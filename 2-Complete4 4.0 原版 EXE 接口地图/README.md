# Complete 4.0 原版 EXE 接口手册（R1–R12 全量定稿封版）

适用样本：`Heroes3.exe` · PE32/x86 · `ImageBase = 0x00400000` · 2,732,032 bytes · `/LARGEADDRESSAWARE` 未置位（原版 2 GiB VAS）。  
本册汇总 R1–R12 的历史研究。当前独立复核的范围、结果和未复现的动态证据见第九节。

## 一、单源真值（SSOT）冲突裁决表

当多个文档对同一地址、偏移或验收红线存在表述差异时，严格按以下唯一权威口径执行：

| 主题域 | 唯一权威文件（SSOT） | 说明 |
|---|---|---|
| **H3HD 接缝列表、渲染脱钩与架构红线** | [H3HD 开发指南](H3HD开发指南.md) | 15 接缝精确补丁字节、调用约定、ΔESP 与避坑清单 |
| **3X 性能剖析、VAS 控压、开关与压测门槛** | [3X 性能剖析与稳定性压测规范](3X性能剖析与稳定性压测规范.md) | 按 `[源码已实现]` / `[需补工具]` / `[待实测标定]` 三态分级 |
| **C++ 结构体偏移、虚表与热路径常量** | [C++ SDK 总头文件](sdk/H3_COMPLETE4_SDK.h) | 含全部 `static_assert` 偏移校验，已通过严格 C++17 编译验证 |
| **全局单例与静态数据表** | [全局单例与静态表](01_GLOBAL_SINGLETONS_AND_TABLES.md) | 原版 `.data` / `.rdata` 全局指针、状态位与网络全局 |
| **函数签名与动态退栈实证** | [函数接口总览](函数接口.md) + [动态退栈表](INDEX/LIVE_RET_REFERENCE.tsv) | 静态分析与实机退栈分层标注 |

## 二、按角色三层导航

### 1. 引擎 / 渲染 / 资源管线开发（首读）
- [H3HD 开发指南](H3HD开发指南.md) — 15 接缝定稿、大地图/城镇/战斗脱钩、安全退出与避坑清单
- [3X 性能剖析与稳定性压测规范](3X性能剖析与稳定性压测规范.md) — `D3D12_PERF_SUMMARY` 指标、2 GiB VAS 防线、现有开关与 5 项回归门禁
- [核心结构偏移速查](03_KEY_STRUCT_OFFSETS.md) — `HeroWindowManager`、`H3BaseDlg`、`AdvManager`、`TownManager`、`CombatManager` 关键字段
- [全局单例与静态表](01_GLOBAL_SINGLETONS_AND_TABLES.md) — 全局管理器指针、音频/光标线程句柄、网络会话与 OOM 槽位

### 2. 联机 / 网络传输层替换开发（R7 定稿）
- [网络与音视频规范（M17/M19）](DOMAINS/M17_M19_NET_AUDIO_VIDEO.md) — 原版 `CDPlay` 包装层及 COM 接缝、`DPERR_NOMESSAGES`、原生包头、收包与文件交接
- [热路径与网络常量头文件](sdk/H3_COMPLETE4_H3HD_HOTPATHS.h) — R1–R12 全部 VA、GUID、包头结构与静态断言

### 3. 全量接口查询与后续计划
- [函数接口总览](函数接口.md) — 按功能分册查询（下方列出全部 8 个分册）

## 三、C++17 SDK 头文件索引（9 个头文件）

| 头文件 | 职责范围 |
|---|---|
| [H3_COMPLETE4_SDK.h](sdk/H3_COMPLETE4_SDK.h) | 总入口聚合头文件（引入全部子头并开启偏移断言） |
| [H3_COMPLETE4_H3HD_HOTPATHS.h](sdk/H3_COMPLETE4_H3HD_HOTPATHS.h) | P0/P1 15 接缝常量、热路径 VA、R7 网络 `CDPlay` 常量与 `H3NetPacketHeader` |
| [H3_COMPLETE4_STRUCTS_V2.h](sdk/H3_COMPLETE4_STRUCTS_V2.h) | 核心管理器结构体（含已校准的 `H3C4::HeroWindowManager` `+0x50..+0x5C`） |
| [H3_COMPLETE4_UI_STRUCTS.h](sdk/H3_COMPLETE4_UI_STRUCTS.h) | `H3HeroWindowManager`、`H3BaseDlg`、`H3DlgItem` 双向链表与弹窗结构 |
| [H3_COMPLETE4_RENDER_ASSETS.h](sdk/H3_COMPLETE4_RENDER_ASSETS.h) | DEF / PCX / 字体 / 调色板与 LOD 资源缓存结构 |
| [H3_COMPLETE4_COMBAT_STRUCTS.h](sdk/H3_COMPLETE4_COMBAT_STRUCTS.h) | `CombatManager`、`CombatStack`、六角格与法术队列结构 |
| [H3_COMPLETE4_ENTITIES.h](sdk/H3_COMPLETE4_ENTITIES.h) | 英雄、城镇、宝物、玩家与大地图核心实体结构 |
| [H3_COMPLETE4_TABLES.h](sdk/H3_COMPLETE4_TABLES.h) | 生物/法术/宝物/建筑/地形等只读静态配置表结构 |
| [H3_COMPLETE4_STREAM_STRUCTS.h](sdk/H3_COMPLETE4_STREAM_STRUCTS.h) | `.h3m` 地图流、存档序列化与 LOD 二进制流结构 |

