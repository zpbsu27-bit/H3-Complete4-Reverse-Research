# H3HD 工程开发指南：架构分工、零泄漏接缝与安全边界（R1–R6 定稿封版）

[返回总目录](README.md)

> **适用目标**：`Heroes3.exe`（Complete 4.0，PE32/x86，`ImageBase = 0x00400000`，2,732,032 bytes）。  
> **封版状态**：R1–R6 逆向与实机验缝已全部闭环。本手册所有补丁字节、跳转目标与全局槽均已对照原版 EXE 独立复核；所有实机指标均对应小窗口无闪烁（`806×649` / 客户区 `800×600`）配对测试原始 TSV 日志，可直接交付 H3HD 渲染层开发使用。

## 一、H3HD 核心架构分工

- **原版 EXE 负责**：游戏规则、AI、随机数（RNG）、网络同步、存档及权威状态。战斗、英雄、城镇、伤害与技能计算等无算法缺陷的原生逻辑**不要为性能重写**。
- **H3HD 负责**：高清资源（3X/BC7）、画面生产、视觉动画、界面渲染及最终呈现。
- **接缝原则**：通过明确的数据/事件接口连接；混合函数只拆视觉与非视觉副作用，**严禁整体跳过**；原版不再重复生产 H3HD 已完成的 1X 画面；重度优化（流式加载、纹理缓存、增量合批）全部落在 H3HD 独立 C++ 模块，EXE 侧只保留极小且栈平衡的固定接缝。

## 二、P0 生产级接缝速查表（15 个联合实机验证接缝）

### 2.1 1X 画面泄漏清零与 DDraw 脱钩（S1–S4 + S2b）

全二进制穷尽审计证实：
- **GDI 写屏 IAT 为零**：`BitBlt`、`StretchBlt`、`SetDIBitsToDevice`、`StretchDIBits`、`GetWindowDC` 均未导入（0 xrefs）；`GetDC`/`ReleaseDC`（`0x63A2EC`/`0x63A2F0`）仅用于属性查询。
- **全部 DDraw 表面交叉引用清底**：`g_PrimarySurf (0x6AACBC)`、`g_BackSurf (0x6AACC0)`、`g_CursorSurf1/2/3 (0x6AACC4/C8/CC)`、`g_Clipper (0x6AACD0)`。
- **视频链路清底（R5-3）**：全二进制扫描 `_SmackDoFrame@4 (0x63A454)`（4 xrefs）、`_SmackToBuffer@28 (0x63A458)`（6 xrefs，全写 `WinMgr+0x40` 软缓冲，0 DDraw Lock）、`_SmackToBufferRect@8 (0x63A46C)`（3 xrefs，全在 `0x5979D0`）；`Video_PresentFrame (0x005979D0)`（13 个调用方）仅有 3 条出口——Smacker（`0x597AC1 -> 0x602BD0`，S1 拦截）、Bink 常规（`0x597B95 -> 0x602BD0`，S1 拦截）、Bink 直写 DDraw（`ds:0x694CD4 == 0x1D`，`0x597BE4`，S3 拦截），**确认不存在第三条 DDraw 输出路径**。

| 接缝 | 目标 VA | 原字节（EXE 已核对） | 补丁 / 处置（均 `ΔESP = 0`） | 安全约束与说明 |
|---|---|---|---|---|
| **S1** | `0x005FFEB8`（`PresentRect` 内） | `A1 C0 AC 6A 00` | `E9 0A 03 00 00`（`jmp 0x006001C7`） | 与原版 `0x5FFEB2 jle 0x6001C7` 同收敛点；配合 `0x44E250(keep_buffer=1)` 保持 `WinMgr+0x40` 与 `0x6AAC70` 持久可读 |
| **S2** | `0x0050CDD1`（`MouseMgr::DrawCursor` 内） | `74 06` | `90 90` | 强制走 `0x50CDD3 -> 0x50D4E7` 安全退出（保持 `LeaveCriticalSection` + SEH 完整），一次性清零主线程与后台线程 `0x577740` 全部 **9 处** `0x6001D0` 调用 |
| **S2b** | `0x0050D932`（`MouseMgr::SetCursor` 内） | `A1 C4 AC 6A 00` | `E9 CA 00 00 00`（`jmp 0x0050DA01`） | GPU 光标接管后直达 `LeaveCriticalSection` 收尾，消除切光标时对 `g_CursorSurf1 (0x6AACC4)` 的离屏 `Blt/Lock/Unlock` |
| **S3** | `0x00597BE4`（`Video::PresentFrame` 内） | `A1 C0 AC 6A 00` | `EB 69 90 90 90`（`jmp 0x00597C4F`） | 跳过 Bink `ds:0x694CD4 == 0x1D` 直调 `g_PrimarySurf->Blt (+0x14)` @ `0x597C1D` |
| **S4** | `0x006003C0`（`DDraw_SetDisplayMode`） | Hook 拦截 | 阻止切回 16bpp 全屏 | 防止 Alt+Tab / 失焦恢复触发全屏分辨率切换 |

> **注意**：若跳过 `0x602DC0`（过场交叉淡化），必须调用 `0x006030C0` 释放 `WinMgr+0x4C` 快照缓冲，防止内存泄漏。

### 2.2 小窗口启动、空闲 CPU 根治与大场景 1X 光栅脱钩

- **启动即小窗口零全屏闪烁配方（`CREATE_SUSPENDED` 在 `WinMain` 前写入，实机验证 `806×649` / 客户区 `800×600`）**：
  1. `*(uint32_t*)0x006987B8 = 0`（`g_FullScreen = 0`）；
  2. `0x0050B370`：`23 F1` -> `33 F6`（防止注册表读取将全屏标志覆盖回 1）；
  3. `0x006014A9`：`0F 94 C0` -> `B0 01 90`（跳过 `0x00601460` 的 16bpp 桌面色深检查）。
