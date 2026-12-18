# DWriteCore 与城镇建筑 TO/TZR 掩码核验
  
**性质：** 独立预研 / 只读核验 / 不构成生产验收  
**项目树：** 未修改 `<project-root>`  
**游戏：** 未启动  
**产品约束：** Complete4 / HD 4.0；Windows 10 1909 最低门槛；原生 D3D12；唯一 3X 档位

## 1. 结论摘要

1. DWriteCore 与 VCMI 提供的 Noto Sans SC 字体文件不冲突。Noto 是矢量字体资产；DWriteCore 是字体处理 API；D3D12 是最终 GPU 绘制 API。三者处于不同层次。
2. 当前 H3 源码尚未使用 DWriteCore，而是使用系统 DirectWrite 5（`dwrite.dll` / `DWriteCreateFactory` / `IDWriteFactory5` / `IDWriteGlyphRunAnalysis`），并同时存在 GDI 字形参考路径。DWriteCore 可作为目标 API，但必须完成 Windows App SDK runtime / bootstrapper 的 x86 插件部署验证。
3. 截图中的 `TORHAL4.PCX` 等属于城镇建筑选择高亮（border）资源；对应的 `TZRHAL4.PCX` 等属于城镇建筑选择区域（area）资源，负责像素级命中测试。两套资源不是同一用途。
4. 在 VCMI 官方配置与运行代码中，border 和 area 与建筑动画使用同一个建筑位置原点；本次抽查的 10 组 Rampart 建筑中，DEF、TOR border、TZR area 的原始画布宽高完全一致。
5. 当前 Complete4 源码中未发现 `TOR*` / `TZR*` 的生产接入；已有 `complete4_town_hit_index.h` 是 TownMain 800x600 命中位图研究辅助模块，不是建筑 area mask 实现。
6. 当前 3X 资源树未找到上述 TO/TZR 掩码的对应文件。native inventory 对部分 TO 掩码保留的 X3 路径引用没有对应实际文件；TZ area 掩码没有 X3 路径记录。不能把旧 inventory 的候选状态当成已交付资源。

## 2. 字体技术：资产、字体引擎、GPU 绘制必须分层

### 2.1 VCMI 字体目录实际提供什么

`H3HD/assets/fonts/font-sources.json` 当前选择：
- `vcmi-noto-regular`
- `vcmi-shadowless-chinese-font/Content/Data/NotoSansSC.ttf`
- 16,437,364 bytes
- SHA-256：`2c76254f6fc379fddfce0a7e84fb5385bb135d3e399294f6eeb6680d0365b74b`
- 许可证：SIL Open Font License 1.1
- 来源：`https://github.com/vcmi-mods/vcmi-shadowless-chinese-font`

该模组 README 说明它使用 Noto Sans CJK SC 静态 Regular 字重替换中文 TrueType 字体，并对 VCMI 字体条目设置 `noShadow=true`。字体二进制本身是未修改的 OpenType 字体数据，只是使用 `.ttf` 文件名供 VCMI 识别。

**因此：VCMI 模组中的 Noto 文件是矢量字体资产，不是字体渲染引擎源码。DWriteCore 可以直接处理该字体资产。**

### 2.2 VCMI 引擎自己的字体处理实现

当前 VCMI `clientsdl3` 源码通过 SDL_ttf API 处理 TrueType：
- `clientsdl3/render/CTrueTypeFont.cpp` 使用 `TTF_OpenFontIO`、`TTF_SetFontHinting(TTF_HINTING_MONO)`、`TTF_RenderText_Blended`。
- `clientsdl3/render/FontChain.cpp` 负责将文本拆成 chunks 并进行字体链处理。
- `clientsdl3/render/TextTextureCache.cpp` 设置 4096 条文本纹理缓存上限。

这是一条 SDL_ttf + SDL Renderer 的字体渲染路径，不是 DWriteCore。它可以作为字体回退、文本缓存、阴影行为的参考，但不应与 DWriteCore 同时成为 Complete4 的两个生产栅格化后端。

