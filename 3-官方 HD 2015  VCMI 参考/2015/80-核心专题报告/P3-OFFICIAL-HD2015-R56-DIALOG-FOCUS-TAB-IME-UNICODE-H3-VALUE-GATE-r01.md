# P3 Official HD 2015 R56 — Dialog Current-Child / Focus / Tab / IME / Unicode H3 Value Gate

队列：R2.156 / P0-B bounded closeout
状态：R56 CLOSED / STATIC-ONLY / NO NEW H3 REQUIREMENT
P0-B 总体状态仍为 STATIC PARTIAL / RUNTIME OPEN；R2.157 NOT STARTED。

## 1. 裁决摘要

R56 核对 2015 Dialog +0x3C current-child ID 与 keyboard focus、Tab traversal、IME / Unicode text-input owner 的关系，并对照 H3 Complete4ImeChatService / FeatureInputContext。

- Dialog +0x3C 是 Modal child event dispatch 的 current-child ID / priority selector。Modal loop 优先把事件送给 ID 匹配的 Child；未处理时再遍历其他 Child。它可能影响键盘事件的先后顺序，但不是 Win32 HWND focus handle，也不是 IME composition owner。
- DAT_0068B074 是独立 Child pointer。现有证据显示它由 hit-test transition 更新，并触发 parent notification；不能与 Dialog +0x3C 合并，也不能直接称为 keyboard focus。
- 2015 ChatEdit 的 Tab filter 会消费 Tab；没有证据表明这些过滤器执行通用焦点循环或顺序导航。
- 已研究的 2015 ChatEdit consumer 是 char / byte-buffer 路径。官方 EXE 使用 ToAsciiEx 与 SDL event queue；SDL2.dll 本身具有 IMM32 / SDL text-input 能力，但没有找到游戏 EXE 将 SDL_StartTextInput / SDL_StopTextInput / SDL_SetTextInputRect 接到该 ChatEdit consumer 的直接证据。
- H3 Complete4 4.0 已有显式 HWND / session / editor / lifetime 输入所有权、IMM32 composition、WM_UNICHAR / WM_CHAR 处理、focus-loss cleanup、callback re-entry / deferred teardown；FeatureInputContext 另有 foreground / textInput / modalBlocked hotkey gate。

决策：不移植 2015 Dialog +0x3C 或 DAT_0068B074；不新增通用焦点循环或 IME owner。保留 2015 行为作为兼容参考。没有具体 H3 缺口时停止该分支的无目标扩张。

## 2. 固定样本与 H3 源码身份

2015 官方 HOMM3 2.0.exe：3,595,896 bytes；SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
静态解密分析 PE：3,595,896 bytes；SHA-256 229E843392D91DA6CAA25C0B27F52E397494E79C3B899BE1F81CC34BFFF391AF。
R16 decrypted .text：2,091,008 bytes；SHA-256 61DB064AEB4561411CD91E54A8E34FF00BFD6B5BE4649AF8370DF3D008DD7237。
官方 SDL2.dll：724,584 bytes；SHA-256 04CBCB80CE445D7A63D600CFE9A369B74E511417D3AE225F2B4993CE662F66D0。
所有 2015 VA 均只绑定该官方 2.0 样本及其静态解密映像，不得跨版本套用。

H3 当前只读对照：branch main。R56 初始 pin 为 1c2f9d707f0e763f201e6cefb4b4aff4f93f08b5；研究期间其他 owner 将 R91 提交到 main。R56 pin 到 R91 的 scoped diff 仅涉及 complete4_d3d12_bootstrap_bridge.cpp：新增 OnHostWindowDpiChanged，并接入 onDpiChangedCallback / Context；bridge 文件 SHA 仍为 E7C8...1DF6A7。Complete4ImeChatService、BasicImeChatController、NativeInputWindow、ChatIdentity IME 与 FeatureInputContext 源文件 SHA 未变化。当前工作树仅有其他 owner 的 docs dirty files；本轮未修改任何 H3 文件。R91 commit message 提及 V35 build pass，但 R56 未运行或独立验收该 build/test。

| H3 source | SHA-256 |
|---|---|
| H3HD/src/complete4_ime_chat_input.h | 8B45A201CF7B037C8DD1DD2472340D0CD979971ED94580ED2F8DD720E67BC60F |
| H3HD/src/complete4_ime_chat_input.cpp | 6B52EAB8AAF545EF8A5AC1FA83B29A7DE549118DB4F0DB22332A2C925240D0AD |
| H3HD/src/hd_native_input_window.h | F9B85977BD1B1E61628E644586EDE972790AB039144D00EEDE11F01ACDCCC6F5 |
| H3HD/src/hd_native_chat_ime.h | 3F5CAF64EFDD1C0AF19CAAB084ED1DEE7ED60E5C2204CE9BC93A90D7F9E7D2F6 |
| H3Feature/src/feature_input.h | F87ECF956342C7E1EEA407AE0F41B877B624D43DD0FD895FB3BF8980D71B833F |
| H3Feature/src/native_admission.h | C45B1291E51562E6FE38E4E386350AC3D6E6C1AA11D4B3CEAAD4439C92DB79B4 |
| H3HD/direct-launch/render/d3d12/complete4_d3d12_bootstrap_bridge.cpp | E7C8AFC274651F5DF9085B796DB379272F57273E1F51180CDE6D0711EE1DF6A7 |

