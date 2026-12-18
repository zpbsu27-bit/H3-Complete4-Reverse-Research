# M14 + M20 — 核心游戏实体状态通知、场景栈与线程同步静默规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 全局场景状态机（`ExecutiveManager 0x00699500` — M20）

| 接口 | VA | 退栈 | 状态机行为 | 验证状态 |
|---|---|---|---|---|
| `ExecutiveManager::AddManager` | `0x004B0B20` | `ret 0x08` | 压入新管理器并调用其 `vtable[0] (Open)` | `L5 + LIVE_PASS` |
| `ExecutiveManager::RemoveManager` | `0x004B0BF0` | `ret 0x04` | 调用 `vtable[1] (Close)` 并弹出管理器 | `L5 + LIVE_PASS` |
| `ExecutiveManager::RunModalManager` | `0x004B0C70` | `ret 0x04` | 禁用 `AdvMapDlg (0x5FF5B0)` → 切换顶层管理器 → 运行事件循环 `0x004B0E40` → 退出恢复 `AdvMap (0x417420)` + 淡入 `0x602C50` | `L5 + LIVE_PASS` |
| `ExecutiveManager::RunLoop` | `0x004B0E40` | `ret` | `FlushInput (0x4EC570)` → `IdleTick (0x4F7FB0)` → `PopEvent (0x4EC590)` → `topMgr->vtable[2](msg)` | `L5 STATIC_ONLY` |
| `ExecutiveManager::CloseAll` | `0x004B0990` | `ret` | 置 `0x699608=1` → 关 `SoundMgr` → 逆序 `RemoveManager` 弹出全部业务管理器，最后关 `WinMgr`/`MouseMgr`/`0x6994E0` | `L5 STATIC_ONLY` |

- **H3HD 场景切换零轮询挂钩**：挂接 `0x004B0B20`/`0x004B0BF0` 并比对 `mgr->vtable`（见 M04：`0x63A678` Adv / `0x63D3E8` Combat / `0x643720` Town）即可精准驱动 H3HD 渲染管线切换。

## 2. 核心游戏实体与 UI 数据变化通知（M14）

- `g_GameState (0x006994E8)`：`+0x20AD0` 玩家数组（步长 `0x168`，`+0x04` 选中英雄，`+0x9C` 7 项资源 `int32[7]`）；`+0x21620` 英雄数组（步长 `0x492`，`+0x00 x/+0x02 y/+0x04 z`）。
- `g_TownMgr (0x006994FC, vtable 0x00643720)`：`+0x38 H3Town*`、`+0x118 H3TownDlg* (vtable 0x0064372C)`；`DrawTownScene (0x005D5410, LIVE_PASS)` 为纯视觉，`ResourceBar::Update (0x00558F20, ret 0x08, LIVE_PASS)` 是玩家资源变化的统一 UI 刷新入口。

## 3. 线程安全、全库锁盘点与退出静默规则（M20）

- **主线程唯一权威**：`GameState`、`AdvManager`、`TownManager`、`CombatManager`、`g_ResourceTree`、`H3BaseDlg` 均无锁保护，严禁 H3HD 后台渲染线程直接读写原生对象，须在主线程渲染 Hook 点打包不可变帧快照。
- **原版全库后台线程盘点（IAT `CreateThread 0x63A240` + `WINMM.dll` 核实）**：
  - `CreateThread` 仅被 CRT `_beginthread (0x00619E63 -> 0x619EA4)` 与 `_beginthreadex (0x619FD4)` 调用；游戏逻辑侧仅在选图/新游戏界面的 `.h3m` 地图头后台扫描器存在 4 处 `_beginthread` 调用（`0x005777DF`、`0x00579B6F`、`0x00581025`、`0x005862AB`）。
  - `WINMM.dll` 仅导入 `timeBeginPeriod (0x63A350)`、`timeEndPeriod (0x63A34C)`、`timeGetTime (0x63A354)`、`mciSendStringA (0x63A358)`，**无** `timeSetEvent` 回调线程。冒险地图、城镇、战斗与存读档逻辑均严格单主线程执行。
- **原版全库 `CRITICAL_SECTION` 盘点（IAT `InitializeCriticalSection 0x63A0DC` 共 8 处）**：
  - **游戏层 4 个临界区**：
    1. `MouseManager+0x78`（初始化 `0x0050CBB0` / 销毁 `0x0050CBD0`）：唯一光标绘制/位置临界区。
    2. `SoundManager+0x90`、`+0xA8`、`+0xC0`（初始化 `0x00599792` / 销毁内联于 `App::Shutdown` `0x004F387A..0x004F389F`）：Miles/AIL 音频与流媒体临界区。
  - **CRT 层 6 处内部锁**：`0x60B5CB`、`0x61B269`、`0x61B2CE`、`0x620C06`、`0x621B28`、`0x621D72`（MSVC6 堆/stdio/locale 内部锁）。
