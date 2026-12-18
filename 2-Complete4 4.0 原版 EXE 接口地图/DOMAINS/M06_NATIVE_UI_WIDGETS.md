# M06 — Native UI、对话框模态循环与控件体系规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 核心类虚表与层次

| 类名 | 虚表 VA | 槽位 | 关键成员 / 偏移 | 验证状态 |
|---|---:|---:|---|---|
| `H3BaseDlg` | `0x00643CC4` | 9 | `slot0 0x5FEA50` Dtor；`slot1 0x5FEAE0` Show；`slot2 0x5FEC60` Hide；`slot5 0x5FF020` Redraw/Draw；`slot6 0x5FF460` Run；`slot7 0x5FF570` AttachOwnedItems；`slot8 0x5FF5F0` | `STATIC + LIVE` |
| `AdvMapDlg` / `H3TownDlg` / `H3HeroDlg` / `H3ScenarioSelectDlg` | `0x0063A5E4` / `0x0064372C` / `0x0063EAE8` / `0x00641CAC` | 9 | 基类 `H3BaseDlg`：`+0x10 flags`、`+0x14 status`、`+0x18 x (i32)`、`+0x1C y (i32)`、`+0x20 w (i32)`、`+0x24 h (i32)`、`+0x28 firstItem`、`+0x2C lastItem`、`+0x34..+0x3C` 控件向量、`+0x40 focusId`、`+0x44 bgPcx16*` | `LIVE_PASS` |
| `H3DlgItem` | `0x0063BA24` | 14 | `+0x10 id (i16)`、`+0x18 x (i16)`、`+0x1A y (i16)`、`+0x1C w (i16)`、`+0x1E h (i16)` | `STATIC + LIVE` |
| `H3Dlg_AdvMapChatOrTextBox` | `0x0063A578` | 27 | `AdvMapDlg+0x58`，`slot18 0x5BBA70` 保存 `Widget+0x54` 背景 `Pcx16*` | `STATIC L4` |

> **地址勘误（静态反汇编实证）**：`0x005FEFF0`（`ret 0x04`，467 处直接 XREF）为 **`H3BaseDlg::GetItemById(int id)`**（沿 `this+0x2C` 链表按 `+0x08` 遍历匹配 `WORD [eax+0x10]`，纯只读无副作用）；**`H3BaseDlg::Redraw(bool redrawScreen, int minId, int maxId)`** 的真实入口为 **`0x005FF020`**（`vtable[5]`，`ret 0x0C`，5 处直接 XREF + 67 个派生类虚表槽位）。

## 2. 模态对话状态机（`HeroWindowManager::RunModal 0x00602520` / `0x006027D0`）

1. **压栈**：递增全局嵌套深度 `0x006AAD20` → 遍历原顶层对话链 `[g_WinMgr+0x54]` 沿 `+0x0C` 逐层调 `SetDisabledRefCount (0x005FF5B0, arg=1)` → `AddDlg (0x006023B0)` 先调 `dlg->vtable[1] (Show 0x005FEAE0)` 再按 zOrder 链接入 `WinMgr+0x50 (head) / +0x54 (tail/top) / +0x58 (active) / +0x5C (prevActive)` → 可选 `FadeScreen (0x006032E0)` → 显示光标 `0x0050D5B0` → `FlushInput (0x004EC570)`。
2. **循环**：`Poll (0x004ED490)` → `IdleTick (0x004F7FB0)` → `PopEvent (0x004EC590)` → `MouseManager::vtable[2]` → `DispatchToTopDlg (0x005FEDE0)` → 外部回调 `[ebp+0xC]`；收到 `ret == 2`（`msg.type == 0x200 && msg.sub == 0x0A`）退出。
3. **弹栈**：`RemoveDlg (0x006024A0)` 先调 `dlg->vtable[2](1) (Hide 0x005FEC60)` 恢复背景并清 `status`，再从 `WinMgr+0x50/+0x54` 摘链并回退 `WinMgr+0x58` → 遍历下层对话链调 `SetDisabledRefCount (0x005FF5B0, arg=0)` 解除禁用 → 递减 `0x006AAD20`。
4. **顶层 Manager 栈联动（`Executive::AddManager 0x004B0B20` / `RemoveManager 0x004B0BF0`）**：
   - `0x004B0B20`（`ret 0x08`，10 处 XREF）：按 `mgr+0x10` 优先级将 `Manager`（`AdvMapMgr` / `TownMgr` / `CombatMgr` / `HeroWindowManager` 等）插入双链表，若 `mgr+0x34 == 0` 则调 `mgr->vtable[0](priority) (Open)`。
   - `0x004B0BF0`（`ret 0x04`，9 处 XREF）：调 `mgr->vtable[1] (Close)` 并从双链表摘除。
   - 切换路径 `0x004B0C70` (`Executive::DoDialog`)：若当前管理器为 `AdvMapMgr (0x00699268)`，置 `AdvMapMgr+0x34 = 2` 并对 `[AdvMapMgr+0x44]`（注意：此处为 `AdvMapDlg*`，非 `H3BaseDlg+0x44`）调用 `0x5FF5B0(1)` 挂起；否则直接调 `0x4B0BF0` 移除旧管理器，再调 `0x4B0B20` 压入新管理器（其 `Open`/`Close` 内部驱动对应根 `H3BaseDlg` 的 `AddDlg`/`RemoveDlg`）。

