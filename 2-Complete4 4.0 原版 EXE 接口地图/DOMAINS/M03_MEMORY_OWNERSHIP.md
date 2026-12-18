# M03 — 内存分配器、对象所有权与生命周期规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

**补充裁定**：正常分配及资源释放已映射；OOM实际回调、重复键和异常Owner仍未动态覆盖。第8个加载器0x55BDD0见M07。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 全局分配器、OOM 契约与 SoD 3.2 → Complete 4.0 漂移裁定

| 接口 | Complete 4.0 真实 VA | 约定 / 退栈 | 行为与副作用 | SoD 3.2 旧 VA（严禁误用） | 静态 / 运行态 |
|---|---|---|---|---|---|
| `CRT::operator_new` | **`0x00616ED2`** | `__cdecl` (`ret`) | 调 `0x0061A417 (_nh_malloc, nhFlag=1)`；`_pnhHeap`（`0x006AB800`）全 `.text` 仅读不写且 `.bss = 0`，OOM 直接返回 `NULL`（不抛 `std::bad_alloc`） | `0x00617492`（C4 中为指令中间字节） | `L5 STATIC` / `LIVE_PASS` |
| `CRT::_nh_malloc` | **`0x0061A417`** | `__cdecl` (`ret`) | 失败且 `nhFlag != 0` 时调 `_callnewh (0x00620F3F)`；返回 0 则直接返 `NULL` | `0x0061A9D5`（C4 中为 `memcpy` 内部） | `L5 STATIC` / `LIVE_PASS` |
| `CRT::operator_delete` | **`0x0060AB30`** | `__cdecl` (`ret`) | 转发 `CRT::free (0x006195E0)` 释放原版 CRT 堆内存。**严禁跨 CRT 堆混用释放** | `0x0060B0F0`（C4 中为函数中段） | `L5 STATIC` / `LIVE_PASS` |
| `H3String::AllocBuffer` | **`0x00404BD0`** | `__thiscall` (`ret 0x4`) | 借 SEH `0x00627440` 异常回退后调 `0x00616ED2`；引用计数字节在 `ptr - 1`（`0x00`/`0xFF` 直接调 `0x0060AB30`，否则递减）；后续 `0x00404C6A`/`0x00404CB0` 无空指针检查 | — | `L5 STATIC` / `NOT_LIVE` |
| *（非函数入口）* | `0x00559560` | — | **Complete 4.0 中非函数入口**（位于字符串拷贝 switch 块中段），切勿按 SoD 3.2 析构入口引用 | `0x00559560` | `L5 STATIC` |

## 2. 缓存资源完整生命周期（Create → Ref → Cache → Deref → Erase → Delete）

所有缓存资源继承 `H3Resource`（基类构造 `0x00558720`, `__thiscall`, `ret 0x8`, 虚表 `0x00640FFC`），共用 0x1C 字节头部：`+0x00 vtable*`、`+0x04 char name[12]`、`+0x10 char nul`、`+0x14 uint32_t type`、`+0x18 int32_t refCount`。

1. **命名资源 vs 匿名资源的所有权分水岭（`0x00558720`）**：
   - **`name != NULL`（缓存树托管对象）**：`H3Resource::ctor (0x00558720)` 拷贝 12 字节名并置 `refCount (+0x18) = 0`，随后由 8 大加载器（`0x0055A800` / `0x0055AFD0` / `0x0055B3E0` / `0x0055BB00` / `0x0055BDD0` / `0x0055C0A0` / `0x0055C720` / `0x0055C7B0`，详见 M07）插入 `g_ResourceTree (0x0069E528)` 后执行 `inc DWORD PTR [esi+0x18]`（`refCount = 1`）。命中缓存时，从 `RBNode+0x1C` 取出 `H3Resource*` 并递增 `[res+0x18]`。
   - **`name == NULL`（匿名/临时 Scratch 对象，如 `WinMgr+0x40`、`H3BaseDlg+0x44`）**：`0x00558759` 置 `name[0] = '\0'`、`type = 0`、**`refCount (+0x18) = 0xFFFFFFFF (-1)`**。因 `Deref (0x0055D0F0)` 使用有符号判断 `test eax, eax; jle skip`，对匿名对象调 `Deref` 不会递减也不会触发树摘除与释放；匿名对象**必须**由持有者直接调 `vtable[0](1)`（`ScalarDeletingDtor`）销毁。