- **退出静默红线**：全局关闭链 `App::Shutdown (0x004F3690)`（含 144 项退出析构 `0x00433000..0x00434800`）执行前，H3HD 必须完成 GPU Flush、自有工作线程 Join 及原生对象引用清零。

## 4. 城镇建筑位掩码与每日/每周/每月全局刷新挂钩（全部 `LIVE_PASS`）

- **城镇建筑位掩码与动画**：`Town+0x150 (u64 builtMask)` 与 `Town+0x158 (u64 displayMask)`；`Town::BuildBuilding (0x005BF210)` 按 `0x006A8BB8[id*8]` 置位并扣费（`0x6A80F8`/`0x6A82DC`）。`TownManager::DrawTownBuildings (0x005C66D0, ret 0x00, LIVE_PASS)` 与 `H3TownDlg::UpdateTownAnim (0x005C2FF0, ret 0x08, LIVE_PASS, this=H3TownDlg*)` 均为纯视觉建筑层绘制，可由 H3HD 独立高清城景替代。
- **全局日期与回合脏通知（`GameState::NewDay 0x004C7FE0, ret 0x00, LIVE_PASS`）**：
  - `GameState+0x1F63E (u16 day)`、`+0x1F640 (u16 week)`、`+0x1F642 (u16 month)`（实机结束回合由 `(M1,W1,D1)` 递增至 `(M1,W1,D2)`）。
  - 跨周/跨月自动调 `NewWeek (0x004C8780)` / `NewMonth (0x004C8F40)`；H3HD 挂载 `0x004C7FE0` 可统一刷新日期栏、资源产量、城镇建造状态与野外刷新物件缓存。

## 5. 城镇建筑动画槽位与主线程 `IdleTick` / 帧节拍等待循环

- **城镇建筑定义与动画槽**：`TownManager::LoadTownVisuals (0x5C33F0)` 遍历 `0x0066CD98..0x0066CEF8`（44 × 8B 建筑位掩码表）并按 `g_FactionAllowedBuildings (0x006976F0[faction*8])` 过滤；`UpdateTownAnim (0x005C2FF0, ret 0x08, LIVE_PASS)` 接收建筑动画槽指针（`+0x04 frame`、`+0x08/+0x0C x/y`、`+0x18 TownManager*`、`+0x1C buildingId`、`+0x20 H3LoadedDef*`）逐建筑调 `CSprite::DrawGroupFrame (0x47BCF0)`。
- **主线程帧节拍与最小化降载（`App::IdleTick 0x004F7FB0` / `SleepWithPump 0x004F82F0 & 0x004F83C0`）**：
  - 入口置位重入守卫 `BYTE ds:0x006995B8 = 1`，执行 `PeekMessage/TranslateMessage/DispatchMessage`；单机模式（`0x0069954C == 0`）窗口最小化（`IsIconic`）时切入 `GetMessage` 阻塞释放 CPU；随后调 `Video::Tick (0x005976E0)` 并清零 `0x006995B8`。
  - **H3HD 高帧率合成关键点**：`0x004F82F0`/`0x004F83C0` 是原版全部过渡/动画的毫秒自旋等待口（轮询 `timeGetTime 0x4F82E0` + `Poll 0x4ED490`）；H3HD 在此接入 SwapChain Present 可在不破坏原版逻辑节拍的前提下实现丝滑 60/120fps 渲染。

## 6. `App::Shutdown (0x004F3690)` 精确销毁序与原生 CPU 性能基线实测

- **`App::Shutdown (0x004F3690)` 有序释放链（H3HD 退出清理必须挂钩在 `0x4F3690` 入口之前！）**：
  1. 置重入/退出守卫 `ds:0x69958D = 1`、`ds:0x699608 = 1`。
  2. 停止音频 (`0x6993C4->vtable[1]`) → 释放 DirectDraw (`0x6019A0`) → 销毁窗口 (`DestroyWindow`) → 清理音频/玩家色表 (`0x6AACAC`) → 联机/场景/视频清理（`NetManager::Shutdown 0x5544B0` / `ExecutiveManager::CloseAll 0x4B0990` / `0x553800` / `Video::FreeBuffers 0x598440` / `Video::CloseVidFiles 0x5986E0`）。
  3. 逆序 `delete` 全局管理器：`0x69928C (AITurnToken)` → `0x699284` → `0x6994FC` → `0x6993D0 (CombatMgr)` → `0x699268 (AdvMgr)` → `0x6994E8 (GameState)` → `0x6993CC` → `0x6993C4 (SoundMgr，0x4F387A..0x4F389F 内联销毁 +0x90/+0xA8/+0xC0 三个 CS)` → `0x699280 (WinMgr)` → `0x699260 (MouseMgr)` → `0x6994E0`。
  - **H3HD 退出契约**：必须在 `0x4F3690` 入口（`0x699268`/`0x6994E8`/`0x699280` 释放前）同步停掉 H3HD 渲染线程并释放全部引用原生对象的 GPU 缓存句柄，防止悬垂指针崩溃。