## 3. 2015 Dialog +0x3C：事件分发优先级

既有 P0B-dialog-current-child-id-chat-key-routes-r44.txt 记录 FUN_005BD910 Modal loop：

1. 读取 Dialog +0x3C current-child ID。
2. 遍历 Dialog Child linked-list，按 Child ID 查找匹配节点。
3. 若找到，先调用该 Child 的事件方法（Child vtable +0x04）。
4. 若该 Child 未处理，再进入普通 Child list dispatch。

既有 P0B-dialog-current-child-field-writers-r45.txt 与 P0B-dialog-current-child-store-site-windows-r01.txt 中可复核的全局 Dialog writes：

- FUN_0052BDC0：0x0052C60D 写 DAT_00683338 + 0x3C，值来自 Child +0x08 ID。
- FUN_0051B560：0x0051B5DA 写入相同 current-child ID。
- FUN_00594BD0：0x00594C81 写入相同 current-child ID。
- FUN_004E03E0：0x004E0490 写入相同 current-child ID；特殊 event branch 将该 ID reset 为 -1。

这些写入支持“当前 Child 的事件分发优先级”解释，不支持将字段改名为 Win32 focus HWND 或 IME owner。

### 与 DAT_0068B074 区分

既有 P0B-current-child-pointer-notification-r01.txt / P0B-current-child-lifecycle-census-r01.txt 显示：

- DAT_0068B074 是独立 global Child pointer。
- FUN_005BBD70 在内部 event type 0x04 的 hit-test transition 更新该指针。
- TextButton / TextWidget / CAdvancedOption 的 Child vtable +0x18 指向 0x005BC200 thunk；该 thunk通过 Child +0x04 Parent pointer 调用 Parent vtable +0x10 并传 Child pointer。
- 多个 Child teardown helper 在销毁时条件清空 DAT_0068B074。

该指针是 hit-test / active-child notification 状态。当前证据没有证明它等于系统键盘焦点，也没有证明它持有 IME context。

## 4. Tab：已确认消费，未确认通用焦点遍历

既有 P0B-chat-edit-variant-key-filters-r23.txt 显示：

- FUN_0054B2B0 NewGame ChatEdit key filter 对 key 9（Tab）、13（Enter）、27（Escape）及其他专用键返回 handled。
- FUN_0057CF20 OptionalRow ChatEdit variant filter 同样消费 Tab / Enter / Escape。
- 这些 filter 的结果是 key handled；没有对应的 Child traversal、next-focus lookup 或循环顺序更新证据。

不能从“Tab 被消费”推导“Tab 会切换焦点”。本结论严格限于已研究的 ChatEdit filters 与现有 Dialog dispatch evidence。

## 5. 2015 IME / Unicode：区分 SDL2 能力与游戏 consumer

### 官方 EXE bounded import / string census

官方 HOMM3 2.0.exe imports 包含 SDL_PeepEvents（IAT 0x006004C4）、SDL_GetModState（0x006004D4）、GetProcAddress（0x0060000C）、ToAsciiEx（0x006005D4）、GetKeyboardState（0x006005E4）、GetKeyboardLayout（0x006005E8）、MapVirtualKeyExW（0x006005EC）、VkKeyScanExW（0x006005F8）。

该 bounded census 未发现游戏 EXE 直接导入 IMM32 composition APIs；搜索到的 EXE 文本字符串中只有 ToAsciiEx 命中本轮查询的 text/IME API 名称。未发现 EXE 对 SDL_StartTextInput、SDL_StopTextInput 或 SDL_SetTextInputRect 的直接字符串引用。

### SDL2.dll 自身能力

官方 SDL2.dll imports 包含 ImmNotifyIME、ImmGetContext、ImmGetCompositionStringW 与 ToUnicode；exports 包含 SDL_SetTextInputRect、SDL_StartTextInput、SDL_StopTextInput。

所以不能说 2015 SDL2 模块没有 IME 能力。正确边界是：SDL2 DLL 有该能力，但本轮没有找到游戏 EXE 将这些 SDL text-input APIs 接入所研究 ChatEdit consumer 的直接证据。

### 已研究 ChatEdit consumer 是 byte-oriented

既有 P0B-chat-edit-submit-character-r01.txt / P0B-chat-edit-variant-key-filters-r23.txt 显示：

