# 全局单例、静态表与常量参考

本文件把全局对象注册表、管理器虚表和主要静态数据表集中编排。全局对象名称以 GLOBAL_SINGLETONS.tsv 为准；静态表名称以原始访问证据和 phase1 冲突裁定为准。

## 1. 全局单例

下列全局地址是指针槽，需先解引用。七个管理器的实际对象vptr已由实机结果确认；ExecutiveManager和GameState不应按vtable对象读取。

| 对象 | 全局地址 | 尺寸 | 构造入口 | 虚表 | 职责 | 状态 |
|---|---:|---:|---:|---:|---|---|
| ExecutiveManager | 0x00699500 | 0x10 | 0x004B0900 | — | 管理器注册链表与全局生命周期根对象。 | CONFIRMED |
| InputManager | 0x006994E0 | 0x960 | 0x004EC460 | 0x0063FE10 | 键盘/鼠标输入事件队列；对象内含 64 槽环形缓冲区。 | CONFIRMED |
| MouseManager | 0x00699260 | 0x90 | 0x0050CB50 | 0x00640028 | 鼠标状态、光标资源和同步对象管理器。 | CONFIRMED |
| HeroWindowManager | 0x00699280 | 0x60 | 0x00602170 | 0x00643D4C | 窗口链表与 800×600 Bitmap16 屏幕缓冲区管理器。 | CONFIRMED |
| SoundManager | 0x006993C4 | 0xD8 | 0x00599760 | 0x0063FE54 | Miles/AIL 音频驱动、播放服务和音频线程同步。 | CONFIRMED |
| HiScoreManager | 0x006993CC | 0x8D4 | 0x004E9070 | 0x0063EB8C | 高分文件与高分数据管理器。 | CONFIRMED |
| GameState | 0x006994E8 | 0x4E7D0 | 0x004CDF20 | — | 游戏世界状态：玩家、英雄、城镇、日期及全局游戏数据。 | CONFIRMED |
| AdvManager | 0x00699268 | 0x3B8 | 0x00406DF0 | 0x0063A678 | 冒险地图状态、地图界面和冒险地图对象管理。 | CONFIRMED |
| CombatManager | 0x006993D0 | 0x140EC | 0x00462760 | 0x0063D3E8 | 战斗管理器：战场格、双方部队、回合和攻城状态。 | CONFIRMED |
| TownManager | 0x006994FC | 0x1D8 | 0x005C3310 | 0x00643720 | 城镇界面、建筑、招募和城镇管理。 | CONFIRMED |
| Pathfinder | 0x00699284 | 0x70 | 0x004B1370 | — | 冒险地图路径搜索对象。 | CONFIRMED |
| AITurnControllerToken | 0x0069928C | 0x01 | 0x00524360 | — | 1 字节 token；构造返回ECX，AITurnControllerToken为语义候选，具体调度归属仍需复核。 | INFERRED (名称) |

## 2. 管理器虚表

| 管理器 | 虚表地址 | 已登记槽数 | 已登记入口 |
|---|---:|---:|---|
| inputManager | 0x0063FE10 | 3 | 0x004EC4D0 / 0x004EC540 / 0x004EC560 |
| mouseManager | 0x00640028 | 4 | 0x0050CBF0 / 0x0050CC40 / 0x004EC560 / 0x0050CBC0 |
| HeroWindowManager | 0x00643D4C | 3 | 0x006021B0 / 0x006022D0 / 0x00602320 |
| SoundManager | 0x0063FE54 | 3 | 0x005997D0 / 0x00599A90 / 0x004EC560 |
| HiScoreManager | 0x0063EB8C | 3 | 0x004E90A0 / 0x005BC690 / 0x004EC560 |
| AdvManager | 0x0063A678 | 3 | 0x00406FD0 / 0x004077E0 / 0x004087B0 |
| CombatManager | 0x0063D3E8 | 3 | 0x00462A20 / 0x00463260 / 0x004740D0 |
| TownManager | 0x00643720 | 3 | 0x005C63C0 / 0x005C71B0 / 0x005D3240 |

MouseManager 的虚表 0x00640028 为4槽，slot3为deleting destructor 0x0050CBC0。

## 3. 主要游戏数据表

| 表名 | 指针/引用地址 | 数据基址 | 步长 | 数量 | 对应数据文件 |
|---|---:|---:|---:|---:|---|
| H3CreatureInfo | 0x006747B0 | 0x006703B8 | 0x74 | 145 | CRTRAITS.TXT |
| H3SpellInfo | 0x00687F58 | 0x00685450 | 0x88 | 81 | SPTRAITS.TXT |
| H3ArtifactInfo | 0x00660B68 | 0x006939F8 | 0x20 | 144 | ARTRAITS.TXT |
| H3ComboArtInfo | 0x00660B6C | 0x006938D8 | 0x18 | 12 | — |
| H3HeroInfo | 0x0067DCE8 | 0x00679DD0 | 0x5C | 156 | HOTRAITS.TXT |
| H3HeroClassInfo | 0x0067DCEC | 0x0067D868 | 0x40 | 18 | HCTRAITS.TXT |
| H3HeroSpecialty | 0x00679C80 | 0x00678420 | 0x28 | 156 | HEROSPEC.TXT |
| H3SecSkillInfo | 0x0067DCF0 | 0x00698CF0 | 0x10 | 28 | SSTRAITS.TXT |