- **大地图 1X 瓦片光栅脱钩（`ΔESP = 0`）**：
  - `DW1`：`0x0040F478 -> 0x0040F6ED`（跳过前 8 层 1X 光栅，保留 `0x40F6ED..0x40F70F` 英雄步进）
  - `DW2`：`0x0040F710 -> 0x0040F769`（跳过第 9 层与边框）
  - `HO1`：`0x0047FCAD -> 0x0047FF62`（必须在 `0x47FCAC push ebx` 之后起跳；保留 `0x47FF62..0x47FFD9` 步行帧步进与脚步声）
- **城镇 1X 场景脱钩与 1-bit HitMask（R5-1 实机通过）**：
  - `TW1`：`TownMgr::DrawTownScene (0x005D5410)` 内 **`0x005D541A`**（原 5 字节 `B9 80 A9 03 00`）-> **`EB 18 90 90 90`**（`jmp 0x005D5434`，直入 `call 0x004ED490`，`ΔESP = 0`），一次性跳过每帧 960KB（`0x3A980` dwords）`rep stosd` 清零与 1X 背景 PCX（`0x450810`）。
  - `TW2`：`BuildingSprite::Draw (0x005C2FF0, thiscall ret 8)` 精确微切缝（EXE 反汇编实证）：
    - 函数体分段：`0x5C3001..0x5C328C` 为 7 次 `0x47BCF0`（1X 彩色建筑渲染 + `[esi+0x04]` 步进，`0x5C3006 push edi` 与 `0x5C3297 pop edi` 配对）；`0x5C328D..0x5C32CE` 为 `0x44FDB0`（1X 黄色悬浮描边）；`0x5C32CF..0x5C330A` 为 `drawHitMask ([ebp+0x0C])` 判别并经 `[esi+0x28]`（`Pcx8*`）调 **`0x0044FDF0`**（`@ 0x5C3307`）写 `[TownDlg+0x50]` 轮廓。
    - **精确 5 字节补丁**：在 **`0x005C3001`**（位于 `0x5C3006 push edi` 之前，原字节 `A1 FC 94 69 00`）写入 **`E9 C9 02 00 00`**（`jmp 0x005C32CF`，**`ΔESP = 0`**），一次性跳过全部 1X 彩色绘制与悬浮描边，**完整保留 `0x0044FDF0` 1-bit HitMask 写入**；若需要保持原版 `[esi+0x04]` 建筑动画帧索引同步，可在 GPU 侧或跳前 stub 自行按 `[esi+0x18]` 步进。
  - **1-bit HitMask 最小保留方案**：城镇建筑轮廓写路径 `[BuildingSprite+0x28]`（`Pcx8`，vtable `0x0063BA14`，`0x44FDF0 -> 0x44FBA0`，内循环 `0x44FC38..0x44FC4A`）仅检查 `pixel != 0`（从不读调色板 `+0x50`）；全二进制仅 2 处读 `[TownDlg+0x50]`（`uint16_t[800*600]`）：悬浮 `0x005C77BA..0x005C77EC`（写 `ds:0x006AA9E8 = g_TownHoverBuildingId`，`0..0x2B`）与点击 `0x005D34A2..0x005D34AD`（`-> 0x005D4AC0`）。H3HD 只需按需保留 1-bit 轮廓掩码，无需保留整张 1X 彩色底图。
- **四类主循环空闲 CPU 根治（唯一 Hook 点 `0x004EC61A`）**：
  - 大地图（`0x4B0E40`）、城镇（`0x5D3240`）、战斗（`0x4740D0`）、模态弹窗（`0x602520`）四类主循环在空闲时全部汇聚到 `InputMgr::PopMsg (0x004EC590)` 的空队列分支 **`0x004EC61A`**（原 6 字节：`89 75 E0 89 75 E8`）。
  - 在 `0x004EC61A` 接入 Win32 **`MsgWaitForMultipleObjects(0, NULL, FALSE, waitMs, QS_ALLINPUT)`**：
    - 单机（`*(uint32_t*)0x0069954C == 0`）：**`waitMs = 8`**（保障 110/150ms 动画与音视频服务零丢帧）。
    - 联机（`*(uint32_t*)0x0069954C != 0`）：**`waitMs = 4`**（远低于 `0x4ED490` 的 60ms 网络收包泵周期）。
  - **AI 零拖慢保证**：**严禁对 `0x004F7FB0 (IdleTick)` 无条件 `Sleep(1)`**（AI 计算循环内联调用 `0x4F7FB0`，但不调用 `0x4EC590`）。

### 2.3 冒险地图高速拖图与 GPU 瓦片缓存失效规则

- **权威摄像机坐标（`g_AdvMgr = *(void**)0x00699268`）**：
  - `AdvMgr + 0xE4`（`uint16_t`）：低 10 位为有符号格坐标 X（`(int16_t)(w << 6) >> 6`，允许边界负值如 `-9`）。
  - `AdvMgr + 0xE6`（`uint16_t`）：低 10 位为有符号格坐标 Y；**bit 10 (`0x0400`)** 为地上/地下层 Z（`0=地上, 1=地下`）。
  - 四类写入路径——小地图拖拽（`0x40A160`）、居格/居中（`0x40A4B0`）、小地图点击（`0x4196C0`）、英雄跟随（`0x4178BD`/`0x417E5C`）——写入 `AdvMgr+0xE4/+0xE6` 后，均调 **`0x00412C40`（`AdvMgr::DrawMinimap`，更新小地图框 `[AdvMapDlg+0x4C]`）** 再调 **`0x0040F3F0`（`DrawWorld` 全视口 21×19 重绘）**。
  - **无级拖图与原生命中测试逆变换硬规则（防 31px 错位）**：原版 `0x40DF04` / `0x40E3B6` 严格按 `AdvMgr+0xE4/+0xE6` 整格偏移（`sar reg, 5`，32px/格）反算鼠标所在格。启用 `ff_advmap_subpixel_scroll` 维护亚像素余数 `(subX, subY) ∈ [0, 31]` 时，必须二选一防错位：
    1. **方案 A（推荐：输入坐标逆变换）**：对落在大地图视口 `[advMapWidget+0x18..+0x1E]` 内的鼠标消息，在注入原版 `WndProc`/`MouseMgr` 前将逻辑坐标补偿为 `(mx_native, my_native) = (mx_viewport + subX, my_viewport + subY)`（跨格进位归零 `subX/subY` 时同步回写 `AdvMgr+0xE4/+0xE6` 并调 `0x412C40`），确保任意亚像素停驻下点击、悬停提示与路径预览 0 像素偏差；
    2. **方案 B（松手回正）**：仅在拖拽进行中应用 `(subX, subY)` 渲染偏移，松开拖图按键瞬间向最近整格平滑阻尼吸附回 `(0, 0)` 并同步回写 `AdvMgr+0xE4/+0xE6`。
