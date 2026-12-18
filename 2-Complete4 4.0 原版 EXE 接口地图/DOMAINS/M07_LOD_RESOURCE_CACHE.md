# M07 — LOD 资源归档、缓存树与 H3HD 资源脱钩规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 全局资源树（`g_ResourceTree`）内存布局与红黑树生命周期

- **全局实例**：`g_ResourceTree (0x0069E528)`，MSVC6 `std::_Tree` 唯一键红黑树（`_Multi (+0x08) == 0`），哨兵头指针位于 **`0x0069E52C`**（`_Head`），空叶哨兵 `_Nil` 位于 **`0x0069E5B4`**，节点计数位于 `0x0069E534`。
- **红黑树节点（`RBNode`）精确布局（经 `0x55DBC0` / `0x55EBD0` / `0x55B00A` 实证）**：
  - `+0x00 RBNode* _Left`、`+0x04 RBNode* _Parent`、`+0x08 RBNode* _Right`
  - `+0x0C char key[13]`（12 字节定长文件名 + NUL，通过 `_strcmpi (0x006191F0)` 忽略大小写比较）
  - **`+0x1C H3Resource* value`**（注意：`+0x1C` 为红黑树节点中的资源指针槽，资源对象自身的引用计数位于 **`[res+0x18]`**！）
  - `+0x20 uint8_t _Color`
- **线程锁守卫**：全部树遍历/插入/删除操作（`0x55EBD0` / `0x55DBC0` / `0x55DCF0` / `0x55E760`）均在栈上构造 CRT `_Lockit` RAII 锁（构造 `0x0060B598` / 析构 `0x0060B634`）。

### 1.1 红黑树与 LOD 核心操作接口（Complete 4.0 真实 VA 与退栈）

| 接口 | VA | 约定 / 退栈 | 精确职责与说明 | 静态 / 运行态 |
|---|---|---|---|---|
| `RBTree::Find (实例 A / B)` | `0x0055D3B0` / `0x0055E330` | `__thiscall` (`ret 0x8`) | 两处等价实例化：调 `0x0055EBD0 (_Lbound)` + `_strcmpi (0x006191F0)`，未命中写回 `_Head (0x0069E52C)` | `L5` / `LIVE_PASS` |
| `RBTree::_Lbound` | `0x0055EBD0` | `__thiscall` (`ret 0x4`) | 持 `_Lockit` 下界二分查找，返回 `RBNode*`（`eax`）；被 `Deref (0x0055D0F0)` 与 `Find` 直接调用 | `L5` / `LIVE_PASS` |
| `RBTree::lower_bound` | `0x0055E740` | `__thiscall` (`ret 0x8`) | 包装 `0x0055EBD0` 返回迭代器；被 `H3LoadedDef::Deref (0x0055D1A0)` 调用 | `L5` / `LIVE_PASS` |
| `RBTree::Insert` | `0x0055DBC0` | `__thiscall` (`ret 0x8`) | 持 `_Lockit` 查找插槽并调 `0x0055E7E0 (_Insert)` 分配/再平衡节点，返回 `pair<iter, bool>` | `L5` / `LIVE_PASS` |
| `RBTree::Erase` | `0x0055DCF0` | `__thiscall` (`ret 0x8`) | 持 `_Lockit`（SEH `0x00630C68`）摘除并再平衡节点、释放节点堆内存 | `L5` / `LIVE_PASS` |
| `H3Resource::ctor` | `0x00558720` | `__thiscall` (`ret 0x8`) | 基类虚表 `0x00640FFC`；`name != NULL` 置 `refCount (+0x18) = 0`，`name == NULL` 置 `refCount = -1` | `L5` / `LIVE_PASS` |
| `H3Resource::Deref` | `0x0055D0F0` | `__thiscall` (`ret`) | 空安全 + 有符号 `> 0` 递减 `[this+0x18]`；归零则 `0x0055EBD0` → `0x0055DCF0` → `vtable[0](1)` | `L5` / `LIVE_PASS` |
| `H3LoadedDef::Deref` | `0x0055D1A0` | `__thiscall` (`ret`) | 归零后先遍历全部 `CSpriteFrame*` 逐项调 `vtable[1] (0x0055D0F0)`，再 `0x0055E740` → `0x0055DCF0` → `vtable[0](1)` | `L5` / `LIVE_PASS` |
| `H3Lod::FindEntry` | `0x004FAA70` | `__thiscall` (`ret 0x4`) | 在单个归档的目录中查找。函数使用 `+0x118` 搜索结果、`+0x180` 目录指针，并在 `0x004FAAC1` 写 `+0x110` 当前条目、在 `0x004FAAD4` 写 `+0x114` 读取进度。跨归档优先级以外层 provider 选择为准。 | EXE 静态复核 |
| `H3Lod::LoadEntry` | `0x004FAB20` | `__thiscall` (`ret 0x8`) | 读取 LOD 条目原始字节（压缩条目经 `0x00606BE0` zlib 解压） | `L5` / `LIVE_PASS` |

