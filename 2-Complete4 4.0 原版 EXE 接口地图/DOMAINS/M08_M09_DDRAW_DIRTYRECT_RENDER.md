# M08 + M09 — DirectDraw 表面、脏矩形调度、重复绘制消除与帧节拍控制规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. DirectDraw 表面状态机（M08）

| 全局地址 | 角色 | 所有权与恢复行为 |
|---|---|---|
| `0x006AACB8` | `g_DirectDraw` | `0x006006E0` 初始化；失活恢复由 `RestoreSurfaces (0x006003C0)` 调 `SetCooperativeLevel (vt+0x50)` + `SetDisplayMode (vt+0x54)` |
| `0x006AACBC` | `g_PrimarySurf` | `FlipOrBlitPrimary (0x006001D0, __fastcall ret 0xC)` 检测 `DDERR_SURFACELOST (0x887601C2)` 与 `DDERR_WRONGMODE (0x8876024B)` 并调 `0x006003C0`/`0x006013A0` |
| `0x006AACC0` | `g_OffscreenSurf` | `PresentRect (0x005FFE70)` 解锁 (`vt+0x80`) → 软件光标合成与 `0x006001D0` 主表面 `Blt` → 重新加锁 (`vt+0x64`) 并重绑 `WinMgr+0x40` 与 `0x006AAC70` |
| `0x006AACC4` | `g_CursorSpriteSurf` | 软件光标前景图元表面（`0x50D8B0` 绘制，`0x50CD90` 以 `DDBLT_KEYSRC | DDBLT_WAIT (0x01008000)` 叠加） |
| `0x006AACC8` | `g_CursorBackSurf` | 软件光标背景保存表面（`0x5FFE70` 与 `0x50CD90` 保存/还原被光标覆盖区域） |
| `0x006AACCC` | `g_CursorTempSurf` | 软件光标合成临时表面（`0x50CD90` 局部双缓冲合成后一次性 Blt 至 `0x6AACBC`） |
| `0x006AAC70` | `g_ScreenPcx16` | 静态全局 `H3Pcx16` 实例（`+0x24=0x6AAC94` 宽、`+0x28=0x6AAC98` 高、`+0x2C=0x6AAC9C` pitch、`+0x30=0x6AACA0` pixels），由 `0x6005F0`/`0x5FFE70` 同步重绑 |
| `[g_WinMgr+0x40]` | `H3Pcx16* screenBuffer` | 原生 `800×600×16bpp` CPU 主软件帧缓冲（`0x6021B0` 构造并以 `0x6AAC94..A0` 首次绑定） |

## 2. 脏矩形调度与重复绘制消除（M09）

- **`HeroWindowManager::UpdateScreen (0x00602BD0, __thiscall, ret 0x10, 122B)`**：
  - `0x602BD6`：检查 `BYTE [this+0x48]`（`disableDraw` / 淡屏抑制位），非 0 直接 `ret 0x10`。
  - `0x602BDE`：入口调用 `InputManager::Poll (0x004ED490)`。
  - `0x602BE3..0x602C26`：将 `(x, y, w, h)` 裁剪至 `[0..800, 0..600]`（`0x320 × 0x258`）；若裁剪后 `w <= 0 || h <= 0` 跳过 `0x5FFE70` 直跳 `0x602C40`。
  - `0x602C28..0x602C3B`：在栈上构造 `RECT {left=x, top=y, right=x+w, bottom=y+h}`，以 `ECX = &rect` 调用 `PresentRect (0x005FFE70)`。
  - `0x602C40`：出口再次调用 `InputManager::Poll (0x004ED490)`。
