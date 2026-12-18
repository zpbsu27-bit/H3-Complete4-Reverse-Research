# M17 + M19 — DirectPlay 联机通信与 Miles 音频 / Smacker 视频规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. DirectPlay 联机与 COM 生命周期（M17）

样本为 PE32 i386，基址 `0x00400000`，SHA-256 `aac39e8cf7ff46fb009057bd53716f4be46a88a49b857165b8d19e04df9d3d7d`。独立复核使用 ReverseResearch 和 radare2 6.2.2，证据限于母本静态字节、分支与当前 H3 生产调用链。

| 项目 | 独立复核结果 |
|---|---|
| 原版创建与生产接管 | `0x005555B0` 返回 AL 成功状态，分配 `0xF4`，在 `0x0055563B` 写虚表 `0x00640D04`，`0x00555659` 将指针写到 `0x0069D808`。调用方 `0x005556EF` 和 `0x0055593C` 均检查 AL。原生初始化槽 `+0x04 -> 0x00498A60` 调 `CoCreateInstance`。H3HD 持有 IAT `0x0063A444` 的真实接缝，LuckbarNet 构造 COM Play4A / Lobby3A 对象。原版 `CDPlay` 包装层继续成立。 |
| 两层虚表 | 原生 `CDPlay` 的 `+0x80/+0x88/+0x8C` 分别指向 `0x00497560/0x004975B0/0x00497C50`，COM 指针在 `this+0x2C`。原生表连续函数指针延伸到 `+0x120`，随后是浮点数据和下一张表。64 项机器索引是截取，早期 40 槽和 15 槽替换范围都不足以描述它。其外层 Send / Receive 与 COM 的 `+0x68/+0x64` 分开核对。 |
| GUID | `0x00643E18` 为 `CLSID_DirectPlay = {d1eb6d20-8923-11d0-9d97-00a0c90a43cb}`，`0x00643E28` 为 `IID_IDirectPlay4A = {0ab1c531-4745-11d1-a7a1-0000f803abfc}`，`0x0063DC18` 为应用 GUID `{8b743aa0-53b2-11d2-808a-00600895fb43}`。原版直接导入 ole32 的 `CoInitialize` 和 `CoCreateInstance`，导入表中无 `CoUninitialize`。 |
| 收包与空队 | `0x004ED62B` 是本次扫描找到的唯一直接调用 `0x005546B0` 的位置。`0x004ED623` 设下一轮 60 ms 阈值，`0x005546B0` 检查模式和会话后进 `0x00552B60`。COM `Receive` 在空队时返回 `0x887700BE`，由原版 `0x004975EF` 写入包装层 `+0x40`，`0x00552D67` 按空队退出。缓冲不足 `0x8877001E` 走原版重配与再次读取。 |
| 队列与计时 | `0x00554400` 从 `0x0069D808` 取 receiver 后调用 `0x00553040`，后者消费包装层 `+0x6C` 起的队列字段，`+0x94` 为数量。`0x0069D630` 是另一个回合计时对象，`0x004ED630` 把它交给 `0x00557AF0`，`0x00557AA0` 对照时钟与限时。`0x0069D818` 的 600,000 ms 分支在 `0x0055473C` 构造 `0x42F`，所以该阈值用于周期发送。 |
| 20 字节原包头 | `+0x00` 玩家索引，`+0x04` DPID，`+0x08` 消息 ID，`+0x0C` 当前总长，`+0x10` 是保留或按路径使用的字段。`0x0055473C..0x00554781` 构造 `0x42F`，`0x00554649/0x0055465B` 写前两字段，`0x005533FD` 以 `[pkt+0x0C]` 发包。`0x00553345` 把原包总长写入压缩包的 `+0x10`，负载从 `+0x14` 开始。冒险分派的 `0x3E8..0x436` 是该跳表范围。 |
| 重试和状态 | `0x005533D0` 的循环计数从 0 到 5。普通发送失败走 `0x004F83C0` 的 200 ms 消息等待，第六次失败后调用 `0x004F6530` 并传入 15,000 ms。`0x88770096` 是 INVALIDPLAYER，与 E_INVALIDARG 有专门分支，相关掉线处理构造 `0x3F6`。`0x004CB599` 的 30 s 位于回合文件交接等待路径。 |
| 聊天、战斗和大厅 | `0x3EC` 的冒险分派入口 `0x00405EE2` 把 `pkt+0x14` 放 ECX、玩家索引放 EDX，再调 `0x00554A20` 格式化聊天。实读 `0x00478F0B` 构造 `0x3EE`，`0x00475200/0x00475FC1` 构造 `0x3F0`。选图对话框基虚表为 `0x00641CAC`，槽 9 在 `0x00641CD0` 指向 `0x00587D00`。`0x00554F10` 的一条分支在 `0x0055503F/0x0055504B` 调 Seed/RandRange，按此分支验证同步。 |
| 回合文件与退出 | `0x004CAFD0` 是带 SEH 的发送函数入口，`0x004CB270` 是内部条件指令。发送侧使用 `0x00677FB0 (data\orig.dat)` 与 `0x00677FA0 (data\diff.dat)`，接收侧 `0x004CC496` 是打开差异文件路径内的指令。`0x005544B0` 经 `+0x20/+0x18/+0x00` 作关闭及退役，并清会话指针与联机标志。 |

