# M13 + M16 — 战斗独立渲染、状态机与随机数确定性红线规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 实机验证的战斗核心布局（M13）

- **`g_CombatMgr (0x006993D0, vtable 0x0063D3E8)`**：
  - `+0x132FC`：`H3CombatDlg*`（实机验证 `0x0FE05560`）
  - `+0x13D6C`：`turn` 当前回合号（实机验证开场 `0`）
  - `+0x54CC`：`BattleStack[42]`（攻方 21 格 + 守方 21 格，每栈步长 **`0x548`**）：
    - `+0x34 int32 creatureId`（实机攻方 `14` 半人马 / 守方 `33` 石像鬼，与大地图野怪 `sub=33` 完全吻合）
    - `+0x38 int32 hex`（实机 `35` / `15`）
    - `+0x4C int32 count`（实机 `18` / `3`）
    - `+0xC0 int32 maxHp`（实机 `8`）
    - `+0xF4 int32 side`（实机 `0` / `1`）；`+0xF8 int32 stackIdx`

## 2. 战斗纯视觉渲染 vs 权威规则解耦矩阵

| 接口 | VA | 约定 / 退栈 | 纯视觉 / 规则分类 | 实机验收 | H3HD 策略 |
|---|---|---|---|---|---|
| `CombatManager::Open` | `0x00462A20` | `__thiscall` / `ret 0x04` | **混合（含 RNG `0x50B230 @ 0x462AEF` 与 3 个 Pcx16 分配）** | `LIVE_PASS` | 保留权威初始化；可拦截软件表面合成 |
| `CombatManager::DrawBackground` | `0x00493CF0` | `__thiscall` / `ret` (`0`) | **`REPLACE_VISUAL_SUBPATH`**（需保留 `+0x53B8 = 1` 与快战门控） | `LIVE_PASS` | 跳过 `0x493D0E..0x493E8E` CPU 绘图，保留 `0x493E8F` 置位 |
| `CombatManager::UpdateOrShowCombatUI` | `0x00494440` | `__thiscall` / `ret 0x18` | **`REPLACE_VISUAL_SUBPATH`**（禁整体跳过；含门控/输入泵/节拍/对话框同步/脏标志） | `LIVE_PASS`（切缝待 Phase 2） | 按第 6 节安全切缝旁路软件光栅与 `UpdateScreen`，未闭环前**不得标 `SAFE_REPLACE`** |
| `CombatManager::RedrawDirtyStacks` | `0x00495BF0` | `__thiscall` / `ret` (`0`) | **`REPLACE_VISUAL_SUBPATH`**（置/清 `+0x13D2C`/`+0x13D34` 与脏区裁剪） | `LIVE_PASS` | GPU 批处理替代像素绘制，保留脏状态位与矩形裁剪 |
| `CombatStack::Draw` | `0x0043E140` | `__thiscall` / `ret 0x0C` | **`REPLACE_WHOLE_CANDIDATE`**（纯视觉 + 临时渲染全局 `0x693858`） | `LIVE_PASS` | 可由 H3HD Shader 染色与 GPU 精灵渲染替代 |
| `CombatManager::HitTestHex` | `0x004647A0` | `__thiscall` / `ret 0x08` | **纯查询**（屏幕坐标 → `0..186` 六角格） | `LIVE_PASS` | 宽屏/缩放时须保证坐标逆映射一致 |
| `CombatManager::TickAnimations` | `0x00474040` | `__thiscall` / `ret` (`0`) | **`REPLACE_VISUAL_SUBPATH`**（输入泵 `0x4ED490` + 节拍写 `0x698998` + `0x4960D0` 待机帧推进） | `STATIC_ONLY`（待 Phase 2 命中） | 禁整体跳过；保留 `0x46A4A0`/`0x4ED490`/节拍与 `0x4960D0` 状态推进（详见第 8 节） |
| `GetEffectiveSpeed` / `HexDistance` / `IsHexInMoat` / `RecalculateAllStacksMoraleLuck` / `IsHexBlockedForMovement` / `IsStackAutoControlled` | `0x448CD0` / `0x469670` / `0x469DC0` / `0x469750` / `0x469A10` / `0x474BF0` | 各已核 | **规则权威（禁改）** | `LIVE_PASS` | 原样保留，H3HD 仅只读消费 |

