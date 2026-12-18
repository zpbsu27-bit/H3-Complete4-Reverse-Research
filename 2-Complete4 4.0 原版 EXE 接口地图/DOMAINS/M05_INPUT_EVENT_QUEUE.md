# M05 — 窗口消息、键鼠输入与事件队列规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 主窗口过程与核心输入单例

- **真实 `WndProc`**：**`0x004F7C00`**（`__stdcall`, `ret 0x10`，由 `0x004F7ADE` 写入 `WNDCLASSA.lpfnWndProc` 后调用 `RegisterClassA`）。
  - 关键分支：激活/失焦时调用音频/视频暂停与恢复（`0x59AC00`/`0x599B90`/`0x59A3F0`/`0x599C40`/`0x597850`/`0x5977A0`/`0x50DA20`）；键盘消息转发 `0x004EC0E0` / `0x004EC290`；菜单命令走 `0x004F8060`；窗口关闭触发 `0x004F3690`。
- **`g_InputMgr (0x006994E0, vtable 0x0063FE10)`**：
  - `+0x34`：激活标志（`== 1` 时队列工作）
  - `+0x38`：64 槽 × 32B 环形事件缓冲（总长 `0x800`）
  - `+0x838`：`read_idx`（`0..63`）；`+0x83C`：`write_idx`（`0..63`）；`+0x840`：重入保护标志（`PushEvent 0x004ECC00` 检查并置 `1`/`0`）
  - `+0x848`：扫描码转字符表；`+0x950`：字符转码抑制标志
- **`g_MouseMgr (0x00699260, vtable 0x00640028)`**：
  - `+0x78`：`CRITICAL_SECTION`（`0x50CBB0` 初始化 / `0x50CBD0` 销毁），保护光标切换 `0x50CCA0`、软件光标绘制 `0x50CD90` 与显隐 `0x50D540`/`0x50D5B0`。

## 2. 完整输入调用链

1. **生产端**：`WndProc (0x004F7C00)` 接收 Win32 键鼠消息，经 `0x004EC0E0`/`0x004EC290` 与 `InputManager::PushEvent (0x004ECC00)` 写入 `+0x38[write_idx]`（`PushEvent` 同时调 `MouseManager::GetClientCursorPos 0x0050D500` 与 `GetAsyncKeyState` 采集 Ctrl=`0x4`/Alt=`0x20`/Shift=`0x1` 至 `msg+0x0C`）；队满时推进 `read_idx` 丢弃最旧事件。
2. **消费端**：`PopEvent (0x004EC590, ret 0x4)` / `GetEventAndTranslate (0x004EC640, ret 0x4)` 先调 `Poll (0x004ED490)` → 出队 32B `H3Msg` → 若 `type == 1` 且 `[+0x950] == 0` 调 `TranslateScanCode (0x004EC6F0)`。
3. **分发端**：`ExecutiveManager::RunLoop (0x004B0E40)` → `topMgr->vtable[2](msg)`；模态窗口由 `HeroWindowManager::RunModal (0x00602520)` → `MouseManager::vtable[2]` → `DispatchToTopDlg (0x005FEDE0)`。

## 3. H3HD 开发边界

- **原生可消除工作**：`MouseManager::DrawCursor (0x0050CD90)` 持 `+0x78` 锁并直接调 `FlipOrBlitPrimary (0x006001D0)` 重画软件光标；H3HD 使用 GPU/硬件光标时可完全跳过其表面 Blit。
- **必须保留的原生行为**：
  1. 必须保留 `InputManager::Poll (0x004ED490)` 的周期消息泵心跳。
  2. `MouseManager::GetClientCursorPos (0x0050D500)` 与 `WndProc` 鼠标坐标必须逆映射到原生逻辑坐标系，保证 `HitTestHex (0x004647A0)` 与 UI 命中正确。
  3. 严禁跨线程无锁写入 `InputManager` 环形队列或绕过 `MouseManager+0x78` 临界区。

## 4. `WndProc (0x004F7C00)` 完整 `WM_*` 分发总表

- `WM_QUIT (0x12)` → `0x4F7DA5 -> 0x4F3690`（全局有序关闭链）。
- `WM_ERASEBKGND (0x14)` → 直接返回非零，禁止 GDI 背景擦除闪烁。
- `WM_ACTIVATEAPP (0x1C)` → 失焦时调用音频暂停 (`0x59AC00`/`0x599B90`)、视频暂停 (`0x597850`)、光标恢复 (`0x50DA20`)；重新激活时对应恢复 (`0x59A3F0`/`0x599C40`/`0x5977A0`)。
- `WM_KEYDOWN (0x100)` / `WM_KEYUP (0x101)` → `0x004EC0E0`（键盘事件入队）。
- `WM_COMMAND (0x111)` → `0x004F8060`（窗口菜单命令：F4 全屏切换 `0x9C49`、退出、关于）。
- `WM_MOUSEMOVE..WM_RBUTTONDBLCLK (0x200..0x206)` → `0x004EC290`（鼠标事件入队）。