R7-3 历史记录报告单实例最小化 47.09 秒、收包调用 762 次和干净退出。本轮目录中未取得引用的原始汇总，保留为历史报告。真实双端最小化、战斗锁步、回合状态/RNG 和自然关房仍需独立验收。

## 2. Miles/AIL 音频与 Smacker/Bink 视频（M19）

- **`SoundManager (0x006993C4, vtable 0x0063FE54)`**：
  - 关键全局：`0x0069FE78` 当前流媒体句柄、`0x00699608` 全局静音/失焦标志、`0x00699290` 音频禁用标志、`0x00698764` 音效音量开关。
  - 线程同步：全部 Miles/AIL API 调用（`0x63A3D4`/`0x63A410`/`0x63A424`/`0x63A430`）外层均加 Win32 `CRITICAL_SECTION`（`SoundManager+0x90`，由 `EnterCriticalSection 0x63A18C` / `LeaveCriticalSection 0x63A188` 保护；对象共含 `+0x90/+0xA8/+0xC0` 三个连续 CS）。
  - 窗口失焦联动：`WndProc (0x004F7C00)` 收到失焦/激活消息时自动调用 `0x59AC00`/`0x599B90`（暂停）与 `0x59A3F0`/`0x599C40`（恢复）。
- **视频呈现桥接**：
  - `SmackToBufferRect (0x005979D0)` 调 Smacker 解码导出 `0x63A46C` 直接写入主软件帧缓冲 `[g_WinMgr+0x40]`，随后调用 `HeroWindowManager::UpdateScreen (0x00602BD0)` 呈现。
  - **H3HD 视频接管策略**：因为视频帧最终仍走 `0x00602BD0` 脏区提交，H3HD 只需通过 M09 的 `UpdateScreen` 脏区纹理上传链路即可天然兼容过场与主菜单 Smacker/Bink 视频，无需重写解码器。

## 3. 联机发包/超时与 Miles/Bink 初始化边界

- `0x005545F0` 用 ECX 接包、EDX 接目标索引，两个附加栈参数控制压缩与发送标志，退栈 `0x08`。索引 `0x7F` 走广播目标。消费者 `0x004F2CE0` 在 `0x004F2D10` 检查字节重入标志 `0x0069958C`。
- **音视频接口划分**。`SoundManager::InitAudio (0x005997D0)` 通过 Miles 及 Smacker/Bink 音频入口初始化输出。Bink 启动可沿 `0x0044D830` 核对。`0x004B69F0` 的 `0x004B6A0F/0x004B6A20/0x004B6A34` 分别访问 IFC20 的 DestroyEffect、CreateEffect、Start。