- **`HeroWindowManager::CaptureTransitionSnapshot (0x00602CC0, __thiscall, ret 0x10, 240B)`（原误标 `BlitRect_DDraw` / `STATIC_ONLY`，T07 反汇编纠偏）**：
  - **真值澄清**：**函数内部无任何 DirectDraw 调用**！它与 `0x00602DC0` 严格成对（同为 34 个调用方），用于物件消失/阵亡兵种淡出前的旧画面快照。
  - 精确路径：检查全局开关 `ds:0x006989C0`（为 0 则直接 `ret 0x10`）→ 裁剪 `(x, y, w, h)` 至 `800×600` → 若 `[this+0x4C]` 非空则调虚析构 `vcall[0](1)` (`0x602D46`) → `operator new(0x38)` (`0x616ED2`) + `H3Pcx16::ctor(w, h)` (`0x44DF70`) 写入 `[this+0x4C]` (`0x602D77`) → 调 `H3Pcx16::CopyFrom (0x0044E3F0)` (`0x602D9A`) 从 `[g_WinMgr+0x40]` 拷贝矩形快照。
- **`HeroWindowManager::CrossFadeFromSnapshot (0x00602DC0, __thiscall, ret 0x14, 757B)`（原误标 `PresentDDraw`，T07 成对核查）**：
  - 与 `0x00602CC0` 配对消费 `[this+0x4C]`：受 `ds:0x006989C0` 门控 → 保存并清零 `[this+0x44]` (`0x602E63`) → 缺省步长 `stepMs = 0x21` (33ms，`arg5 == -1` 时) → 将新画面 `[this+0x40]` 拷贝至栈临时 `H3Pcx16 [ebp-0x8C]` → 执行 8 步（`0..7`）CPU 16bpp 线性混合，每步调用 `PresentRect (0x5FFE70)` (`0x60300C`) + `WaitUntilTimeMs (0x4F82F0)` (`0x603014`) → 末帧写回 (`0x44E2B0` + `0x5FFE70` at `0x603073`) → 恢复 `[this+0x44]`、释放 `[this+0x4C]` 并置空 (`0x603080..0x603091`)。
  - **H3HD 替代边界**：`0x00602CC0` 与 `0x00602DC0` 均为 **`REPLACE_VISUAL_SUBPATH`**，**必须成对替代或同步跳过**（若只跳过 `0x602DC0` 而未跳过 `0x602CC0`，将导致 `[WinMgr+0x4C]` 泄漏或残留；若在 H3HD 中直接用 GPU 淡入淡出替代，跳过两者时须确保最终帧触发一次呈现且 `[WinMgr+0x4C] == nullptr`、`[WinMgr+0x44]` 保持原值）。
- **`HeroWindowManager::FadeTransition (0x00602C50)` / `FadeScreen (0x006032E0, ret 0x4)`**：纯视觉 50ms 步进 CPU 像素右移淡入淡出，阻塞主线程。
- **`Pcx16::BlitToSurface (0x0044E2B0)` / `CopyFrom (0x0044E3F0)` / `FillRect (0x0044E4C0)` / `DarkenRect (0x0044E5F0)` / `TintRect (0x0044E6A0)`**：全部纯 CPU 光栅，已全数实机 PASS。
- **H3HD 替代与保留边界**：
  - **可安全替代**：Hook `0x00602BD0` 收集脏区合批上传；接管 `0x005FFE70` 跳过 DDraw 锁表面/软件光标/`0x006001D0` Flip；成对替代 `0x00602CC0`/`0x00602DC0` 局部交叉淡化与 `0x006032E0` 全屏 CPU 淡屏循环。
  - **必须保留**：拦截 `0x00602BD0` 时必须保留 `[this+0x48]` 门控及入口 `0x602BDE`、出口 `0x602C40` 两次 `InputManager::Poll (0x004ED490)` 消息泵心跳。

## 3. 16bpp 通道掩码与阴影混合精确数学（实机内存裁定 — 防止通道反序！）

- **全局 16bpp 通道掩码实机真值**（**注意两组全局的通道顺序不同！**）：
  - `Pcx16` 掩码组（`DarkenRect 0x44E5F0` / `TintRect 0x44E6A0` 读取）：`0x00694D60 = Green (0x07E0)`、`0x00694D64 = Blue (0x001F)`、`0x00694D68 = Red (0xF800)`。
  - `Palette565` 掩码组（`0x522810` 24→16bpp 转换读取）：`0x0069CC60 = Green (0x07E0)`、`0x0069CC64 = Red (0xF800)`、`0x0069CC68 = Blue (0x001F)`。
