# 2015 HD Edition 原生画面、HD 接管与 Present 链

## 1. 主线概览
官方 2015 HD Edition 的显示链不是一个单独的 D3D9 Present 函数，而是多个层次协作：

原版 screen / Bitmap16 更新
→ dirty-rectangle pixel processing
→ HD screen texture
→ render/update queue
→ 主 EXE SDL_RenderCopy / SDL_RenderPresent
→ SDL2 OpenGLES2 renderer
→ SDL_GL_SwapWindow
→ libEGL eglSwapBuffers
→ ANGLE backend Surface
→ IDirect3DSwapChain9::Present。

必须区分原始像素生产、HD 纹理接管、SDL 最终输出和 D3D9 swap-chain Present。

## 2. SDL 事件与帧调度
主程序注册 30ms SDL timer callback 0x004FA7F0。该 callback 在需要时调用 SDL_GL_MakeCurrent，调用 SDL_PumpEvents，通过 SDL_PeepEvents 排空事件，分派键盘/鼠标/窗口事件；当事件队列为空时调用 0x00487320 进行帧渲染，再进入帧尾更新。

30ms 是 timer callback 注册间隔，不等于实测游戏帧率或固定 33.3 FPS。

## 3. 原版画面如何进入 HD 屏幕纹理
0x005BDED0 是正常 screen dirty-rectangle 更新入口：
1. 将更新矩形裁剪到原版游戏屏幕边界。
2. 获取 Window Manager 的 screen bitmap。
3. 将有效区域交给 0x00543AE0。

另有 0x005BED10、0x005BE730、0x005BE1A0 等全屏/效果/动画区域 producer；它们也进入 0x00543AE0。

关键 handoff：
- 0x00543AE0：screen surface / Bitmap16 区域处理和 HD texture 合成入口。
- 0x00543A40：16-bit Surface row-copy helper。
- 0x00489DA0：GL textured-quad render-to-target wrapper。
- 0x004A2200：shader/texture draw primitive。
- HD screen texture global：0x00681368。
- 更新队列 append：0x00508AB0。
- 0x00544970：render/update queue consumer，消费更新并调用 0x00487320。

这是当前最强的原版画面进入 HD renderer 静态证据。它不代表所有 pixel producer 和 takeover 条件已经全部枚举。

## 4. HD / SD 显示模式切换
0x00486AE0 是 HD/SD screen texture mode switcher。它会更新 mode-switch lock 和 transition 状态、设置目标显示模式、重置 frame counter、设置 transition frame limit 0x1E（30），执行 cursor/redraw 工作，并在过渡完成后清除 transition flag。

相关状态：
- 0x00681323：mode-switch lock。
- 0x006812B7：transition-in-progress。
- 0x006812DC：transition frame counter。
- 0x00681388：transition frame limit。
- 0x0068135B：target mode。
- 0x00671374：screen texture mode state。

显示切换是多步状态迁移，不是单个 boolean。正常启动时 0x00671374=1，对应 HD screen texture 分支。

## 5. 应用层 frame Present
0x00487320 是主 EXE 的 SDL render/present owner：
- SDL_RenderClear 清理目标。
- SDL_RenderCopy 复制 screen / HD screen / video textures。
- 执行 overlay/blend work。
- 通过 SDL_RenderPresent IAT 0x00600450 提交帧，调用点 0x00487735。
- 初始化阶段另有一次 Present，调用点 0x005447BB。

普通 HD startup 路径使用 0x00681368 的 HD screen texture。legacy SD branch 使用 0x006812F0，通过 0x0049F510 的 SDL_UpdateTexture 路径更新。Video texture branch 由独立 video globals 控制，不应并入游戏 screen producer。

## 6. SDL → EGL → ANGLE → D3D9 最终输出
静态主路径：
SDL_RenderPresent → SDL2 GLES2 renderer Present callback → SDL_GL_SwapWindow → eglSwapBuffers（libEGL export 0x100072C0）→ EGLSurface swap dispatch → ANGLE backend Surface → IDirect3DSwapChain9::Present。

backend Surface：
- allocator 0x10090900 分配 0x38 bytes。
- constructor 0x10095370 初始化对象。
- vtable address point 0x101361F0。
- object +0x24 是 IDirect3DSwapChain9*。
- backend slot 3 / +0x0C 目标 0x10095910，负责 swapRect/Present。
- SwapChain vtable +0x0C 是 IDirect3DSwapChain9::Present。

不要误写成 IDirect3DDevice9::Present。有界 Renderer9 vtable scan 未发现 Device Present +0x44 调用。

## 7. R17 Main EXE / EGL resize correlation

- FUN_004FA7F0 使 GL context current、pump/drain SDL events；事件队列为空时调用 FUN_00487320，再进入 frame-tail update。
- 主 EXE 的 SDL_RenderPresent frame callsite 为 0x00487735；初始化阶段另有 0x005447BB。SDL_RenderPresent 是 void API，主 EXE 不取得底层 SwapChain Present HRESULT。
- 成功的 eglSwapBuffers（EGL_SUCCESS 0x3000）之后，libEGL 才执行 HWND client-rect 检查；EGLSurface +0x44 与 +0x48 控制是否检查以及 backend Surface resize/recreate 分支，具体见 05-设备生命周期Resize与Reset.md。
- Present 静态链最终落在 IDirect3DSwapChain9::Present，不是 IDirect3DDevice9::Present。

## 8. 当前边界
- screen dirty-rect → HD texture → update queue → SDL Present 主干已静态映射。
- 特殊 pixel producer、视频帧和所有 HD takeover conditions 仍 OPEN。
- SDL_RenderPresent 返回 void；主 EXE 不从该返回值取得底层 SwapChain Present HRESULT。
- 没有 runtime frame capture、GPU capture、Present timing、画面正确性或帧率验收。R17 的 main-EXE 与 EGL 结果仍为静态证据，不证明 runtime resize/fullscreen 或 GPU Present。