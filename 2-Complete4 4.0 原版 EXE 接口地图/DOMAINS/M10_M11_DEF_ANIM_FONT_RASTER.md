# M10 + M11 — DEF 精灵动画系统与字体光栅化替代规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. DEF 精灵与动画时钟体系（M10）

### 1.1 核心入口、完整 ABI 与转发链（静态反汇编全核实）

| 入口 VA | 符号 / 角色 | 调用约定 & 退栈 | 转发目标 / 核心职责 |
|---|---|---|---|
| `0x0047BA40` | `CSprite::~CSprite`（含循环尾 `0x47BA90`） | `__thiscall`, `ret 0x00` | 逐组析构并释放 `groups (+0x1C)`、虚析构 `pal565 (+0x20)` 与 `pal888 (+0x24)`、释放 `activeGroups (+0x2C)`、调基类析构 `0x5587A0`（`resource::~resource`） |
| `0x0047BB80` | `CSprite::SetPalette565` | `__thiscall`, `ret 0x04` | 析构旧 `pal565 (+0x20)`，按入参 `pal888*` 新建 `Palette565`（`0x5226A0`）；调用点 `0x4566EF` / `0x4EAA32` |
| `0x0047BC00` | `CSprite::ResetPalette565FromPal888` | `__thiscall`, `ret 0x00` | 基于自身 `pal888 (+0x24)+0x1C` 销毁并重建 `pal565 (+0x20)`；由 `ResourceManager` 在 `0x559F00` / `0x55A10C` 调用（色深/像素格式重建） |
| `0x0047BCC0` | `CSprite::GetPalette16Colors` | `__thiscall`, `ret 0x00` | 返回 `this->pal565 ? (this->pal565 + 0x1C) : nullptr`（即无头 `uint16_t* colors` 数组指针） |
| `0x0047BCD0` | `CSprite::RotatePalette` | `__thiscall`, `ret 0x0C` | 直接转发 `this->pal565->RotateRange(startIdx, endIdx, steps)` (`0x522950`)；全库 9 处调用均在 `0x4ED516..0x4ED609` |
| `0x0047BCF0` | `CSprite::DrawGroupFrame` | `__thiscall`, `ret 0x38` (14 args) | 索引 `groups[group]->frames[frame]` 并压入 `this->pal565`，转发 `CSpriteFrame::DrawFormatDispatch (0x47C570)`；全库 41 处调用 |
| `0x0047C120` | `CSprite::DrawGroupFrame_ClippedShadow` | `__thiscall`, `ret 0x34` (13 args) | 索引 `groups[group]->frames[frame]` 并压入 `this->pal565` 与 `0`，转发 `CSpriteFrame::DrawFormat3ClippedShadow (0x47D4F0)`；全库 3 处调用均在 `0x47FC80` (`0x47FE28/47FF09/47FF5D`) |
| `0x0047C570` | `CSpriteFrame::DrawFormatDispatch` | `__thiscall`, `ret 0x34` (13 args) | 按 `[this+0x24]` (`compressionType`) 分发：`0/2 -> 0x47DD40`、`3 -> 0x47D0A0`、`1 -> 内联执行 Format-1 RLE 解码` |
| `0x005FFE20` | `Palette565::ApplyPlayerColor565` | `__fastcall(uint16_t* colors, int playerIdx)`, `ret 0x00` | **注意 ABI 纠偏**：`ECX` 为无头 `uint16_t* colors`（`pal565+0x1C` 或 `H3LoadedPcx+0x50`），从 `g_PlayerColors565 (0x6AACA8) + (playerIdx<<6) + 0x1C` 拷贝 64B (32 色) 至 `ecx+0x1C0` (`colors[224..255]`) |
| `0x005FFE40` | `Palette888::ApplyPlayerColor888` | `__fastcall(H3Palette888* pal888, int playerIdx)`, `ret 0x00` | `ECX` 为含 `0x1C` 头的 `H3Palette888*` 对象基址，从 `g_PlayerColors888 (0x6AACAC) + playerIdx*96 + 0x1C` 拷贝 96B (32 RGB888) 至 `ecx+0x2BC` (`pal888->colors[224..255]`) |
| `0x00522950` | `Palette565::RotateRange` | `__thiscall(startIdx, endIdx, steps)`, `ret 0x0C` | 经 `memmove (0x617590)` 原地循环移位 `colors[startIdx..endIdx]`（`steps > 0` 左移，`steps < 0` 右移）；3 处调用：`0x47BCE2`（冒险地图）与 `0x4967E7`/`0x4967F8`（战斗） |