## 3. 随机数与确定性红线（M16）

- `RNG::RandRange (0x0050B230, LIVE_PASS)` 与 `RNG::Seed (0x0050C5F0, LIVE_PASS)` 底层依赖 `CRT::rand (0x00617E5C)`，**真实种子状态在当前线程 CRT TLS 块 `+0x14`**（`0x0067FB94` 仅为影子记录）。
- **新增审计发现（`0x0050B1D0` 视觉随机分支）**：`0x0050B1D0`（`__fastcall int (int min, int max)`）在联机模式（`ds:0x69954C != 0`）使用 `timeGetTime (0x004F82E0)`，但**在单机模式（`ds:0x69954C == 0`）会直接调用 `CRT::rand (0x00617E5C)`**！原版 `0x004960D0`（由 `0x00474040` 及 `0x004740D0` 内联路径调用）在 `0x49666D`/`0x4966C6` 调用 `0x0050B1D0` 驱动生物待机抖动。
- **确定性铁律**：H3HD 任何新增视觉动画/特效严禁调用原版 `0x0050B230`、`0x0050B1D0` 或 `0x00617E5C`，必须使用独立 PRNG；同时在单机等价性测试中须控制/对齐 `0x4960D0` 触发频次或隔离待机抖动对 CRT TLS `+0x14` 的消费。

## 4. 战场六角格精确像素几何与法术动画管线（`HitTestHex 0x004647A0` 完整反汇编）

- **187 格（17 列 × 11 行）精确命中几何**：
  - 先判定 4 个英雄/战争机器包围盒：`0x694F08` (`ret 0xFC`)、`0x694EF0` (`ret 0xFD`)、`0x694EA8` (`ret 0xFE`)、`0x694ED8` (`ret 0xFF`)。
  - 六角格变换：`rx = x - 14`, `ry = y - 86`, `row = ry / 42`；若 `(row & 1) == 0`（偶数行）则 `rx -= 22`；`col = rx / 44`；有效区域 `0 <= rx < 748 (17×44)`、`0 <= ry < 472 (11×42+10)`，顶部 `10px` 三角尖端执行斜边精修。
- **战斗渲染脏框与法术动画**：`CombatManager+0x13D2C` 启用局部脏框追踪（`+0x13D30..+0x13D44`）；`PlaySpellEffect (0x00496840)` 读取 `g_SpellAnimEntryTable (0x00641E08)`，更新 `CombatMgr+0x132E8/+0x132F0` 并逐帧调 `UpdateOrShowCombatUI (0x00494440)`。

## 5. 战场障碍物列表与攻城城墙状态数组（`0x495730` / `0x466290`）

- **障碍物渲染列表**：位于 `CombatManager+0x13D58` 向量（`+0x13D5C` 首指针），`DrawObstacleList (0x495730)` 结合 `BattleHex+0x04/+0x06` (`refX/refY`) 调 `0x495500 -> CSprite::DrawGroupFrame (0x47BCF0)` 绘制；`CombatManager+0x13FFC` 为全局障碍/格网动画计数（由 `0x4960D0 @ 0x4967D6` 递增）。
- **攻城城墙部件状态**：`InitBattleHexArray (0x466290)` 按 `Town+0x04` 阵营索引 `0x0066D868`、城防等级 `[CombatMgr+0x132F4]`（`3` = 城堡）及 `0x0063BD00`/`0x0063BCE8` 六角格索引表，初始化 `CombatManager+0x13F60..+0x13FA8` 城墙/箭塔/吊桥耐久状态数组；`DrawSiegeWallParts (0x495B00)` 读取该数组并经 `0x44FDB0` 绘制完好/破损/摧毁态。

## 6. P0 审计纠偏与精确安全切缝：`0x00494440 (CombatManager::UpdateOrShowUI)`

- **分类裁定**：**`REPLACE_VISUAL_SUBPATH`（严禁整体跳过；未完成 Phase 2 实机等价性与性能闭环前严禁标 `SAFE_REPLACE`）**
- **函数原型**：`__thiscall void CombatMgr::UpdateOrShowUI(bool updateScreen [ebp+0x08], bool dirtyStacks [ebp+0x0C], bool dirtyRect [ebp+0x10], int delayMs [ebp+0x14], bool redrawBg [ebp+0x18], bool waitFrame [ebp+0x1C])`，`ret 0x18`（`0x494B72` / `0x494C12`），全 `.text` 共 **88 处调用方**。
- **逐段指令级切缝规范（Complete 4.0 反汇编核实）**：