- **英雄移动步进边界（`0x00480380`）**：扣移动力、刷迷雾、触发物件均在调用方 `0x4805E0`；不可整段跳空 `0x480481..0x4805A3` 插值循环（会丢 `0x4ED490` 轮询、`+0x200` 帧步进与脚步声），启用 DW1/DW2/HO1 下每步至少执行 1 次 `0x40F870(0)`。
- **GPU 瓦片缓存最小失效矩阵（`H3MapItem` 数组 `g_Game + 0x1FB70`，步长 `0x26`）**：
  - **跳过重扫（99%+ 帧）**：纯摄像机平移、地上/地下切层（`0x409FAE`，切换已缓存 Z=0/Z=1 纹理）、水面/熔岩/传送门动画（`0x4ED490` 内 9 次 `0x47BCD0`，`ds:0x6989B4` 110/200ms 节拍，改 shader uniform 即可）。
  - **O(1) 局部刷新**：揭迷雾（`0x49CDD0 -> 0x423110`，更新 Dirty SubRect）、拾取删物件（`0x4A9740`/`0x4AA820`）、占矿/换旗（`0x4A1D60`/`0x4A63B0`）。
  - **全量重建**：仅新回合/读档/切图（`0x41A181`/`0x4BEEA0`/`0x4BEF20`）。

### 2.4 网络与联机红线（`gbMultiplayer = *(uint32_t*)0x0069954C != 0`）

1. **严禁阻断或长周期节流 `0x004ED490`**：其内置 60ms (`+0x3C`) 收包泵 `0x5546B0 -> 0x552B60`（`IDirectPlay4::Receive` -> `g_NetQueue 0x69D630`）；联机态 `0x4EC61A` 等待必须 **≤ 4ms**，否则会触发对端 `0x4CB560..0x4CB5E0` 的 **30s (`0x7530`) 超时断线**。
2. **严禁失焦/最小化时冻结主循环**：联机最小化时仅可跳过 GPU 呈现，不可阻塞在 `GetMessageA`。
3. **现代传输层替换最小接缝（R7 定稿）**：替换 `dplayx.dll` 仅需 Hook `CDPlay` 工厂 `0x005555B0` 返回 `0xF4` 字节 `CDPlayShim`（实现虚表 `0x00640D04` 的 15 个核心槽位，`+0x88 Receive` 队列为空返回 `false` 时**必须写 `[this+0x40] = 0x887700BE` (`DPERR_NOMESSAGES`)**，以匹配 `0x00552D67` 的 `cmp eax, 0x887700BE`）；消息头固定 20 字节（`H3NetPacketHeader`，战斗锁步 `0x3EE`/`0x3F0`），入站聊天拦截点 `0x00554A20`（详见 [M17 网络规范](DOMAINS/M17_M19_NET_AUDIO_VIDEO.md)）。
3. **严禁篡改 `0x004F82E0 (timeGetTime)`**：`0x5533D0` 的 5 次重发与 30s 超时均依赖真实单调时钟。
4. **严禁在网络模态弹窗期间写入 `g_Game`**：`0x4F2CE0` 持有重入锁 `ds:0x69958C == 1` 时，任何对 `g_Game` 的修改都会污染 `orig.dat`（`0x41A181` 保存）基准，导致 `diff.dat` 增量校验失步。
5. **严禁干涉原生 RNG（`0x617E5C` / `0x50B230` / `0x50C5F0`）与回放逻辑**。

### 2.5 线程与安全退出静默协议（5 步强制顺序）

`0x00577740` 是**异步光标线程（`AsyncCursorThread`，每 41ms 调 `MouseMgr->0x50D680->0x50CD90`）**，原版 `0x004F3690` 退出时不等待该线程结束，存在 41ms UAF 竞态。H3HD 退出/卸载前必须按序执行：
1. 置 `*(uint8_t*)0x00699608 = 1`；
2. 若线程句柄 `*(uint32_t*)0x0069FDCC` 或停止事件 `*(uint32_t*)0x0069FDD0` 非空，主线程显式调用原版 **`0x00577810`**（`SetEvent(0x69FDD0)` + `WaitForSingleObject(0x69FDCC, INFINITE)` + `CloseHandle`；若二者初始均为空则无需强呼，对齐 `QuiesceNativeAsyncCursorThreadForShutdown`）；
3. 确认 **`*(uint32_t*)0x0069FDCC == 0` 且 `*(uint32_t*)0x0069FDD0 == 0`** 后，再销毁 H3HD GPU/SwapChain 并卸载 Hook（未清空时应返回失败允许 `StopOwnerRuntime` 安全重试）；
4. 若 `gbMultiplayer != 0`，先允许原版关闭 `g_NetSession (0x69D808)`；
5. 放行原版 `0x004F3690` 进程收尾（注意：未捕获 C++ 异常直达 `0x61D40A terminate` 绕过 `0x4F3690`）。

### 2.6 高清视口与坐标边界（R6-2）

- **全引擎 `800×600`（`0x320 / 0x258`）硬编码分布**：
  - `MouseMgr` 光标绘制裁剪 `0x0050CF3E..0x0050CF5A` 与可见性检查 `0x0050D77B / 0x0050D789` 硬编码 `800×600`。
  - `WinMgr::MoveDlg (0x005FF240)` 居中/边界裁剪 `0x005FF26B / 0x005FF281` 硬编码 `800×600`。
  - **战斗六角格命中测试 `CombatMgr::HitTestHex (0x004647A0)` 100% 硬编码于 `800×600`**（4 块特殊矩形 `0x694EA8..0x694F14`、起点 `(14, 86)`、行高 `42px`、列宽 `44px`、偶数行 `-22px`、`17×11 = 187` 格）——**严禁修改**。
  - **大地图点格命中（`0x40DF04..0x40DF62`、`0x40E3B6..0x40E449`）不硬编码 `800×600`**：仅读取 `[advMapWidget+0x18/+0x1A/+0x1C/+0x1E]` 并按 `sar reg, 5`（32px/格）换算。