2. **释放与销毁链**：
   - `H3Resource::Deref (0x0055D0F0, vtable[1], __thiscall, ret)`：自带 `this == NULL` 保护；若 `[this+0x18] > 0` 则减 1；归零后调 `_Lbound (0x0055EBD0, ret 0x4)` + `_strcmpi (0x006191F0)` 查树 → 调 `RBTree::Erase (0x0055DCF0, ret 0x8)` 摘除节点 → 调 **`vtable[0](1)`** 析构并经 `0x0060AB30` 释放。
   - `H3LoadedDef::Deref (0x0055D1A0, vtable[1], __thiscall, ret)`：自带 `this == NULL` 保护；`refCount` 归零后先调 `0x0047C1D0(type)` 遍历全部有效分组 `[this+0x1C][g]`，对每个非空 `CSpriteFrame*` 调其 `vtable[1]`（即 `0x0055D0F0`），随后再做一次 `refCount` 归零复检 → 调 `0x0055E740 (lower_bound, ret 0x8)` → `0x0055DCF0` 摘除 → 调 `vtable[0](1)` (`0x0047B8F0`) 释放。
3. **`GetSprite (0x0055C7B0)` 双重所有权与异常边界**：
   - 入口查 `g_ResourceTree (0x0069E528)` 命中则 `refCount++` 返回；未命中则经 `0x00616ED2` 申请临时 LOD 缓冲并由 `0x004FAB20` 读入。
   - 逐帧构建 `CSpriteFrame` 时，每个子帧自身也会查树/插入 `g_ResourceTree`（`0x0055E330`/`0x0055DBC0`），同名子帧直接递增其 `refCount` 并挂入 `H3LoadedDefGroup`（`0x0047BB60`）；构造完毕在 `0x0055CE7C` 调 `0x0060AB30` 释放临时 LOD 缓冲，再将顶层 `H3LoadedDef` 插入 `g_ResourceTree`（`0x0055CEB3`，未检查 `pair.second`）。
   - **已知 OOM 泄漏点**：`0x0055C971` 分配失败早退时，原始 LOD 堆缓冲 `[ebp-0x20]` 未释放。
   - **H3HD 替代分类**：`0x0055C7B0` 为 **`OBSERVE_ONLY` / `REPLACE_VISUAL_SUBPATH`**，严禁破坏子帧与顶层 `H3LoadedDef` 在 `g_ResourceTree` 的双重 `refCount` 平衡。

## 3. RMG 对象所有权转移完整链与异常边界（Type B / Type A / Scratch）

RMG 对象共享基类虚表 `0x00640A74`（Scratch/Base），所有子类在 `this+0x04` 持有原型指针 `RMG_ObjectPropsRef*`，构造时执行 `inc DWORD PTR [propsRef+0x08]`，析构时执行 `dec DWORD PTR [propsRef+0x08]`。**空指针硬约束**：基类与子类析构（`0x00533120`/`0x005338D0`/`0x005339F0`）均**不检查** `this+0x04 != NULL`，构造后严禁置空原型指针。

### 3.1 Type B（`0x00640AF4`，尺寸 `0x28` B）嵌套复合所有权转移完整链

1. **分配与工厂构造**：
   - 先构造内嵌子对象（例如 `0x00534BDB` 写入子对象虚表 `0x00640B04`），再调用 **`CRT::operator_new (0x00616ED2)`** 申请 `0x28` 字节（`0x00534C08..0x00534C11`，另两处同类构造位于 `0x00534D84`/`0x00534E74`）。
   - 写入基类虚表 `0x00640A74` → 绑定 `this+0x04 = propsRef` 并递增 `[propsRef+0x08]` → 接管子对象指针写入 **`this+0x20`** → 覆写最终虚表 **`0x00640AF4`**（`s0=0x005339C0`, `s1=0x005BC690`, `s2=0x00533A50 (ret)`, `s3=0x00533500`）。
   - **OOM 异常边界**：若 `0x00616ED2(0x28)` 返回 `NULL`，跳转 `0x00534C5A` 返回 `0`，但**未释放已构造的入参子对象 `[ebp+0x8]`**，存在 OOM 孤儿泄漏风险。