| VA 区间 | 原生行为 | 副作用 / 寄存器约束 | H3HD 切缝处置 |
|---|---|---|---|
| `0x494440..0x494475` | 入口栈帧、检查 `[esi+0x132F8]`、`call 0x46A4A0 (IsQuickCombat)`、`[esi+0x13300]`；`push ebx; mov bl,[ebp+0xC]` | 快战/隐藏战/无 UI 时直接跳 `0x494C0E` | **原样保留** |
| `0x494476..0x4944B7` | `push edi`（`0x494478`，与 `0x494B0D pop edi` 配对）；若 `bl!=0` 调 `0x495BF0` 并置 **`[esi+0x13D30]=1`**（`0x494482`）；若 `ds:0x69D7C4 \|\| ds:0x69D7D4` 清 **`[esi+0x13D30]=0`**、`[ebp+0x10]=0`、`[ebp+0x0C]=0`（`0x4944A4..0x4944B4`） | **状态副作用区**；须保持 `edi` 栈平衡及 `+0x13D30` / `[ebp+0xC]/[ebp+0x10]` 语义 | **保留状态位与栈平衡**；可仅旁路 `0x49447D (call 0x495BF0)` 像素绘制 |
| `0x4944B8..0x4945C4` | 3 处 `H3Pcx16::DrawToPcx16 (0x44E2B0)` 背景拷屏（`0x4944FD`/`0x494568`/`0x4945B7`）及 `0x4945C0 call 0x493CF0 (DrawBackground)` | 仅 `0x493CF0` 会在末尾置 `[esi+0x53B8]=1` | **安全旁路区 #1**：跳过全部 `0x44E2B0` 拷屏与 `0x493CF0` 绘图（若 `[esi+0x53B8]==0` 须代置 `1`），直接落到 `0x4945C5` |
| `0x4945C5..0x494AA3` | 11×15 地面障碍物 (`0x495500`)、攻城底墙 (`0x4958E0`)、双英雄与旗帜 (`0x4952B0`)、11 行×8 层光栅主循环（`0x494C20`/`0x43E140`/`0x495500`/`0x494F40`/`0x4958E0`）与前景城墙 | **唯一非视觉副作用在 `0x494A62`**：每行调用 1 次 **`0x004ED490 (InputManager::Poll)`**（共 11 次/帧）；无 RNG/规则写入 | **安全旁路区 #2**：在 **`0x4945C5`** 切入 H3HD GPU 战斗渲染并跳至 **`0x494AA4`**，旁路内**强制补调至少 1 次 `0x004ED490`** |
| `0x494AA4..0x494AC0` | `0x494AAC call 0x473290(0)`（同步 `CombatDlg+0x50` 状态栏，因 `arg=0` 不调 `0x602BD0`）；若 `ds:0x6987C8!=0` 于 `0x494ABC call 0x495650`（同步 `CombatDlg+0x74..0x88` 6 个控件） | 对话框 UI 逻辑状态同步 | **原样保留** |
| `0x494AC1..0x494B09` | 若 `arg6 ([ebp+0x1C]) != 0`：于 `0x494ACE call 0x4F82F0(ds:0x698998)`（阻塞等待帧节拍，内含 `PeekMessageA`/`TranslateMessage`/`DispatchMessageA`），计算 `__ftol((float)arg4 * g_SpeedTbl[ds:0x6987EC])`（`0x494AE9 call 0x6179D4`，**注：已纠偏为 `__ftol` 而非 `clock/time`**），经 `0x494AF6 call 0x4F82E0 (timeGetTime)` 更新 `ds:0x698998` | 决定战斗动画播放时长与消息泵响应 | **原样保留** |
| `0x494B0A..0x494C14` | `0x494B0D pop edi; 0x494B10 pop ebx`；若 `arg1!=0`：全屏路径于 `0x494B69` 调 `UpdateScreen (0x602BD0)` 并直接 `ret 0x18 (0x494B72)`；脏区路径经 `0x494B75..0x494BC8` 裁剪 `[esi+0x13D38..+0x13D44]` 后于 `0x494BF1` 调 `0x602BD0`；出口 `0x494BF6..0x494C0D` 若 `arg2\|\|arg3` 清 **`[esi+0x13D30]=0`**（`0x494C04`） | 呈现边界 + 脏标志清零 | **安全旁路区 #3**：将 `0x494B69` / `0x494BF1` 的 `0x602BD0` 呈现转交 H3HD GPU Swap/Composite；**必须保留 `0x494B75..0x494BC8` 脏区裁剪与 `0x494C04` 清 `+0x13D30=0`** |