- **推荐视口架构**：
  - **菜单 / 城镇 / 战斗 / 弹窗**：原版全程维持 `800×600` 逻辑空间，H3HD 窗口坐标做**等比逆映射**喂入 `WndProc` / `MouseMgr`，GPU 按 3X/4K 渲染，**零破坏原生命中测试**。
  - **大地图（可选真宽屏扩展）**：仅需同步放宽 `[advMapWidget+0x1C/+0x1E]` 与 `MouseMgr` 可见性上限 `0x50D77B/0x50D789`，同时保持城镇/战斗/弹窗留在 `800×600` 逻辑域。

## 三、P1 生产级接缝与边界（资源 / UI / 战斗）

### 3.1 资源加载、元数据占位与缺陷定稿补丁（R4-1 + R6-3 复核修正）

- **八种名称资源工厂**：`LoadPcx8 (0x55A800)`、`LoadPcx16 (0x55AFD0)`、`LoadPalette16 (0x55B3E0)`、`LoadFont (0x55BB00)`、`LoadTextFile/Table (0x55BDD0 / 0x55C0A0)`、`LoadWav (0x55C720)`、`GetSprite (0x55C7B0)`。
- **HitTest 像素依赖分类**：
  - **可 100% 跳过 1X 像素解码（仅保留宽高/帧数元数据占位）**：大地图 DEF、战斗 DEF、常规 UI `Pcx8`/`Pcx16`。
  - **必须保留轻量化 CPU 数据**：城镇建筑轮廓保留 **1-bit HitMask**；`H3Font` 保留字形宽度表供 `0x4B5820/0x4B5920/0x4B5990` 测宽。
  - **严禁 stub**：`Palette16`、`TextFile (0x642D98)`、`TextTable (0x642DA4)`、`Wav`。
- **原版资源加载两处缺陷定稿补丁（已修正 R6-3 跳入指令中段隐患）**：
  - **缺陷 A（OOM 判空）**：`0x0055C93A`（`call 0x616ED2`）分配临时 LOD 缓冲后无 NULL 检查；切入 **`0x0055C93F`**（原 6 字节 `8B 4E 14 83 C4 04`）-> `E9 <rel32> 90` 跳入 `stub_oom`：先执行 `add esp, 4; test eax, eax; jz .oom_fail`，正常路径补执行 `mov ecx, [esi+0x14]; jmp 0x0055C945`；**`.oom_fail` 必须执行 `pop edi; pop esi; xor eax, eax; jmp 0x0055C9BD`（或直接跳至 `stub_leak` 的 `.skip_free` 标签），严禁跳往 `0x0055C9B9`**（因缺陷 B 的 6 字节补丁覆盖 `0x0055C9B7..0x0055C9BC`，跳往 `0x55C9B9` 会落入 `E9` 跳转指令中段导致崩溃）。
  - **缺陷 B（失败路径泄漏释放）**：切入 **`0x0055C9B7`**（原 6 字节 `75 13 5F 5E 33 C0`）-> `E9 <rel32> 90` 跳入 `stub_leak`：`jnz 0x0055C9CC`（保留正常返回）；失败路径若 `[ebp-0x20] != 0`，则调用 `0x0060AB30([ebp-0x20])` 释放并清零，再于 `.skip_free` 执行 `pop edi; pop esi; xor eax, eax; jmp 0x0055C9BD`（`pop ebx; ...; ret`）。
- **键截断与 OOM 回调**：红黑树 `0x0069E528` 通过 `0x00618A10 (strncpy)` 截断键为 12 字符且无类型区分器，H3HD 须用自有 `(full_name, type)` 哈希表；`_pnhHeap (0x006AB800)` 仅为原版 EXE CRT `operator new` 的静态/实机确认槽位（**当前生产源码未挂接，且严禁在回调内执行同步 GPU 驱逐或获取渲染/主线程阻塞锁**，显存与 VAS 控压须走安全点分批回收，详见 [3X压测规范](3X性能剖析与稳定性压测规范.md)）。

### 3.2 UI 控件树与去每帧重建（R4-2）

- **权威窗口/控件链表（`g_WinMgr = *(void**)0x00699280`，经 `0x6023B0`/`0x6024A0`/`0x5FF020`/`0x5FECB0`/`0x5FEDE0` 反汇编一锤定音）**：
  - `H3HeroWindowManager`：`+0x50 head_window`（最底层）、`+0x54 tail_window`（最顶层）、`+0x58 active_window`、`+0x5C prev_active_window`（已同步修正 `sdk/H3_COMPLETE4_UI_STRUCTS.h`）。
  - `H3BaseDlg`：`+0x04 z_order (int32)`、`+0x08 next_dlg`（向 `tail`/高 Z）、`+0x0C prev_dlg`（向 `head`/低 Z）、`+0x28 first_item`（低 Z）、`+0x2C last_item`（高 Z）、`+0x30..+0x3F items`（MSVC6 vector，`+0x34 first / +0x38 last / +0x3C end`）。
  - `H3DlgItem`：**`+0x08 prev_item`**（向 `first_item`/低 Z，供 `0x5FEDE0` 与 `0x5FEFF0` 遍历）、**`+0x0C next_item`**（向 `last_item`/高 Z，供 `0x5FF020 Redraw` 遍历）——**注意与 `H3BaseDlg` 的 `+0x08/+0x0C` 方向正好相反**（已同步修正 `sdk/H3_COMPLETE4_RENDER_ASSETS.h` 与 `DOMAINS/M06_NATIVE_UI_WIDGETS.md`）。