2. **容器与管理器接管链**：
   - `0x00533A50 (TypeB::vtable[2], ret)` → `0x0054B490 (ret 0x4)` → `0x0054B300 (ret 0x8)` → `0x005470D0 (ret 0xC)` → **`0x005469B0 (CommitObjectGroup, __thiscall, ret 0x10)`** 遍历 `group+0x2C..+0x30` 逐项调用 **`RMG_Main::vtable[1]` (`0x005371C0 AddObjectToMap`, `__thiscall`, `ret 0x10`)**，将 `RMG_Object*` 压入 **`RMG_Main+0xEC4`**（`begin=+0xEC8`, `end=+0xECC`, `cap=+0xED0`）所有者 vector。
   - **放置失败早退/回滚**：`0x005470D0`（`0x005472B1`/`0x005472D2`）与 `0x0054B300`（`0x0054B44F`/`0x0054B46D`）在匹配失败返回 `false` 前，均经 `0x0060AB30` 释放局部候选坐标 vector 并恢复 SEH 链 `fs:0`；未提交至 `0x005469B0` 的对象不会进入 `RMG_Main+0xEC8`，由调用方分组对象负责销毁。
3. **统一析构与释放**：
   - **`RMG_Main::dtor (0x005363B0..0x0053640C, __thiscall, ret)`** 遍历 `RMG_Main+0xEC8..+0xECC`，对每个非空元素调用 **`vtable[0](1)`**。
   - 对 Type B 触发 `0x005339C0 (ScalarDeletingDtor, ret 0x4)` → `0x005339F0 (dtor, SEH 0x0062F7B8)`：先检查 `if (this+0x20 != NULL)` 递归调用 **`child->vtable[0](1)`** 销毁嵌套子对象，再还原 `vtable = 0x00640A74`、递减 `[propsRef+0x08]`，最后在 `0x005339D2` 经 **`0x0060AB30`** 释放自身。
   - RMG 生成器家族 `0x00640B64..0x00640C30` 共 18 张虚表全部核实归属。

### 3.2 Type A（`0x00640AE4`）与 Scratch（`0x00640A74`）异常边界

| 类型 | 虚表 VA / 槽位 | 分配/构造特征 | 析构与释放链 | 异常/空指针/SEH 边界 |
|---|---|---|---|---|
| **Type A** | `0x00640AE4`（`s0=0x00533590`, `s1=0x005BC690`, `s2=0x005338E0`, `s3=0x00533170`） | 全 `.text` 唯一工厂 **`0x00534FD0` (`ret 0xC`)**，调 `0x00616ED2(0x24)`；`+0x20` 仅存非所有权标量/借用值 | `0x00533590 (ret 0x4)` → `0x005338D0 (ret)`：仅还原 `0x640A74` 并递减 `[propsRef+0x08]`，**不释放 `+0x20`**；`flags & 1` 时调 `0x0060AB30` | OOM 时 `0x0053502D` 安全返回 `NULL`；`propsRef (+0x04)` 无空检查 |
| **Scratch / Base** | `0x00640A74`（`s0=0x00533120`, `s1=0x005BC690`, `s2=0x00484620`, `s3=0x00533170`） | 40 处 `.text` 引用；既作全部 RMG 子类基类，也作栈上/堆上临时占位对象 | `0x00533120 (ret 0x4)`：递减 `[propsRef+0x08]`，仅当 `flags & 1` 时调 `0x0060AB30` | 栈上临时对象须 `flags = 0`（禁止传 1 触发堆释放）；`propsRef (+0x04)` 无空检查 |

## 4. Type A 长期全局单例与 Scratch 帧内/调用内缓冲异常 Owner 边界

### 4.1 Type A 全局长期持有单例（`IManager` 与根对象）

- 8 个带虚表全局管理器（`InputManager 0x6994E0`、`MouseManager 0x699260`、`HeroWindowManager 0x699280`、`SoundManager 0x6993C4`、`HiScoreManager 0x6993CC`、`AdvManager 0x699268`、`CombatManager 0x6993D0`、`TownManager 0x6994FC`）及无虚表根对象（`ExecutiveManager 0x699500`、`GameState 0x6994E8`、`Pathfinder 0x699284`、`AITurnControllerToken 0x69928C`）由启动链在原版 CRT 堆一次性分配，并在退出时按严格逆序由原版 `0x0060AB30` 销毁（详见 M14/M20）。H3HD 仅可只读观测或 Hook 虚表槽，**严禁**提前释放或替换其堆块。

### 4.2 `H3Pcx16::RebindBuffer (0x0044E250)` 借用显存视图边界