- **阴影与压暗精确公式（`CSpriteFrame::InitShadowBlendMasks 0x0047C460`）**：
  - 标准 50% 阴影掩码 `0x006968A4` = **`0x7BEF`**（RGB565 下每通道右移 1 位 → 等效 Shader 亮度系数 `0.50`）。
  - 75% 压暗（25% 亮度）掩码 `0x006968AA` = **`0x39E7`**（RGB565 下每通道右移 2 位 → 等效 Shader 亮度系数 `0.25`）。

## 4. `0x005FFE70 (PresentRect)`、`0x0044E250 (RebindBuffer)` 与 `0x0050CD90 (DrawCursor)` 精确切缝与缓冲契约

### 4.1 `HeroWindowManager::PresentRect (0x005FFE70, __fastcall ECX=const RECT*, ret 0x0, 860B)`
- **分类**：**`REPLACE_VISUAL_SUBPATH`（严禁直接 `ret` 跳过！）**
- **ABI 纠偏**：`ECX` 传入的是 **`const RECT* dirtyRect`**（客户区 `{left, top, right, bottom}`），并非 `WinMgr*`（由 `0x602C32` / `0x602241` 实证）。
- **逐段指令分解与安全切缝**：
  1. **前置门控 (`0x5FFE79..0x5FFEB7` — 必须保留)**：
     - `0x5FFE82`：`IsIconic(g_hWnd [0x699600]) != 0` → 直跳 `0x6001C7` 返回；
     - `0x5FFE90`：`g_DirectDraw (0x6AACB8) == nullptr` → 直跳 `0x6001C7`（若 H3HD 彻底卸载原生 DDraw，Hook 需移除该判空或写入非空哨兵）；
     - `0x5FFE9D..0x5FFEB2`：`dirtyRect->right <= dirtyRect->left || dirtyRect->bottom <= dirtyRect->top` → 直跳 `0x6001C7`。
  2. **可完全消除的 DDraw 呈现与软件光标段 (`0x5FFEB8..0x600163` — 安全切缝起止)**：
     - `0x5FFEB8..0x5FFEDC`：`g_OffscreenSurf (0x6AACC0)->Unlock(nullptr)` (`vt+0x80` at `0x5FFEC2`)；
     - `0x5FFEDD..0x5FFF28`：`ClientToScreen` + `OffsetRect` 将脏区转为屏幕坐标；
     - `0x5FFF29..0x60011B`：检测脏区是否与 `g_MouseMgr (0x699260)` 光标矩形 `[+0x3C..+0x48]` 相交：
       - **并发陷阱 (`0x5FFF69..0x5FFF70`)**：若 `[g_MouseMgr+0x74] != 0`，原版会执行 **`jmp 0x5FFF70` 死循环自旋**；跳过软件光标段可彻底消除该风险；
       - 相交分支：`0x6001D0` 备份光标下背景至 `0x6AACC8` → `Lock(0x6AACC0)` (`0x60001E`) → `0x47BCF0` (`0x600083`) 软绘光标 DEF → `Unlock` (`0x600092`) → `0x6001D0` (`0x6000C3`) Blt 至主表面 `0x6AACBC` → `0x6001D0` (`0x600117`) 还原 `0x6AACC8 -> 0x6AACC0`；
       - 不相交分支 (`0x600101..0x600117`)：直接调 `0x6001D0` 将 `0x6AACC0` Blt 至 `0x6AACBC`；
     - `0x60011C..0x600163`：`g_OffscreenSurf (0x6AACC0)->Lock(NULL, &ddsd, DDLOCK_WAIT(1), NULL)` (`vt+0x64` at `0x60014A`)，重新获取 `lpSurface/lPitch/dwWidth/dwHeight`。
  3. **缓冲指针重绑契约 (`0x600164..0x6001B1` — 必须保留或等价满足)**：
     - `0x600164..0x60018E`：若 `[g_WinMgr(0x699280)+0x40] != nullptr`，调用 `H3Pcx16::RebindBuffer (0x0044E250)` 写入 `(dwWidth, dwHeight, lPitch, lpSurface)`；
     - `0x60018F..0x6001B1`：无条件对静态全局 `g_ScreenPcx16 (0x006AAC70)` 调用 `0x0044E250` 写入相同四元组。
