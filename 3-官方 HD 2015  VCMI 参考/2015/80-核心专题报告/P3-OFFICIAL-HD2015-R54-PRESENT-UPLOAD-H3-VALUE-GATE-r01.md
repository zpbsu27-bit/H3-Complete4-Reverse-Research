# P3 / Official HD 2015 — R54 Upload / Draw / Present H3 Value Gate
- 状态：P1B-VALUE-GATE-CLOSED-FOR-H3-CUSTOM-OVERLAY / STOP-GENERIC-2015-SDL-PRESENT-REVERSE / P2-NEXT
- 目标：对照 2015 SDL texture upload / draw / present 与 H3 当前 D3D12 HostUI / FontAtlas / Sprite3X sinks，判断是否有值得继续逆向的机制。
- 2015 固定样本：HOMM3 2.0.exe，3,595,896 bytes，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- H3 当前仓库：\H3，branch main；本轮只读，无源码修改。
- H3HD Complete4 4.0 与 H3Net 3.45 是不同目标；本报告只比较 H3HD / Complete4 4.0 自研 D3D12 HostUI / overlay pipeline，不把它冒充 2015 2.0 的同一 renderer ABI。

## 1. 裁决摘要

**H3HD / Complete4 4.0 的自研 HostUI / font / Sprite3X overlay pipeline 已经比 2015 SDL texture upload/draw/present 更现代；不需要为了复刻 SDL surface-to-texture、texture cache 或 present wrapper 而继续逆向 2015。**

但必须限定比较范围：
- H3 D3D12 HostUI 是 custom UI / font / Sprite3X overlay 的 rendering path，不等于整个原生游戏 renderer 已经被 D3D12 全面替换。
- H3 的 base game/native rendering 仍可由原生游戏路径负责；D3D12 sinks 负责明确接入的 HD overlay submissions。
- 因此本轮结论是“自研 overlay pipeline 的上传/同步/销毁合同 H3 更先进”，不是“2015 所有原生像素行为都已被 H3 替换”。

## 2. 2015 2.0：SDL texture / draw / present 已有静态证据

来源：P3-OFFICIAL-HD2015-FONT-UI-TEXTURE-CACHE-SDL-UPLOAD-DRAW-PRESENT-r01.md。

已记录的典型链：
1. PCX / surface decode 得到 CPU surface。
2. HD overlay / SpriteSheet / DDS 资源被装配到 renderer texture。
3. renderer texture cache 按资源/名称复用 texture。
4. draw path 从 wrapper 取 texture，按 source/destination rectangle、alpha / palette / clipping 等参数提交。
5. SDL_RenderPresent 提交当前 renderer backbuffer。

2015 的 cache、surface、texture wrapper、renderer lock 和 SDL lifecycle 分散在多个 owner；前一份报告已经把其资源所有权和部分销毁路径单独记录。R54 不重复扩展这些旧函数的 XREF。

## 3. H3 D3D12 HostUI Runtime：显式 frame / device / target / fence 状态

源码：
- H3HD/direct-launch/render/d3d12/d3d12_hostui_runtime.h
- H3HD/direct-launch/render/d3d12/d3d12_hostui_runtime.cpp

H3 HostUI Runtime 维护：
- runtime state；
- deviceGeneration / targetGeneration；
- frameSerial；
- command queue / command list / swapchain resource owners；
- fence value / completed fence；
- Resize / DeviceLost / Recover / Drained / Stop 等状态转换。

Present path 不只是调用一个 SDL present wrapper；它将当前 frame、target、device generation 和 GPU completion fence 作为提交合同的一部分。Resize / recover / device-lost path 需要先处理在途 GPU work，再重建 target/device-bound resources。

这使资源生命周期与“GPU 是否已经完成读取”明确绑定，而不是依赖 renderer cache 当前是否还有一个 CPU wrapper pointer。

## 4. H3 FontAtlas Sink：upload resource 与 submission lease 分离

源码：
- H3HD/direct-launch/render/d3d12/d3d12_font_atlas_sink_v1.cpp
- H3HD/src/complete4_font_pipeline.h
- H3HD/src/complete4_font_cpu_atlas.cpp

