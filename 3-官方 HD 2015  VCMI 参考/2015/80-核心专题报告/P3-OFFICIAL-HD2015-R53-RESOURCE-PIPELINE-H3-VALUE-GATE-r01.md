# P3 / Official HD 2015 — R53 Resource Pipeline H3 Value Gate
- 状态：P1A-VALUE-GATE-CLOSED / STOP-GENERIC-2015-RESOURCE-REVERSE / P1B-NEXT
- 目标：先检查 H3 当前 SpriteSheet / DEF / PCX / DDS / cache / teardown，再决定是否继续逆向 2015 资源加载。
- 2015 固定样本：HOMM3 2.0.exe，3,595,896 bytes，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- H3 当前仓库：\H3，branch main。H3 工作树已有其他修改；本轮只读，没有修改、覆盖或提交 H3 源码。
- H3HD Complete4 4.0 与 H3Net 3.45 是不同目标；本轮 P1-A 对照使用 H3HD / Complete4 4.0 资源代码，不把 2015 2.0 或 H3Net 3.45 的地址混用。

## 1. 裁决摘要

**H3HD / Complete4 4.0 的资源缓存、失败处理、代际、预算、批量回滚和销毁合同已经明显比 2015 的通用 SpriteSheet / texture wrapper 设计更完整。** P1-A 不应继续为“把 2015 资源对象所有权逆向到底”而扩展 Ghidra。

但要准确限定 H3 的覆盖范围：
- H3 的 PCXHiDPIAssetStore 是“原生 PCX/Lod reference + HD image overlay/raster”配对，不是完全替代原生 PCX loader。
- H3 的 Complete4HardwareCursor 提供二进制 DEF parser/cache，但范围是硬件 cursor 的指定 DEF group，不是通用全部 DEF loader。
- H3 的 HD Assets3X 使用 JSON manifest + PNG/BC7 + typed cache；不是 2015 的 PAK SpriteSheet descriptor + DDS DXT1/3/5 协议。
- 其余基础 PCX/DEF/DDS 仍可由原生游戏资源系统负责；不能把“没有在 H3HD 新源码里重写”说成“功能缺失”。

**研究决定：停止 2015 通用 PCX/DEF/DDS/SpriteSheet cache/teardown 深挖。** 只保留 2015 特有文件格式兼容行为，且必须由 H3 当前明确缺口或实际兼容问题触发。

## 2. 2015 2.0：已有资源链事实

来源：P3-OFFICIAL-HD2015-RESOURCE-LOAD-AND-OWNERSHIP-CHAINS-r02.md、P3-OFFICIAL-HD2015-FONT-UI-TEXTURE-CACHE-SDL-UPLOAD-DRAW-PRESENT-r01.md。

已有静态链覆盖：
- PCX native image 经 SDL RW / IMG_LoadPCX_RW 解码，再与 HD x2/x3 image overlay 组合。
- Bitmap16 / Bitmap8 走 LOD native resource path，失败时存在不同的默认 PCX fallback。
- SpriteSheet descriptor 使用专用 descriptor parser，随后按 sheet/frame 取得 DDS texture；报告已记录 frame ID / sheet ID 边界与 wrapper cache owner 的问题。
- DDS 路径涉及 DXT1 / DXT3 / DXT5。
- SpriteSheet wrapper、sheet texture vector、renderer cache、PCX surface 与 HD overlay 并非同一个 owner；某些最终 destructor / failure unwind 仍为 OPEN。
- 2015 SDL/texture path 的 cache ownership、renderer lock、failure cleanup 与 teardown 静态事实已足够支持“不照搬旧 wrapper”的裁决；本轮不再追所有 2015 destructor。

## 3. H3 PCX / HD overlay：有显式配对状态和异步 raster cache

源码：
- H3HD/src/pcx_hidpi_asset_store.h
- H3HD/src/pcx_hidpi_asset_store.cpp
- H3HD/src/pcx_hidpi_asset_catalog.cpp
- H3HD/src/hd_async_image_cache.h
- H3HD/src/hd_async_image_cache.cpp

H3 AssetStore::Request 先检查 started、native reference、native geometry、HD catalog entry，再返回明确状态：
- Stopped
- InvalidRequest
- NoNativeAsset
- GeometryMismatch
- NoHdAsset
- NativeReferenceFailed
- Ready / Queued / Pending / Busy / DecodeFailed

它不会把“HD 文件不存在”伪装成成功的空 texture；NoHdAsset 可以保留 native fallback。原生 reference 不存在、几何不匹配、native reference 获取失败和 HD 解码失败分开记账。

RequestRaster 还校验 sourceEpoch、native reference、HD image、crop geometry 和 target dimensions，然后把 raster 请求交给 AsyncImageCache。

AsyncImageCache：
- bounded worker queue；
- ready / failed entries 分开管理；
- byte budget 与 LRU eviction；
- transient failure retry/backoff；
- 不要求 UI draw path 同步进行 filesystem I/O / image decode；
- Shutdown 请求 worker stop、join worker，再清空 entries / LRU / accounting。

