# M21 — OS 适配、文件包装器、CWD 与异常处理规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. `H3FileWrapper` 构造/析构与虚表（`0x00643D20`, 11 槽，全部 `STATIC_ONLY`）

> **纠偏说明**：原表误将非虚析构 `0x005FFB40` 记为 `slot0` 且遗漏 `slot2`。经 `0x00643D20` 逐槽反汇编核实：`0x005FFB20` 为构造函数（`ret 0x00`，写虚表 `0x00643D20`、清零 `[this+0x04]` 句柄与 `[this+0x108]`），`0x005FFB40` 为非虚析构函数（`ret 0x00`，若 `[this+0x04]!=0` 则调 `CloseHandle`）；另 `0x005FFB90` 为独立辅助函数 `DeleteFileIfExists`（`ret 0x00`，先 `_access 0x61A26E` 再 `DeleteFileA 0x63A198`）。

| 槽位 | 偏移 | VA | 调用约定 / 退栈 | Win32 API 底层 | 语义与注意事项 |
|---:|---|---|---|---|---|
| `slot0` | `+0x00` | `0x005FFB70` | `__thiscall` / `ret 0x00` | `CloseHandle (0x63A0C4)` | 关闭句柄、清零 `[this+0x04]`，返回 `bool (AL)` |
| `slot1` | `+0x04` | `0x005FFBC0` | `__thiscall` / `ret 0x08` | `CreateFileA (0x63A104)` | `Open(path, access)`；相对路径依赖进程当前工作目录 CWD |
| `slot2` | `+0x08` | `0x005FFB60` | `__thiscall` / `ret 0x00` | 无 | `IsOpen`，返回 `[this+0x04] != 0` (`AL`) |
| `slot3` | `+0x0C` | **`0x005FFC80`** | `__thiscall` / **`ret 0x08`** | `ReadFile (0x63A0F0)` | `Read(void* buf, DWORD size)`；成功返回实读字节数，失败返回 `0`（`neg/sbb/and`） |
| `slot4` | `+0x10` | `0x005FFC50` | `__thiscall` / `ret 0x08` | `WriteFile (0x63A114)` | `Write(const void* buf, DWORD size)`；成功返回实写字节数，失败返回 `0` |
| `slot5` | `+0x14` | `0x005FFD20` | `__thiscall` / `ret 0x08` | `SetFilePointer (0x63A1A0)` | `Seek(LONG offset, LONG base)` |
| `slot6` | `+0x18` | `0x005FFCD0` | `__thiscall` / `ret 0x00` | `SetFilePointer (0x63A1A0)` | `SeekBegin`（`FILE_BEGIN, 0`） |
| `slot7` | `+0x1C` | `0x005FFCB0` | `__thiscall` / `ret 0x00` | `SetFilePointer (0x63A1A0)` | `SeekEnd`（`FILE_END, 0`） |
| `slot8` | `+0x20` | `0x005FFCF0` | `__thiscall` / `ret 0x04` | `SetFilePointer (0x63A1A0)` | `SeekCur(LONG delta)`（`FILE_CURRENT`） |
| `slot9` | `+0x24` | `0x005FFD70` | `__thiscall` / `ret 0x00` | `SetFilePointer (0x63A1A0)` | `Tell`（`FILE_CURRENT, 0`） |
| `slot10` | `+0x28` | **`0x005FFD90`** | `__thiscall` / **`ret 0x00`** | 虚表 `slot9`/`slot7`/`slot5` | `GetFileSize`：`Tell → SeekEnd → Seek(saved, 0)`，句柄为空返回 `0` |

## 2. `0x005FFC80` 与 `0x005FFD90` 深度审计（静态调用方、副作用与实机触发边界）

- **全库构造范围**：`H3FileWrapper::ctor (0x005FFB20)` 全库仅 **2 处**调用（`0x004CB0DD` 与 `0x004CC49C`），均属于 DirectPlay 联机差量存档模块（读写 `data\orig.dat (0x677FB0)` 与 `data\diff.dat (0x677FA0)`）。
- **`0x005FFC80` (`H3FileWrapper::Read`, `__thiscall`, `ret 0x08`)**：
  - **全部静态调用方（共 3 处直接 `E8`，纠正旧文“4 处”说法）**：
    - `0x004CB123`（`0x004CAFD0` 读 `data\orig.dat`）与 `0x004CB16B`（`0x004CAFD0` 读新存档）：**完全未检查返回值**（零错误/短读检查）。
    - `0x004CC601`（`0x004CC496` 联机接收差量后读 `data\orig.dat`）：仅判 `eax != 0`（未校验 `eax == requestedSize` 短读）；若返回 `0`，立即关句柄 → 弹错 `0x4F3A60` → 调 `App::Shutdown (0x4F3690)` 强退。
  - **副作用**：推进底层 Win32 文件句柄指针并向调用方缓冲区写入字节；无全局游戏状态修改（分类：`KEEP_NATIVE` / `OBSERVE_ONLY`）。