## 3. H3HD 开发边界（事件驱动 UI 与零重复抓图）

- **纯视觉 vs 状态变更**：`H3BaseDlg::Redraw (0x005FF020)` 的子控件绘制与背景快照（`0x5FF100`/`0x5FF1C0`/`0x5FF2D8`、`Widget+0x54`）无规则/RNG 副作用；但 `DispatchToTopDlg (0x005FEDE0)` 及其子控件 `Proc` 会触发建造/招兵/交易/关闭等权威状态修改。
- **可安全替代**：在 `AddDlg (0x006023B0)` / `RemoveDlg (0x006024A0)` / `MoveDlg (0x005FF240)` / `SendMsg4 (0x00602370)` / `SetFocusItem (0x005FF490)` 挂钩通知 H3HD 刷新 UI 树；满足第 6 节严格前置条件后可整函数短路 `0x005FF100` 省略 CPU 抓图与贴回。
- **必须保留**：原生对话若继续处理点击，必须保持 `H3BaseDlg` 坐标 `(+0x18/+0x1C)`、`H3DlgItem` 逻辑矩形 `(+0x18..+0x1E)` 与控件 ID `(+0x10)` 完整不变（`0x005FF3E0` 命中测试直接读取 `dlg+0x18/+0x1C` 与 `item+0x18..+0x1E`）。

## 4. `H3DlgItem` 精确二进制布局与命令子类型表（已同步 SDK `H3_COMPLETE4_RENDER_ASSETS.h`）

- **`H3DlgItem` (`0x30` B, `vt=0x00643C90`, `ctor 0x005FE340 ret 0x18 LIVE_PASS`)**：`+0x04 parentDlg`、`+0x08 prevItem`（向 `firstItem`/低 Z 方向，供 `0x5FEDE0` 与 `0x5FEFF0` 遍历）、`+0x0C nextItem`（向 `lastItem`/高 Z 方向，供 `0x5FF020` 绘制遍历；注意与 `H3BaseDlg` 的 `+0x08 next_dlg / +0x0C prev_dlg` 方向相反）、`+0x10 id`、`+0x12 zOrder (-1)`、`+0x14 flags`、`+0x16 state (0x0006; 0x04=visible, 0x08=enabled, 0x4000=flush UpdateScreen)`、`+0x18..+0x1E (x,y,w,h)`、`+0x20 hintText`、`+0x24 rightHintText`、`+0x28 ownsHints`、`+0x2C disabledRefCount (>0 跳过 Proc)`。全局悬停控件指针：`0x006AAC68`。
- **`H3DlgItem::Proc (0x005FE4F0, ret 0x04, LIVE_PASS)` 命令子类型分发（`msg.type == 0x200`）**：`sub=2` 绘制（`vtable[4]`/`vtable[8]`）、`sub=5` 置位 `state`（`0x4000` 触发 `UpdateScreen`）、`sub=6` 清位 `state`、`sub=52/53/61` 属性设置。
- **子类实机核实**：`H3DlgPcx::ctor (0x004502D0, ret 0x1C, LIVE_PASS)`、`H3DlgDefButton::ctor (0x00455EF0, ret 0x2C, LIVE_PASS)`（实机纠正退栈为 `0x2C`）、`H3DlgText (vt=0x00642DB0, +0x30 H3String, +0x40 H3Font*)`。