## 7. 战斗纯像素子路径传递审计（含 `0x493CF0` / `0x495BF0` / `0x43E140` 核实）

- `CombatMgr::DrawObstacle (0x00495500, ret 0x14)`：仅调 `0x47BCF0` → **`REPLACE_WHOLE_CANDIDATE`**。
- `CombatMgr::DrawSiegeWall (0x004958E0, ret 0x0C)`：仅调 `0x44FDB0` → **`REPLACE_WHOLE_CANDIDATE`**。
- `CombatMgr::DrawMoatOrWall (0x00494C20)`：仅调 `0x4957B0` → **`REPLACE_WHOLE_CANDIDATE`**。
- `CombatMgr::DrawBackground (0x00493CF0..0x00493E9A, __thiscall, ret 0)`：唯一调用方 `0x4945C0`；调 `0x46A4A0`（快战门控）、`0x55CF00`/`0x55A800`、`0x44FDB0`/`0x44E2B0`、`0x493930`，于 `0x493E8F` 置 **`[esi+0x53B8] = 1`**，无 RNG/输入/音频副作用 → **`REPLACE_VISUAL_SUBPATH`**（安全切缝：`0x493D0E..0x493E8E` 可跳过，保留 `0x493CF3` 门控与 `0x493E8F` 置位）。
- `CombatMgr::RedrawDirtyStacks (0x00495BF0..0x00495F4D, __thiscall, ret 0)`：全 `.text` 14 处调用方（含 `0x49447D`、`0x4965E1`）；遍历 `+0x14000` 脏栈/英雄/障碍物表，置/清 `CombatMgr+0x13D2C/+0x13D34`，调 `0x43E140`/`0x495F50`/`0x495090`，尾部 `0x495EFB..0x495F46` 裁剪脏区 `[esi+0x13D38..0x13D44]`；无 RNG/输入/音频副作用 → **`REPLACE_VISUAL_SUBPATH`**（保留 `+0x13D2C/+0x13D34` 清零与脏区裁剪）。
- `CombatStack::Draw (0x0043E140..0x0043E9CE, __thiscall, ret 0x0C)`：全 `.text` 7 处调用方（`0x4468B7`/`0x446AF3`/`0x4948E8`/`0x494FC9`/`0x495079`/`0x495C64`/`0x4B4D60`）；调 `0x46A4A0`（快战门控）、`0x47BCC0`（DEF）、`0x522650..0x522D50`（临时调色板染色）、`0x44E940`/`0x4B5490`（数量框文字）与 `0x4953B0`（法术叠加），仅写临时渲染偏移 `ds:0x00693858`，无 RNG/输入/音频/规则副作用 → **`REPLACE_WHOLE_CANDIDATE`**。

## 8. 深度静态审计：`0x00474040 (CombatManager::TickAnimations)`（完成）

- **函数边界与调用约定**：`0x00474040..0x004740CB`（140 字节），**`__thiscall void (CombatMgr* this)`**，`ecx = g_CombatMgr (0x006993D0)`，**无栈参数，`ret`（0 字节退栈）**。
- **调用方全量核实（`.text` 与数据段扫描）**：
  - 全 `.text` 仅 **2 处直接 `call`**：`0x005A3081`（位于 `0x005A3070`，战斗目标/选格对话框处理器）与 `0x005A3286`（位于 `0x005A3250`，战斗法术选目标对话框处理器）；`.rdata`/`.data` 中无 vtable/间接指针引用。
  - **关键架构发现**：战斗主事件循环 `0x004740D0`（`CombatMgr::ProcessEvent`）在 **`0x4740F7..0x474179`** 内联了与 `0x00474040` **逐指令等价**的节拍与动画推进逻辑。因此常规战斗主循环走内联路径，**仅当进入选目标/法术指向模式时才会调用 `0x00474040`**。