## 4. 战斗、法术与引擎查找表

| 名称 | VA | 类型/范围 | 用途或已知值 | 状态 |
|---|---:|---|---|---|
| g_CombatObstacleTable | 0x0063B850 | struct{int32_t,int32_t}[] | 战斗障碍物定义/参数查找表；记录布局和具体索引需结合访问点复核。 | INFERRED |
| g_HexDirOffsetsA | 0x0063BCE8 | uint8_t[11] | 战场六角格方向偏移表 A；与 0x0063BCF4 配对使用。 | CONFIRMED |
| g_HexDirOffsetsB | 0x0063BCF4 | uint8_t[11] | 战场六角格方向偏移表 B；与 0x0063BCE8 配对使用。 | CONFIRMED |
| g_SiegeWallHexIndexTables | 0x0063BD00 | uint8_t[11] x 2 (second at +0x0B) | Two adjacent 11-byte siege-wall/hex index arrays; the second begins at +0x0B. Do not model as a single uint8_t[18]. | CONFIRMED |
| g_CombatTerrainTable | 0x0063BD18 | int32_t[9] | 战斗地形/布局相关的 9 项整型查找表；具体索引语义仍需结合调用点。 | INFERRED |
| g_SiegeWallPartTable | 0x0063BE60 | SiegeWallPart[8] (stride 0x0C) | Eight siege-wall part records; type is source-reported INFERRED, not a fully confirmed public struct. | INFERRED |
| CombatBottomBar::vtable | 0x0063D410 | void*[4+] | R2 确认为 CombatBottomBar（构造 0x0046B610，CombatLogBar/CombatTacticsBar 基类）；槽位以 EXE 实测为准。 | CONFIRMED |
| g_ArcheryBonusBySkill | 0x0063E9E8 | float[4] | 四级箭术加成表：0、0.10、0.25、0.50。 | CONFIRMED |
| g_OffenseBonusBySkill | 0x0063E9F8 | float[4] | 四级进攻术加成表：0、0.10、0.20、0.30。 | CONFIRMED |
| g_ArmorerBonusBySkill | 0x0063EA08 | float[4] | 四级防御术减伤表：0、0.05、0.10、0.15。 | CONFIRMED |
| g_ResistanceBonusBySkill | 0x0063EA48 | float[4] | 四级抗魔术概率表：0、0.05、0.10、0.20。 | CONFIRMED |
| g_SorceryBonusBySkill | 0x0063EA78 | float[4] | 四级法术增益表：0、0.05、0.10、0.15。 | CONFIRMED |
| g_CombatAuxLookupA | 0x0063EAA8 | int32_t[7] | 7 项整型辅助查找表；用途尚未完整确认。 | INFERRED |
| g_CombatAuxLookupB | 0x0063EAC4 | int32_t[7] | 7 项整型辅助查找表；用途尚未完整确认。 | INFERRED |
| g_OrbSpellDamageMultiplier | 0x0063EB30 | float | 宝珠相关法术伤害倍率，1.5。 | CONFIRMED |
| g_SpellAnimEntryTable | 0x00641E08 | SpellAnimEntry[] (stride 0x0C) | Spell animation entry table; each entry advances by 0x0C. | CONFIRMED |
| g_ConstIntTable_00643698 | 0x00643698 | int32_t[9] | Nine-entry integer constant table. Table shape is confirmed; semantic label remains intentionally generic. | CONFIRMED |
| g_ArtifactInfoTablePtr | 0x00660B68 | ArtifactInfo* | 静态神器数据表指针。 | CONFIRMED |
| g_ComboArtifactInfoTablePtr | 0x00660B6C | ComboArtifactInfo* | 组合神器数据表指针；不是副技能表。 | CONFIRMED |
| g_CreatureInfoTable | 0x006747B0 | CreatureInfo[145] (stride 0x74) | 145 creature records, each 0x74 bytes. | CONFIRMED |
| g_HeroSpecialtyTablePtr | 0x00679C80 | HeroSpecialty* | 英雄特长数据表指针；不是建筑成本表。 | CONFIRMED |
| g_SpellInfoTablePtr | 0x00687F58 | SpellEntry* | 静态法术数据表指针。 | CONFIRMED |

## 5. Phase 1 静态表纠错