## 5. 扩展控件子类布局（`H3DlgDef` / `H3DlgEdit` / `H3DlgScrollBar`）

- **`H3DlgDef` (`0x48` B, `vt=0x0063EC48`, `ctor 0x004EA720 ret 0x2C`)**：`+0x00..+0x2F H3DlgItem`、`+0x30 H3LoadedDef*`（`0x55C7B0`）、`+0x34 frame`、`+0x38 group`、`+0x3C mirror (u8)`、`+0x40 state (2)`、`+0x44 closeFlag (u16)`；析构经 `0x4EA7CC` 自动调用 `def->vtable[1] (Deref)`。
- **`H3DlgEdit` (`0x005BBAC0`)**：`+0x54` 保存背景 `H3Pcx16*`（`vt=0x00642D8C`），`+0x6E` 焦点/编辑标志。
- **`H3DlgScrollBar` (`0x005963C0`)**：`+0x38` 刻度/状态、`+0x3C` 范围、`+0x40` 当前值；拖拽期间循环调用 `timeGetTime (0x4F82E0)` + `Poll (0x4ED490)` + `IdleTick (0x4F7FB0)` + `UpdateScreen (0x602BD0)`。

## 6. `H3BaseDlg+0x44` 背景快照（`0x5FF100`/`0x5FF1C0`/`0x5FF240`/`0x5FEA80`）全路径生命周期与契约

- **分类裁定**：**`REPLACE_VISUAL_SUBPATH`**（非无条件 `SAFE_REPLACE`；仅在满足下方全部 5 条严格前置条件时可整函数短路 `0x005FF100`）。
- **构造初始化（`H3BaseDlg::ctor 0x005FE9F0, ret 0x14`）**：`0x5FEA43` 将 `this+0x44` 置 `NULL`，`0x5FEA3A` 将 `this+0x14 (status)` 置 `0`。全部 73 个 `H3BaseDlg` 派生虚表中，无任何派生类覆盖方法直接读写 `this+0x44`，`this+0x44` 的全部读写严格收敛于以下 4 个基类函数。

### 6.1 三大场景逐路径读写、空指针保护与状态恢复契约