- **全量纯视觉光栅入口（全部实机 PASS，无状态/RNG 副作用）**：`CSprite::DrawGroupFrame (0x47BCF0)`、`DrawGroupFrameWithShadow (0x47BD60, ret 0x38 -> 0x47C9E0)`、`DrawFrame0_Format3 (0x47BDC0, ret 0x30 -> 0x47D0A0)`、`DrawFrame0_Format3_Ex (0x47BE10, ret 0x34 -> 0x47D0A0)`、`DrawFrame0_ShadowOnly (0x47BE60, ret 0x30 -> 0x47D930)`、`DrawFrame0_Full (0x47BEB0, ret 0x20 -> 0x47C570)`、`DrawFrame0 (0x47BF00, ret 0x30 -> 0x47C570)`、`DrawFrame0_Format02 (0x47BF50, ret 0x34 -> 0x47DD40)`、`DrawFrame0_Format23Shadow (0x47BFA0, ret 0x34 -> 0x47E820)`、`DrawFrame0_Format23Shadow_Off (0x47BFF0, ret 0x34 -> 0x47DD40+0x47E820)`、`DrawGroupFrame_Format3 (0x47C080, ret 0x34 -> 0x47D0A0)`、`DrawGroupFrame_ShadowOnly (0x47C0D0, ret 0x34 -> 0x47D930)`、`DrawGroupFrame_ClippedShadow (0x47C120, ret 0x34 -> 0x47D4F0)`、`DrawGroupFrame_Ex (0x47C170, ret 0x38 -> 0x47EF60)`、`CSpriteFrame::DrawFormat1WithShadow (0x47C9E0, ret 0x38)`、`DrawFormat3 (0x47D0A0, ret 0x34)`、`DrawFormat3ClippedShadow (0x47D4F0, ret 0x34)`、`DrawShadowOnly (0x47D930, ret 0x30)`、`DrawFormat02 (0x47DD40, ret 0x34)`、`DrawFormat23WithShadow (0x47E820, ret 0x34)`、`CSprite::GetPalette16Colors (0x47BCC0)`。

### 1.2 帧步进规则与水面/熔岩/地形调色板循环

- **统一时钟源**：消费 `timeGetTime (0x004F82E0)`。
- **冒险地图地形/河流调色板循环（嵌入 `0x004ED490` 内部 `0x4ED4B3..0x4ED60E`）**：
  - `0x004ED490`（`InputManager::Poll`，重入锁 `ds:0x699578`，属 **`KEEP_NATIVE`**）在处理 Windows 消息泵 (`0x50D680`) 后，以 `ds:0x6989B4` 为节拍时间戳驱动调色板轮转：当速度档 `ds:0x698A18 == 1 || 3` 时周期为 **`110ms` (`+0x6E`)**，否则为 **`200ms` (`+0xC8`)**；受动画开关 `ds:0x67F574` 门控。
  - 从 `ds:0x699268` 读取 5 个地形/河流 DEF，全部调用 `CSprite::RotatePalette (0x47BCD0)`（`steps = -1`，向右循环 1 格），共 **9 个精确调色板区间**：
    1. `[ds:0x699268+0x80]`（水面 `watrtl.def`）：`[0xE5..0xF0]` (`229..240`, 12 色)、`[0xF2..0xFD]` (`242..253`, 12 色)
    2. `[ds:0x699268+0x7C]`（熔岩 `lavatl.def`）：`[0xF6..0xFE]` (`246..254`, 9 色)
    3. `[ds:0x699268+0x8C]`（清澈河流 `clrrvr.def`）：`[0xB7..0xC2]` (`183..194`, 12 色)、`[0xC3..0xC8]` (`195..200`, 6 色)
    4. `[ds:0x699268+0x94]`（泥泞河流 `mudrvr.def`）：`[0xE4..0xEF]` (`228..239`, 12 色)、`[0xB7..0xBC]` (`183..188`, 6 色)、`[0xF0..0xF5]` (`240..245`, 6 色)
    5. `[ds:0x699268+0x98]`（熔岩河流 `lavrvr.def`）：`[0xF0..0xF8]` (`240..248`, 9 色)
