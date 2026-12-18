# 2015 HD Edition EGL / ANGLE / D3D9 设备生命周期、Resize 与 Reset

## 1. backend Surface 与 SwapChain
backend Surface 由 0x10090900 分配 0x38 bytes，再由 0x10095370 构造；vtable address point 为 0x101361F0。

| slot | 偏移 | 目标 | 角色 |
|---:|---:|---:|---|
| 0 | +0x00 | 0x100953E0 | destructor |
| 1 | +0x04 | 0x100958F0 | configuration/resize forwarder |
| 2 | +0x08 | 0x10095610 | resource create/recreate |
| 3 | +0x0C | 0x10095910 | swapRect / Present |
| 4 | +0x10 | 0x10095500 | SwapChain refresh/recreate |

对象 +0x24 保存 IDirect3DSwapChain9*，+0x28 保存 backbuffer。SwapChain vtable +0x0C 是 Present，+0x14 是 GetBackBuffer，+0x24 是 GetPresentParameters。

## 2. EGLSurface post-swap resize
eglSwapBuffers export 0x100072C0 进入 EGLSurface swap。只有成功返回 EGL_SUCCESS (0x3000) 后，才进入 post-swap client-rect 检查。

检查条件包括 EGLSurface DWORD +0x44 为 0、HWND 不是 iconic/minimized，再调用 GetClientRect 比较 client rectangle 与 backend 当前尺寸。

尺寸变化时，EGLSurface byte +0x48 选择：
- +0x48 = 0：走 0x10001C20，调用 backend Surface slot +0x04，更新现有 Surface。
- +0x48 != 0：走 0x10001A90，调用 backend Surface slot +0x08，重建 Surface。

+0x44 gate 和 +0x48 mode byte 的 writer/语义名称仍 OPEN。主 EXE 创建窗口时没有 RESIZABLE bit，不等于 EGL 内部不存在尺寸检查；也不能反过来宣称 runtime resize 已通过。

## 3. ANGLE 默认 Renderer9 / D3D9 HAL 创建

在 bundled SDL2/libEGL/libGLESv2 路径且没有 SDL_VIDEO_GL_DRIVER / SDL_VIDEO_EGL_DRIVER override 的条件下：

1. SDL2 调用 eglGetDisplay(0)，随后 eglInitialize。
2. libEGL Display constructor 将 native-display 值 0 存入 Display +0x04/+0x08。
3. eglInitialize 经 libEGL → libGLESv2 Ordinal 177，把 Display +0x04（0）传给 ANGLE renderer factory。
4. Ordinal 177 对 native-display 0 选择 Renderer9；只有特殊 sentinel 0xFFFFFFFE / 0xFFFFFFFD 选择 Renderer11。前者在 Renderer11 init failure 时可回退 Renderer9；后者失败则返回 null。
5. Renderer9 constructor 0x1008DCD0 设置 adapter index 0、device type 1（D3DDEVTYPE_HAL）。
6. Renderer9.virtual_4 0x100920B0 先执行 D3DCompile prerequisite，再尝试 Direct3DCreate9Ex；Ex 不可用或创建失败时回退 imported d3d9.dll!Direct3DCreate9（IAT 0x1012515C，SDK version 0x20）。
7. ANGLE 创建 1×1 的 AngleHiddenWindow（HWND_MESSAGE parent），构造 1×1 windowed D3DPRESENT_PARAMETERS，backbuffer count 1。
8. 调用 IDirect3D9::CreateDevice（COM vtable +0x40），adapter 0、HAL、behavior flags 0x852；在符合条件的失败 HRESULT 下以 0x822 重试，部分 HRESULT 直接失败。

Renderer11 是 DLL 内的真实替代实现：加载 dxgi.dll/d3d11.dll 并调用 D3D11CreateDevice；但 bundled baseline native-display=0 走 Renderer9，不应把“存在 D3D11 代码”误写为默认使用 D3D11。

以上是静态控制流，不是当前机器运行时已创建 D3D9Ex、D3D9 或 D3D11 device 的观察。
## 4. Renderer9 Device Lost 与 EGLContext fanout
- D3D9Ex 分支调用 IDirect3DDevice9Ex::CheckDeviceState（vtable offset +0x200）。
- D3D9 fallback 调用 IDirect3DDevice9::TestCooperativeLevel（offset +0x0C）。
- failed HRESULT 时写 Renderer9 +0x3C = 1，再调用 Renderer9 slot +0x6C / 0x10093620。
- 0x10093620 读取 Renderer9 +0x04 的 EGLDisplay pointer，再进入 EGLDisplay slot 0 / 0x100057C0，向 EGLContext children fanout。
- EGLContext Lost consumer 是 ANGLE 内部 error-latch 路径；没有证明它直接调用 Reset。