- **`0x005FFD90` (`H3FileWrapper::GetFileSize`, `__thiscall`, `ret 0x00`)**：
  - **全部静态调用方（共 3 处直接 `E8`）**：`0x004CB109`、`0x004CB150`（`0x004CAFD0`）与 `0x004CC5D2`（`0x004CC496`，返回 `0` 则弹错 `0x4F3A60` 并调 `App::Shutdown 0x4F3690`）。
  - **副作用**：临时移动文件指针到末尾后恢复原偏移（`Tell -> SeekEnd -> Seek(saved, 0)`），正常路径保持文件偏移不变（分类：`KEEP_NATIVE` / `OBSERVE_ONLY`）。
- **Phase 2 实机触发边界（关键）**：单人模式与热座模式**永不调用** `0x005FFC80`/`0x005FFD90`。Phase 2 仅在**双实例 TCP/IP（`127.0.0.1`）DirectPlay 联机局完成第 1 回合交接**（触发 `0x4CAFD0(arg3=1)` 与接收端 `0x4CC496`）时可实机命中；若 Phase 2 仅执行单机测试，两项必须继续保留 `STATIC_ONLY (MULTIPLAYER_DELTA_ONLY)` 登记。

## 3. CWD、SEH 异常处理 (`0x0061DEE0`) 与停止清理边界

- **工作目录 (`CWD`)**：原版通过 `CRT::_chdir (0x006194D0)` 依赖游戏根目录解析 `Data/`、`Maps/`、`Games/` 相对路径；H3HD 若弹出系统文件对话框或加载外部插件，必须保证恢复原进程 CWD。
- **未处理异常过滤器 (`0x0061DEE0`, `__stdcall`, `ret 0x04`)**：
  - 实为 MSVC6 CRT `__CxxUnhandledExceptionFilter`：启动期于 `0x0061DF26` 调用 `SetUnhandledExceptionFilter (0x63A124)` 注册并将旧过滤器存于 `ds:0x006AB7F4`；退出期于 `0x0061DF37` 恢复 `ds:0x006AB7F4`。
  - 过滤逻辑：仅当 `ExceptionCode == 0xE06D7363`（MSVC C++ 异常）且 `NumberParameters == 3`、`ExceptionInformation[0] == 0x19930520` 时跳转 `terminate (0x0061D40A)`；其余异常经 `0x0062494E` 校验后链式调用 `ds:0x006AB7F4`，或返回 `0 (EXCEPTION_CONTINUE_SEARCH)`。
  - **H3HD 崩溃转储规范**：H3HD 的 MiniDump 过滤器必须链式保存并调用原过滤器（不可静默吞噬），且在 `App::Shutdown (0x004F3690)` 之前完成日志刷盘；进程终止底层仅在 CRT 存在 `ExitProcess (0x63A1C0)`（`0x618ED9`/`0x61A3FE`）与 `TerminateProcess (0x63A1B0)`（`0x618E58`）。

## 4. 静态与动态缺口区分登记（M21）

| 条目 | VA | 当前状态 | 缺口说明 |
|---|---|---|---|
| `H3FileWrapper::Read` | `0x005FFC80` | `STATIC_ONLY (MULTIPLAYER_DELTA_ONLY)` | 静态确认 `ret 0x08` 与 3 处联机差量调用方；需双实例 TCP/IP 联机实机触发 |
| `H3FileWrapper::GetFileSize` | `0x005FFD90` | `STATIC_ONLY (MULTIPLAYER_DELTA_ONLY)` | 静态确认 `ret 0x00` 与 3 处联机差量调用方；需双实例 TCP/IP 联机实机触发 |
| `H3FileWrapper` 其余 9 槽 (`slot0..2/4..9`) | `0x005FFB60..0x005FFD70` | `STATIC_ONLY (MULTIPLAYER_DELTA_ONLY)` | 静态全槽核实闭环，同属联机差量路径 |
| `__CxxUnhandledExceptionFilter` | `0x0061DEE0` | `STATIC_ONLY` | 静态确认 `ret 0x04`、注册/恢复点 (`0x61DF26`/`0x61DF37`) 与 `ds:0x6AB7F4` 链式规则 |