这比 2015 PCX + HD overlay 的简单串接更明确地处理了 pending / failed / missing / geometry mismatch / shutdown。

## 4. H3 SpriteSheet / HD 3X：typed cache 与 atomic group rollback

源码：
- H3HD/src/complete4_hd_assets3x.h
- H3HD/src/complete4_hd_assets3x.cpp
- H3HD/src/complete4_asset_manifest_v12.h
- H3HD/src/complete4_hd_typed_cache.h
- H3HD/src/complete4_hd_typed_cache.cpp

### 4.1 Manifest / frame contract

H3 HD Assets3X 使用 JSON manifest 与 3X image frame：
- 明确 3X asset path / frame mapping / crop geometry；
- FrameOverride 与 SequenceReplace 是不同操作；
- strict geometry / frame bounds；
- manifest parse 与 decode work 使用独立队列；
- 失败不会静默变成一张任意 fallback texture。

它不是 2015 PAK descriptor 的 wire/file-format 复刻；是 H3 自己的 typed 3X asset contract。

### 4.2 Typed cache owners

H3 typed cache 至少拆分：
- CpuDecodeStageOwner
- GpuSprite3XTextureOwner
- GpuBc7TextureOwner
- SpriteSheetGroupOwner

TypedLruCore 提供：
- 强类型 key / owner 分离；
- byte budget；
- evictable 与 pinned entries 分离；
- O(1) LRU bookkeeping；
- deviceGeneration；
- stale generation rejection；
- pinned bytes / retired pinned accounting；
- cache stats / budget rejection reasons；
- resource release 不在 cache lock 内执行。

SpriteSheetGroupOwner：
- 对 group frame slots 有明确 sheet ID / slot bounds；
- LoadGroupAtomic 通过 BatchTransaction 暂存；
- 所有 frame 成功才 commit；
- 任一 frame 失败或 PutSlot 失败时执行 rollback callback；
- PinnedGroup lease 保护当前消费中的 group；
- TryGetSheet 对越界 sheet ID 返回 SheetIdOutOfBounds。

代码注释明确把 2015 HD 00494290 的越界缺陷作为该边界的历史回归背景。H3 测试显式检查 sheetId=4 和 99999 越界、BatchFrameFailed、BudgetExceeded、orphan slot rollback。

### 4.3 Queue / memory / shutdown budgets

H3 HD Assets3X 明确设置：
- max pending decode queue 256；
- max staged decoded frames 64；
- max staged decoded bytes 64 MiB；
- transient I/O failure entries 256；
- transient I/O retries 3；
- max pending manifest queue 256；
- default HD Assets3X GPU budget 256 MiB；
- retained sprite quads bounded。

Shutdown 停止 decode worker、等待相关 native detours quiesce，再 reset index / cache / renderer state；不能在仍有 active detour 的情况下提前释放正在被借用的资源。

这已经是比 2015 SpriteSheet wrapper / shared texture vector 更严格的 resource owner 和 batch transaction。

## 5. H3 binary DEF：hardware cursor 专用 parser/cache

源码：
- H3HD/direct-launch/render/d3d12/complete4_hardware_cursor.h
- H3HD/direct-launch/render/d3d12/complete4_hardware_cursor.cpp
- H3HD/tests/test_complete4_cursor_def_decoder.py

该 parser / decoder 对 binary DEF cursor path 检查：
- DEF header / group / frame count；
- frame offset / frame size；
- width / height / palette / compression type；
- RLE command extent / row bounds；
- invalid/truncated commands；
- BGRA conversion / alpha mask。

Hardware cursor owner 还具备：
- bounded cursor cache（max 512）；
- LRU；
- last presented cursor protection；
- HCURSOR handle create/destroy accounting；
- destroy handle 在 lock 外执行；
- hook disable / active detour quiescence；
- Shutdown 清理 cache 和 preloaded DEF，不能让正在使用的 HCURSOR 被提前销毁。

范围限制：这是硬件 cursor 的专用 DEF path，不应声称它是通用 SpriteSheet/DEF loader。基础 DEF 资源仍由原生游戏资源系统负责。

## 6. H3 D3D12 sprite sink 与 P1-B 分开记账

源码：H3HD/direct-launch/render/d3d12/d3d12_sprite3x_sink_v1.cpp / .h。

该 sink 管理：
- D3D12 texture/upload resources；
- descriptor heap；
- upload ring / frame serial；
- deviceGeneration / targetGeneration；
- max sprites / upload bytes；
- fence completion / resource retirement；
- ComPtr 和 explicit release。

它是 P1-B 的 upload/draw/fence sink，不是 P1-A 的 disk asset catalog/cache。两层必须分开，不能把 renderer fence retire 误当成 asset manifest cache eviction。

## 7. 测试源码证据与成熟度