已观察到：
- CPU FontAtlasSubmission 带 fontEpoch / atlasGeneration / contentRevision。
- D3D12 sink 校验 submission 与当前 device/target generation。
- 创建/更新 D3D12 texture 与 upload resource。
- 通过 command list copy / resource state transition 提交。
- upload bytes lease 和 ComPtr owner 分开管理。
- fence 未完成前保留仍可能被 GPU 读取的资源。
- device lost / generation mismatch 不会把旧 generation 资源重新发布给新 device。

这比 2015 将 SDL texture wrapper / CPU surface / cache entry 混合管理更明确。

## 5. H3 Sprite3X Sink：bounded upload ring 与 fence retirement

源码：
- H3HD/direct-launch/render/d3d12/d3d12_sprite3x_sink_v1.h
- H3HD/direct-launch/render/d3d12/d3d12_sprite3x_sink_v1.cpp

已观察到：
- 每帧 Sprite3X submission 有 frameSerial、deviceGeneration、targetGeneration。
- 对 sprite count、upload bytes、viewport、frame identity 做输入边界校验。
- 维护 upload ring / descriptor heap / GPU resources。
- 使用 ComPtr 持有 D3D12 objects。
- 提交后按 fence retire，不在 GPU 仍可能读取时提前释放 upload/resource。
- 支持 abort / commit / retire / release 等不同阶段。
- 资源预算或 generation 不匹配时显式失败，不以半成品资源继续绘制。

该 sink 是 renderer submission owner，不是 P1-A 的 disk asset cache；R53 已单独核对 asset cache。

## 6. 对 2015 机制的价值判断

| 2015 SDL 机制 | H3 D3D12 对照 | 决策 |
|---|---|---|
| surface -> texture upload | D3D12 FontAtlas / Sprite3X upload resource | H3 自研 overlay 更先进 |
| renderer texture wrapper cache | R53 typed asset owners + D3D12 sinks | 不复制旧 wrapper |
| draw call 提交 | frameSerial / targetGeneration / command list | H3 有更明确 frame contract |
| SDL_RenderPresent | HostUI present / command queue / fence | H3 overlay pipeline 更先进 |
| texture destroy | ComPtr + fence retirement + device generation | 不复制 SDL lock/destroy 逻辑 |
| resize / device reset | HostUI Resize / DeviceLost / Recover / Drained | 转 P2 做生命周期 value gate |
| blend / palette / clip / pixel compatibility | H3 不一定逐像素复刻 2015 | 仅作为兼容测试基线，需实际差异触发 |

**本轮没有发现需要从 2015 SDL upload/draw/present 机制移植到 H3 的通用架构。** 2015 特有的 alpha/palette/clipping/scaling/ordering 只保留为视觉兼容行为；没有 runtime/pixel comparison 前，不声称两者像素等价。

## 7. 验收边界

- H3 D3D12 HostUI / FontAtlas / Sprite3X source review：完成。
- H3 build/test/runtime：本轮未运行。
- 2015 game launch / GPU capture / pixel diff / frame pacing / performance：NOT RUN。
- 本轮未修改 H3 生产源码、资源、构建配置或二进制。
- R2.157 NOT STARTED。

## 8. 下一步 P2 value gate

先检查 H3 当前：
- Resize / DPI / window target lifecycle；
- DeviceLost / Recover / Drained；
- input capture / modal / text input gating；
- native hook detach / active callback quiescence。

再决定 2015 Window/Input/Device lifecycle 是否有 H3 尚未覆盖的特定行为。H3 若已更完整，停止 P2 对应的 2015 逆向。

## P2 value gate superseding note

P2 已对照 H3 D3D12 HostUI Resize/DeviceLost/Recover/Drained、Complete4ImeChatService window subclass/IME/DBCS/focus cleanup/quiescence 和 H3Feature modal/input gates。停止通用 2015 Resize/Lost/Reset/Modal/input callback 逆向。High DPI 在当前 bounded source/evidence scan 中双方都没有明确直接证据，保持 UNKNOWN；只有具体 requirement 或 runtime discrepancy 才重开。详细报告：P3-OFFICIAL-HD2015-R55-WINDOW-INPUT-DEVICE-H3-VALUE-GATE-r01.md。