- **战斗场景调色板循环（`0x004967CE..0x0049682E`）**：
  - 递增 `[CombatMgr+0x13FFC]` 帧计数，对战斗全局共用调色板 `ds:0x6AACB0` 直接调用 2 次 `Palette565::RotateRange (0x522950)`（`steps = -1`）：**`[0x60..0x67]` (`96..103`, 8 色)** 与 **`[0x70..0x77]` (`112..119`, 8 色)**，随后触发 `CombatMgr::UpdateOrShowUI (0x494440)` 并按 `ds:0x6989B8`（`>= 100ms`）推进节拍。
- **侧栏与英雄移动帧步进**：
  - 冒险地图侧栏由 `AdvManager::UpdateAnimAndSidebar (0x00415DE0)` 的 7 态状态机 `[AdvMgr+0x398]` / `[+0x39C]` 驱动；整屏刷新见 `0x00417420`（内部含 `0x5FFE20` 玩家边框着色）。
  - 冒险地图移动英雄帧步进（`AdvMgr+0x200`）及马蹄/划船音位于 `AdvMgr::DrawActiveHeroOverlay (0x0047FC80)` 尾部 `0x47FF62..0x47FFD9`，与前段 `0x47C120` 光栅解耦。

### 1.3 H3HD GPU 替代策略与缓存失效条件

- **H3HD 替代策略**：GPU Texture2D Array（存储索引图）+ 256 色调色板 LUT（支持 8 玩家色动态着色与阴影 Alpha 混合），彻底替代 CPU RLE 解码。
- **GPU 图集与 LUT 缓存失效/同步条件（必守 5 点）**：
  1. **`CSprite::ResetPalette565FromPal888 (0x0047BC00)`**：`ResourceManager` 在色深/DDraw 像素格式重建（`0x559F00` / `0x55A10C`）时销毁并重建 `pal565` → **必须失效并重建该 DEF 的 GPU LUT**。
  2. **`CSprite::SetPalette565 (0x0047BB80)`**：动态替换调色板（`0x4566EF` / `0x4EAA32`）→ **必须失效并重建该 DEF 的 GPU LUT**。
  3. **`ApplyPlayerColor565 (0x005FFE20)` / `ApplyPlayerColor888 (0x005FFE40)`**：原地覆写 `colors[224..255]` → GPU 侧可按 `(defPtr, playerIdx)` 索引化着色，或在观察到写入时脏标 LUT。
  4. **`CSprite::RotatePalette (0x0047BCD0)` / `Palette565::RotateRange (0x00522950)`**：原地轮转水面/熔岩色槽 → H3HD 通过 **`OBSERVE_ONLY`** 同步相位计数或在 Shader 中按上述 9+2 区间等效循环。
  5. **`CSprite::~CSprite (0x0047BA40)`**：DEF 卸载析构 → **必须释放对应 GPU Texture2D Array 与 LUT 缓存条目**（防止地址复用导致陈旧贴图串帧）。

## 2. 字体引擎与光栅化替代契约（M11）

- **`H3Font` 字段布局（`0x1260 B`, `vt=0x63E5F4`）**：`+0x21 lineHeight (u8)`、`+0x22 lineSpacing (i8)`、`+0x3C..+0xC3B` 256 字符度量三元组（`left/width/right`, 12B/字符）、`+0xC3C..+0x103B` 字形偏移表、`+0x103C..+0x1257` 内嵌 `H3Palette565`（`+0x1058` 16bpp 颜色表、`+0x1098` 为 `{...}` 金色高亮）、`+0x1258` 像素基址。
- **10 函数完整族谱（纯视觉 + 纯度量，零全局写/零外部调用）**：
  - 生命周期：`ctor (0x004B5070, ret 0x04, LIVE_PASS)`、`dtor (0x004B5160, ret 0x00)`、`vtable_dtor (0x004B5140, ret 0x04)`、`GetSize (0x004B5190, ret 0x00)`。
  - 光栅与度量核心 6 入口：
    - `DrawGlyph (0x004B51A0, ret 0x14, LIVE_PASS)`
    - `DrawLine (0x004B5260, ret 0x2C, LIVE_PASS)` — 解析 `{` (`0x7B`) / `}` (`0x7D`) 金色切换、对齐模式 `0..9` 跳表 `0x004B547C`
    - `DrawText (0x004B5490, ret 0x24, LIVE_PASS)` — 按空格 (`0x20`) 断词、`\n` (`0x0A`) 硬换行；垂直居中 (`flags & 4`) / 底对齐 (`flags & 8`) 调 `GetLineCount`
    - `GetLineCount (0x004B5820, ret 0x08, LIVE_PASS)`
    - `MeasureLineWidth (0x004B5920, ret 0x04, STATIC_ONLY)` — 全库 4 调用者 / 7 调用点：`0x005BB400` (`H3DlgEdit::Draw`)、`0x005BB660` (`H3DlgEdit::UpdateScroll`)、`0x00451220`（冒险地图侧栏 `AdStatOt.pcx`）、`0x004F6990`（`NormalDialog` 且 `[ebp+0x2A0]==1`）。**原生边界缺陷**：遇 `\n` (`0x0A`) 时 `0x4B5948 je 0x4B5979` 跳过了 `inc esi`，原版会死循环；H3HD 替代实现须在遇 `\n` 时终止当前行宽统计或安全前进。
    - `MeasureMaxLineWidth (0x004B5990, ret 0x04, LIVE_PASS)`