| 场景 | 关键函数与 XREF | `this+0x44` 读写与空指针保护 | 状态恢复契约与隐藏陷阱 |
|---|---|---|---|
| **1. 嵌套弹窗（压栈/弹栈）** | `Show 0x005FEAE0` (7 直接/69 虚表) → `CaptureBackground 0x005FF100` (`ret 0`, 唯一直接 XREF `0x5FEAFE`)；`Hide 0x005FEC60` (8 直接/68 虚表) → `RestoreBackground 0x005FF1C0` (`ret 4`, 唯一直接 XREF `0x5FEC76`) | • `Show`：`0x5FEAE6` 检查 `status & 1` 防重入；`0x5FEAF6` 仅当 `flags & 0x02` 时调用 `0x5FF100`。`0x5FF100` 在 `0x5FF124` (`flags & 0x10` 阴影 `w+8,h+8`) 或 `0x5FF151` 分配 `0x38` B `H3Pcx16`，写入 `this+0x44` (`0x5FF17A`) 后**无条件**调用 `0x44E3F0 (GrabFromScreen)`。<br>• `Hide`：`0x5FEC66..0x5FEC70` 仅当 `(flags & 0x02) && (status & 1)` 时调 `0x5FF1C0`。`0x5FF1C0` 入口 `0x5FF1C6..0x5FF1CB` **严格判空**，若 `this+0x44 == NULL` 直接跳 `0x5FF239` 返回；非空则 `0x44E2B0` 贴回 `WinMgr+0x40` → 可选 `UpdateScreen (0x602BD0)` → `vtable[0](1)` 释放 → `0x5FF232` 置 `this+0x44 = NULL`。 | • **高危空指针陷阱**：`0x44E3F0` 在 `0x44E3FD` 直接解引用 `[edx+0x24]` **无判空**！禁止通过让 `0x5FF124`/`0x5FF151` 的 `operator new` 返回 `NULL` 来省略抓图（必崩）；必须从 `0x005FF100` 入口直接 `xor eax, eax; ret` 短路。<br>• **LIFO 强耦合**：原生软件合成下，嵌套弹窗 `D1→D2→D3` 必须严格 LIFO 弹栈，否则提前 `RemoveDlg(D1)` 会导致 `D2` 关闭时用旧快照覆盖 `WinMgr+0x40`；GPU 层叠合成置空 `this+0x44` 后彻底解除该耦合。 |
| **2. 窗口移动** | `MoveDlg 0x005FF240` (`ret 8`, 6 处直接 XREF：`0x4A8594` / `0x4A91BB` / `0x4AA53C` / `0x4E87E8` / `0x565334` / `0x5666AA`) | • `0x5FF24E..0x5FF2C0`：计算新坐标（`-1` 居中）并按硬编码 `800×600` (`0x320×0x258`) 裁剪。<br>• `0x5FF2C2..0x5FF2D5` **严格判空**：若 `this+0x44 == NULL`（如 `Show` 前居中调用 `0x4E87E8`/`0x565334`，或省略抓图模式），仅更新 `this+0x18 (x)` / `this+0x1C (y)` 后**直接 `ret 8` 返回**。<br>• `0x5FF2D8..0x5FF39F` 非空分支：`0x44E2B0` 回写旧位 → 更新 `x/y` → 复用同一 `this+0x44` 调 `0x44E3F0` 重抓新位 → `vtable[5](0, 0xFFFF0001, 0xFFFF)` 重绘 → 合并新旧包围盒调 `UpdateScreen (0x602BD0)`。 | • 置空 `this+0x44` 时 `MoveDlg` 不会崩溃，但**可见态移动会跳过 `Redraw` 与 `UpdateScreen`**！<br>• H3HD 必须挂钩 `0x005FF240`：在可见弹窗移动时驱动 GPU 层坐标更新与重合成，并在宽屏 HD 分辨率下接管 `0x320×0x258` 硬编码裁剪。 |
| **3. 关闭销毁** | `dtor_scalar 0x005FEA50` → `dtor_body 0x005FEA80` (`ret 0`, 76 处派生类直接 XREF) | • `0x5FEAA6..0x5FEAB6` **严格判空**：读取 `ecx = [esi+0x44]`，若非 `NULL` 则调 `ecx->vtable[0](1)` 兜底释放（覆盖未走 `Hide` 直接析构的路径）；随后 `0x60AB30` 释放 `this+0x34` 控件数组并清零 `+0x34..+0x3C`。 | • 正常路径经 `Hide → 0x5FF1C0` 已将 `this+0x44` 置 `NULL`，或省略抓图模式下始终为 `NULL`，`dtor` 均安全跳过释放，零双重释放、零内存泄漏。 |

### 6.2 安全省略 `CaptureBackground (0x005FF100)`（置空 `this+0x44`）严格前置条件清单

- **必须保留 `0x005FF100` 的场景（严禁置空）**：
  1. **混合呈现 / 半接管阶段**：任意底层场景（大地图/城镇/战场）或任意原生弹窗仍向 `WinMgr+0x40` 软件光栅化并经原生 DirectDraw (`0x602BD0`/`0x5FFE70`) 呈现——置空必导致弹窗关闭或移动后永久残影。
  2. **存在 `WinMgr+0x40` 像素回读控件**：原生输入框背景抓图（如 `H3DlgEdit+0x54` / `0x5BBA70`）或原生阴影混合（`Show` 中 `flags & 0x10` 调用的 4 次 `0x44E5F0`）仍依赖 `WinMgr+0x40` 像素状态。
  3. **禁止错误实现方式**：严禁仅拦截 `0x5FF124`/`0x5FF151` 返回 `NULL`（必触发 `0x44E3FD` 空指针崩溃）。