- **签名与退栈**：`__thiscall void H3Pcx16::RebindBuffer(int w, int h, int pitch, void* buf)`，**`ret 0x10`**。在 `WinMgr::PresentRect (0x005FFE70)` 的 `0x0060018A`/`0x006001AD` 用于将 DirectDraw Lock 后的显存表面指针回绑至 `WinMgr+0x40` 与 `g_ScreenPcx16 (0x006AAC70)`。
- **所有权切换契约**：
  1. 无 `this == NULL` 检查，入口立即读 `[this+0x30]`（旧 `buffer`）。
  2. 若旧 `buffer != NULL` 且 **`keep_buffer (+0x34) == 0`**（此前为堆自有缓冲），先调 **`0x0060AB30`** 释放旧堆缓冲，再清零 `buffer`/`keep_buffer`。
  3. 写入新 `w (+0x24)`、`h (+0x28)`、`size = w*h*2 (+0x1C/+0x20)`、`pitch (+0x2C)`、`buffer (+0x30)`，并**无条件置 `keep_buffer (+0x34) = 1`**（即便 `buf == NULL`）。
  4. **析构保证**：`H3Pcx16::ScalarDeletingDtor (0x0044E020, ret 0x4)` → `H3Pcx16::dtor (0x0044E100, ret)` 仅在 `buffer != NULL && keep_buffer == 0` 时释放像素缓冲；重绑后变为非所有权借用视图，不会误 `delete` DirectDraw/H3HD 外部显存。

### 4.3 `H3BaseDlg+0x44` 对话框背景快照 Scratch 缓冲（`0x005FF100` / `0x005FF1C0` / `0x005FEA80`）

- **`H3BaseDlg::SaveBg (0x005FF100, __thiscall, ret, SEH 0x00638376)`**：
  - 调 `0x00616ED2(0x38)` 分配 `H3Pcx16` 并经 `0x0044DF70` 构造匿名像素缓冲（`flags+0x10 & 0x10` 含阴影时宽高各 `+8`；`name = NULL`、`refCount = -1`、`keep_buffer = 0`）。SEH 帧 `0x00638376`（状态 0/1）仅在 `0x0044DF70` 抛异常时回收 `[ebp-0x10]` 的 `0x38` 字节原始内存。
  - **高危异常边界 #1（OOM 空指针解引用崩溃）**：若 `0x00616ED2(0x38)` 返回 `NULL`，`0x005FF178` 将 `this+0x44` 置 0 后，**`0x005FF1A3..0x005FF1A7` 未检查空指针直接以 `ecx = NULL` 调用 `H3Pcx16::CopyFromScreen (0x0044E3F0)`**，后者在 `0x0044E3FD (mov ebx, [edx+0x24])` 立即空指针崩溃。
  - **高危异常边界 #2（重复调用泄漏）**：入口未检查原 `this+0x44` 是否已非空，直接覆写 `[esi+0x44]`；若未配对调用 `RestoreBg` 即二次 `SaveBg` 会泄漏前一次 `H3Pcx16`。
- **`H3BaseDlg::RestoreBg (0x005FF1C0, __thiscall, ret 0x4)`**：
  - **具备完备空指针保护**（`0x005FF1C9 test ecx, ecx; je 0x005FF239`）；非空时先经 `0x0044E2B0` 拷回 `WinMgr+0x40`、按参选调 `WinMgr::Redraw (0x00602BD0)`，随后直接调 **`vtable[0](1)`**（绕过 `Deref`）销毁并清零 `this+0x44 = NULL`。
- **`H3BaseDlg::dtor (0x005FEA80, __thiscall, ret, SEH 0x0063834B)`**：
  - 析构兜底：若弹窗早退未调用 `RestoreBg`，`0x005FEAA6..0x005FEAB6` 检查 `if (this+0x44 != NULL)` 并调 `vtable[0](1)` 兜底回收，避免泄漏（随后经 `0x0060AB30` 释放控件指针数组 `this+0x34`）。

## 5. H3HD 开发边界

- **必须保留**：凡登记在 `g_ResourceTree` 的命名原生对象（`refCount >= 1`）必须走 `vtable[1] (Deref)` 回收，严禁由 H3HD 直接 `delete`；凡匿名对象（`refCount == -1`）必须走 `vtable[0](1)`，严禁走 `Deref`。
- **可安全替代**：H3HD GPU 纹理与高清缓冲使用独立内存池，Hook `0x0055D0F0`/`0x0055D1A0` 的归零分支同步驱逐 GPU 缓存；若替换 `WinMgr::PresentRect`，须维持 `WinMgr+0x40` 与 `0x006AAC70` 的合法 `keep_buffer = 1` 绑定语义。