- **持久 16bpp 后备缓冲等价接管契约（`keep_buffer = 1`）**：
  - H3HD 分配一块**生命周期覆盖整个进程（晚于 WinMgr 析构释放）的持久 16 字节对齐 `800×600×16bpp` 内存缓冲**（`width=800, height=600, pitch=1600, size=960,000B`）。
  - 在初始化及 `0x006005F0`（表面创建/恢复）后、以及 `0x005FFE70` Hook 内部校验：若 `WinMgr+0x40->buffer != persistentPtr || WinMgr+0x40->keep_buffer != 1`（或 `0x6AAC70` 同理），立即调用 `0x0044E250(800, 600, 1600, persistentPtr)` 重绑两者。
  - 完成校验后，直接把 `dirtyRect` 写入 H3HD D3D12 脏区上传队列并 `ret 0x0`，**跳过全部 `0x5FFEB8..0x600163` DDraw 调用**；原生所有读写 `WinMgr+0x40->buffer` 与 `0x6AAC70.buffer` 的代码均安全命中同一块有效 CPU 后备缓冲，仍须验证全部表面恢复、CPU读者、线程和生命周期。

### 4.2 `H3Pcx16::RebindBuffer / AttachExternalBuffer (0x0044E250, __thiscall, ret 0x10, 91B)`
- **签名**：`void __thiscall H3Pcx16::RebindBuffer(H3Pcx16* this, int width, int height, int pitch, void* pixels)`。
- **所有权状态机（逐指令实证 `0x44E255..0x44E2AA`）**：
  - 清零 `+0x24(w)`、`+0x28(h)`、`+0x1C(size)`、`+0x20(allocSize)`；
  - 若旧 `[this+0x30] != nullptr` 且 **`BYTE [this+0x34] == 0`**（非外部借用），调用 `operator delete (0x60AB30)` 释放旧缓冲；若 `[this+0x34] != 0` 则**跳过释放**；
  - 写入 `+0x24 = width`、`+0x28 = height`、`+0x1C = +0x20 = (width * height) << 1`、`+0x2C = pitch`、`+0x30 = pixels`，并**强制置 `BYTE [this+0x34] = 1` (`keep_buffer = 1`)**。
- **全库 4 处调用方**：`0x005FFE70`（`0x60018A`/`0x6001AD`）、`0x006005F0`（`0x6006AC`/`0x6006C6`，创建/重建离屏表面）、`0x006021B0`（`0x602227`，WinMgr 构造首次绑定）、`0x0050D8B0`（光标表面）。
- **结论**：由 `0x44E250` 绑定的外部持久缓冲因 `keep_buffer = 1` 不会被后续重绑或 `H3Pcx16::~H3Pcx16 (0x44E100)` 误 `delete`，是 H3HD 零拷贝持久后备缓冲方案的原生安全锚点。

### 4.3 `MouseManager::DrawCursor (0x0050CD90, __thiscall, ret 0x4, 1902B)`
- **分类**：**`REPLACE_VISUAL_SUBPATH`**
- **必须保留的逻辑 (`0x50CDB3..0x50CF12` & `0x50D4D2..0x50D4FD`)**：
  1. `CRITICAL_SECTION [this+0x78]` 加锁/解锁配对（`EnterCriticalSection 0x63A18C` / `LeaveCriticalSection 0x63A188`）；
  2. 重入守卫 `BYTE ds:0x69CA22` 置 1 / 清 0；
  3. 当 `arg0 == 0` 时 (`0x50CDE3..0x50CE2B`)：`GetCursorPos (0x63A304)` → `x &= ~1` (`0x50CE04`) → `ScreenToClient(g_hWnd)` (`0x63A308`) → 写回 **`[this+0x6C] = pt.x`**、**`[this+0x70] = pt.y`**；
  4. `[this+0x68]`（隐藏计数）与 `[this+0x60]` 门控、`[this+0x74]` 锁计数递增/递减配对、以及热点表 `0x67FF50`/`0x67FF54` 计算后的光标左上角 **`[this+0x58]`/`[this+0x5C]`** 更新。