VCMI 引擎源码许可证为 GPL-2.0-or-later；字体资产许可证为 OFL 1.1。二者必须分开处理。使用 Noto 字体资产不等于复制 VCMI 引擎代码；若要复制 VCMI C++ 实现，必须单独做许可证兼容性审查。

### 2.3 当前 Complete4 源码实际是什么

本地源码核验：
- `H3HD/src/hd_font_vector_physical.h` 包含 `<dwrite_3.h>`。
- `PhysicalVectorSource::Open` 从 System32 加载 `dwrite.dll`，解析 `DWriteCreateFactory`，创建 `IDWriteFactory5`。
- 通过 `IDWriteInMemoryFontFileLoader` 加载内存中的 SFNT 字体。
- `Rasterize` 使用 `CreateGlyphRunAnalysis` 和 `CreateAlphaTexture(DWRITE_TEXTURE_ALIASED_1x1)` 生成灰度 alpha 覆盖率。
- `H3HD/src/hd_font_vector_source.h` 另有 `GdiVectorSource`，使用 `AddFontMemResourceEx`、`GetGlyphIndicesW`、`GetGlyphOutlineW` 提取逻辑字形参考和指标。
- `H3HD/src/complete4_font_text_layout.h` 仍包含 GBK/CP936 解码、文本 token、按词换行和颜色继承逻辑，并注明吸收 H3FontExtension 的部分思路。
- `font-sources.json` 的 `physicalBackend` 写的是 `DirectWrite private mapped SFNT grayscale`，不是 DWriteCore；`vectorProfile.name` 仍叫 `hd345-physical-v2`，属于需要后续清理的旧命名。

这意味着当前设计是 GDI 字形参考 + DirectWrite 5 物理栅格化的混合路径。它不是 VCMI SDL_ttf 后端，也尚未切换到 DWriteCore。GDI 部分究竟只保留为兼容性度量来源，还是完全由 DWriteCore 接管，需要通过原版 H3 字宽/基线/换行回归来决定；不应把它暴露为第二个可选生产字体后端。

### 2.4 DWriteCore 与 D3D12 的关系

Microsoft Learn 定义：DWriteCore 是 DirectWrite 的 Windows App SDK 实现。DirectWrite 是 DirectX 家族的高质量文本 API，但 DWriteCore 不是 D3D12 的组成部分。

DWriteCore 当前支持：字体枚举、字体 API、shaping、基本文本布局、`IDWriteGlyphRunAnalysis`、`IDWriteBitmapRenderTarget`、内存字体加载等。它不与 Direct2D 互操作，低级呈现仅部分支持，软件文本呈现是主要限制。

这不阻碍 Complete4 使用 D3D12：
1. 将 CP936/GBK 字节转换成 UTF-16，并保留原始字节偏移与 H3 控制码映射。
2. 使用 DWriteCore `IDWriteTextLayout` / `IDWriteTextAnalyzer` 处理 Unicode shaping、字形度量、布局与回退。
3. 使用 `IDWriteGlyphRunAnalysis` 生成 A8 灰度字形覆盖率。
4. 将 A8 Glyph Atlas 上传到 D3D12 纹理。
5. D3D12 负责字形四边形批处理、混合、资源状态、Descriptor 和 Fence 生命周期。

DWriteCore 不需要自己执行 D3D12 绘制，也不需要 Direct2D。D3D12 是最终显示路径，DWriteCore 是字体处理路径。

### 2.5 DWriteCore 迁移和 OS / 部署约束

Microsoft 官方迁移说明给出的 DirectWrite -> DWriteCore 变化很小：
- `dwrite_3.h` 改为 `dwrite_core.h`。
- `DWrite.lib` 改为 `DWriteCore.lib`。
- `DWriteCreateFactory` 改为 `DWriteCoreCreateFactory`。
- 增加 Windows App SDK package/runtime。