- **精确执行流与副作用**：
  1. `0x474043`：调用 `IsQuickCombat (0x0046A4A0)`，快战直接返回 `0x4740CA`。
  2. `0x47404D..0x474095`（输入心跳分支）：调 **`0x004F82E0` (`WINMM.dll!timeGetTime` @ IAT `0x63A354`)** 与 `ds:0x698998` 比较（**不调用阻塞等待 `0x004F82F0`**）；若到期，于 `0x47405D` 调用 **`0x004ED490` (`InputManager::Poll` + 调色板循环)**，再按 `ds:0x6987EC`（速度档 `0/1/2`）取 `0x63CF7C` (`[1.0f, 0.63f, 0.40f]`) × `0x63AC68` (`100.0f` ms)，经 `0x006179D4 (__ftol)` 取整并写回 **`ds:0x698998`**。
  3. `0x474096..0x4740CA`（空闲动画推进分支）：调 `0x004F82E0` 与 `ds:0x6989B8` 比较；若到期且重入锁 `ds:0x6989EC == 0`，置 `ds:0x6989EC = 1` → 于 `0x4740BB` 调用 **`0x004960D0` (`CombatMgr::CycleCombatAnimFrame`, `ret 0`)** → 清 `ds:0x6989EC = 0`。
  4. **`0x004960D0` 传递副作用**：清/写脏表 `CombatMgr+0x14000..+0x1402E`、推进英雄/旗帜/生物栈待机帧（`BattleStack+0x3C/+0x40/+0xFC`）、递增 `CombatMgr+0x13FFC`、旋转高亮调色板 (`0x522950`)、调 `0x495BF0 @ 0x4965E1` 与 `0x494440 @ 0x49680B`、推进 `ds:0x6989B8`（`+100ms`）；且于 `0x49666D`/`0x4966C6` 调 `0x0050B1D0`（单机消费 `CRT::rand`）。
- **结论**：`0x00474040` 归类为 **`REPLACE_VISUAL_SUBPATH`**（严禁整体 NOP），保留 `0x46A4A0`/`0x4ED490`/节拍全局变量与 `0x4960D0` 动画状态推进，视觉渲染由 `0x4960D0` 尾部调用的 `0x00494440` 安全切缝统一接管。

## 9. Phase 2 实机战斗验证方案（主控串行调度用）

1. **快速触发与双点命中路径**：
   - 准备单人战前存档（确保关闭快速战斗 `GameState+0x1F69D == 0`，开局英雄旁存在野怪且英雄具备至少 1 个指向性法术如魔法神箭/减速）。
   - **命中 `0x00494440`**：点击野怪进战后执行 1 次移动 + 1 次攻击/施法（覆盖 `arg2=0/1`、`arg5=0/1`、`arg6=0/1` 全部路径，含 `0x4945C5..0x494AA3` 光栅与 `0x494ACE` 节拍）。
   - **命中 `0x00474040`**：战斗中打开法术书并点击指向性法术进入**选目标悬停态**（触发 `0x005A3250 -> 0x5A3286 call 0x474040`）或远程/单格确认态（触发 `0x005A3070 -> 0x5A3081 call 0x474040`），停留 `>= 300ms` 并移动鼠标，验证 `0x474040`、`0x47405D (0x4ED490)` 与 `0x4740BB (0x4960D0)` 三段均命中。
2. **A/B 等价性与性能采集指标（原版 Baseline vs H3HD `0x494440` 切缝旁路，同存档同输入）**：
   - **生物栈状态等价**：每回合/每次行动后快照 `BattleStack[0..41]`（`g_CombatMgr+0x54CC`, 步长 `0x548`）的 `creatureId (+0x34)`、`hex (+0x38)`、`count (+0x4C)`、`lostHp (+0x58)`、`flags (+0x84)`、`maxHp (+0xC0)`，要求 **0 差异**。
   - **伤害与法术结果等价**：记录每次近战/远程/法术结算伤害值、目标剩余数量、`g_CombatMgr+0x13D6C` 回合号与战斗日志，要求 **100% 一致**。
   - **战斗 RNG 等价**：在每次行动边界读取当前线程 CRT TLS `+0x14` 种子值并记录 `0x0050B230 (RandRange)` 返回序列；同时统计 `0x0050B1D0` 调用次数，确认逻辑 RNG 序列 **0 漂移**且无额外 CRT `rand` 污染。
   - **帧时间与原生 CPU 耗时**：用 QPC 采集 `0x00494440` 单次总耗时（P50/P95/Max，μs）、`0x4945C5..0x494AA3` 光栅段 CPU 耗时占比、`0x00474040` 命中次数与单次耗时、主线程帧时间（ms）及长动画期间键盘/鼠标输入延迟（验证保留 `0x4ED490` 无死锁）。