- **可消除的原生工作 (`0x50CF13..0x50D4D1`)**：启用 OS/GPU 硬件光标时，完全跳过内部 4~5 次 `0x6001D0` DirectDraw 表面 Blt（`0x50D08F`/`0x50D107`/`0x50D201`/`0x50D222`/`0x50D26C` 与非相交分支 `0x50D3C0`/`0x50D3E0`/`0x50D47A`/`0x50D4B6`），并将 `[this+0x3C..+0x48]` 置空矩形 `{0,0,0,0}`。

### 4.4 关联呈现接口分类汇总
- `HeroWindowManager::UpdateScreen (0x00602BD0)` → **`OBSERVE_ONLY` / `REPLACE_VISUAL_SUBPATH`**（保留 `[+0x48]` 与双次 `0x4ED490`，仅合批/替代 `0x602C3B -> 0x5FFE70`）。
- `HeroWindowManager::CaptureTransitionSnapshot (0x00602CC0)` + `CrossFadeFromSnapshot (0x00602DC0)` → **`REPLACE_VISUAL_SUBPATH`**（须成对替代，确保 `[WinMgr+0x4C]` 无泄漏且 `[WinMgr+0x44]` 还原）。
- `HeroWindowManager::FadeScreen (0x006032E0)` → **`REPLACE_VISUAL_SUBPATH`**（保留 `WinMgr+0x48` 与 `MouseManager` 显隐配对 `0x50D540`/`0x50D5B0`；替代内部逐像素调色 + `0x5FFE70` 循环）。

---

## 5. 帧节拍忙等自旋分析与 CPU 降载 / 输入响应风险边界（`0x4F82E0` / `0x4F82F0` / `0x4F83C0` / `0x4F7FB0`）

### 5.1 反汇编核查结论（原版单核 99.8% 满载根因）
| 地址 | 签名 / 角色 | 忙等自旋机理（逐指令实证） |
|---|---|---|
| `0x004F82E0` | `DWORD __stdcall timeGetTime` (6B thunk) | 直接 `jmp DWORD PTR ds:0x63A354`（`WINMM.dll!timeGetTime`），全库统一毫秒时钟源。 |
| `0x004F7FB0` | `void __cdecl Win32::PumpMessages / IdleTick` (170B) | 置 `g_InMessagePump (0x6995B8) = 1` → 非阻塞 `PeekMessageA(PM_REMOVE)` (`0x4F7FDE`) 抽干消息队列 → **仅在单人模式 (`0x69954C == 0`) 且最小化 (`IsIconic != 0`) 时阻塞于 `GetMessageA (0x4F8019)`** → 调 `0x5976E0`（Bink/Smacker 视频帧心跳）→ 清 `0x6995B8 = 0`。**前台运行或联机时无任何 `Sleep`/`WaitMessage`**，被 `ExecutiveManager::RunLoop (0x4B0E40)` 与模态框循环 (`0x602520`/`0x602A40`) 高频死循环调用，直接打满单核。 |
| `0x004F82F0` | `void __fastcall WaitUntilTimeMs(DWORD targetMs)` (`ECX=targetMs`, `ret 0x0`, 205B) | `0x4F82FC..0x4F8304` 与 `0x4F83A8..0x4F83B1` 用有符号差值 `(int)(timeGetTime - targetMs) < 0`（防 49.7 天回绕）控制循环；每次迭代抽干 `PeekMessageA` → 最小化单人阻塞检查 → `0x5976E0` → 清 `0x6995B8` → 调 `InputManager::Poll (0x4ED490)` (`0x4F83A3`) → **无 `Sleep` 立即回跳 `0x4F8317` 忙等**。 |
| `0x004F83C0` | `void __fastcall WaitDurationMs(DWORD durationMs)` (`ECX=durationMs`, `ret 0x0`, 208B) | 入口计算 `targetMs = timeGetTime + durationMs` (`0x4F83D1..0x4F83D7`)，循环体与 `0x4F82F0` 完全同构，同样无 `Sleep` 忙等。 |