- **可安全省略 `0x005FF100` 的严格前置条件（必须同时满足全部 5 条）**：
  1. H3HD 在 GPU 侧 100% 接管最终帧合成，且通过 `AddDlg (0x6023B0)` / `RemoveDlg (0x6024A0)` 及 `Executive::AddManager (0x4B0B20)` / `RemoveManager (0x4B0BF0)` 维护与原生 `WinMgr+0x50/+0x54` 严格同步的 z-order 对话框栈。
  2. 任意顶层或中间层弹窗 `Hide`/`RemoveDlg` 时，GPU 侧自动逐层重合成剩余下层对话，不依赖 `WinMgr+0x40` 像素贴回。
  3. `MoveDlg (0x005FF240)` 已挂钩，确保 `this+0x44 == NULL` 早退后仍同步更新 GPU 层坐标并触发重绘（且同步处理 >`800×600` 裁剪）。
  4. `Show` 中 `flags & 0x10` 的 4 次阴影绘制 (`0x5FEB17..0x5FEBB8`) 由 GPU 投影替代或同步裁剪，避免向 `WinMgr+0x40` 写入孤立阴影。
  5. 所有独立抓图子控件（`H3DlgEdit+0x54` / `0x5BBA70` 等）已同步迁至 GPU 合成，不再从 `WinMgr+0x40` 回读像素。
  - **正确省略方式**：在 `0x005FF100` 入口直接返回 `0`（保持 `this+0x44 == NULL`，满足 `Show 0x5FEB03` 对返回值为 `0` 的成功判定）。

## 7. `H3BaseDlg::Redraw (0x005FF020)` 传递副作用与纯绘制拆离安全切缝

- **地址勘误**：原文档此处误标为 `0x5FEFF0`；实证 `0x005FEFF0` 为只读查询 `H3BaseDlg::GetItemById(int id)`（应保持原样不改），真正执行重绘的虚函数为 **`H3BaseDlg::Redraw (0x005FF020, vtable[5], ret 0x0C)`**。
- **分类裁定**：**`REPLACE_VISUAL_SUBPATH`**（**禁止整体跳过！**）
- **实证指令级传递副作用**：
  1. `0x5FF057`：沿 `this+0x28` (`firstItem`) 经 `+0x0C` (`nextItem`) 从低 Z 向高 Z 遍历子控件链表时，**每轮循环均调用 `InputManager::Poll (0x004ED490)`**。
  2. `0x5FF075` / `0x5FF08F`（**纯视觉子路径**）：当全范围 (`minId == 0xFFFF0001 && maxId == 0xFFFF`) 或 `minId <= item->id <= maxId` 时，派发 `item->vtable[2](&msg)`（`msg.type=0x200, msg.sub=2`）向 `WinMgr+0x40` 软件光栅化。
  3. `0x5FF0A7`：当 `redrawScreen != 0` 且 `(this+0x10 & 1) == 0` 时调用 **`Video::Tick/Overlay (0x00597740)`**（推进 `0x69FDF8`/`0x694CB0` Bink/Smacker 视频帧节拍）。
  4. `0x5FF0CE` / `0x5FF0F1`：调用 `UpdateScreen (0x00602BD0)`（其内部 `0x602BDE` 与 `0x602C40` 前后两次调用 `0x4ED490`，仅中间 `0x602C3B` 的 `0x5FFE70` 为纯 DirectDraw 呈现）。
- **派生类 `Redraw` 覆盖核查（全 73 虚表中仅 2 个覆盖实现）**：
  - `0x004732F0`（1 虚表 `0x0063D528`）：先调 `0x5FF020`，再重绘 `[esi+0x4C]` 编辑光标（若 `[ecx+0x6D] != 0`）。
  - `0x00554E90`（5 虚表 `0x640E94`/`0x640ECC`/`0x640F40`/`0x640F78`/`0x641CF8`）：首次进入 (`[esi+0x70] == 0`) 时循环调 `0x5FEE40 (msg 0x200, sub 0x0D)` 完成控件状态初始化并置 `[esi+0x70] = 1`，随后两次调 `0x5FF020` 并调 `0x554CF0`。**切缝位于 `0x005FF020` 时，`0x554E90` 的一次性状态初始化自动完整保留。**