- 0x0063BD00 是两组相邻的 11 字节数组，第二组起点 +0x0B；不能再标为单一 uint8_t[18]。
- 0x0063BE60 的类型为 SiegeWallPart[8]、stride 0x0C，来源状态 INFERRED。
- 0x0063D410 是 void*[4+] 代码指针表，不是已确认的 CombatControlBar vtable。
- 0x00641E08 是 SpellAnimEntry[]、stride 0x0C。
- 0x00643698 只定型为 int32_t[9]，用途保持通用名称。
- 0x006747B0 是 CreatureInfo[145]、stride 0x74。

## 6. 常量与数值表

| 名称 | VA | 格式 | 值 |
|---|---:|---|---|
| kResistanceSurcoatBonus | 0x0063B8D0 | f32 | 0.10f |
| kResistanceBootsBonus | 0x0063EB28 | f32 | 0.15f |
| kTownCommonBuildingCosts | 0x006A80F8 | int32[7] | — |
| kTownSpecialBuildingCosts | 0x006A82DC | int32[7] | — |
| kTownDwellingBuildingCosts | 0x006A9818 | int32[7] | — |
| kTownBuildingPrerequisites | 0x00697798 | uint64 | — |

## 6.1 关键运行时控制与渲染全局槽（EXE 独立复核）

| 名称 | VA | 类型 | 用途与注意点 | 状态 |
|---|---:|---|---|---|
| gbAppActive | 0x006783D0 | int32 / bool | `WndProc (0x4F7C00)` 响应 `WM_ACTIVATEAPP` 写入；失焦为 0 | CONFIRMED |
| gbMultiplayer | 0x0069954C | int32 / bool | 联机标志（275 处引用）；**不是** `TownManager`（后者为 `0x006994FC`） | CONFIRMED |
| g_InDlgRedrawGuard | 0x00699578 | uint32 | `H3BaseDlg::Redraw (0x5FF020)` 重入标志；临时置 1 可做零补丁纯视觉重绘 | CONFIRMED |
| g_FullScreen | 0x006987B8 | uint32 / bool | 全屏标志；启动前（`CREATE_SUSPENDED`）置 0 配合 `0x50B370`/`0x6014A9` 补丁实现小窗口零闪烁启动 | CONFIRMED |
| g_lpDD / Primary / Back | 0x006AACB8 / BC / C0 | IDirectDraw* / Surface* | `0x6AACB8=g_lpDD`、`0x6AACBC=g_PrimarySurf`、`0x6AACC0=g_BackSurf`；`0x6AACC4/C8/CC` 为光标表面 1/2/3、`0x6AACD0=g_Clipper`（EXE 实证） | CONFIRMED |
| _pnhHeap | 0x006AB800 | _PNH 回调指针 | MSVC6 `operator new` OOM 回调槽（仅拦截原版 EXE CRT 堆；严禁用于 D3D12 资源同步驱逐，仅可作诊断计数） | CONFIRMED |
| g_AsyncCursorThread / Event | 0x0069FDCC / D0 | HANDLE | 异步光标线程 `0x577740`（每 41ms 调 `0x50D680->0x50CD90`，非地图扫描线程）；退出前须先调 `0x577810` | CONFIRMED |
| g_AsyncCursorQuitFlag | 0x00699608 | uint8_t | `0x577740` 退出标志；置 1 后调 `0x577810` 可 100% 静默线程 | CONFIRMED |
| g_MouseDrawGuard | 0x0069CA22 | uint8_t | `MouseMgr::DrawCursor (0x50CD90)` 重入守卫字节 | CONFIRMED |
| g_PaletteAnimTick / NetPumpTick | 0x006989B4 / AC | uint32_t | `0x4ED490` 调色板动画节拍（110/200ms）与网络收包泵节拍（60ms） | CONFIRMED |
| g_NetQueue / g_NetSession | 0x0069D630 / 0x0069D808 | struct / ptr | DirectPlay 全局收包队列与 `CDPlay*`（大小 `0xF4`，vtable `0x00640D04`，`+0x2C` 为 `IDirectPlay4A*`，`+0x40` 为 `lastHR`） | CONFIRMED |
| g_LocalDpid / gbIsHost | 0x0069D608 / 0x0069D804 | uint32 / int32 | 本地玩家 `DPID` 与房主标志（`1`=房主，`0`=客户端） | CONFIRMED |
| g_NetReentryLock / g_LastKeepaliveTick | 0x0069958C / 0x0069D818 | uint32 / uint32 | `ProcessNetworkQueue (0x4F2CE0)` 重入锁与 10 分钟周期心跳（`0x927C0`, `msgId=0x42F`）时间戳 | CONFIRMED |

## 7. 使用边界

- 静态表地址、类型、步长、用途是不同层次的结论；某一层确认不代表其余层自动确认。
- 表项类型冲突、用途未知或跨轮次不一致的条目保持 OPEN/INFERRED。
- 具体访问范围和索引条件应回到对应函数的反汇编与 xref。
- 早期机器索引的全局对象名称曾发生错位；现已按 GLOBAL_SINGLETONS.tsv 重新映射，原始文件保留在 H3_INTERFACE_INDEX.pre-reconcile.json。
