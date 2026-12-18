# M17 + M19 — DirectPlay 联机通信与 Miles 音频 / Smacker 视频规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. DirectPlay 联机与 COM 生命周期（M17，R7 深度逆向定稿）

- **联机模式与核心全局（EXE 实证）**：
  - `gbMultiplayer (0x0069954C)`：非零表示联机/网络会话活跃。
  - `g_NetSession (0x0069D808)`：指向 `CDPlay` 传输层对象（大小 `0xF4` 字节，工厂函数 `0x005555B0`，`0x0055563B` 写入虚表指针 `0x00640D04`，共 40 槽 `+0x00..+0x9C`）。
  - `g_LocalDpid (0x0069D608)`、`gbIsHost (0x0069D804)`、`g_NetReentryLock (0x0069958C)`、`g_LastKeepaliveTick (0x0069D818)`、`g_NetQueue (0x0069D630)`。
  - DirectPlay 4 COM 标识（`.rdata` 逐字节核验）：
    - `CLSID_DirectPlay (0x00643E18)` = `{d1eb6d20-8923-11d0-9d97-00a0c90a43cb}`
    - `IID_IDirectPlay4A (0x00643E28)` = `{0ab1c531-4745-11d1-a7a1-0000f803abfc}`
    - `H3_APP_GUID (0x0063DC18)` = `{8b743aa0-53b2-11d2-808a-00600895fb43}`
- **最小现代传输层替换接缝（`CDPlayShim`）**：
  - Hook `0x005555B0` 返回 `0xF4` 字节的 `CDPlayShim` 对象并挂载自定义虚表，仅需实现 `0x00640D04` 中的 **15 个核心虚槽**（`+0x00` 析构 / `+0x04` / `+0x08` / `+0x0C` / `+0x10` / `+0x18` / `+0x1C` / `+0x20` / `+0x5C` / `+0x60` / `+0x64` / `+0x68` / `+0x70` / `+0x80 Send (0x00497560)` / `+0x88 Receive (0x004975B0)`）即可彻底绕开 `dplayx.dll`，对接现代 TCP/QUIC/Relay 传输。
  - **关键契约（`DPERR_NOMESSAGES`）**：`0x00552D67` 原指令为 `3d be 00 77 88 74 34`（`cmp eax, 0x887700BE; je +0x34`）。当 `CDPlayShim::Receive (+0x88)` 因队列为空返回 `false` 时，**必须同步写入 `[this+0x40] = 0x887700BE`**，否则原版收包泵会误判为致命传输错误。
- **消息协议与同步状态机（20 字节定长包头 `H3NetPacketHeader`）**：
  - 包头布局（已入 `sdk/H3_COMPLETE4_H3HD_HOTPATHS.h`，`static_assert(sizeof == 0x14)`）：`+0x00 senderDpid`、`+0x04 msgId (0x3E8..0x436)`、`+0x08 totalSize`、`+0x0C field_0C`、`+0x10 payloadSize`。
  - **收包主泵**：`InputManager::Poll (0x004ED490)` 内部 `0x004ED62B`（`e8 80 70 06 00`）是 `ReceivePumpOuter (0x005546B0)` 的**唯一调用点**，每 60ms (`+0x3C`) 驱动 `0x00552B60` 读取网络包入 `g_NetQueue (0x0069D630)`。
  - **发包重传与超时**：`Retry5Send (0x005533D0)` 最多尝试 6 次（每次间隔 200ms），超过 15s (`0x3A98`) 弹出网络等待弹窗 `0x004F6530`；对端 ACK 超时门限在 `0x004CB599`（`3d 30 75 00 00`，即 `0x7530` = 30,000ms）。
  - **战斗锁步与回合交接**：战斗核心消息 ID 包含 `0x3EE`（动作指令）、`0x3F0`（就绪确认）、`0x3EC`（联机聊天）、`0x3F6`（断线通知）；回合交接差异同步文件位于 `.rdata` `0x00660410 ("orig.dat")` 与 `0x00677FA0 ("data\diff.dat")`；会话随机数同步点 `0x00554F10` 显式调用 `RNG::Seed (0x0050C5F0)` 与 `RNG::RandRange (0x0050B230)`。