- **背景快照与 `MoveDlg` 接缝（全 Z-order GPU 合成后生效）**：`RestoreBackground (0x5FF1C0)` 天然判空安全；防御补丁 **`0x005FF2C7: 75 0F -> 90 90`**（`ΔESP = 0`）强制走快路径仅更新 `[esi+0x18/+0x1C]`。
- **纯视觉重绘零补丁缝（`0x005FF020`）**：仅在调用 `H3BaseDlg::Redraw` 的**局部作用域内**临时置 `*(uint32_t*)0x00699578 = 1` 并立即恢复（**严禁全局常驻**），不破坏 `H3DlgScrollbar` 与 `H3DlgEdit`。

### 3.3 战斗 GPU 接管与只读状态字典（R4-3 + R5-2 实机定稿）

> **R5-2 关键纠偏**：R4 静态选定的 `CB1 = 0x004944BE` 在常规战斗中命中率为 **0**（因 `0x0049448C..0x0049449C` 检查 `ds:0x69D7C4 / 0x69D7D4` 为 0 时直接 `jz 0x00494507` 绕过）。正式版统一改用 R5-2 实机验证（1,773 次命中、3 对配对零偏差）的通用入口 **`0x0049448C`**。

| 接缝 | 所属函数与退栈 | 切入 VA | 原字节（EXE 已核对） | 补丁 / 跳转目标（`ΔESP = 0`） | 保留的原生非视觉副作用 |
|---|---|---|---|---|---|
| **CB1** | `CombatMgr::Draw` (`0x494440`, `ret 0x18`) | **`0x0049448C`** | `A0 C4 D7 69 00` | Hook stub：若 `ds:0x69D7C4 \|\| ds:0x69D7D4` 则置 `dword [esi+0x13D30]=0`；`call 0x004ED490`；`jmp 0x00494A74` | 保留 `0x46A4A0` 门控、`0x4ED490` 轮询、`0x473290` 同步、`0x4F82F0` 帧控与脏标记清除 |
| **CB2** | `CombatMgr::DrawBackground` (`0x493CF0`, `ret 0`) | `0x00493D0E` | `8B 96 B0 53 00 00` | `E9 7C 01 00 00 90`（`jmp 0x00493E8F`） | 保留 `[esi+0x53B8]=1` 背景已就绪标志 |
| **CB3** | `CombatMgr::RedrawDirtyStacks` (`0x495BF0`, `ret 0`) | `0x00495BF0` | `55 8B EC ...` | 默认不改（由 CB4 接管）或 `55 -> C3` | 仅当外层无附加逻辑时可直接 `ret` |
| **CB4** | `CombatStack::Draw` (`0x43E140`, `ret 0xC`) | `0x0043E184` | `8B 83 00 01 00 00` | `E9 33 08 00 00 90`（`jmp 0x0043E9BC`） | 直达 SEH 收尾，零栈失衡，跳过单兵种 1X DEF 软件光栅 |

- **只读动画字典与零 RNG 干涉红线**：`CombatManager`（`*(void**)0x006993D0`，`0x140EC` B），部队数组 `CombatMgr + 0x54CC`，每槽 `CombatStack` 步长 `0x548`（双方各 21 槽，见 `sdk/H3_COMPLETE4_COMBAT_STRUCTS.h`）。**严禁加速 `ds:0x698998` / `ds:0x6989B8` 时钟或额外调用 `0x474040 / 0x4740D0 / 0x4960D0`**（会触发 `0x50B1D0 -> rand` 消耗随机数）。

## 四、全场景实机配对与 15 接缝组合压测数据（R3–R6 小窗口零闪烁）

| 实测场景 | 核心指标 | C0（原版基线） | 新方案（实测） | 结论 |
|---|---|---:|---:|---|
| 主菜单空闲 (3.0s, R3) | 主线程 CPU% / `0x6001D0` | `87.84%` / `117` | **`1.04%` / `0`** | CPU 降 84×，泄漏清零 |
| 模态弹窗空闲 (4.0s, R3) | CPU% / `0x4ED490` / 输入 P99 | `96.65%` / `17,271,805` / `6.404 ms` | **`0.39%` / `1,539` / `0.260 ms`** | CPU 降 248×，P99 快 24.6× |
| 大地图活跃空闲 (4.0s, R4) | CPU% / `0x6001D0` / 输入 P99 | `91.62%` / `75` / `0.126 ms` | **`0.00%` / `0` / `0.080 ms`** | CPU 归零，亚毫秒响应 |
| 过回合 AI (Day 1->2, 3 对, R4) | Wall 均值 / CPU 均值 / `0x6001D0` | `477.10 ms` / `473.96 ms` / `223` | **`448.54 ms` / `119.79 ms` / `0`** | Wall `-5.99%`，CPU `-74.7%`，SHA-256 一致 |
| 城镇场景 (2 对, R5-1) | 空闲 CPU% / `0x6001D0` / Hover IDs | `0.78%` / `55` / `[13,14,16,42]` | **`0.26%` / `0` / `[13,14,16,42]`** | 泄漏清零，建筑悬浮命中 100% 一致 |
| 真实战斗 (3 对 6 次, R5-2) | 空闲 CPU% / `0x6001D0` / `DrawBg` | `95.99%` / `2,706` / `5–16` | **`0.52%` / `0` / `0`** | CPU 降 **184.6×**，RNG `rand=262` 与战果 100% 一致 |
| **15 接缝组合压测 (R6-1)** | 7 阶段连续循环 (`35.4s`, `546 .def`) | — | **`0x6001D0 = 0` / 零崩溃 / 零 UAF** | 读档/大地图/地下/城镇/过回合/存档弹窗/5 步退出全通 |

> **说明**：R6-1 组合压测第 4 阶段自动化脚本因 `H` 键切焦点未触发进战（非崩溃，该阶段零泄漏、加载 98 个 `.def`），战斗完整闭环已由 R5-2 的 3 对 6 次实机配对独立证明。所有原始 TSV 日志位于同级 `tmp/`。

## 五、3X 高清素材与自研优化的稳定性及性能防线（工程落地必读）

原版 EXE 的接口地图解决的是“**把 1X 引擎彻底让路、不抢 CPU、不漏画面、不破坏同步**”。进入 H3HD 3X 高清素材与自研优化阶段后，真正的热点与不稳定源会转移到 H3HD 自己的 C++ 渲染与资源管线，开发期必须建立以下 5 道防线：