- **原版 4.0 实测原生 CPU 性能基线（`r67_t10`，无调试器 200Hz EIP 采样 + `GetProcessTimes`）**：
  - **冒险地图静止 3s (`AdvMap_Idle_3s`)**：`CPU_user = 1406.2ms, CPU_kern = 1562.5ms`，单核占用 **`98.8%`**；`99.1%` 样本耗在 DirectDraw/Win32 忙等循环（`timeGetTime`/`PeekMessage`/DDraw Blt）。
  - **冒险地图连续滚屏 3s (`AdvMap_ArrowScroll_3s`)**：`CPU_user = 1328.1ms, CPU_kern = 1437.5ms`，单核占用 **`92.2%`**；`98.6%` DDraw/Kernel + `1.4%` `DefRaster (0x47B-0x47F)`。
  - **城镇界面静止 3s (`TownScreen_Idle_3s`)**：`CPU_user = 218.8ms, CPU_kern = 187.5ms`，单核占用 **`13.5%`**。
  - **性能收益指引**：H3HD 在冒险地图消除 `0x40F3F0` 9 层光栅 + `0x5FFE70` DirectDraw 呈现并在 `0x4F82F0`/`0x4F7FB0` 接入 VSync/帧节拍限流，可将冒险地图空载单核占用从 **`98.8%`** 降至与城镇相当甚至更低。

## 7. `0x00461130`（AI 城建可负担判断）静态审计与 M14/M20 缺口登记

- **`0x00461130` (`BOOL __fastcall AI_Town_CanAffordBuilding(H3Town* town /* ECX */, int buildingId /* EDX */)`) — `STATIC_ONLY`**：
  - **调用约定与退栈**：`__fastcall`，**`ret 0x00` (`0xC3`)**（无栈参数，`ECX = H3Town*`，`EDX = buildingId`；返回 `EAX = 1` 可负担 / `0` 不可负担）。
  - **实现与副作用**：在栈局部 `[ebp-0x1C]` 分配 `int cost[7]`，调 `Town::GetBuildingCost (0x005C10F0, __thiscall, ret 0x08)` 取建筑 7 项资源开销，随后按 `ds:0x0069CCA8 (g_CurrentPlayerId)` 索引 `g_GameState (0x006994E8)+0x20AD0 + playerId*0x168 + 0x9C` 逐项比较 7 项资源。**纯只读查询，零副作用**（分类：`KEEP_NATIVE` / `OBSERVE_ONLY`）。
  - **全部静态调用方（共 4 处，全部位于 AI 城建模块）**：
    - `0x0042ABDC`：AI 建造 `buildingId = 0x0E` 前检查（经 `Town::CanBuild 0x5C0D20` 后调 `0x461130`，通过则调 `Town::Build 0x5BF3C0`）。
    - `0x0042B457`：AI 评估 `buildingId ∈ [0x0A, 0x0F]` 范围建筑可负担性。
    - `0x0042C000`：AI 通用城建评估循环（经 `0x5C10F0` + `0x42A470` 后复核 `0x461130`）。
    - `0x00431A88`：AI 建造 `buildingId = 0x05` 前检查。
  - **未命中原因与 Phase 2 实机触发路径**：人类玩家在城镇大厅点击建造不经过 `0x00461130`；Phase 2 需在**含至少 1 名拥有城镇的 AI 对手的单人局**中按 **`E` 结束 Day 1 回合**，进入 AI 回合即可稳定命中 `0x00461130` 并验证 `ret 0x00`。
- **M14/M20 静态 vs 动态缺口台账**：
  - `LIVE_PASS`：`0x004B0B20`、`0x004B0BF0`、`0x004B0C70`、`0x004C7FE0`、`0x00558F20`、`0x005C2FF0`、`0x005C66D0`、`0x005D5410`。
  - `STATIC_ONLY`：`0x00461130`（待 Phase 2 AI 回合实机退栈验收）、`0x004B0E40`（主消息循环入口独立退栈）、`0x004B0990` / `0x004F3690`（退出销毁链动态顺序实测）。