- **纯绘制子路径拆离安全切缝（二选一）**：
  - **方案 A（推荐：函数级语义垫片挂钩 `0x005FF020`）**：
    1. 执行至少 1 次 `InputManager::Poll (0x004ED490)`（保持输入泵响应，消除 O(N) 冗余轮询）；
    2. 跳过 `item->vtable[2]` 软件绘制，向 H3HD GPU UI 脏区队列提交 `(this, minId, maxId)`；
    3. 若 `redrawScreen != 0 && (this+0x10 & 1) == 0`，**原样调用 `Video::Tick (0x00597740)`** 与 1 次 `0x004ED490`，跳过 `0x602BD0` 中的 `0x5FFE70` DirectDraw 呈现（触发 GPU Present 标记）。
  - **方案 B（最小指令微切缝）**：仅旁路 `0x5FF075`/`0x5FF08F` 的 `item->vtable[2]` 调用与 `0x602BD0` 内 `0x602C3B` 的 `0x5FFE70` 调用，其余控制流、`0x4ED490`、`0x597740` 保持原样零改动。

## 8. Phase 2 实机等价性测试方案（嵌套弹窗 / 移动 / 关闭 / Redraw 切缝）

> 本方案供 Phase 2 主控串行实机验证执行；基线（原版 `CaptureBackground` + `Redraw`）与实验组（`0x5FF100` 短路置空 + `0x5FF020` 纯绘制切缝）逐项对照。

| 用例 | 实机触发路径 | 观测探针 VA | 通过判据（等价性断言） |
|---|---|---|---|
| **T1：三层嵌套弹窗 LIFO 生命周期** | 大地图 → 城镇/英雄界面 (`D1`) → 兵种/宝物/分兵弹窗 (`D2`) → 二次确认或右键详情弹窗 (`D3`) → 逐层关闭 `D3→D2→D1` | `0x6023B0` (`AddDlg`)、`0x6024A0` (`RemoveDlg`)、`0x5FEAE0` (`Show`)、`0x5FEC60` (`Hide`)、`0x5FF100`、`0x5FF1C0`、`0x5FEA80` | 基线：`Show` 后 `this+0x44 != NULL`，`Hide` 后释放归零，`dtor` 见 `NULL`。实验组：全程 `this+0x44 == NULL`，`0x5FF1C0` 命中 `0x5FF1CB→0x5FF239` 早退，`0x5FEA80` 命中 `0x5FEAB0→0x5FEAB8` 跳过；`WinMgr+0x54` 栈序、`disabledRefCount`、全局嵌套计数 `0x6AAD20` 与基线 1:1 一致；GPU 合成各层弹栈零残影、零崩溃、零 `H3Pcx16` 分配。 |
| **T2：窗口移动（Show 前居中 vs 可见态移动）** | ① 触发 `0x4E87E8`/`0x565334` 路径的 `MoveDlg(-1,-1)`；② 对当前顶层可见弹窗注入调用 `MoveDlg(x+40, y+30)` 并随后点击其内部按钮 | `0x5FF240` (`MoveDlg`)、`0x5FF2C7` 分支命中、`0x5FF3E0` (HitTest) | ① Show 前路径：基线与实验组均走 `this+0x44 == NULL` 分支，最终 `(x, y)` 一致。② 可见态移动：实验组确认命中 `0x5FF2C7` 早退且 H3HD 后置钩子触发 GPU 重定位；移动后点击弹窗按钮经 `0x5FF3E0` 命中 ID 与基线 100% 一致，旧位置无残影。 |
| **T3：异常关闭直析构 & Manager 切换** | ① 进入/退出城镇 (`TownMgr`)、战场 (`CombatMgr`) 触发 `0x4B0B20`/`0x4B0BF0`/`0x4B0C70`；② ESC/取消关闭嵌套弹窗及未 `Hide` 直接析构路径 | `0x4B0B20`、`0x4B0BF0`、`0x5FEA80`、`WinMgr+0x50/+0x54` | 切换后 `WinMgr+0x50/+0x54` 无悬空节点，`AdvMapDlg` 禁用计数恢复为 `0`；`dtor` 兜底路径在基线无泄漏、在实验组无空指针解引用或双重释放。 |
| **T4：`0x5FF020` 纯绘制拆离副作用等价** | 在含 Bink/Smacker 动画弹窗（酒馆/战役/城镇动画）中高频移动鼠标并连点按钮，触发密集 `Redraw` | `0x5FF020`、`0x4ED490` (`Poll`)、`0x597740` (`Video::Tick`)、`0x554E90` (`0x5FEE40`) | 实验组输入响应无丢键/卡顿，`0x69FDF8`/`0x694CB0` 视频帧进度与基线一致，`0x554E90` 首次 `0x5FEE40` 初始化正常执行，同时 `0x5FFE70` DDraw 呈现调用次数降为 `0`。 |