3. **升级门槛**：仅当上述 4 项指标全部 `LIVE_PASS` 且 `0x494440` 切缝收益与输入稳定性闭环后，方可评估从 `REPLACE_VISUAL_SUBPATH` 升级状态。

## R11 战斗特效、攻城跳过接缝与实战配对验证（EXE 逐字节复核定稿）

### 1. 纯视觉跳过总判定与 5 处精确补丁（ΔESP = 0）

原版 `CombatManager::IsQuickOrHidden (0x0046A4A0)` 判定快速战斗/隐藏战斗路径；以下 5 处均为独立复核后的全分支汇聚点（已修复初稿投石车 `0x467A99` 与箭塔 `0x4682B9` 被上游 `jne`/`jmp` 绕过的缺陷）：

| 模块 | 函数 VA | 切入 VA | 原字节（6B） | 补丁字节（6B） | 收敛目标 VA | 说明 |
|---|---|---|---|---|---|---|
| **远程弹道** (`Projectile_Ranged`) | `0x0043F2C0` | **`0x0043F2F0`** | `0F 85 8D 05 00 00` | `E9 8E 05 00 00 90` | `0x0043F883` | `jne -> jmp`，ΔESP=0 |
| **投石车动画** (`Catapult_Anim`) | `0x00467A00` | **`0x00467A9F`** | `8B 45 14 8B 75 08` | `E9 FA 02 00 00 90` | `0x00467D9E` | 全分支汇聚点，城墙扣血仍在调用方 `0x4462B9` |
| **箭塔动画** (`ArrowTowers_Anim`) | `0x00468220` | **`0x004682BF`** | `8B 75 14 8B 45 0C` | `E9 DA 03 00 00 90` | `0x0046869E` | 全分支汇聚点，箭塔伤害仍在 `0x465D18` |
| **单体法术特效** (`SpellFX_1`) | `0x00496840` | **`0x0049684D`** | `0F 85 AD 01 00 00` | `E9 AE 01 00 00 90` | `0x00496A00` | 查静态表 `SpellAnimTable @ 0x00641E08`（83 项×12B） |
| **区域法术特效** (`SpellFX_2`) | `0x00496A10` | **`0x00496A21`** | `0F 85 1E 02 00 00` | `E9 1F 02 00 00 90` | `0x00496C45` | 屏幕/格点/头顶锚点分发 |

### 2. 战术布阵、战斗栏、快速战斗与战后结算接缝

- **关键入口**：战术布阵 `0x00475ED0`（`[CombatMgr+0x13D68]` `isTacticsPhase`，联机结束发 `0x3F0`）、底部控制栏 `0x00472A50`（10 项跳转表 `0x00472B4C`）、日志栏 `0x00472900`（全局 `0x00695000`，由 `0x00469A90` 追加）、快速/招魂结算 `0x00477470`（遍历 42 槽 `CombatMgr+0x54CC`，步长 `0x548`）、英雄升级弹窗 `0x004F8880`、护城河/城墙距离辅助 `0x00469670`。
- **R11-2 实机配对结果**：在 `S1+S2+S3 + 0x4EC61A + CB1/CB2/CB4` 上叠加 R11 远程/法术跳过缝实测 `AUTOSAVE.GM1`，战斗空闲主线程 CPU 从 `93.73% / 95.61%` 降至 **`1.87%`**，`0x6001D0 = 0`，`CB1` 跳过 `517` 次，`Projectile_Ranged (0x43F2C0)` 命中并安全跳过，零崩溃；结合 R5 6 轮配对归档（`262` 次 `rand` 严格一致、经验 `+325` 零偏移），确认零 RNG 与规则漂移。