DWriteCore 文档最低支持 Windows 10 1809；Windows App SDK 2.2 的支持矩阵也包含 Windows 10 1809。因此 Complete4 的 Windows 10 1909 门槛满足 DWriteCore 的 OS 下限；Agility SDK 仍按其自己的 1909 门槛核验。

**真正需要验证的风险是部署，而不是与 D3D12 的技术冲突：**
- H3 是传统 unpackaged x86 进程，Complete4 是被加载的 DLL。
- Framework-dependent 部署需要 Windows App SDK runtime 与 Bootstrapper API；必须在第一次调用 DWriteCore 前完成初始化。
- 需要验证 x86 runtime、bootstrapper 初始化位置、进程中其他模块的 Windows App SDK 版本冲突，以及 DWriteCore 对象销毁前不得 shutdown。
- 不得在 DllMain、Draw、Present 或 GPU 回调中执行 runtime bootstrap。
- 可比较 framework-dependent 与 self-contained 方案，但需在独立 x86 fixture 中验证，不在项目树中试验。

### 2.6 建议的字体规范修订

建议将“复用 VCMI 开源字体实现”这句容易引起误解的规范改为：

> 字体资产复用 VCMI 社区模组提供的 Noto Sans CJK SC（保留 OFL 1.1、来源和 SHA-256）；Complete4 唯一生产字体处理 API 采用 DWriteCore；VCMI 的 SDL_ttf / FontChain 只作为行为与回退参考，不作为第二生产渲染后端；字体输出由 Complete4 适配成 D3D12 A8 Glyph Atlas 和绘制队列。GBK/CP936 仅作为原版输入编码适配，不重新开发独立 CJK 字体引擎。

## 3. 城镇建筑 TO/TZR PCX 资源语义

### 3.1 官方文档定义

VCMI 官方《Town Building Format》明确要求每个城镇建筑具备：
- Town animation file
- Selection highlight
- Selection area
- Town hall icon

同一文档对 `Town Structure` 字段的定义：
- `animation`：建筑主动画。
- `x` / `y`：城镇屏幕位置。
- `z`：绘制顺序；值越大越靠前。
- `border`：建筑选中时显示的金色边框图像。
- `area`：用于建筑选择的区域图像。

来源：`https://vcmi.eu/modders/Entities_Format/Town_Building_Format/`

### 3.2 VCMI Rampart 配置的实际绑定

本地 VCMI `config/factions/rampart.json` 中的实际绑定包括：

| 建筑 | Town 动画 | Border | Area |
|---|---|---|---|
| Capitol | `TBRMHAL4.def` | `TORHAL4.bmp` | `TZRHAL4.bmp` |
| Grail | `TBRMHOLY.def` | `TORHOLY.bmp` | `TZRHOLY.bmp` |
| Mage Guild 1 | `TBRMMAGE.def` | `TORMAG1.bmp` | `TZRMAG1.bmp` |
| Mage Guild 2 | `TBRMMAG2.def` | `TORMAG2.bmp` | `TZRMAG2.bmp` |
| Mage Guild 3 | `TBRMMAG3.def` | `TORMAG3.bmp` | `TZRMAG3.bmp` |
| Marketplace | `TBRMMARK.def` | `TORMRK1.bmp` | `TZRMRK1.bmp` |
| Resource Silo | `TBRMSILO.def` | `TORMRK2.bmp` | `TZRMRK2.bmp` |
| Tavern | `TBRMTVRN.def` | `TORTAV.bmp` | `TZRTAV.bmp` |
| Pegasus dwelling | `TBRMDW_3.def` | `TORPEG1A.bmp` | `TZRPEG1A.bmp` |
| Pegasus dwelling upgrade | `TBRMUP_3.def` | `TORPEG2A.bmp` | `TZRPEG2A.bmp` |

原版 H3 `H3bitmap.lod` 的资源清单识别这些 PCX 名称；`H3sprite.lod` 中有对应 `TBRM*.DEF` 动画名称。VCMI 配置中同 basename 使用 `.bmp`，而原版 native inventory 标记为 `.PCX`；具体资源格式别名/解析规则仍需单独核验，不应仅凭扩展名推断文件内容不同。