1. **32 位进程地址空间（VAS）红线（锁死原版 2 GiB）**：保持 `Heroes3.exe` 原版 **2 GiB** 用户态 VAS（`/LARGEADDRESSAWARE` 未置位），**严禁改 EXE PE 头加 LAA**（保护 EXE SHA-256 身份门禁）。3X 素材须采用 **BC7/BC3 压缩 + 异步流式加载 + `GlobalMemoryStatusEx.ullAvailVirtual` 预算限流 + Fence 安全点回收**；严禁通过 `_pnhHeap (0x006AB800)` 做同步 D3D12 驱逐（详见 [3X压测规范 §II](3X性能剖析与稳定性压测规范.md)）。
2. **性能埋点与分阶段统计（对齐 `D3D12_PERF_SUMMARY`）**：分别统计 **CPU 独占阶段、Copy/GPU 异步耗时（开启 GPU 时间戳后再读取 `gpuFrame`）、Present 阻塞等待、纹理上传量与驻留量**，不强行把 CPU/异步 GPU/阻塞等待相加成四个互斥桶；核心战斗 UI 白名单允许的同步读盘/解码须单独量化（详见 [3X压测规范 §I](3X性能剖析与稳定性压测规范.md)）。
3. **Feature-Flag 逐项隔离与二分回归**：所有自研优化（异步解码线程池、GPU Instancing 合批、纹理图集复用、局部脏区更新）必须做成可运行时/配置开关的独立 Feature Flag；遇到花屏、卡顿或偶发崩溃时直接关回最小 15 接缝基线做二分定位。
4. **单线程状态边界铁律**：H3HD 异步解码/上传线程**严禁直接读写 `g_Game / AdvMgr / CombatMgr / WinMgr` 原生内存**；只在主线程安全点抽取只读渲染快照，后台线程只消费快照与磁盘素材。
5. **联机态保活与 1X 归因门槛**：取消 `0x006001D0 == 0` 一刀切红线，改为考核 **「非预期 1X 回退 = 0」**（保留硬件光标源码白名单 `0x006000C3`/`0x00600117`）；`0x4EC61A (waitMs = 4)` 明确为空消息队列等待。R7-3 单实例 `CDPlayShim` 实机压测已验证最小化 `47.09s` 保活（`0x005546B0` 与 `+0x88` 均触发 `762` 次、`16.18 Hz`、主线程 CPU `0.33%`、`net_retry_delta=0`）；真实双端 TCP/IP 回合交接（`orig.dat`/`diff.dat`）与跨机最小化压测作为联机上线前双机必测门禁。

## 六、全量避坑纠偏清单（R2–R6 合并）

| 地址 | 历史误标 / 隐患 | EXE 独立复核真实结论与修正 |
|---:|---|---|
| `0x0055C9B9` | R6-3 `stub_oom` 在 OOM 时 `jz 0x0055C9B9` | **严重崩溃隐患（已修）**：缺陷 B 的 6 字节补丁占 `0x55C9B7..0x55C9BC`，`0x55C9B9` 位于 `E9` 指令中段；OOM 必须执行 `pop edi; pop esi; xor eax, eax; jmp 0x0055C9BD` |
| `0x004944BE` | R4 静态选定的 CB1 入口 | 常规战斗因 `0x49448C` 判 `0x69D7C4/D4 == 0` 直接 `jz 0x494507` 绕过（命中率 0）；已改用 R5-2 实机通用入口 **`0x0049448C`** |
| `0x0040F422` | R6-2 文中笔误写为 DW1 入口 | 真 DW1 入口为 **`0x0040F478 -> 0x0040F6ED`**（`C7 45 14 FF FF FF FF`） |
| `0x006006E0` | `DDraw_InitDirectDrawAndSurfaces` / `RestoreSurfaces` | **`DDrawErrorHandler`**（31 处错误分支）；真恢复表面为 **`0x006013A0`** |
| `0x006001C7` | 旧终点 `0x00600163` | `0x5FFE70` 跳过 DDraw 的唯一栈平衡恢复点（`0x5FFEB2 jle 0x6001C7`） |
| `0x006AACB8..D0` | R4-0.5 误标 `Clipper/Primary/Back` 槽位 | **`0x6AACB8=g_lpDD`**、**`0x6AACBC=g_PrimarySurf`**、**`0x6AACC0=g_BackSurf`**、**`0x6AACC4/C8/CC=g_CursorSurf1/2/3`**、**`0x6AACD0=g_Clipper`** |
| `0x004B69F0` | `BinkVideo_OpenAndStart` / Smacker 视频 | **`IFC20.dll` 力反馈手柄驱动调用**（IAT `0x63A074/78/7C`），非视频函数 |
| `0x0055C93F` | R4-1 误写原字节为 `83 C4 04 8B F8` | EXE 实证：`0x55C93F` 为 **`8B 4E 14`**，`83 C4 04` 在 `0x55C942` |
| `0x00415DE0` | 地形/水面动画时钟 | **`AdvMgr::UpdateBottomRightInfoBox`**；真调色板动画在 `0x4ED490`（9 次 `0x47BCD0`） |
| `0x00577740` | 后台 `.h3m` 地图扫描线程 | **`AsyncCursorThread`**（41ms 异步光标线程）；安全停止函数为 **`0x00577810`** |
| `0x00404BD0` | OOM 处理器 | MSVC6 `std::string::_Copy`；真 OOM 回调槽为 **`0x006AB800 (_pnhHeap)`** |
| `0x00642DA4` | `H3TextFile` | **`H3TextTable`**（Tab 解析）；真 `H3TextFile` 为 **`0x00642D98`** |
| `0x00642D40` | `H3DlgTextPcx` | **`H3DlgEdit`**（`0x70` B）；真 `H3DlgTextPcx` 为 **`0x00642DE8`**（`0x54` B） |
| `0x0067D868` | `0x0067D86C`（偏移 +4） | **`H3HeroClassInfo[18]`** 真实基址，指针槽 **`0x0067DCEC`** |
| `0x00474680` | 可达函数 | **`EH_UNWIND_ONLY`**（仅 `__ehhandler$` 引用），勿 Hook |
| `0x0069954C` | `TownManager` | **`gbMultiplayer`**（275 处引用）；真 `TownManager` 为 **`0x006994FC`** |