- **联机大厅与聊天 UI 接缝**：
  - 联机建房/选图大厅：`NewScenarioDlg`（虚表 `0x00641CD0`，消息处理 `0x00587D00`）。
  - 联机聊天输入框：`H3ChatEdit`（虚表 `0x00640E94`）与 `CombatChatEdit`（虚表 `0x00640ECC`）；入站聊天文本统一拦截点为 `0x00554A20`。
- **COM 生命周期与 H3HD 联机红线**：
  - `ole32.dll` 仅导入 `CoInitialize` 与 `CoCreateInstance`，原版退出前不调用 `CoUninitialize`；H3HD 若在同一主线程使用 DirectWrite/WIC/COM，须做好 STA 幂等与 `RPC_E_CHANGED_MODE` 容错。
  - 联机模式下严禁阻断 `0x004ED490` / `0x00555190` 收包泵，且严禁在任何本地渲染 Hook 中调用 `RNG::RandRange`。
- **R7-3 实机保活验证结果（单实例内存态 `CDPlayShim`）**：
  - 条件：`gbMultiplayer = 1`、`0x4EC61A` 空队列等待 `waitMs = 4`、小窗口最小化（`IsIconic = True`）持续 `47,094.2 ms`（原始汇总 `tmp/r7_net_summary.json`）。
  - 实测指标：`0x005546B0` 与 `CDPlayShim::Receive (+0x88)` 均精确触发 `762` 次（最小化频率 `16.18 Hz` vs 前台 `16.13 Hz`），最大间隔 `101.15 ms`，主线程 CPU `0.33%`，`net_retry_delta = 0`，`ddraw_blt_delta = 0`，进程存活 `alive = true` 且干净退出 `clean_exit = true`。
  - **范围边界说明**：R7-3 已闭环验证“主循环最小化保活 + `CDPlayShim` 虚表与 `0x887700BE` 契约”；**双机真实 TCP/IP 联机回合交接（`orig.dat`/`diff.dat` 零失步）**仍列为联机上线前的双端实机验收项。

## 2. Miles/AIL 音频与 Smacker/Bink 视频（M19）

- **`SoundManager (0x006993C4, vtable 0x0063FE54)`**：
  - 关键全局：`0x0069FE78` 当前流媒体句柄、`0x00699608` 全局静音/失焦标志、`0x00699290` 音频禁用标志、`0x00698764` 音效音量开关。
  - 线程同步：全部 Miles/AIL API 调用（`0x63A3D4`/`0x63A410`/`0x63A424`/`0x63A430`）外层均加 Win32 `CRITICAL_SECTION`（`SoundManager+0x90`，由 `EnterCriticalSection 0x63A18C` / `LeaveCriticalSection 0x63A188` 保护；对象共含 `+0x90/+0xA8/+0xC0` 三个连续 CS）。
  - 窗口失焦联动：`WndProc (0x004F7C00)` 收到失焦/激活消息时自动调用 `0x59AC00`/`0x599B90`（暂停）与 `0x59A3F0`/`0x599C40`（恢复）。
- **视频呈现桥接**：
  - `SmackToBufferRect (0x005979D0)` 调 Smacker 解码导出 `0x63A46C` 直接写入主软件帧缓冲 `[g_WinMgr+0x40]`，随后调用 `HeroWindowManager::UpdateScreen (0x00602BD0)` 呈现。
  - **H3HD 视频接管策略**：因为视频帧最终仍走 `0x00602BD0` 脏区提交，H3HD 只需通过 M09 的 `UpdateScreen` 脏区纹理上传链路即可天然兼容过场与主菜单 Smacker/Bink 视频，无需重写解码器。

## 3. 联机发包/超时与 Miles/Bink 初始化边界

- **`NetManager::SendPacketToPlayer (0x005545F0, ret 0x08)` / `BroadcastPacket (0x00482390)` / `ProcessNetworkQueue (0x004F2CE0)`**：均以 `0x0069954C != 0` 为联机总开关；`0x005546B0` 含 `0x927C0`（600,000 ms）联机超时检测。
- **`SoundManager::InitAudio (0x005997D0)`**：经 IAT `0x63A3E0..0x63A43C` 初始化 Miles Sound System 驱动，并经 `_SmackSoundUseMSS@4 (0x63A450)`、`0x5999EF (_BinkOpenMiles@4)` 与 `0x5999FA (_BinkSetSoundSystem@8)` 绑定 Smacker/Bink 音频输出；`BinkVideo::OpenAndStart (0x004B69F0)` 经 `binkw32.dll` IAT `0x63A38C..0x63A3BC` 启停 Bink 过场视频。