### 3.3 VCMI 运行代码如何使用

本地 `client/windows/CCastleInterface.cpp`：
- `CBuildingRect::show` 在选中建筑或显示覆盖层时绘制 `border`，位置为 `pos.topLeft`。
- `CBuildingRect::receiveEvent` 先检查 `pos.isInside(...)`，再调用 `area->isTransparent(position - pos.topLeft)`；透明像素拒绝该建筑事件。
- `clickPressed` 只有在 `area` 存在且建筑已被选中时才调用 `buildingClicked`。
- `showAll` 在选中建筑时同样绘制 border。

因此，TOR 与 TZR 是两个独立契约：
- **TOR：视觉选择高亮。**
- **TZR：鼠标悬停/选择命中区域。**

它们不是冒险地图通行阻挡 mask，也不是地图对象访问格。

### 3.4 原始 1X 画布几何核验

当前 native resource inventory 对以下 Rampart 资源记录的原始画布尺寸一致：

| 建筑 | DEF | TOR | TZR | 原始画布 |
|---|---|---|---|---:|
| Capitol | TBRMHAL4 | TORHAL4 | TZRHAL4 | 266×180 |
| Grail | TBRMHOLY | TORHOLY | TZRHOLY | 115×125 |
| Mage Guild 1 | TBRMMAGE | TORMAG1 | TZRMAG1 | 163×96 |
| Mage Guild 2 | TBRMMAG2 | TORMAG2 | TZRMAG2 | 179×118 |
| Mage Guild 3 | TBRMMAG3 | TORMAG3 | TZRMAG3 | 199×143 |
| Marketplace | TBRMMARK | TORMRK1 | TZRMRK1 | 151×73 |
| Resource Silo | TBRMSILO | TORMRK2 | TZRMRK2 | 67×50 |
| Tavern | TBRMTVRN | TORTAV | TZRTAV | 134×75 |
| Pegasus dwelling | TBRMDW_3 | TORPEG1A | TZRPEG1A | 144×128 |
| Pegasus dwelling upgrade | TBRMUP_3 | TORPEG2A | TZRPEG2A | 144×173 |

这说明原版 DEF 动画、border、area 至少在上述 10 个样本中采用同一个原始画布宽高坐标系。还需进一步检查每个 DEF 的逐帧偏移/帧尺寸，以及原版 H3 4.0 二进制中真正的加载与点击函数。

### 3.5 当前 3X 资源覆盖情况

- `towns_buildings` inventory 中，`TO*` PCX 共 340 条，其中 301 条有历史 X3 路径字段。
- `TZ*` PCX 共 335 条，当前没有 X3 路径字段。
- 当前 `H3HD/assets/CompleteOfficialRelease--v1` 下不存在预期 `Pcx3x` 目录；在整个 `H3HD/assets` 中也未找到本次检查的 `TORHAL4`、`TZRHAL4`、`TORHOLY`、`TZRHOLY`、`TORMAG*`、`TZRMAG*`、`TORMRK*`、`TZRMRK*`、`TORTAV`、`TZRTAV`、`TORPEG*`、`TZRPEG*` 目标文件。
- 因此 inventory 中的 TO X3 路径目前只能视为未解析的历史候选引用，不能当作实际存在的 3X 文件；TZ area 资源则没有 X3 登记。

### 3.6 对 Complete4 高清素材的正确处理原则

不修改已经完成的高清建筑美术，不通过裁切/缩放可见 alpha bbox 来“自动对齐”。应把原版逻辑画布与高分辨率可见内容分开：