- **H3HD 替代红线**：必须**成对替换绘制与度量**（`Draw*` + `GetLineCount`/`Measure*`），完整支持 `{`/`}` 零宽度颜色标签与 `0..9` 对齐码，确保原生弹窗自动尺寸计算与 `H3DlgEdit` 光标定位不溢出。

## 3. DEF/字体精确二进制结构、玩家着色与像素语义（已同步 SDK `H3_COMPLETE4_RENDER_ASSETS.h`）

- **DEF 完整内存层次（全部 `LIVE_PASS`）**：
  - `H3LoadedDef (0x38 B, vt=0x63D6B0, ctor 0x47B920 ret 0x10, dtor 0x47BA40 ret 0)`：`+0x1C groups`、`+0x20 pal565`、`+0x24 pal888`、`+0x28 groupsCount`、`+0x2C activeGroups`、`+0x30 w`、`+0x34 h`。
  - `H3LoadedDefGroup (0x0C B, ctor 0x47B840)`：`+0x00 count`、`+0x04 capacity`、`+0x08 CSpriteFrame** frames`。
  - `CSpriteFrame (0x48 B, vt=0x63D6BC)`：`+0x24 compressionType (0/1/2/3, 0x47C570 分发)`、`+0x28/+0x2C fullW/H`、`+0x30/+0x34 w/h`、`+0x38/+0x3C marginL/T`、`+0x44 rawData`。
- **玩家旗色与水流调色板轮转（全部 `LIVE_PASS`）**：
  - `Palette565::ApplyPlayerColor565 (0x005FFE20)`（`ECX = uint16_t* colors` 无头指针，经 `0x47BCC0` 或 `H3LoadedPcx+0x50` 传入）从 `g_PlayerColors565 (0x006AACA8, 步长 64B, +0x1C)` 拷贝 **32 色** 至 `ecx+0x1C0`（即 `colors[224..255]`）；`0x005FFE40`（`ECX = H3Palette888*` 含头指针）从 `g_PlayerColors888 (0x006AACAC, 步长 96B, +0x1C)` 拷贝 32 个 RGB888 色至 `ecx+0x2BC`（`pal888->colors[224..255]`）。
  - `Palette565::RotateRange (0x00522950, ret 0x0C)` 循环移位调色板区间，驱动冒险地图 9 个地形/河流区间（经 `0x47BCD0`）及战斗 2 个区间（`ds:0x6AACB0`）的水面/熔岩/瀑布动画。
- **字体精确像素语义（`H3Font 0x1260 B, vt=0x63E5F4, ctor 0x4B5070 LIVE_PASS`）**：
  - `glyphData` 单字节规则（`0x004B51A0`）：`0x00` = 透明、`0xFF` = 前景色 `palette565.colors[colorIdx]`（`+0x1058`）、其余非零字节（如 `0x01`）= 阴影色 `palette565.colors[32]`（`+0x1098`）。
  - `H3FontCharMetrics[256]` 精确位于 `+0x3C..+0xC3B`（每字符 12B：`leftMargin / width / rightMargin`），`glyphOffsets[256]` 位于 `+0xC3C..+0x103B`，内嵌 `H3Palette565` 位于 `+0x103C..+0x1257`。

## 4. DEF Format-1 / Format-3 RLE 像素流精确解码规范

- **Format-1 RLE 规范（`0x0047C745..0x0047C986`，内联于 `0x0047C570`）**：
  - `[this+0x44]` (`rawData`) 头部为每行 1 个 `uint32_t` 相对偏移表（`rawData + row * 4`）。
  - 行内由 2 字节指令对 `(code, len_minus_1)` 构成，`runLen = len_minus_1 + 1 (1..256)`：`code == ds:0x69689C`（首次执行由 `0x6968A6` 惰性初始化的原始像素标记）时紧随 `runLen` 字节原始调色板索引；否则若透明跳过标志 `[ebp+0x38] != 0` 则跳过，否则重复填充 `runLen` 个 `pal565[code]`。支持水平镜像（`[ebp+0x34] != 0` 时从右向左 `sub edi, 2` 写入）。