已找到：
- H3HD/tests/complete4_hd_assets3x_test.cpp：包括 256 MiB LRU eviction / DeviceGeneration reset 等测试。
- H3HD/tests/complete4_hd_typed_cache_test.cpp：包括 pinned lease、budget rejection、stale device generation、SpriteSheetGroupOwner bounds、atomic batch failure、orphan slot rollback。
- H3HD/tests/test_complete4_cursor_def_decoder.py：包括 truncated RLE、invalid row offsets、invalid surface masks。
- H3HD/tests/hd_native_pcx24_source_test.cpp：PCX native source 的静态约束测试。

本轮没有运行这些测试；记录为 SOURCE + TEST SOURCE PRESENT，不升级为 TESTED / BUILT / RUNTIME VERIFIED。

## 8. G123 消费判断

| 2015 机制 | H3 对照 | 决策 |
|---|---|---|
| PCX + HD x2/x3 overlay | AssetStore + native reference + HD catalog + AsyncImageCache | H3 的状态/异步/预算合同更完整 |
| Bitmap8/16 LOD fallback | H3 保留 native reference，HD overlay 缺失时显式 NoHdAsset | 不复制 2015 fallback loader |
| SpriteSheet wrapper / sheet texture vector | SpriteSheetGroupOwner + typed key + pinned group + atomic rollback | H3 更先进，不复制 wrapper |
| 2015 sheet ID/frame access | H3 TryGetSheet 明确 bounds check，并有越界测试 | 不重复追 2015 00494290 |
| DDS DXT1/3/5 | H3 HD 3X 用 PNG / BC7 / D3D12；原生 legacy formats 由 native engine 负责 | 不移植旧 DDS path |
| DEF frame decode | H3 cursor DEF parser 对 RLE/offset/palette 有严格边界；非 cursor DEF 仍由 native engine 负责 | 只保留特定格式兼容需求 |
| wrapper teardown / cache eviction | typed owner、budget、pin、generation、batch rollback、quiescence | H3 已有更明确合同 |

**本轮没有发现任何必须从 2015 复制到 H3 的通用资源所有权或缓存机制。** 2015 的具体 PCX palette、DEF RLE、DDS DXT 行为可以作为兼容测试基线，但只有在 H3 实际接管该 legacy format 且出现兼容缺口时才继续研究。

## 9. 停止条件与下一步

- STOP：2015 通用 PCX/Bitmap/SpriteSheet/DDS loader 的全量 caller / destructor census。
- STOP：2015 SpriteSheet wrapper final destructor 的无目标扩张；H3 typed cache 已有 atomic batch rollback / pin / generation / budget。
- STOP：2015 通用资源缓存 / renderer texture cache 的复制研究。
- KEEP OPEN：H3 若未来需要接管 legacy PCX palette / general DEF / DXT1/3/5 decode，再按具体格式缺口研究 2015 行为。
- 下一阶段 P1-B：对照 2015 SDL texture upload / draw / final present 与 H3 D3D12 font/sprite sinks、command queue、fence、present / resize / device lost；先确认 H3 已领先的部分，停止重复逆向。
- R2.157 NOT STARTED；本轮 build/test/runtime/GPU/performance NOT RUN。

## 10. Evidence

2015：
- P3-OFFICIAL-HD2015-RESOURCE-LOAD-AND-OWNERSHIP-CHAINS-r02.md
- P3-OFFICIAL-HD2015-FONT-UI-TEXTURE-CACHE-SDL-UPLOAD-DRAW-PRESENT-r01.md

H3：
- H3HD/src/pcx_hidpi_asset_store.h / .cpp
- H3HD/src/pcx_hidpi_asset_catalog.cpp
- H3HD/src/hd_async_image_cache.h / .cpp
- H3HD/src/complete4_hd_assets3x.h / .cpp
- H3HD/src/complete4_asset_manifest_v12.h
- H3HD/src/complete4_hd_typed_cache.h / .cpp
- H3HD/direct-launch/render/d3d12/complete4_hardware_cursor.cpp
- H3HD/direct-launch/render/d3d12/d3d12_sprite3x_sink_v1.cpp
- H3HD/tests/complete4_hd_assets3x_test.cpp
- H3HD/tests/complete4_hd_typed_cache_test.cpp
- H3HD/tests/test_complete4_cursor_def_decoder.py

## P1-B value gate superseding note

P1-B 已对照 H3 D3D12 HostUI、FontAtlas Sink 与 Sprite3X Sink。H3 custom overlay pipeline 已有 frame/device/target generation、command queue/list、swapchain、fence、upload lease、bounded upload ring、commit/abort/retire/release；停止通用 2015 SDL texture upload/cache/present 逆向。注意这是 H3 overlay path，不是整个原生 renderer 替换；2015 alpha/palette/clipping/scaling/order 仅保留为兼容参考。详细报告：P3-OFFICIAL-HD2015-R54-PRESENT-UPLOAD-H3-VALUE-GATE-r01.md。