## 4. 循环音通道池 (`0x00599E80`/`0x0059A210`)、视频帧推进 (`0x00597740`) 与退出静默

- **循环音与通道池控制（均 `STATIC_ONLY`，分类 `KEEP_NATIVE`）**：
  - **`SoundManager::StopSample (0x00599E80, __thiscall, ret 0x04)`**：共 19 处直接调用方（含 `AdvMgr::DrawActiveHeroOverlay 0x47FF9E` 停止马蹄/划船循环音）。校验 `ds:0x699290 == 0`、`[ecx+0x3C] != 0`、`sample != 0` 后，加 `SoundManager+0x90` 临界区调用 `mss32.dll!_AIL_end_sample@4 (0x63A430)` 并解锁。
  - **`SoundManager::WaitForSample (0x00599EC0, __thiscall, ret 0x08)`**：等待音频播放结束（默认超时 `0xFA0 = 4000ms`），在循环查询 `AIL_sample_status (0x63A424) == 4 (SMP_PLAYING)` 期间持续调用 `IdleTick (0x4F7FB0)` 与 `InputManager::Poll (0x4ED490)`。
  - **`SoundManager::PlaySample (0x0059A210, __thiscall, ret 0x04)`**：共 28 处直接调用方（含 `0x47FFB0` 启动移动循环音）。校验 `0x699290`/`[ecx+0x3C]`/`[ecx+0x84]`/`0x691209`/`0x698764` 后，加 `SoundManager+0x90` 临界区，按 `[wav+0x28]` 索引通道分组表 `0x00684AB8`，遍历 `[ecx+0x44 + esi*4]` 查找 `AIL_sample_status == 2 (SMP_DONE)` 的空闲槽（满槽时按轮转抢占并先调 `AIL_end_sample`），绑定音频缓冲、循环次数、音量并启动播放。
- **视频双入口分工（`0x005976E0` vs `0x00597740`）**：
  - `Video::Tick (0x005976E0, ret 0x00)`：由 `IdleTick (0x4F7FB0)` 调用，带重入守卫 `ds:0x69FE54`，分别推进 Smacker (`0x598EB0`) 与 Bink (`0x44DAA0`)。
  - **`Video::DoFrame (0x00597740, ret 0x00)`** 由 `H3BaseDlg::Redraw (0x005FF020)` 在 `0x005FF0A7` 条件调用。Smacker 与 Bink 分别按活跃及暂停状态推进。替换弹窗绘制须保留此调用，`0x005FEFF0` 是按控件 ID 查找。
- **退出静默链（`App::Shutdown 0x004F3690` 内部调用序）**：
  1. `0x004F374E` 调 `NetManager::Shutdown (0x005544B0)`，由包装层关闭或退役会话并复位联机槽。
  2. `0x004F3759` 调 `ExecutiveManager::CloseAll (0x004B0990)` 完成对象栈的关闭。更早的音频及窗口清理见 [M20](M14_M20_CORE_DATA_SYNC_QUIESCENCE.md)。
  3. `0x004F3768/0x004F376D` 调 `0x00598440/0x005986E0` 清理视频缓冲与 VID 句柄。
  4. `SoundManager` 析构（`0x004F387A..0x004F389F`）：销毁 `+0x90`/`+0xA8`/`+0xC0` 三个 `CRITICAL_SECTION`。

## 5. 静态与动态缺口区分登记（M17/M19）

| 条目 | VA | 当前状态 | 缺口说明 |
|---|---|---|---|
| `Video::SmackToBufferRect` | `0x005979D0` | `LIVE_PASS` | 过场/主菜单视频解码写入帧缓冲已实机验证 |
| 创建、收包与 HRESULT | `0x005555B0` / `0x00640D04` / `0x00552D67` / `0x005546B0` | 静态独立复核 | 单实例 R7-3 只保留历史报告，当前候选需重验。 |
| 发送、战斗消息与回合文件 | `0x005533D0` / `0x004CB599` / `0x00554A20` | 静态独立复核 | 真实双端协议结果仍待联测。 |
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