> **关键解释**：这就是为何 Phase 1 实测仅跳过 `0x40F3F0` 8 层地图光栅时，冒险地图空载单核 CPU 仅从 `99.8%` 降至 `96.9%`——空出来的全部时间立即被 `0x4F7FB0` 与 `0x4F82F0`/`0x4F83C0` 的零让出忙等循环吃满。

### 5.2 节拍让出方案（`Sleep(1)` / `MsgWaitForMultipleObjectsEx`）与 CPU 降载机理
1. **定时等待口（`0x004F82F0` / `0x004F83C0`）— 高收益、低风险首选切口**：
   - 保留每次迭代的 `PeekMessageA` 抽干、`IsIconic && !g_IsMultiplayer` 最小化暂停、`0x5976E0` 视频心跳、`0x6995B8` 标志配对及 `0x4ED490` 输入泵。
   - 在 `0x4F83A8` 校验剩余时间 `rem = (int)(targetMs - timeGetTime)`：
     - 若 `rem >= 2`：调用 **`MsgWaitForMultipleObjectsEx(0, NULL, min(rem - 1, 4), QS_ALLINPUT, MWMO_INPUTAVAILABLE)`**（或配合 `timeBeginPeriod(1)` 后的 `Sleep(1)`），立即让出时间片给 OS；
     - 若 `rem == 1`：短自旋或 `SwitchToThread` 保证毫秒级截止精度，避免超睡。
   - **降载机理**：动画步进（英雄移动 `0x480380`、战斗动作 `0x494440`、淡入淡出 `0x602DC0`/`0x6032E0`）期间，90%+ 的等待时间从忙等转为内核可中断等待，单核占用直降。
2. **主循环空闲泵（`0x004F7FB0`）— 必须“条件自适应让出”，严禁无条件 `Sleep(1)`**：
   - **原因**：`0x4F7FB0` 有 30+ 调用方，除 `RunLoop (0x4B0E40)` 空闲等待外，还被 AI 回合计算、滚动条拖拽 (`0x5963C0`)、音效等待 (`0x59A4C0`)、Bink 视频 (`0x44DD20`) 高频调用；若无条件 `Sleep(1)`，会拖慢 AI 计算并导致视频/拖拽掉帧。
   - **安全让出条件**：仅当以下全部满足时，在 `0x4F7FB0` 尾部（`0x5976E0` 之后）执行一次 **`MsgWaitForMultipleObjectsEx(0, NULL, 1, QS_ALLINPUT, MWMO_INPUTAVAILABLE)`**：
     1. 本次 `PeekMessageA` 抽得 **0 条**消息；
     2. 无活跃视频播放（`ds:0x69FDF8 == 0 && ds:0x694CB0 == 0`）；
     3. 连续空泵计数达到阈值（例如连续 `>= 2` 次空泵且距上次有效渲染/输入事件已超过 `1ms`），或由 H3HD 在 `RunLoop` / D3D12 `Present` 侧统一限帧（VSync / 目标帧率节拍）。

### 5.3 输入响应与时序风险边界（强制红线）
- **Windows 默认 15.6ms 时钟粒度陷阱**：未调用 `timeBeginPeriod(1)` 时，`Sleep(1)` 实际睡眠可达 **15.6ms**，将导致 33ms 交叉淡化 (`0x602DC0`) 拉长至 47ms、英雄移动步进卡顿、拖拽迟滞。**硬要求**：H3HD 启动时必须调用 `timeBeginPeriod(1)`（退出时配对 `timeEndPeriod(1)`），并优先使用 `MsgWaitForMultipleObjectsEx(..., QS_ALLINPUT, MWMO_INPUTAVAILABLE)` 而非盲 `Sleep(1)`。
- **输入响应设计目标（待实测）**：`MsgWaitForMultipleObjectsEx` 监听 `QS_ALLINPUT`，任何鼠标移动、点击、键盘按下均在 `< 0.1ms` 内立刻唤醒主线程，不会引入 `Sleep(1)` 的半周期输入延迟。
- **联机 DirectPlay 心跳边界 (`ds:0x69954C != 0`)**：联机模式下单次等待超时上限必须封顶 `<= 4ms`（建议 `1~2ms`），确保 `0x4ED490 -> 0x5546B0` 网络收包轮询永不饥饿；且严禁进入 `GetMessageA` 无限阻塞。
- **状态与重入契约**：不得省略 `ds:0x6995B8` (`g_InMessagePump`) 的 `1 -> 0` 配对，不得跳过 `0x5976E0`（否则过场动画/战役视频卡死），不得省略 `0x4F82F0`/`0x4F83C0` 循环尾部的 `0x4ED490` 调用。