## 四、函数接口分册（8 册）

| 分册 | 覆盖域 |
|---|---|
| [01_RUNTIME.md](FUNCTIONS/01_RUNTIME.md) | 启动、主循环、消息泵、输入、内存分配与运行时基础 |
| [02_RESOURCE.md](FUNCTIONS/02_RESOURCE.md) | LOD 归档、DEF/PCX 解码、红黑树缓存与字体光栅化 |
| [03_ADVENTURE.md](FUNCTIONS/03_ADVENTURE.md) | 大地图视口、小地图（`0x00412C40`）、移动与地图物件 |
| [04_COMBAT.md](FUNCTIONS/04_COMBAT.md) | 战斗主循环、动画、施法、弹道与攻城结算 |
| [05_GAMESTATE.md](FUNCTIONS/05_GAMESTATE.md) | 城镇管理、回合推进、线程静默与核心游戏状态 |
| [06_UI.md](FUNCTIONS/06_UI.md) | `HeroWindowManager`、`H3BaseDlg`、弹窗与控件分派 |
| [07_RMG_AI.md](FUNCTIONS/07_RMG_AI.md) | 随机地图生成（RMG）与大地图/战斗 AI 评估 |
| [08_IO_MEDIA_NET.md](FUNCTIONS/08_IO_MEDIA_NET.md) | 文件 I/O、Miles 音频、Smacker/Bink 视频与 DirectPlay 联机 |

## 五、系统专题（M01–M23）

| 专题 | 模块 | 专题 | 模块 |
|---|---|---|---|
| [启动与版本身份](DOMAINS/M01_M02_STARTUP_IDENTITY.md) | M01/M02 | [内存与所有权](DOMAINS/M03_MEMORY_OWNERSHIP.md) | M03 |
| [虚表与分派](DOMAINS/M04_VTABLE_DISPATCH.md) | M04 | [输入事件](DOMAINS/M05_INPUT_EVENT_QUEUE.md) | M05 |
| [窗口与控件](DOMAINS/M06_NATIVE_UI_WIDGETS.md) | M06 | [LOD与资源](DOMAINS/M07_LOD_RESOURCE_CACHE.md) | M07 |
| [DirectDraw、脏区与节拍](DOMAINS/M08_M09_DDRAW_DIRTYRECT_RENDER.md) | M08/M09 | [DEF与字体](DOMAINS/M10_M11_DEF_ANIM_FONT_RASTER.md) | M10/M11 |
| [冒险地图与规则提交](DOMAINS/M12_M15_ADVMAP_RENDER_MOVEMENT.md) | M12/M15 | [战斗、动画与RNG](DOMAINS/M13_M16_COMBAT_RENDER_RNG.md) | M13/M16 |
| [核心状态与线程静默](DOMAINS/M14_M20_CORE_DATA_SYNC_QUIESCENCE.md) | M14/M20 | [网络与音视频（R7 定稿）](DOMAINS/M17_M19_NET_AUDIO_VIDEO.md) | M17/M19 |
| [存档与地图格式](DOMAINS/M18_SAVE_LOAD_H3M.md) | M18 | [文件系统与异常](DOMAINS/M21_OS_FS_EXCEPTION.md) | M21 |
| [全局验收](DOMAINS/M22_GLOBAL_CONSOLIDATION_AND_ACCEPTANCE.md) | M22 | [跨版本身份](DOMAINS/M23_CROSS_VERSION_IDENTITY.md) | M23 |

## 六、游戏规则详解（历史 L4 静态结论，P2 按需查阅）

- [军队与玩家](RULES/军队与玩家.md) · [地图存档与序列化](RULES/地图存档与序列化.md) · [城镇与建筑](RULES/城镇与建筑.md) · [基础接口与数据表](RULES/基础接口与数据表.md) · [战斗与法术](RULES/战斗与法术.md) · [英雄与技能](RULES/英雄与技能.md)

