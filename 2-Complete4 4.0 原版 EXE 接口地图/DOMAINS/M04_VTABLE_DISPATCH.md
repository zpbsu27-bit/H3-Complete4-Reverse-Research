# M04 — 虚表体系、真实管理器虚表与多态分发规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 全局管理器真实虚表（实机进程内存裁定 — 纠正早期静态误标）

| 单例全局指针 | 对象类型 | 实机确认虚表 VA | 槽位布局 | 验证状态 |
|---|---|---|---|---|
| `0x00699500` | `ExecutiveManager` | **无虚表**（首字段为活动管理器链表头指针，实测指向 `g_MouseMgr`） | 非多态结构体 | `LIVE_PASS` |
| `0x006994E8` | `GameState` | **无虚表**（纯数据根结构） | 非多态结构体 | `LIVE_PASS` |
| `0x006994E0` | `InputManager` | **`0x0063FE10`** | `IManager` 3 槽 (`Open/Close/ProcMsg`) | `LIVE_PASS` |
| `0x00699260` | `MouseManager` | **`0x00640028`** | `IManager` 3 槽 | `LIVE_PASS` |
| `0x00699280` | `HeroWindowManager` | **`0x00643D4C`** | `IManager` 3 槽 | `LIVE_PASS` |
| `0x006993C4` | `SoundManager` | **`0x0063FE54`** | `IManager` 3 槽 | `LIVE_PASS` |
| `0x00699268` | `AdvManager` | **`0x0063A678`** | `IManager` 3 槽（`slot2 = 0x004087B0`） | `LIVE_PASS` |
| `0x006993D0` | `CombatManager` | **`0x0063D3E8`** | `IManager` 3 槽（`slot0 = 0x00462A20`） | `LIVE_PASS` |
| `0x006994FC` | `TownManager` | **`0x00643720`** | `IManager` 3 槽（`slot0 = 0x005C63C0`, `slot1 = 0x005C71B0`, `slot2 = 0x005D3240`） | `LIVE_PASS` |

> **冲突裁定记录**：此前部分静态表误将 `0x63A698`/`0x63D678`/`0x63EE18`/`0x63FD08`/`0x643DF8` 记为管理器虚表，经反汇编和 `r52` 活体内存实读证实上述地址实为 `.rdata` 常量/GUID，真实虚表以上表实机值为唯一真值。

## 2. 核心 UI 与资源多态继承树

- **`H3BaseDlg` (`0x00643CC4`, 9 槽)** → `AdvMapDlg (0x0063A5E4)` / `H3TownDlg (0x0064372C)` / `H3HeroDlg (0x0063EAE8)` / `H3ScenarioSelectDlg (0x00641CAC)` / `H3MainMenuDlg (0x0063FF50)` / `H3NewGameMenuDlg (0x0063E6D8)`。
- **`H3DlgItem` (`0x0063BA24`, 14 槽)** → `H3Dlg_AdvMapChatOrTextBox (0x0063A578, 27 槽)`（完整复用槽 0–13，扩展槽 14–26 编辑/焦点/背景保存 `Widget+0x54`）。
- **`H3Resource` 家族**：`Pcx8 (0x0063BA14)` / `Pcx16 (0x0063B9C8)` / `CSpriteFrame (0x0063D6BC)` 均以 `slot0 = ScalarDeletingDtor(ret 0x4)`、`slot1 = Deref (0x0055D0F0)` 为统一约定。
- **`H3FileWrapper` (`0x00643D20`, 11 槽)**：`Close/Open/IsOpen/Read/Write/SeekPos/SeekBeg/SeekEnd/SeekCur/Tell/GetFileSize (0x005FFD90)`。

## 3. H3HD 开发边界

- H3HD 可直接依据上述活体确认虚表地址（`*(uint32_t*)obj`）零歧义识别当前顶级管理器、当前弹窗类型与控件子类，无需依赖猜测偏移或字符串匹配。
- **待补充项**：其余 292 张非核心业务 `INFERRED` 虚表的完整槽位语义按 H3HD 需求渐进升级，当前均不阻塞核心开发。

## R8 356/356 虚表全量确权与继承族谱（已合入 `INDEX/VTABLE_REFERENCE.tsv`）

全二进制 `.text` 构造点扫描已将原有 252 张 `INFERRED` 虚表 100% 升级为 `CONFIRMED_R8`（总计 **356 / 356 全量静态确权**），并同步清零 SDK 残留 3 处 `[INFERRED]`（`0x00468990`、`0x00469A90`、`0x0055D1A0`）：

| 继承族谱 / 子系统 | 虚表数 | 典型基类与架构意义 |
|---|---:|---|
| **`H3BaseDlg`（弹窗基类族）** | 113 | 全部非主场景 UI 与模态弹窗，均挂载 `HeroWindowManager (0x006992D0)` 链表（`+0x50 head / +0x54 tail / +0x58 active / +0x5C prevActive`） |
| **`H3DlgItem`（UI 控件族）** | 53 | 基类 `0x00643C90`，含 `H3DlgText (0x00642DB0)` -> `H3DlgEdit (0x00642D40)` -> `H3ChatEdit (0x00640E94)` / `CombatChatEdit (0x00640ECC)` |
| **`CRT_STL_Runtime`** | 43 | MSVC6 运行时（`0x60A000..0x625000`），H3HD 不触碰 |
| **`Combat_System`** | 42 | 战斗管理器、障碍/特效/法术动画与 AI 对象 |
| **`AdvMap_And_AI`** | 35 | 大地图管理器、寻路与物件交互对象 |
| **`Other_GameObject` / `AdvObj_Hero_Audio`** | 34 | 城镇/战役/输入/音频与通用逻辑对象（20 + 14） |
| **`Net_Resource_LOD` / `H3Resource`** | 26 | `CDPlay (0x00640D04)`、LOD 流（14）及 `H3Resource (0x00640FFC)` 资源族（12） |
| **`UI_SubDlg_Lobby` / `RMG_MapGen` / `GameState_Engine`** | 10 | 大厅辅助（4）、RMG 生成器（4）、游戏状态流（2） |