---

## 6. Phase 2 实机性能测试方案（供主控串行执行）

### 6.1 对照组矩阵（单变量递进，固定 800×600 窗口/同一存档）
| 组别 | 配置内容 | 验证目标 |
|---|---|---|
| `C0_NATIVE_BASELINE` | 原版无修改（原生 8 层地图光栅 + 原生 `0x5FFE70` DDraw + 原生自旋） | 复现基线（参考既有实测：冒险地图 3s 窗口 `3031.2ms` / `99.8%` 单核，DDraw 占 `98.6~99.1%` 样本） |
| `C1_SKIP_8LAYER_RASTER` | 仅跳过 `0x40F3F0` 8 层 CPU 光栅，保留原生 `0x5FFE70` 与 `0x4F82F0`/`0x4F7FB0` | 复现光栅单独消除收益边界（参考既有实测：`2984.4ms` / `96.9%` 单核，证明仅跳光栅无法降载） |
| `C2_SKIP_RASTER_AND_PRESENT` | `C1` + 接管 `0x5FFE70`（跳过 `0x5FFEB8..0x600163`，持久 `800×600×16bpp` 缓冲经 `0x44E250` 绑定 `WinMgr+0x40` & `0x6AAC70`，`keep_buffer=1`）+ `0x50CD90` 跳过 DDraw Blt，保留原生自旋 | 剥离 DDraw Unlock/Blt/Lock 耗时与自旋底噪，验证 `0x6001D0` 调用归零与后备缓冲指针零崩溃 |
| `C3_SKIP_PRESENT_AND_PACING_YIELD` | `C2` + `timeBeginPeriod(1)` + `0x4F82F0`/`0x4F83C0` `MsgWaitForMultipleObjectsEx(min(rem-1,4))` + `0x4F7FB0` 条件自适应让出（0 消息且无视频时 `1ms`） | 验证完整 CPU 降载、帧时间稳定性与输入响应无退化 |

### 6.2 必测场景与采集窗口（每组 1s 预热 + 3s/5s 稳态采样，各跑 3 轮取中位数）
1. **S1 冒险地图静置（3000ms 窗口）**：加载标准冒险地图存档、选中英雄、无键鼠输入。
2. **S2 冒险地图英雄移动（单次 8~12 格路径移动）**：覆盖 `0x480380` + `0x40F3F0` + `0x602BD0` + `0x4F82F0`，记录总移动耗时偏差。
3. **S3 战场待机 + 兵种动作（3000ms 窗口）**：覆盖 `0x494440` + `0x602BD0` + `0x4F82F0` + `0x602CC0`/`0x602DC0`（若触发阵亡淡出）。
4. **S4 最小化 / Alt-Tab 失焦恢复压力（3 次切换）**：验证 `WinMgr+0x40->buffer == persistentPtr`、`0x6AAC70.buffer == persistentPtr`、`keep_buffer == 1` 且无 `DDERR_SURFACELOST` 崩溃。

### 6.3 采集指标与验收门槛
- **线程 CPU 耗时**：`GetThreadTimes`（主线程 User + Kernel ms）/ 墙钟 ms → 单核 CPU %。
  - **PASS 门槛**：`C3` 在 S1 静置下单核 CPU **`<= 15%`**（目标 `< 10%`，相对 `C0` `99.8%` 降载 `> 85%`）。
- **关键函数调用次数与 QPC 耗时（含 P50/P95/P99 µs）**：`0x602BD0`、`0x5FFE70`、`0x6001D0`、`0x44E250`、`0x50CD90`、`0x4F82F0`、`0x4F83C0`、`0x4F7FB0`、`0x602CC0`、`0x602DC0`。
  - **PASS 门槛**：`C2`/`C3` 中 `0x6001D0` 调用次数 = **`0`**，`0x5FFE70` 单次平均耗时 **`< 50 µs`**。