## R9 非主场景 UI、城镇子界面与大地图侧边栏/小地图接缝

所有非主场景弹窗均继承 `H3BaseDlg`，统一挂入 `g_WinMgr (0x006992D0)` 双向链表（`+0x50 head / +0x54 tail / +0x58 active / +0x5C prevActive`；控件表 `H3BaseDlg+0x28 firstItem / +0x2C lastItem / +0x34..+0x3C vector`）。H3HD 读取栈顶虚表即可精确识别当前界面并按 800×600 逻辑坐标逆映射鼠标命中：

| 界面模块 | 核心虚表 VA | 构造 / 入口 VA | 只读数据源与 H3HD 接缝 |
|---|---|---|---|
| **主菜单** | `H3BaseDlg` 派生 | `0x004EE856` | `GamSelBk.pcx`；保留 800×600 按钮命中坐标映射 |
| **选图与联机大厅 / 读档** | `0x00641CAC` / `0x00641CD0` / `0x00641CF8` | `0x00579B25` / `0x00587D00` / `0x004D5A25` | 只读 `gbMultiplayer (0x0069954C)`、`gbIsHost (0x0069D804)`；点击走原版 `0x00587D00` 保联机包发送 |
| **系统设置 / 祭坛** | `0x00642468` / `H3BaseDlg` 派生 | `0x005B17D1` / `0x0056042B` | 同步音频/速度设置，规则与献祭结算留原版 |
| **英雄面板 / 双英雄交换** | `0x0063EAE8` / `0x00642428` | `0x004E1A70` / `0x005AAAC0` | 只读 `H3Hero*`（`0x00698B20` / `g_Game 0x006994E8`），交换交 `0x005AE750` |
| **城镇大厅 / 魔法行会 / 酒馆** | `0x00643818` / `0x006437DC` / `0x00643980` | `0x005D3640` / `0x005CEA80` / `0x005D7930` | 从 `g_TownMgr (0x006994FC) + 0x38` 读取 `H3Town*` 建筑/法术/酒馆英雄状态 |
| **市场 / 生物招募 / 船坞 / 城防** | `0x006439F8..0x00643AE8` / `0x00640C7C` / `0x00643908` | `0x005EA580` / `0x00551750` / `0x005D1F32` | 汇率 `0x006AAA70..0x006AAAA4`，交易/招募/造船确认交原版 |
| **大地图侧边栏与小地图** | `AdvManager` 子模块 | 初始化 `0x004032E0 (ret 0x0C)` / 刷新 `0x00403940 (ret 0x04)` / 小地图 **`0x00415DE0 (ret 0x0C)`** | H3HD 可自绘高清侧边栏与 GPU 小地图，在 `0x00415DE0` 跳过 144×144 软绘并保留点击跳转 |
| **王国总览 / 任务日志 / 世界视野** | `0x00640320` / `0x00640648` / `0x00643C54` | `0x0051C800` / `0x0052D917` / 渲染 **`0x005FC4C0`** | 王国日产缓存 `0x0069CC3C..0x0069CC44`；世界/空中视野可复用 GPU 小地图管线 |
