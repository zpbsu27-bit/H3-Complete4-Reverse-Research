# M18 — 存读档、.h3m 地图解析与压缩流规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 序列化流与压缩包装

- **存读档入口**：`0x004BEB60..0x004BF193` 围绕 `g_GameState (0x006994E8)` 通过流对象虚表 `vtable[1]`（`Read`）/`vtable[2]`（`Write`）顺序序列化地图头、玩家、英雄、城镇、物件与事件状态；调用 `GameState::SaveToStream (0x004BE3F0)`、`H3GzFile::ctor/close (0x004D6C50/0x004D6D60)` 完成核心状态读写。
- **Zlib 压缩/解压核心**：`0x00606BE0`（被 `H3Lod::LoadEntry 0x004FAB20` 及 `.h3m`/`.gm1` 读档共用），内部封装 `0x00605DD0` / `0x00605DF0` / `0x00605C70`（`inflateInit` / `inflate` / `inflateEnd`）。

## 2. H3HD 缓存失效与开发边界

- **不可替代**：存读档与 `.h3m` 解析属于 100% 规则权威与持久化兼容层，H3HD **严禁修改存档格式或字段序列化顺序**（保证与原版 `.gm1`/`.cgm` 存档 100% 互通）。
- **必须挂钩的全局失效点**：读档或加载新地图完成时，`GameState (0x006994E8)`、`H3Map ([AdvMgr+0x5C])`、`Hero`、`Town` 内容将被整体覆写；H3HD 必须在 `0x004BC750` / `0x004BE260` / `AdvManager::Open` 完成后**清空全部地图分块/迷雾/实体 GPU 缓存**，避免残留上一局画面。

## 3. 精确读档入口与 `H3GzFile` 虚表

- **`GameState::LoadGameFromFile (0x004BC750)`**：先 `_chdir (0x006194D0)` 切换目录，安装 MSVC C++ EH 帧（`fs:[0] -> 0x62B8C6`），构造 `H3GzFile (0x004D6C50, vtable 0x0063E74C)` 包装 zlib `0x00606220`，经唯一内部流入口 `GameState::LoadFromStream (0x004BE260)`（唯一调用方 `0x004BC94C`）反序列化全盘状态后 `0x004D6D60 -> 0x00606AC0` 关闭流。
- **`H3GzFile` (`vt=0x0063E74C`)**：`slot0 0x4D6CD0 (dtor)`、`slot1 0x4D6D80 (Read -> 0x6066F0)`、`slot2 0x4D6DA0 (Write -> 0x606930)`。
- **H3HD 全量缓存失效点**：挂钩 `0x004BC750`（读档）与 `0x004BE260` 返回点，立即清空上一局全部 GPU 地图/迷雾/实体缓存。

## 4. `.h3m` 格位流读取验证

- `H3Map::LoadH3M_Stream (0x004FE220, ret 0x0C)` 直接按 `H3Map+0xD4 (mapSize)` 迭代写入 `H3Map+0xD0` 格位数组，步长 `0x26`（`add esi, 0x26 @ 0x004FE455`），与运行态 `H3MapItem (0x26 B)` 100% 吻合。

## 5. 读档 / 存档 / 联机差量同步与回放状态恢复边界

- **全库静态调用方图谱**：
  - `GameState::LoadGameFromFile (0x004BC750)`：仅 3 处直接调用方——`0x004BCE51`（局内读档）、`0x00577932`（主菜单读档）、`0x005832AD`（战役/联机读档）。
  - `GameState::SaveGameToFile (0x004BEEA0, ret 0x14, LIVE_PASS)`：7 处直接调用方——`0x00418301` / `0x0041A186`（冒险地图手动/快速存档）、`0x004C710E` / `0x004C7270`（回合自动存档）、`0x004CB0A9` / `0x004CB283`（联机差量发送 `0x004CAFD0`）、`0x00589BE1`（战役切关存档）；内部唯一流写入口为 `GameState::SaveToStream (0x004BE3F0)`（唯一调用方 `0x004BF0D8`）。