- **帧时间 / 呈现间隔**：`0x602BD0` 相邻调用间隔（Avg / P50 / P95 / P99 / Max ms）与 S2 移动总时长。
  - **PASS 门槛**：S2 移动总耗时与 `C0` 偏差 **`<= ±5%`**，无异常卡顿尖峰。
- **输入响应延迟**：合成 `WM_MOUSEMOVE`/`WM_KEYDOWN` 投递时间戳至 `0x4ED490` / `0x4EC590` 出队耗时。
  - **PASS 门槛**：`C3` P99 输入响应 **`< 5 ms`**（与 `C0` 持平）。
- **契约与稳定性**：S1~S4 全程零崩溃、零堆破坏，`WinMgr+0x40->keep_buffer == 1` 与 `0x6AAC70.keep_buffer == 1` 恒成立。

---

## Phase 2 实机切缝栈平衡纠偏与 A/B/C/D CPU 实测

- **`0x005FFE70 (WinMgr::PresentRect)` 切缝栈平衡硬红线**：
  - 入口仅执行了 `0x5FFE7E push esi`（尚未 `push edi`），而 `0x600169` 含 `pop edi` 且 `0x600171..0x6001AD` 依赖 `0x5FFEB8..0x600163` 内部 `IDirectDrawSurface::Lock` 写入的 `[ebp-0x80..-0x9C]`（`DDSURFACEDESC`）。
  - 因此跳过 DDraw 呈现时，**严禁**从 `0x5FFEB8` 跳至 `0x600164`（会破坏 `ESP` 并向 `0x44E250` 传入未初始化栈垃圾）；安全切缝为 **`0x005FFEB8 -> 0x006001C7`**（`E9 0A 03 00 00`，直达 `pop esi; mov esp, ebp; pop ebp; ret`），前提为此前已对 `WinMgr+0x40` 与 `0x006AAC70` 绑定持久 16bpp 后备缓冲（`keep_buffer=1`）。
- **冒险地图稳态 3000ms 实机 A/B/C/D 对照（`GetThreadTimes` / `GetProcessTimes`）**：
  - `C0_NATIVE_BASELINE`：主线程 CPU **`2921.9 ms / 3004.7 ms` (`97.2%`)**，进程 CPU `3000.0 ms` (`99.8%`)，`DrawWorld=17`，`PresentRect=18`。
  - `C1_SKIP_9LAYER_RASTER`（`DW1 0x40F478->0x40F6ED` + `DW2 0x40F710->0x40F769` + `HO1 0x47FCAD->0x47FF62`）：主线程 CPU **`2843.8 ms / 3008.0 ms` (`94.5%`)**，进程 CPU `2984.4 ms` (`99.2%`)，`DrawWorld=17`，`PresentRect=17`。
  - `C2_SKIP_RASTER_AND_PRESENT`（`C1` + `PR1 0x5FFEB8->0x6001C7`）：主线程 CPU **`2953.1 ms / 3001.7 ms` (`98.4%`)**，进程 CPU `2984.4 ms` (`99.4%`)，`DrawWorld=16`，`PresentRect=16`。
  - `C3_SKIP_PRESENT_AND_PACING_YIELD`（`C2` + `0x4F83B1` / `0x4F804C` `Sleep(1)` 让权）：主线程 CPU **`0.0 ms / 3014.7 ms` (`0.0%`，低于 15.6ms 量子)**，进程 CPU **`109.4 ms` (`3.6%`，降载 `-96.4%`)**，`DrawWorld=17`，`PresentRect=17`；`C3` 下按 `E` 结束回合由 `D2 -> D3` 正常推进，英雄坐标与战争迷雾指针一致，**0 异常/0 死锁**。
  - **结论**：仅跳过光栅 (`C1`) 或再跳过 DDraw 呈现 (`C2`) 无法降低稳态核占比，因为空出的 CPU 时间会立刻被 `0x4F82F0`/`0x4F7FB0` 的自旋泵吃满；**必须与 `C3` 节拍让权联动，才能兑现主线程 `97.2% -> 0.0%` 的真实 CPU 降载**。