- FUN_0057C000 从 event field 提取单个 char，并将 keypad key codes 映射为 ASCII digit。
- FUN_0057C0B0 对 ChatEdit 字节缓冲区执行插入、删除、光标等 mutation。
- IRC Entry FUN_0052F860 也使用 FUN_0057C000 取单字节字符，再按 Enter / Escape / 普通字符分流。

该消费者链没有 UTF-16 / Unicode scalar composition owner 的证据。此结论只描述已研究 UI consumer，不扩大成“整个 2015 SDL2 不支持 IME”。

## 6. H3 Complete4 4.0 对照

### Complete4ImeChatService

当前 H3 bridge 源码存在生产配置和消息路径：

- Configure：complete4_d3d12_bootstrap_bridge.cpp line 3241
- Window message forwarding：line 1011
- Shutdown：line 3385
- Complete4ImeChatService::OnWindowMessage 先验证 hostIdentityAdmitted / live Adventure Chat editor，再执行 Tab / Enter activation 和 IME controller route。

BasicImeChatController 具有精确 HWND 与 ownerThreadId_、HIMC existing/created context 绑定保存和 teardown、WM_IME_* / WM_CHAR handling、WM_KILLFOCUS / WM_CANCELMODE / WM_ACTIVATEAPP composition cancellation，以及 inCallback_ / pendingDestroy_ / CallbackGuard，避免 IMM32 synchronous re-entry 与 callback 中销毁。

### NativeInputWindow / ChatIdentity IME source contract

只读源码还包含独立的 native input-window owner：

- NativeInputWindow::State 保存 HWND、owner thread、window lifetime、callback count。
- subclass attach / remove 与 callback reference retirement 有显式生命周期。
- ChatIdentity 由 session / editor / lifetime 组成。
- IME consumer 处理 WM_IME_STARTCOMPOSITION / WM_IME_COMPOSITION / WM_IME_ENDCOMPOSITION、WM_UNICHAR、WM_CHAR，并区分 Unicode / ANSI / DBCS partial state。

以上是源码合同；本轮没有运行或重新验收它们。

### FeatureInputContext 与 H3 Tab

FeatureInputContext 明确包含 foreground、textInput、modalBlocked；ResolveFeatureInput 在这些条件不满足时拒绝生成 feature command。它是 feature hotkey admission gate，不是 2015 Dialog child tree 的复刻。

H3 当前 Complete4ImeChatService 把未激活 Adventure Chat 的 plain Tab 作为聊天栏激活快捷键；已激活 native ChatEdit 时由 service 接管 Tab。它不是全局 UI focus-cycle 证明，也不应与 2015 ChatEdit 的 Tab filter 混为一谈。

## 7. H3 价值门槛裁决

| 研究点 | 2015 证据 | H3 现状 | 决策 |
|---|---|---|---|
| Dialog +0x3C | current-child ID / event dispatch priority | H3 有 typed input admission；未证明 generic Dialog child tree 同构 | 不移植旧字段 |
| DAT_0068B074 | hit-test active-child pointer / parent notification | H3 使用明确 HWND / editor / lifetime owner contracts | 不移植旧 pointer |
| Tab | ChatEdit filters consume Tab；无通用 traversal 证据 | Tab 是 Adventure Chat activation shortcut | 不新增 focus cycle |
| IME | SDL2 有 IMM32 能力；EXE ChatEdit consumer 未证实接入 | Complete4ImeChatService 已有 production message route 与 IMM32 controller | 无新架构需求 |
| Unicode | 已研究 ChatEdit consumer 为 char / byte buffer | H3 有 WM_UNICHAR / WM_CHAR 与 Unicode / DBCS handling | 不回退为 byte-only owner |

R56 最终裁决：CLOSED / NO NEW H3 REQUIREMENT。

- 不复制 Dialog +0x3C current-child ID 或 DAT_0068B074 pointer。
- 不把 legacy Child dispatch priority 当作 Win32 keyboard focus / IME owner。
- 不新增 Tab focus traversal；仅当 G123 有明确通用焦点导航需求时另行定义和验收。
- H3 继续使用现有 Complete4ImeChatService / FeatureInputContext 合同。
- P0-B 总体仍为 STATIC PARTIAL；本次只关闭 R56 bounded focus/Tab/IME/Unicode value-gate。不得把 R56 的静态结论升级为 runtime/game acceptance。

## 8. 证据索引

主要 2015 raw evidence：

H3 source evidence is bound by the HEAD and per-file SHA table in §2. Machine receipt and raw evidence summary accompany this report.

## 9. Non-claims / execution boundary

- STATIC ONLY. No runtime instrumentation, game launch, injection, Hook, GPU capture, performance measurement, pixel diff or game acceptance.
- No H3 production source, tests, build configuration, binary, game resource, G123, NET or Main modification.
- No R2.157 start.
- H3 source dirty state belongs to other work; this R56 session only read and hashed the listed files.