## 七、机器索引

| 文件 | 当前规模与证据状态 |
|---|---|
| [全量函数](INDEX/REVIEWED_FUNCTION_INDEX.tsv) | 11,526 地址/标签（非全部可调用 API） |
| [动态退栈](INDEX/LIVE_RET_REFERENCE.tsv) | **233** 个不同地址（R1 187 + R2 新增 46，含 `0x00525E80` 复核）；R2 项均已做 EXE 直接调用点与退栈独立复核 |
| [候选重点接口](INDEX/H3HD_SHORTLIST_149.tsv) | **148 / 149** 正常路径动态覆盖（R1 102 + R2 报告 46）+ **1** 项 `EH_UNWIND_ONLY`（`0x00474680`） |
| [虚表](INDEX/VTABLE_REFERENCE.tsv) | **356 张、2,999 个已索引槽**已与母本逐字比对。类名、继承、完整表长和活体 receiver 各按各自证据核对。 |
| [全局归属](INDEX/GLOBAL_VA_OWNERSHIP.tsv) | 全局地址分类 |
| [H3HD消费](INDEX/H3HD_REFACTORING_CONSUMPTION.tsv) | 6,205 条 |

## 八、证据分级与目录边界

1. **EXE 独立复核（高可信）**：直接来自 `Heroes3.exe` 静态二进制校验（调用点 `E8`/`E9`、退栈 `ret N`、虚表写入、GUID/字符串、跳转目标、`.data` 指针与补丁原字节）。
2. **小窗口配对实机记录（R3–R12）**：资料保留原试验口径。当前交付目录未提供其中引用的 `tmp/` 原日志，复核采用静态证据。动态退栈索引记录历史采样，当前活体重验独立执行。
3. **分离验收**：动态退栈、完整 ABI、业务闭环、替代等价与性能分开验收；未证明安全边界的入口不得整体跳过。
4. **目录边界**：本目录只保留面向开发的最终参考与当前索引，不放过程日志、轮次报告、原始反汇编或临时脚本；逆向工作区位于同级 `tmp/`。

## 九、以原版母本独立复核

首验 M17，随后遍历 M01–M23 的 16 份专题、8 份函数分册和 6 份历史规则笔记。固定样本为 `01-Binary-Inventory/Complete4-target/Heroes3.exe`，SHA-256 `aac39e8cf7ff46fb009057bd53716f4be46a88a49b857165b8d19e04df9d3d7d`。证据由 ReverseResearch、其自带的 radare2 6.2.2、独立反汇编及 PE 字节交叉取得。

| 覆盖面 | 结果及消费范围 |
|---|---|
| 网络 M17 | 核对原版包装对象、COM GUID 与 IAT、收包/重试、HRESULT、构包/压缩、聊天/大厅、回合文件和退场。纠正 15 槽替代、包头偏移、回合计时对象和会话退出顺序。现行 H3 侧定向离线 CTest 七项通过，待补双端实机。见 [M17 主表](DOMAINS/M17_M19_NET_AUDIO_VIDEO.md) 和 H3 主仓 `docs/08D`。 |
| M01–M09 | 12 个启动全局写入、原版分配器与命名资源引用、356 张表的 2,999 个槽值、WndProc 注册、输入环及光标/DDraw 接缝均有母本证据。纠正 WinMgr 全局与消息泵重入标志。 |
| M10–M16 | 复核字体 LF 分支、英雄移动的原版轮询/等待、战斗绘制参数和城镇精灵 receiver。按 `type - 2` 重算 214 项物件跳表，得到 94 个不同落点，修正 22 个文档示例。 |
| M18–M23 | 复核文件及状态流入口、H3GzFile/文件包装虚表、IFC20 与 Bink 归属、原版退场调用次序和 15 组身份锚点。两份补充样本在相同 4.0 文件偏移均 0/15 匹配。 |
| 机器索引与退栈 | 11,526 个函数索引 VA 均落在原版可执行节。76 个提供具体位置的 `EXE_LAST_RET` 均匹配指令，56 处冲突的当前退栈字段已同步修正。对 1,440 个函数分册地址做 CFG 与退场检查，233 项历史动态退栈和 149 项重点记录均核对了当前静态路径。导入跳板、无正常返回函数和缺少退栈声明的条目保留各自证据类型。 |

以上覆盖地址、查表、退栈及已经追到原版调用和消费者的行为。11,526 条标签中的推断语义、全量虚表类归属与当前候选的运行等价仍分别标证据。局部锚点命中只授权在受控基线定位。生产更改还须核对活体对象、生命周期、原生状态副作用和 failure semantics。