- **Format-3 RLE 规范（`0x0047D190..0x0047D2D0`）**：
  - **32 像素水平分块结构**：每行按 `width >> 5`（`shr eax, 5` / `and edi, ~0x1F`）切分为 32px 水平块，帧数据头部为每块的 `uint16_t` 字节偏移表，便于任意水平裁剪直接跳转目标块。
  - **单字节 RLE 控制码**：每个控制字节 `b` 拆分为 `code = b >> 5 (0..7)` 与 `runLen = (b & 0x1F) + 1 (1..32)`：
    - `code == 7`（`cmp al, 0x07`）：紧随 `runLen` 字节原始调色板索引像素（直接查 `palette565`）。
    - `code == 0..6`：连续重复 `runLen` 个特殊功能像素（`0`=透明跳过、`1`=阴影边缘、`4`=50% 阴影体 `0x6968A4`、`5`=选区高亮、`6`=阴影+选区）。

## 5. 传递副作用审计、五轨验收状态与 H3HD 替代分类裁定

- **字体光栅与度量链（`0x4B51A0` `DrawGlyph` / `0x4B5490` `DrawText` / `0x4B5820` `SplitLines` / `0x4B5920` `MeasureLineWidth` / `0x4B5990` `MeasureMaxWidth`）**：
  - **传递审计结果**：**零全局内存读写、零外部函数调用**（仅内部互调），无 RNG/输入/音频/规则副作用。
  - **替代分类**：**`REPLACE_WHOLE_CANDIDATE`**（须成对替换度量 + 光栅化，以保证自动换行与控件裁剪一致）。
- **M10 DEF 光栅与调色板链隐藏非视觉副作用逐项排查（反汇编全量核实）**：
  - **全局状态写入**：**零游戏逻辑状态写入**。仅 `0x47C5DF..0x47C5EC`（`0x6968B7` bit0 / `0x69689C`）、`0x47CA98..0x47CAA6`（`0x6968B4` / `0x6968B5`）与 `0x47F01D..0x47F023`（`0x6968A7` / `0x6968B6`）存在 MSVC 局部 `static` 渲染常量的一次性惰性初始化（缓存 `0x6968A6`）；`0x47D0A0` / `0x47D4F0` / `0x47D930` / `0x47DD40` / `0x47E820` 全程**零全局写**。
  - **时钟推进**：**零**（上述 DEF 绘制、着色与调色板轮转入口均不调用 `timeGetTime (0x4F82E0)` 且不修改时间戳；时钟推进位于外层 `0x4ED490` / `0x4967CE` / `0x415DE0`）。
  - **输入轮询**：**零**（注意调用 `0x47BCD0` 的外层 `0x4ED490` 自身是输入消息泵，属 `KEEP_NATIVE`，不可跳过 `0x4ED490`，仅可替换下游 DEF 光栅或 `OBSERVE_ONLY` 调色板轮转）。
  - **资源引用变更**：光栅绘制入口（`0x47BCF0` / `0x47C120` / `0x47C570` 等）与调色板就地改色/轮转（`0x5FFE20` / `0x522950`）**零资源引用变更**；仅生命周期/重建入口 `0x47BA40`（析构释放）、`0x47BB80`（替换 `pal565`）、`0x47BC00`（重建 `pal565`）修改本对象内部指针，须作为 H3HD 缓存失效钩子。
  - **替代分类裁定**：
    - `CSprite::DrawGroupFrame (0x47BCF0)`、`DrawGroupFrame_ClippedShadow (0x47C120)`、`CSpriteFrame::DrawFormatDispatch (0x47C570)` 及全部子光栅入口 → **`REPLACE_WHOLE_CANDIDATE`**（暂不升 `SAFE_REPLACE`，待完成下述替代等价性与性能实机对照）。
    - `Palette565::ApplyPlayerColor565 (0x5FFE20)`、`Palette565::RotateRange (0x522950)`、`CSprite::RotatePalette (0x47BCD0)`、`CSprite::ResetPalette565FromPal888 (0x47BC00)`、`CSprite::~CSprite (0x47BA40)` → **`OBSERVE_ONLY`**（同步旗色/水面相位与 GPU LUT 生命周期失效；亦可于 GPU Shader 中等效替代 CPU 轮转）。