## 4. 循环音通道池 (`0x00599E80`/`0x0059A210`)、视频帧推进 (`0x00597740`) 与退出静默

- **循环音与通道池控制（均 `STATIC_ONLY`，分类 `KEEP_NATIVE`）**：
  - **`SoundManager::StopSample (0x00599E80, __thiscall, ret 0x04)`**：共 19 处直接调用方（含 `AdvMgr::DrawActiveHeroOverlay 0x47FF9E` 停止马蹄/划船循环音）。校验 `ds:0x699290 == 0`、`[ecx+0x3C] != 0`、`sample != 0` 后，加 `SoundManager+0x90` 临界区调用 `mss32.dll!_AIL_end_sample@4 (0x63A430)` 并解锁。
  - **`SoundManager::WaitForSample (0x00599EC0, __thiscall, ret 0x08)`**：等待音频播放结束（默认超时 `0xFA0 = 4000ms`），在循环查询 `AIL_sample_status (0x63A424) == 4 (SMP_PLAYING)` 期间持续调用 `IdleTick (0x4F7FB0)` 与 `InputManager::Poll (0x4ED490)`。
  - **`SoundManager::PlaySample (0x0059A210, __thiscall, ret 0x04)`**：共 28 处直接调用方（含 `0x47FFB0` 启动移动循环音）。校验 `0x699290`/`[ecx+0x3C]`/`[ecx+0x84]`/`0x691209`/`0x698764` 后，加 `SoundManager+0x90` 临界区，按 `[wav+0x28]` 索引通道分组表 `0x00684AB8`，遍历 `[ecx+0x44 + esi*4]` 查找 `AIL_sample_status == 2 (SMP_DONE)` 的空闲槽（满槽时按轮转抢占并先调 `AIL_end_sample`），绑定音频缓冲、循环次数、音量并启动播放。
- **视频双入口分工（`0x005976E0` vs `0x00597740`）**：
  - `Video::Tick (0x005976E0, ret 0x00)`：由 `IdleTick (0x4F7FB0)` 调用，带重入守卫 `ds:0x69FE54`，分别推进 Smacker (`0x598EB0`) 与 Bink (`0x44DAA0`)。
  - **`Video::DoFrame (0x00597740, ret 0x00)`**：7 处直接调用方（含 `H3BaseDlg::Redraw 0x5FF0A7`、`0x5FEBD4`、`0x4EE88C`）。不置 `0x69FE54`；若 Smacker 活跃且未暂停 (`0x69FE18 == 0`) 且 `0x69FE5C != 0`，调用 `smackw32.dll!_SmackDoFrame@4 (0x63A454)`；若 Bink 活跃且未暂停 (`0x694CDC == 0`)，尾跳 `0x0044D9E0`（调 `_BinkDoFrame@4`）。因此 H3HD 替换 `0x5FEFF0` 绘制子路径时**严禁跳过 `0x597740`**。
- **退出静默链（`App::Shutdown 0x004F3690` 内部调用序）**：
  1. `ExecutiveManager::CloseAll (0x004B0990, ret 0x00)`：置 `ds:0x699608 = 1` → 调 `SoundManager->vtable[1]`（停止采样并调 `mss32.dll!_AIL_shutdown@0 (0x63A434)`）。
  2. `NetManager::Shutdown (0x005544B0, ret 0x00)`：清空联机标志 (`0x69D804`/`0x6989F0`/`0x69D7B8`/`0x69D7C4`) 与 20 槽玩家表 (`0x69D7B0`, 步长 `0x88`)；若 `0x69954C != 0`，经 `0x69D808` 虚表 `[+0x20]/[+0x18]/[+0x00]` 关闭 DirectPlay 会话并清零 `0x69954C`。
  3. 视频清理：`0x00598440` 释放 3 块 Smacker 全局缓冲 (`0x69FE2C`/`0x69FDE0`/`0x69FE28`)；`0x005986E0` 调用 `CloseHandle` 关闭 3 个 `.vid` 文件句柄 (`0x682E80`/`0x682E7C`/`0x682E84`) 并释放索引表 (`0x69D848`/`0x69D850`)。
  4. `SoundManager` 析构（`0x004F387A..0x004F389F`）：销毁 `+0x90`/`+0xA8`/`+0xC0` 三个 `CRITICAL_SECTION`。