1. 原始 1X DEF/TO/TZ 画布及其位置是逻辑坐标基准。
2. 3X 建筑素材若有透明边或画布偏移，记录显式 `visualOffsetX/Y`、画布尺寸和 anchor，不改动美术文件本身。
3. TZ area 作为原始点击契约，优先保留 1X CPU mask；鼠标从物理屏幕坐标逆变换到原始逻辑坐标后查询，避免因为高清图 alpha bbox 变大而扩大点击区域。
4. TOR border 是视觉选中高亮，应单独制作/适配到 3X 画布并与高清建筑可见轮廓对齐，同时保持原始逻辑 anchor。
5. 不要把 TZ area 简单改成 TOR border 的形状；交互区域可以与可见外轮廓有意不同。
6. 建筑重叠时还要保持原版 z 顺序/命中优先级，不因高清图片透明边或画布外扩改变点击赢家。

### 3.7 当前 Complete4 源码状态

对 `H3HD/src`、`H3Feature/src` 的只读检索没有发现 `TOR*`、`TZR*`、`borderName`、`areaName` 的生产接入。

`H3Feature/src/complete4_town_hit_index.h` 是 TownMain 800×600 原版命中位图的研究辅助模块；当前检索没有发现生产调用点。它不等于城镇建筑 TO/TZR mask 系统。

### 3.8 原版 4.0 客户端身份与后续逆向边界

本地 `<game-dir>\Heroes3 HD.exe`：
- FileVersion：4.0
- PE：x86 / PE32
- SHA-256：`62D657CDA9ABAE7430BB39D77C54A11DF82DB34E0B5BAD03920E5C99BCA56B1C`

同目录 `Data\H3bitmap.lod` 与 `Data\H3sprite.lod` 的目录名扫描分别能找到上述 PCX mask 和 DEF 动画资源名。

本次没有启动游戏，也没有声称已经反汇编确认原版 4.0 点击函数。VCMI 文档/源码是强语义参照；原版 4.0 的真实加载、绘制、鼠标命中路径仍需独立 Ghidra 静态逆向验证。现有 ReverseResearch Ghidra 服务没有被操作。

## 4. 下一步预研任务

1. 使用隔离 Ghidra 项目对已核验的 x86 4.0 客户端进行静态分析，不连接或修改已有用户会话。
2. 追踪原版城镇建筑 animation / TOR border / TZR area 的资源加载与点击处理函数。
3. 解码 `TOR*`、`TZR*` 原始 PCX 的 palette/transparency 语义，核对 VCMI `.bmp` 扩展名映射。
4. 抽取 Rampart 十组 DEF 的逐帧画布/偏移，与 TOR/TZR 画布进行逐像素坐标对照。
5. 建立 1X 逻辑坐标到唯一 3X 显示坐标的显式变换规范，覆盖透明 padding、anchor、裁剪和 z 命中优先级。
6. 对 DWriteCore 做独立 x86 Win32 DLL fixture：验证 Windows App SDK bootstrapper、字体加载、IDWriteGlyphRunAnalysis A8 输出、D3D12 上传、关闭/重启生命周期。

## 5. 参考来源

- VCMI Town Building Format: https://vcmi.eu/modders/Entities_Format/Town_Building_Format/
- VCMI source: `client/windows/CCastleInterface.cpp`
- VCMI Rampart config: `config/factions/rampart.json`
- DWriteCore overview: https://learn.microsoft.com/en-us/windows/win32/directwrite/dwritecore-overview
- DirectWrite -> DWriteCore migration: https://learn.microsoft.com/en-us/windows/apps/windows-app-sdk/migrate-to-windows-app-sdk/guides/dwritecore
- Windows App SDK supported OS: https://learn.microsoft.com/en-us/windows/apps/get-started/versioning-overview
- Windows App SDK unpackaged runtime / bootstrapper: https://learn.microsoft.com/en-us/windows/apps/windows-app-sdk/use-windows-app-sdk-run-time

**结论：** DWriteCore 是 Complete4 应采用的字体处理 API 候选，不与 VCMI Noto 字体资产冲突；截图中的 TOR PCX 是城镇建筑选择高亮资源，真正的鼠标命中对应 TZR area 资源。二者必须分别处理并保持原版逻辑坐标，不得通过修改已完成的高清建筑素材来补偿。