## 七、实机疑难一锤定音：4 项渲染接管专项实证（EXE 反汇编定稿）

1. **大地图外边界 `EDG`（M0-C-01）是否只有 Ground 层？**
   - **实证结论**：全量反汇编 `DrawWorld (0x0040F3F0)` 全部 9 个逐格渲染 Pass 后确认：**仅 Pass 1（`0x00412900` Ground/EDG）不拦截越界坐标**；Pass 2–9（`0x411B80` 河流道路、`0x411D60` 贴地覆盖、`0x412470` 阴影/物件、`0x411590` 物件/英雄、`0x411F50` 网格1、`0x410C00` 迷雾、`0x4120B0` 网格2、`0x412220` 路径）入口均直接判断 `x < 0 || y < 0 || x >= 0x6783C8 || y >= 0x6783CC` 早退。
   - **Overhang 细则**：`MapWorldScene` 覆盖率门禁对越界 `EDG` 瓦片**只需查 Ground 层**；但锚定在**界内边缘格**（如 `x==0` 或 `y==0`）的高大树/山体精灵会在 Pass 4/5 自然溢出投影到 `EDG` 屏幕像素上（裁剪到视口 `(8,8,592,544)`），迷雾/网格/路径永不绘制到 `EDG`。
2. **大地图卷屏/右键拖图（`0x412C40` / `0x40A160` / `0x40A4B0`）是否做局部列搬移？**
   - **实证结论**：**原版不做局部列搬移！** `0x00412C40` 实为 `AdvMgr::DrawMinimap`（只刷新小地图控件 `[AdvMapDlg+0x4C]`）；`0x00412900 (DrawGround)` 全 EXE 仅 1 个调用点（`0x40F4A4` 在 `0x40F3F0` 内）。无论小地图拖拽（`0x40A160 -> 0x412C40 -> 0x40F3F0`）、居格（`0x40A4B0 -> 0x412C40 -> 0x40F3F0`）还是边缘/键盘卷屏，原版每帧均全视口 21×19 重绘（`DW1/DW2/HO1` 已 100% 覆盖）。
   - **拖动/ESC 弹窗往 `WinMgr+0x40` 写/搬移部分矩形的真实路径**：`H3BaseDlg::CaptureBackground (0x005FF100)` 抓图到 `[dlg+0x44]`、`RestoreBackground (0x005FF1C0)` 关闭弹窗时贴回 `WinMgr+0x40`、`MoveDlg (0x005FF240)` 搬移快照（由 `0x5FF2C7` 缝拦截），以及 `0x0040F2F0` 四角边框（由 `DW2` 跳过）。
3. **战斗右栏兵卡 & 战场 3X 接管精确合成链（含“悬停兵消失”根因）**
   - **战斗生物信息卡片（`0x0046CEB0`, `vt=0x0063D444`，`CombatDlg+0x7C/+0x80` 完整版 `78×288`，左 `(1,267)` / 右 `(721,267)`；`+0x84/+0x88` 精简版 `78×126`，左 `(1,429)` / 右 `(721,429)`）**：
     - 控件 ID 列表：`0x0898` 背景 `CCrPop.pcx`（精简版 `SpellInf.pcx`）；`0x0899` 兵种头像 `TwCrPort.def` `(10,6,58,64)`；`0x089A/0x089B` 攻击标签/值 `(9,75,60,12)`；`0x089C/0x089D` 防御 `(9,87,60,12)`；`0x089E/0x089F` 伤害 `(9,99,60,12)`；`0x08A0/0x08A1` 生命 `(9,111,60,12)`；`0x08A2` 士气标签 + `0x08A3` `imrls.def` `(47,131,22,12)`；`0x08A4` 运气标签 + `0x08A5` `ilcks.def` `(47,143,22,12)`；`0x08A6` 头像数量文字 `(10,8,58,64)`（**字体 `Verd10B.fnt`**）；`0x08A7..0x08A9` 3 个激活法术图标 `spellint.def` `(15,169/207/245,48,36)`；`0x08AA` 无状态文字 `(15,169,48,36)`。所有属性标签与数值均使用 **`tiny.fnt` (`0x660CB4`)**。
   - **`CombatMgr::Draw (0x00494440)` 精确合成链**：
     1. 离屏底图 `0x00493CF0`：`0x493D1A` 绘 `CMBKGRMT` -> `0x493E48` 存干净底图至 `[esi+0x53AC]` -> `0x493E53` 调 **`0x00493930`** 绘 **`CCELLGRD`/`CCELLSHD` 与静态障碍** -> 拷入 `[esi+0x53B0]` 并 blit 至 `WinMgr+0x40`。
     2. `0x49447D`：`arg_partial==1` 时调 `0x495BF0 (ComputeDirtyRect)`，置 **`[esi+0x13D34]=1`（Dry-Run 仅算包围盒模式）** 试跑 `0x43E140` 填充 `[+0x13D38..+0x13D44]` 并置 `[esi+0x13D30]=1`。
     3. `0x4944FD/494568/4945B7` 拷贝 `[esi+0x53B0]` -> `0x49468D` 下层动画障碍 -> `0x494720..0x4947A6` 双方英雄 -> `0x4947C3..0x494A73` 11 行 × 8 Pass × 17 列遍历（Pass 1 尸体 `0x4948E8`、活兵 `0x4949D4 -> 0x494F40 -> 0x43E140`）-> `0x43E140` 内部先后绘精灵、数量牌框（`0x43E66B -> 0x4958E0`）、数量牌底色（`0x43E6A0/0x43E742 -> 0x44E940` `28×9`）、数量文字（`0x43E78A -> 0x4B5490` `ds:0x698A04`）与法术特效（`0x43E9B7 -> 0x4953B0`）-> `0x494AAC` 底栏 `0x473290` -> `0x494ABC` 侧栏兵卡 `0x495650`。
   - **鼠标悬停高亮分支与“悬停兵消失”根因**：鼠标悬停战场六角格触发 **`0x00464B10: call 0x493930(0,1)`**（仅改写 `[esi+0x53B0]` 格子阴影）随后 **`0x00464B23: call 0x494440(1,0,0,0,1,0)`**（局部脏区重绘，走 `0x495BF0` Dry-Run，`0x43E23F..0x43E275` 按 `CombatMgr+0x132CC/+0x132D0/+0x132C8` 与 `[stack+0x4F1]` 选 `0x70/0x60` 描边）。若 H3HD 在局部重绘帧未区分 `[CombatMgr+0x13D34]==1`（Dry-Run）或只重绘了 `0x494440` 局部脏区而清空/覆盖了整场兵堆列表，就会导致“悬停兵消失”；正确做法是挂在最终合成边界（`CB1 0x0049448C`）每次都按权威 `CombatMgr+0x54CC` 全量合成 3X 战场。