## 2. 8 大缓存资源加载器完整核实表（`0x0055A800..0x0055C7B0`）

> **重要纠偏（T03 实证）**：`0x0055A800..0x0055C7B0` 区间内实际存在 **8 个** 缓存资源加载器（原文档漏列 `0x0055BDD0`）。**`0x0055BDD0` 并非 `FindLODItem`**，而是第 5 号加载器 **`H3ResourceManager::LoadTextFile`**（构造 `0x30` 字节 `H3TextFile`）；全部 8 个加载器统一采用 **`__fastcall(const char* name)`**（参数在 `ecx`，退栈 **`ret` = 0 字节**）。

| # | 加载器接口 | 真实 VA | 约定 / 退栈 | 查树入口 | 内部构建链 / 对象构造 | 堆尺寸 | 对象虚表 | `vtable[0]` (`ret 0x4`) / `vtable[1]` (`ret`) | 静态 / 运行态 |
|---|---|---|---|---|---|---|---|---|---|
| 1 | `LoadPcx8` | `0x0055A800` | `__fastcall` (`ret`) | `0x0055D3B0` | 内联松散文件/LOD 解码（SEH `0x00630954`） | `0x56C` | `0x0063BA14` | `0x0044F7D0` / `0x0055D0F0` | `L5` / `LIVE_PASS` |
| 2 | `LoadPcx16` | `0x0055AFD0` | `__fastcall` (`ret`) | `0x0055E330` | `0x0055AC40` → `0x0044E050` | `0x38` | `0x0063B9C8` | `0x0044E020` / `0x0055D0F0` | `L5` / `STATIC` |
| 3 | `LoadPalette16` | `0x0055B3E0` | `__fastcall` (`ret`) | `0x0055E330` | `0x0055B060` → `0x00522770` | `0x21C` | `0x00640368` | `0x00522670` / `0x0055D0F0` | `L5` / `STATIC` |
| 4 | `LoadFont` | `0x0055BB00` | `__fastcall` (`ret`) | `0x0055E330` | `0x0055B8D0` → `0x0055B750` → `0x004B5070` | `0x1260` | `0x0063E5F4` | `0x004B5040` / `0x0055D0F0` | `L5` / `LIVE_PASS` |
| 5 | **`LoadTextFile`** | **`0x0055BDD0`** | `__fastcall` (`ret`) | `0x0055E330` | `0x0055BB90` → `0x005BBBA0` (`type=0x2`) | **`0x30`** | **`0x00642D98`** | `0x005BBB70` / `0x0055D0F0` | `static role` / `LIVE_RET_OBSERVED` |
| 6 | `LoadTextTable` | `0x0055C0A0` | `__fastcall` (`ret`) | `0x0055E330` | `0x0055BE60` → `0x005BBE70` | `0x34` | `0x00642DA4` | `0x005BBE40` / `0x0055D0F0` | `L5` / `LIVE_RET_OBSERVED` |
| 7 | `LoadWav` | `0x0055C720` | `__fastcall` (`ret`) | `0x0055E330` | `0x0055C3C0` → `0x00566DA0` (`type=0x20`) | `0x34` | `0x006416D0` | `0x00566E30` / `0x0055D0F0` | `L5` / `LIVE_PASS` |
| 8 | `GetSprite` (`DEF`) | `0x0055C7B0` | `__fastcall` (`ret`) | `0x0055E330` | 内联逐帧构造 `CSpriteFrame` (`0x48` B, vt `0x0063D6BC`, `s0=0x0047C280`) | `0x38` | `0x0063D6B0` | `0x0047B8F0` / `0x0055D1A0` | `L5` / `LIVE_PASS` |

- **引用计数增减一致性**：全部 8 个加载器命中缓存时均执行 `mov eax, [node+0x1C]; inc [eax+0x18]`；未命中时先构造（`refCount = 0`）→ `0x0055DBC0` 入树 → `inc DWORD PTR [res+0x18]`（`refCount = 1`）。