## 5. 静态与动态缺口区分登记（M17/M19）

| 条目 | VA | 当前状态 | 缺口说明 |
|---|---|---|---|
| `Video::SmackToBufferRect` | `0x005979D0` | `LIVE_PASS` | 过场/主菜单视频解码写入帧缓冲已实机验证 |
| `CDPlay` 工厂 / 虚表 / `DPERR_NOMESSAGES` / `ReceivePumpOuter` | `0x005555B0` / `0x00640D04` / `0x00552D67` / `0x005546B0` | `EXE_VERIFIED + LIVE_SHIM_PASS` | R7 已完成 EXE 逐字节/GUID 确权，且单实例 `CDPlayShim` 最小化 `47.09s` 实机保活通过（`762` 次、`16.18 Hz`、CPU `0.33%`） |
| `NetManager` 协议包头 / `Retry5Send` / 战斗锁步 / 聊天拦截 | `0x005533D0` / `0x004CB599` / `0x00554A20` | `EXE_VERIFIED` | 包头（20B）、消息 ID（`0x3E8..0x436`）、`0x7530` 超时与 `orig.dat`/`diff.dat` 已静态确权；**双机真实 TCP/IP 回合交接**留待双端实机联调验收 |
| `SoundManager::StopSample` / `PlaySample` | `0x00599E80` / `0x0059A210` | `STATIC_ONLY` | 静态 ABI（`ret 0x04`）与 `SoundMgr+0x90` 锁闭环；尚未独立登记动态退栈 |
| `Video::Tick` / `Video::DoFrame` | `0x005976E0` / `0x00597740` | `STATIC_ONLY` | 静态确认 `ret 0x00` 与 Smacker/Bink 帧推进副作用；待独立动态采样 |

## 6. R10 高清音视频替换、魔法书与战役简报接缝

- **音频高清同步（`g_SoundMgr = 0x006993C4`，勘误：旧文档偶见 `0x00699414` 引用数为 0）**：
  - `mss32.dll` 共 31 项 IAT 导入（`0x0063A3C4..0x0063A43C`）；BGM 开流/切歌入口 **`0x0059A6B0`**、音量淡入淡出/同步入口 **`0x0059B080`**，可保留原生 SFX 并将 BGM 侧挂替换为无损 FLAC/OGG。
- **高清视频替换（外部 MP4/WebM 替代 `.bik`/`.smk`）**：
  - Bink 打开封装 **`0x0044D5A0`**（`binkw32.dll` 13 项 IAT）、Smacker 打开封装 **`0x00598790`**（`smackw32.dll` 11 项 IAT），均接收无后缀视频名 `ECX`；最终呈递统一汇聚于 **`0x005979D0`**，可在此提交高清硬件解码纹理并保留原版按键跳过状态机。
- **魔法书与战役界面**：
  - **魔法书 `H3SpellbookDlg`**：虚表 `0x00641DCC`，构造 `0x0059BDF0`（逻辑框 `x=90, y=2, w=620, h=595`），活跃全局指针 **`0x006A34EC`**，`[+0x60]` 法术域、`[+0x64]` `H3Hero*`、`[+0x68]` 法力上下文、`[+0x6C]` 输出法术 ID；持久化状态 `0x00684B40..0x00684B48`、`0x006A34F4`。
  - **战役系统**：选关大地图 `CampaignSelectDlg (vt 0x0063BC2C, ctor 0x004590C0)`、过场简报 `CampaignBriefingDlg (vt 0x0063BCA4, ctor 0x0045DEE0)`、区域高亮子控件 `CampaignMapSubCtrl (vt 0x00645810, ctor 0x00488880)`；接入 R10-1 字体与 R10-2 视频接缝即可自动实现 4K 战役简报。
