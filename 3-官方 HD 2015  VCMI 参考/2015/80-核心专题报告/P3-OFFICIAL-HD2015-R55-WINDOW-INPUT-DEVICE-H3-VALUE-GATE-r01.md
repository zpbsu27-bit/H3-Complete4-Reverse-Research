# P3 / Official HD 2015 — R55 Window / Input / Device Lifecycle H3 Value Gate

- 状态：P2-VALUE-GATE-PARTIAL-CLOSED / STOP-RESIZE-DEVICE-REVERSE / DPI-UNKNOWN
- 目标：对照 H3 当前 Resize / Input / Modal / DeviceLost / Recover / DPI 能力，判断 2015 P2 剩余静态逆向是否还有增量价值。
- 2015 固定样本：HOMM3 2.0.exe，3,595,896 bytes，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- H3 当前仓库：\H3，branch main。只读查看；未修改 H3 源码。
- H3HD Complete4 4.0、H3Net 3.45、2015 2.0 是不同目标；本报告只作源码架构对照，不迁移 native VA / ABI。

## 1. 裁决摘要

H3HD / Complete4 4.0 已有明确的：
- D3D12 HostUI Resize / DeviceLost / Recover / Drained 生命周期；
- frame/device/target generation 与 fence retirement；
- IME / keyboard / focus / window-subclass lifecycle；
- feature input context 中 foreground / textInput / modalBlocked 等 fail-closed gate；
- modal callback lease / post-modal revalidation / detour quiescence。

因此，**停止继续扩展 2015 的通用 Resize / Lost / Reset / Modal / keyboard-input 逆向**。H3 的资源与 callback 生命周期合同更清晰。

**High DPI 仍是 UNKNOWN，而不是 H3 已完成或 2015 更先进。** 本轮在 H3HD bounded source scan 中没有找到 WM_DPICHANGED / GetDpiForWindow / SetProcessDpiAwarenessContext / per-monitor DPI awareness 的明确处理；在当前已落盘的 R2.156 2015 evidence 中也没有找到 SDL_WINDOW_ALLOW_HIGHDPI / SDL_GetDisplayDPI / SDL_GL_GetDrawableSize 等明确证据。缺少命中不等于证明整个程序绝对没有 DPI 行为。没有具体 DPI 缺陷或 runtime reproduction 前，不启动大范围 DPI 逆向。

## 2. H3 D3D12 HostUI：Resize / DeviceLost / Recover / Drained

源码：
- H3HD/direct-launch/render/d3d12/d3d12_hostui_runtime.h
- H3HD/direct-launch/render/d3d12/d3d12_hostui_runtime.cpp
- H3HD/direct-launch/render/d3d12/d3d12_font_atlas_sink_v1.cpp
- H3HD/direct-launch/render/d3d12/d3d12_sprite3x_sink_v1.cpp

已确认的状态合同：
- HostUI runtime 持有 runtime state、deviceGeneration、targetGeneration、frameSerial。
- command queue / command list / swapchain resources 由 D3D12 runtime owner 管理。
- Resize / DeviceLost / Recover / Drained / Stop 是显式状态转换。
- resize / recover 需要先处理在途 GPU work，再替换 target/device-bound resources。
- FontAtlas 与 Sprite3X sink 使用 ComPtr、upload lease、frame/device/target generation 和 fence retirement。
- 不在 GPU 仍可能读取 upload/resource 时提前释放；generation mismatch 不会把旧 device 的资源重新发布给新 device。

这比只追踪 SDL window/renderer pointer 和 texture destroy 顺序更完整。停止 2015 resize/reset 的无目标 XREF 扩张。

## 3. H3 输入与 Modal 生命周期

源码：
- H3HD/src/complete4_ime_chat_input.h
- H3HD/src/complete4_ime_chat_input.cpp
- H3Feature/src/d_native_adventure.h
- H3Feature/src/complete4_learning_native_v1.h
- H3Feature/src/native_admission.h

已确认：
- Complete4ImeChatService 通过 bootstrap bridge 配置，并在 host admitted 路径接入 window subclass。
- 输入路径覆盖 WM_IME composition、DBCS Backspace、Enter / Tab / Escape、focus loss / activation 清理和 code-page-aware commit。
- 输入服务有 active state / shutdown quiescence，不把 subclass detach 与 active callback teardown 混为一谈。
- H3Feature 的 FeatureInputContext 把 foreground、textInput、modalBlocked 等状态作为业务操作前置 gate。
- Modal choice 使用 callback source validation、ContextKey revision、manager identity、visit/prompt generation、post-modal revalidation 和 reentrancy guard。

这些机制已经超出 2015 单纯 child event dispatch / magic modal return code 的生命周期合同。停止通用 2015 Modal / input callback 逆向。

## 4. High DPI：保持 OPEN，不做无证据结论

本轮 bounded source search：
- H3HD：未找到 WM_DPICHANGED、GetDpiForWindow、SetProcessDpiAwarenessContext、DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 的明确命中。
- 当前 R2.156 2015 evidence：未找到 SDL_WINDOW_ALLOW_HIGHDPI、SDL_GetDisplayDPI、SDL_GL_GetDrawableSize 的明确命中。

这只说明当前已检索范围没有直接证据，不证明程序绝对没有通过 manifest、SDL 初始化参数或外部 host 设置 DPI mode。

若后续确实需要高 DPI：
1. 先固定 H3HD 4.0 与 2015 2.0 的 manifest / process DPI awareness 身份；
2. 再比较 logical size、drawable size、window client rect、mouse coordinate conversion；
3. 只有发现真实的 coordinate / scaling discrepancy，才追对应 2015 message path。
不因为“P2 清单里写了 High DPI”就继续反编译无关函数。

## 5. 价值判断

| P2 子项 | H3 当前源码 | 决策 |
|---|---|---|
| Resize | D3D12 HostUI explicit state + targetGeneration + fence | STOP generic 2015 reverse |
| DeviceLost / Recover | explicit device generation / resource rebuild / Drained | STOP generic 2015 reverse |
| Input / IME | window subclass / IME / DBCS / code page / quiescence | STOP ordinary 2015 input reverse |
| Modal | typed callback owner / revision / revalidation | STOP magic callback census |
| Window detach / hook teardown | active callback / detour quiescence | STOP generic 2015 detach reverse |
| High DPI | no explicit bounded-source proof either side | UNKNOWN / KEEP OPEN only if a concrete need appears |

## 6. 验收边界

- H3 source review：完成；本轮未修改 H3 源码。
- H3 build/test/runtime：NOT RUN。
- 2015 runtime / window resize / device lost / high DPI reproduction：NOT RUN。
- GPU capture / pixel comparison / performance：NOT RUN。
- R2.157 NOT STARTED。
- P2 当前裁决为 PARTIAL CLOSED：Resize / DeviceLost / Recover / Input / Modal 的通用逆向停止；High DPI 保持 UNKNOWN。

## 7. 下一步

- 若没有具体 high-DPI defect，停止 P2 静态扩张。
- P3 runtime/performance 只有在隔离条件和可重复测量条件具备后启动；本轮不运行游戏。
- H3Net 3.45 native chat send slot / flags 仍因 exact 3.45 EXE identity 未固定而 OPEN；不使用 2015 2.0 或 Complete4 4.0 代替。
- 可向 G123 交付的当前结论是：优先沿用 H3 已有 D3D12 generation/fence、IME/window-subclass quiescence、typed modal event contracts；2015 只作为格式/像素兼容行为参考。