## 3. 核心多态管理器（`IManager`）真实 VA 与退栈核实

全部 8 个带虚表全局管理器（含 M04 活体确认 7 大核心管理器 + `HiScoreManager`）均严格遵守 `__thiscall` 统一 ABI：构造 `ret`，`vtable[0] Open(int)` `ret 0x4`，`vtable[1] Close` `ret`，`vtable[2] ProcMsg(H3Msg*)` `ret 0x4`（仅 `MouseManager` 额外拥有 `vtable[3] ScalarDeletingDtor` `ret 0x4`）。

| 管理器 | 全局指针槽 | 构造 VA（退栈） | 真实虚表 VA | `vtable[0] Open`（退栈） | `vtable[1] Close`（退栈） | `vtable[2] ProcMsg`（退栈） | 额外槽 |
|---|---|---|---|---|---|---|---|
| `InputManager` | `0x006994E0` | `0x004EC460` (`ret`) | `0x0063FE10` | `0x004EC4D0` (`ret 0x4`) | `0x004EC540` (`ret`) | `0x004EC560` (`ret 0x4`) | — |
| `MouseManager` | `0x00699260` | `0x0050CB50` (`ret`) | `0x00640028` | `0x0050CBF0` (`ret 0x4`) | `0x0050CC40` (`ret`) | `0x004EC560` (`ret 0x4`) | `s3=0x0050CBC0` (`ret 0x4`) |
| `HeroWindowManager` | `0x00699280` | `0x00602170` (`ret`) | `0x00643D4C` | `0x006021B0` (`ret 0x4`) | `0x006022D0` (`ret`) | `0x00602320` (`ret 0x4`) | — |
| `SoundManager` | `0x006993C4` | `0x00599760` (`ret`) | `0x0063FE54` | `0x005997D0` (`ret 0x4`) | `0x00599A90` (`ret`) | `0x004EC560` (`ret 0x4`) | — |
| `HiScoreManager` | `0x006993CC` | `0x004E9070` (`ret`) | `0x0063EB8C` | `0x004E90A0` (`ret 0x4`) | `0x005BC690` (`ret`) | `0x004EC560` (`ret 0x4`) | — |
| `AdvManager` | `0x00699268` | `0x00406DF0` (`ret`) | `0x0063A678` | `0x00406FD0` (`ret 0x4`) | `0x004077E0` (`ret`) | `0x004087B0` (`ret 0x4`) | — |
| `CombatManager` | `0x006993D0` | `0x00462760` (`ret`) | `0x0063D3E8` | `0x00462A20` (`ret 0x4`) | `0x00463260` (`ret`) | `0x004740D0` (`ret 0x4`) | — |
| `TownManager` | `0x006994FC` | `0x005C3310` (`ret`) | `0x00643720` | `0x005C63C0` (`ret 0x4`) | `0x005C71B0` (`ret`) | `0x005D3240` (`ret 0x4`) | — |

## 4. 缓存失效规则、LOD 归档表与 H3HD 脱钩契约

- **失效条件**：无 LRU/容量淘汰；仅当最后一名持有者调 `Deref (0x0055D0F0 / 0x0055D1A0)` 使 `[res+0x18] == 0` 时从树摘除并析构。未独立穷尽传递副作用；文本、字体度量、音频及逻辑资源不得统一当作纯视觉。
- **H3HD 双层解耦方案**：
  1. **原生元数据占位层**：原生逻辑读取 `Pcx/Def/Font` 尺寸、帧数与字形宽度，H3HD 绕开 LOD 像素解码时须保留轻量化合法 `H3Resource` 元数据头（且保持 `refCount` 与 `g_ResourceTree` 登记一致）。
  2. **GPU 资产直通层**：按 `name` 键直接加载高清纹理/图集至 GPU，并挂接 `0x0055D0F0`/`0x0055D1A0` 归零分支同步释放 GPU 资源。
- **`H3Lod` 数组（`0x0069D874`，步长 `0x190` B）**：`+0x104 FILE* fp`、`+0x108 entryTable`、`+0x118 lastFoundIdx`、`+0x17C..+0x18B` 内部缓存向量；缺失回退资源名固化于 `.rdata`：`default.pcx (0x64108C)`、`default24.pcx (0x641098)`、`default.pal (0x6410B8)`、`default.fnt (0x6410D0)`、`default.wav (0x6410DC)`。