- **M10 五轨验收当前状态与升级 `SAFE_REPLACE` 所需实机对照项**：
  - **动态退栈**：`PASS`（`0x47BCF0`/`0x47C570`/`0x5FFE20`/`0x522950` 及 12 个绘制入口均已实机退栈通过；`0x47C120 ret 0x34 (retSite=0x0047FF0E)` / `0x47C0D0 ret 0x34 (retSite=0x0047FC77)` / `0x47BA40 ret 0x00 (retSite=0x0047B8FB)` / `0x47BCD0 ret 0x0C (retSite=0x004ED51B)` 均已实机退栈通过 (`nv_ok=true`)；仅 `0x47BC00` 保持静态闭环）。
  - **完整 ABI**：`PARTIAL`（静态调用约定/栈帧/入参语义已全补齐，含 `0x5FFE20` 无头 `colors*` 纠偏；待实机回签 `0x47C120`、`0x47BA40`、`0x47BC00`、`0x47BCD0` 动态寄存器/入参快照）。
  - **业务行为**：`PASS`（旗色替换与调色板轮转实机已观测）。
  - **替代等价性**：`PENDING` — **升级 `SAFE_REPLACE` 必做实机对照项**：
    1. **空绘制/GPU 接管等价性实验**：在冒险地图 + 战斗 + 城镇三场景下短路 `0x47BCF0` / `0x47C120` / `0x47C570` 的 CPU 写入（保持原 `ret` 退栈），验证回合推进、英雄移动（含 `0x47FC80` 尾部步进与马蹄音）、战斗动画时序、弹窗交互零崩溃且无游戏状态漂移；
    2. **视觉像素与色彩等价性对照**：核对 8 玩家旗色（`colors[224..255]`）、Format-0/1/2/3（含水平镜像、阴影边缘/50% 阴影体 `0x6968A4`/选区高亮）、冒险地图 9 区间水面/熔岩与战斗 2 区间调色板轮转相位、以及色深重建 (`0x47BC00`) 与资源卸载 (`0x47BA40`) 后的 GPU LUT 刷新一致性。
  - **性能验收**：`PENDING` — **升级 `SAFE_REPLACE` 必做实机对照项**：在冒险地图滚动、大型战斗（多堆叠同屏动画）与城镇界面三场景下，对比 `NATIVE_BASELINE` 与 `H3HD_DEF_REPLACED` 的 CPU 采样占比与帧耗时降幅（确认消除 CPU RLE 解码热点）。

## R10-1 高清字体排版协议与矢量/SDF 替换接缝

- **`H3Font`（虚表 `0x0063E5F4`，继承 `H3Resource`）EXE 实证偏移**：
  - `+0x21 (uint8_t)`: `lineHeight`；`+0x3C/+0x40/+0x44 + ch*12 (int32_t)`: `leftMargin` / `glyphWidth` / `rightMargin`（单字步进 = 三者之和）；
  - `+0xC3C + ch*4 (uint32_t)`: `glyphOffset[256]`；`+0x1058 (uint16_t[])`: 16-bit 前景调色板；`+0x1098 (uint16_t)`: 阴影色；`+0x1258 (uint8_t*)`: 8-bit 字形流；`+0x125C (uint32_t)`: `glyphBufferSize`（`GetMemSize 0x004B5250` 返回 `size + 0x1260`）。
- **核心入口与排版协议**：
  - **`H3Font::DrawText (0x004B5490, __thiscall, ret 0x24)`**（57 处调用，原字节 `55 8B EC 83 EC 18 8B 55 08 53 56 33`）：`{` (`0x7B`) / `}` (`0x7D`) 为 0 宽高亮色切换符（`colorIdx` bit 8=0 时 `+9`）；`alignFlags` bit 2 (`0x04`) 为垂直居中，低 2 位 `0/1/2` 对应左/中/右对齐；遇 `\n` 强制换行，超宽向前按空格回溯断词。
  - **`H3Font::GetLinesCountInText (0x004B5820, __thiscall, ret 0x08)`**（11 处调用）：同步 Hook 可保证高清 TTF/SDF 字体与原版弹窗高度计算一致。
  - **替换策略**：在 `0x004B5490` 拦截文本与逻辑框坐标入队高清 MSDF/DirectWrite 渲染后直接 `ret 0x24`（ΔESP=0），天然支持 UTF-8/GBK 中文扩展而无需修改 `.fnt` 文件。