## 5. Reset 是独立路径
Renderer9 Reset state machine 为 0x10093C40；当前报告映射为 Renderer9 vtable base 0x10135E14 的 slot 2 / offset +0x08。

有界直接调用者：
- cleanup helper 0x1008DFC0。
- callsite 0x1008E029 → 0x10093C40。

Reset 路径包含 pre-reset release helper 0x10093B20、D3D9 Reset slot +0x40 或 D3D9Ex ResetEx slot +0x210，以及成功后的 post-reset resource recreation 0x10093060。

Lost poller → EGLDisplay fanout 与 cleanup helper → Reset 是两条分开的静态路径。没有证据证明 EGL_CONTEXT_LOST 自动进入 Reset，也没有证据证明 Lost 自动触发 terminate。

## 6. SDL VideoDevice 与退出
SDL2 Windows VideoDevice factory 安装 GL unload callback：
- VideoDevice global 0x100ABED0。
- Windows factory 0x1008EDA0 创建/初始化 VideoDevice。
- VideoDevice +0x90 = 0x10095C50 是 GL unload callback。
- SDL_GL_UnloadLibrary 0x100051E0 → DYNAPI pointer 0x100A780C → implementation 0x10086630 → VideoDevice +0x90 → EGL function table +0x1C / eglTerminate。

另一个 VideoDevice +0xB4 callback 位于 SDL_VIDEO_ALLOW_SCREENSAVER policy 的 init/quit 路径，受 +0xE4 guard 控制。它与 GL unload +0x90 是不同 callback slot；+0xB4 的 target/writer 仍 OPEN。不能把普通 VideoQuit +0xB4 路径直接等同于 EGL terminate。

主 EXE quit 路径 0x004F6420 在创建 guard 设置时调用 0x00543F80，先 DestroyRenderer (0x00544067)，再 DestroyWindow (0x00544073)。OpenGL window destroy 可进入 SDL GL unload；实际 runtime EGL terminate 未观察。

## 7. R17 Main EXE / EGL / Reset correlation

- homm3.ini 的 FULLSCREEN 由 0x00485BA0 读取，并由 0x00544080 在 SDL_CreateWindow 时消费。Windowed flags 为 0x2002，fullscreen flags 为 0x2003；两者均未设置 SDL_WINDOW_RESIZABLE (0x20)。
- 30ms timer callback 0x004FA7F0 使 GL context current、pump/drain SDL events；事件队列为空时进入 frame renderer 0x00487320。被检查的窗口事件分支处理 10/11/12，没有显式 RESIZED(5)/SIZE_CHANGED(6) 分支。
- Main SDL_RenderPresent callsites 为 frame path 0x00487735 和初始化 0x005447BB。正常退出静态顺序为 SDL_DestroyRenderer 0x00544067 → SDL_DestroyWindow 0x00544073；OpenGL window destroy 可进入 SDL GL unload / EGL terminate 条件链，runtime invocation 未观察。
- 主 EXE 的 SDL2 import table 有 76 项；R16 decrypted-text Ghidra pass 中 74/76 项有 code references。直接 window resize/fullscreen API imports 缺席不排除 indirect/dynamic dispatch。
- EGL 内部 post-swap client-rect 检查只在 swap 成功 (0x3000)、EGLSurface +0x44 == 0 且 HWND 非 iconic 时进入；+0x48 == 0 选择 backend slot +0x04 更新现有 Surface，非零选择 +0x08 重建 Surface。字段 writer/语义仍 OPEN。
- Renderer9 Lost poller → EGLDisplay/EGLContext fanout 与 cleanup helper 0x1008DFC0 → Reset 0x10093C40（callsite 0x1008E029）是两条独立静态路径；没有 Lost-to-Reset edge 证据。

## 8. 状态
已静态映射：SwapChain Present、Surface refresh、post-swap resize/recreate 分支、Renderer9 Lost fanout、独立 Reset caller、SDL VideoDevice GL unload 和主程序正常销毁顺序。

仍 OPEN / NOT RUN：EGLSurface +0x44/+0x48 writer/语义；backend slot +0x04/+0x08 的完整具体实现和 SwapChain refresh 关系；Display virtual_4 上层 caller；Lost-to-Reset、Lost-to-terminate trigger；+0xB4 callback target；runtime Resize/Fullscreen/Device Lost/Reset/ResetEx/GPU output/game acceptance。