4. **大地图右侧 5 槽（逻辑列表 8 英雄 / 7 城）头像退回 1X 的真实绕过路径**
   - **实证结论**：原版 `AdvMapDlg` 右栏可见槽为 5 个英雄槽（控件 ID `0x0F..0x13`，`H3DlgPcx*` 存 `[AdvMapDlg+0x70+slot*4]`，选中框 `[AdvMapDlg+0x84+slot*4]`）与 5 个城镇槽（ID `0x20..0x24`，`H3DlgDef*`）。`H3DlgPcx::SetName (0x004504C0)` 全 EXE 仅 7 处调用（`0x4033DC`/`0x40360E`/`0x40366B`/`0x40374F`/`0x403992`/`0x458E57`/`0x46CC46`）。
   - **为何只 Hook `0x403560` 会退回 1X**：`0x403560` 只换绑控件的 `H3Pcx*` 并可选调一次 `Redraw`；此后**任何**触发 `H3BaseDlg::Redraw (0x5FF020)` 或单控件绘制的路径——包括 `0x4032E0`（34 处调用：切英雄、移动结束、过天、访物件等 -> `0x403393`）、`0x403420`（14 处调用 -> `0x4034D7`）、`0x403992`（直调选中框 `vtable+0x10`）以及模态关闭（`0x5FF1C0 RestoreBackground` / 全对话重绘）——都会直接调 **`H3DlgPcx::Draw`（`vt=0x0063BA94` slot 4 `+0x10`）** 与 **`H3DlgDef::Draw`（`vt=0x0063EC48` slot 4 `+0x10`）** 往 `WinMgr+0x40` 绘回 1X 头像。**根治方案**：不要在 `0x403560` 拦截，统一在 `H3DlgPcx::Draw` / `H3DlgDef::Draw` 或全 Z-order GPU UI 合成层按控件 ID（`0x0F..0x13`、`0x20..0x24`）接管，并配合 `ff_gpu_ui_zorder` 关闭 `0x5FF1C0` 贴回。

3X 性能剖析、VAS 监控、Feature Flag 与 5 项回归门槛见 [3X 性能剖析与稳定性压测规范](3X性能剖析与稳定性压测规范.md)；机器接口见 [消费索引](INDEX/H3HD_REFACTORING_CONSUMPTION.tsv)；逆向结项状态见 [待补研究](待补研究.md)。

## 八、R8–R12 扩展接缝速查（字体 / 音视频 / 战斗特效 / M23 门禁）

- **全量虚表与非主场景 UI（R8–R9）**：`INDEX/VTABLE_REFERENCE.tsv` 已达成 **356 / 356 全量确权**，SDK `[INFERRED]` 清零；非主场景界面（主菜单、选图/大厅、英雄/交换、城镇全子界面、大地图侧边栏/小地图 `0x00415DE0`、王国/任务/世界视野 `0x005FC4C0`）均以栈顶虚表识别并保留原版 800×600 命中映射（详见 [M04](DOMAINS/M04_VTABLE_DISPATCH.md) / [M06](DOMAINS/M06_NATIVE_UI_WIDGETS.md)）。
- **高清字体、音视频与魔法书/战役（R10）**：主字体拦截点 `H3Font::DrawText (0x004B5490, ret 0x24)` + `GetLinesCountInText (0x004B5820, ret 0x08)`；高清视频拦截 `0x0044D5A0 (Bink)` / `0x00598790 (Smacker)` 汇聚 `0x005979D0`；BGM 流控 `0x0059A6B0`/`0x0059B080`；魔法书全局指针 `0x006A34EC (vt 0x00641DCC)`（详见 [M10](DOMAINS/M10_M11_DEF_ANIM_FONT_RASTER.md) / [M17/M19](DOMAINS/M17_M19_NET_AUDIO_VIDEO.md)）。
- **战斗特效与攻城 5 处视觉跳过缝（R11，ΔESP = 0，均经 EXE 逐字节复核）**：
  - `Projectile_Ranged`: `0x0043F2F0` (`0F 85 8D 05 00 00` -> `E9 8E 05 00 00 90` -> `0x0043F883`)
  - `Catapult_Anim`: `0x00467A9F` (`8B 45 14 8B 75 08` -> `E9 FA 02 00 00 90` -> `0x00467D9E`)
  - `ArrowTowers_Anim`: `0x004682BF` (`8B 75 14 8B 45 0C` -> `E9 DA 03 00 00 90` -> `0x0046869E`)
  - `SpellFX_1`: `0x0049684D` (`0F 85 AD 01 00 00` -> `E9 AE 01 00 00 90` -> `0x00496A00`)
  - `SpellFX_2`: `0x00496A21` (`0F 85 1E 02 00 00` -> `E9 1F 02 00 00 90` -> `0x00496C45`)
- **存档互通、AI 只读与 M23 注入门禁（R12）**：严禁向 `g_Game (0x006994E8)` 存档序列化区写入扩展字段（`H3SVG` / zlib 1.1.3，`0x004BE3F0` / `0x004BC0E0`）；注入前须校验 `Heroes3.exe` SHA-256（`aac39e8c...df9d3d7d`）及 M23 15 处原始字节（详见 [M18](DOMAINS/M18_SAVE_LOAD_H3M.md) / [M23](DOMAINS/M23_CROSS_VERSION_IDENTITY.md)）。