- **联机差量同步路径（`0x004CAFD0` 发送 / `0x004CC496` 接收，`STATIC_ONLY`）**：
  - `0x004CAFD0` 共 4 处调用方：`0x004C7658`（回合交接，`arg3 = 1` 启用差量）、`0x004F4E39`（远端同步，`arg3 = 1` 启用差量）、`0x0058C540` 与 `0x0058C825`（开局全量发送，`arg3 = 0` 跳过差量）。
  - 启用差量时通过 `H3FileWrapper (0x00643D20)` 读取 `data\orig.dat (0x677FB0)` 与当前临时存档，经 `0x00491030` 生成二进制差量；接收端 `0x004CC496` 将收包写入 `data\diff.dat (0x677FA0)` → 经 `H3GzFile` 解压 → 读 `data\orig.dat` → 经 `0x00490F60` 还原完整存档（任一 I/O 失败直接弹错 `0x4F3A60` 并调 `App::Shutdown 0x4F3690` 强退）。
- **读档 vs 回合回放（Turn Replay）状态恢复边界**：
  - **全量读档（`0x004BC750` / `0x004BE260`）**：原地覆写 `g_GameState` 全部实体、地图格位与迷雾位掩码，但全局管理器单例指针（`AdvMgr 0x699268`、`WinMgr 0x699280`、`SoundMgr 0x6993C4`）不重新分配；H3HD 必须执行全量 GPU 地形/迷雾/实体/小地图缓存失效。
  - **对手/AI 回合回放（AdvMap Turn Replay）**：不经过 `0x004BC750`/`0x004BE260`，而是直接复用 `AdvMgr::MoveHeroStep (0x00480380)` 与 `AdvMgr::DrawWorld (0x0040F3F0)` 步进已变更的 `GameState`；H3HD 仅需增量更新可见实体与局部脏区，严禁误触发全量读档缓存重建。

## 6. 静态与动态缺口区分登记（M18）

| 条目 | VA | 当前状态 | 缺口说明 |
|---|---|---|---|
| `GameState::SaveGameToFile` | `0x004BEEA0` | `LIVE_PASS` | 实机验证 `ret 0x14` |
| `Zlib::UncompressWrapper` | `0x00606BE0` | `LIVE_PASS` | 实机验证 `ret 0x08` |
| `GameState::LoadGameFromFile` / `LoadFromStream` | `0x004BC750` / `0x004BE260` | `STATIC_ONLY` | 静态调用图、EH 帧与缓存失效边界闭环；待独立动态退栈验证 |
| `H3Map::LoadH3M_Stream` | `0x004FE220` | `STATIC_ONLY` | 静态确认 `ret 0x0C` 与 `0x26 B` 步长；待独立动态退栈验证 |
| 联机差量同步 (`data\orig.dat` / `data\diff.dat`) | `0x004CAFD0` / `0x004CC496` | `STATIC_ONLY` | 仅联机模式触发；996B 分块逐字段偏移明细 `[UNVERIFIED_DETAIL]`（不阻塞单机 H3HD 开发） |

## R12 LOD 优先级、RMG、存档互通与 AI 只读边界

- **LOD 四归档固定挂载序（`0x00559110`）**：`1. h3bitmap.lod (0x682EF8)` -> `2. h3sprite.lod (0x682EE8)` -> `3. h3ab_bmp.lod (0x682ED8)` -> `4. h3ab_spr.lod (0x682EC8)`；主检索入口 `0x0055A250`（归档表 `0x0069D874`）。H3HD 高清纹理须采用**侧挂渲染目录**，严禁破坏原版 `.lod` 内的 `.txt`/`.msk` 规则表。
- **`.h3m` 加载与 RMG**：地图主加载 `0x004FC000`（子例程 `0x00507E20`）解码后直接填充 `g_Game (0x006994E8)` 的 `H3MapItem` 数组供 H3HD 只读渲染；RMG 模板加载 `0x00537FF0 (rmg.txt)`、主生成 `0x00549CB0`（4 张核心虚表 `0x00640E58..0x00640E7C`），空闲让出补丁对 RMG CPU 耗时 0% 拖慢。
- **存档 100% 原版互通红线**：静态链接 **zlib 1.1.3**，存档签名 `H3SVG (0x00677D38)`、版本 `0x2A`；写存档 **`0x004BE3F0`**、读存档 **`0x004BC0E0`**。H3HD 配置与视角偏好须独立存放（`h3hd.ini`/sidecar），严禁污染 `g_Game` 序列化区间。
- **AI 只读边界（严禁改动数值逻辑）**：大地图寻路评估 `0x004B1530`、战斗回合决策 `0x00424120`、战斗法术评估 `0x00436300 (ret 0x0C)`。
