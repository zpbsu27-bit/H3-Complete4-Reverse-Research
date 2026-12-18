# P3 / Official HD 2015 — R52 Modal / Dialog Value Gate

- 状态：R52-VALUE-GATE-CLOSED / 2015-MAGIC-DIALOG-REVERSE-STOP / P0B-REMAINING-OPEN
- 目标：对照 2015 Modal child dispatch / Dialog callback / choice state，与 H3 当前 H3Feature / Complete4 事件模型，判断哪些机制仍有吸收价值。
- 固定 2015 样本：HOMM3 2.0.exe，3,595,896 bytes，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- H3 当前仓库：\H3，branch main。H3 源码有其他工作树修改；本轮只读，未修改、未覆盖、未提交。
- H3HD Complete4 4.0、H3Net 3.45、2015 2.0 是不同目标；本报告比较的是 H3Feature / Complete4 的设计合同，不迁移 2015 VA 或结构布局。

## 1. 裁决摘要

**2015 Modal / Chat Action Dialog 的 magic event IDs、全局 selection DWORD 和 callback 业务状态，不值得继续作为 H3 的独立逆向主线。** H3Feature 对选择对话框已采用更严格的 typed POD ABI、源位置校验、callback lease、session/revision/generation、manager identity、post-modal revalidation、reentrancy 和 sequence replay fence。

但必须区分：
- H3 的 DNativeAdventureLearning 是特定 Scholar / Witch Hut 学习选择的业务适配器，不是通用 Dialog child tree。
- H3 的 DMapNoticeExecution 只处理 reward/consumption 已提交后的 informational notice，不替代 choice dialog。
- H3 当前源码未展示一个与 2015 相同的自研通用 Dialog child linked-list / owning-vector 框架；H3Feature 多数功能借用原生 UI / Modal，并在其上建立 typed event boundary。因此不能声称两套 UI 树结构等价。

研究结论：停止对 2015 0x7801 / 0x7802 magic selection、callback census、Modal child event return 值和 child owner 的无目标扩张。只有在 G123 明确计划新建独立 Dialog/Child tree 时，才重新评估 2015 generic child list 的可吸收设计。

## 2. 2015 2.0：已确认的 Modal / Dialog 行为

来源：P3-OFFICIAL-HD2015-P0B-MODAL-CHILD-AND-TEXT-CONSUMER-EVENT-ROUTING-r01.md、P3-OFFICIAL-HD2015-P0B-DIALOG-CALLBACK-AND-ADVANCEDOPTION-OWNER-r01.md。

### 2.1 Generic Modal child dispatch

FUN_005BD910 的静态顺序：
1. 进入 Modal nesting，设置 modal-active 状态，清空 MainBack 当前 child ID。
2. 输入队列取 0x20-byte event record。
3. 先调用 MainBack vtable +0x08。
4. 若 Dialog +0x3C 指向当前 child ID，先调用该 child vptr +0x04。
5. 当前 child 返回 0 时，再从 Dialog child list 遍历其他 child；next 位于 child +0x08，child ID 位于 +0x10。
6. child dispatch 后调用 Dialog callback；callback 与 child handler 是不同层。

child handler 在当前 Modal loop 的可证返回语义：
- 0：未处理，继续扫描其他 child。
- 1：事件被 child 消费，跳过本轮 Modal callback。
- 2：停止本轮 child 扫描，继续调用 Modal callback；退出还需满足对应 type/subtype 条件。
- 不能把返回 2 一概等同于“点击成功”或“关闭”。

Dialog callback 的返回 ABI 必须按具体 owner 追踪；Ghidra 显示 void 的原型不能自动证明机器级 EAX 无意义。

### 2.2 2015 Chat Action Dialog choice state

- FUN_004F3E40 检查 type=0x200 / subtype=13，接受按钮 ID 0x7800–0x7802。
- 命中时写 DAT_00683338 + 0x38 = 0x7801。
- 将事件改写为 type=0x200 / subtype=10，并返回 2。
- 其他事件返回 1。
- 另有 FUN_00470070、FUN_004722D0、FUN_004DA7D0 等专用 callback 处理不同的选择/超时路径。

这是固定样本的 native Dialog 业务状态，不应将 0x7801/0x7802 变成 H3 的通用 ABI 或跨版本协议。

## 3. H3 / Complete4 选择 Dialog：typed source contract 更严格

核心源码：
- H3Feature/src/complete4_learning_native_v1.h
- H3Feature/src/d_native_adventure.h
- H3Feature/src/native_admission.h
- H3Feature/tests/d_native_adventure_test.cpp
- H3Feature/tests/d_native_producer_leaves_test.cpp

### 3.1 Versioned POD ABI 与 source owner

Complete4 learning native ABI 的 EventV1 / FactsV1 / SiteV1 / SelectionV1 / PromptV1 / ResultV1 / ServicesV1 均为 trivial standard-layout POD，并有冻结 size assertion。

ServicesV1 显式绑定 ownerModule 和 capture/check/selection/showPrompt/grant 函数指针。Bind 校验：
- 当前 UI thread；
- H3HD.dll host module 身份；
- ownerModule 一致；
- 所有 service callback 地址均属于该 host module；
- Feature admission 已接受。

这与 2015 依赖 vtable + callback 指针、全局 magic selection DWORD 的方式不同。

### 3.2 Selection identity 与 modal lifetime

DLearningCapture / DLearningSelection 包含：
- hostEpoch / session / dialog；
- lifetimeRevision / configRevision / turnRevision / authorityRevision；
- callbackToken / sequence / stateRevision；
- heroIdentity / objectIdentity；
- visitGeneration / promptGeneration；
- managerIdentity；
- selectedControl；
- finalAfterWrapper。

CaptureCompleteLearningSelection 从经过校验的 GlobalManager borrow 读取 manager +0x38 的最终选择值；要求 afterWrapperCleanup、manager identity、callback token、visit/prompt generation 和 ContextKey 全部匹配，并在实际读前后执行 Gate revalidation。该 +0x38 属于 H3 Complete learning manager，不是 2015 DAT_00683338 +0x38。

### 3.3 Modal 前后重新捕获与原生效果保持

DNativeAdventureLearning::Execute：
1. 捕获并验证当前 native facts。
2. 校验 exact site、host/session/dialog/lifetime/revision、hero/object identity。
3. 校验 scene、foreground、textInput、modalBlocked、human/localOwner/peer facts。
4. 只有通过 admission 后才读最终选择或显示 secondary prompt。
5. Modal 返回后重新 CaptureLearning，并比较 hero/object identity、visit/prompt generation、turn/authority revision、skill state 和输入上下文。
6. 重新验证 callback source，再把选项交给原有 legacy decision projection。
7. 仅允许精确的 continuation RVA；需要 grant 时只允许一次经过 revalidation 的 native grant。
8. reentrant / exception / unknown state 失败关闭；已发出 feature prompt 后失去权限不会回退为原始 grant。

这套机制的重点不是 UI 样式，而是防止 modal pump 期间对象、session、selection manager 或 native callback 已经变化。

### 3.4 Sequence replay fence

SourceVerifiedSequence：
- 只在物理 source 校验成功后提交 authenticated sequence；
- 不允许不可信 caller 先提交一个超大 sequence 污染合法 watermark；
- 同 key 下重复/倒退 sequence 被拒绝；
- 分配失败锁闭，避免已发生原生效果后重试；
- 仅由 owner stop/unload 才允许 reset。

这比 2015 单个全局 selection DWORD 的生命周期更明确。

## 4. H3 informational notice 与 choice dialog 必须分开

源码：H3Feature/src/complete4_notice_native_v1.h、H3Feature/src/d_native_adventure.h。

DMapNoticeExecution 只允许把一个已经 reward/consumption committed、phase 为 InformationalAfterCommit、visibleToLocal 的消息从 NativeModal 改为 Corner：
- EventV1 携带 callback token、sequence、stateRevision、notice incarnation。
- FactsV1 携带 session、revision、eventId、visibleToLocal、phase。
- capture/check/publish 由 host module 的真实 callback 提供。
- publish 返回 Accepted / Refused / OutcomeUnknown；若可能已发布但结果未知，返回 Uncertain 并抑制原生 modal replay，防止重复呈现。
- 不管理原生奖励、对象移除、RNG、文本所有权或 renderer。

它不是 2015 Chat Action Dialog 的按钮选择器。H3 的真正 choice path 是 DNativeAdventureLearning。不能用 informational notice 的 Corner/Modal 模型替代选择对话框。

## 5. 测试证据与成熟度

已找到测试源码：
- H3Feature/tests/d_native_adventure_test.cpp：覆盖 caller event aliasing、prompt-issued mutation、final selection mutation、Yes/No、invalid scene/focus/textInput/modalBlocked、foreign UI thread、AI/unknown peer、reentrancy、exception、post-modal identity/generation changes。
- H3Feature/tests/d_native_producer_leaves_test.cpp：覆盖 manager memory PAGE_NOACCESS、manager identity、callback token、afterWrapperCleanup、prompt/visit generation、ContextKey、double gate、source borrow mutation 和异常。
- H3HD/tests/complete4_ime_chat_test.cpp：覆盖 Complete4 IME chat input 的 service smoke tests；属于前一轮 R51 的输入 UI 对照。

本轮没有运行这些测试；成熟度记录为 SOURCE + TEST SOURCE PRESENT，不升级为 TESTED / RUNTIME VERIFIED。

## 6. G123 消费判断

| 2015 机制 | H3 对照 | 研究决定 |
|---|---|---|
| 0x7801 / 0x7802 magic selection | typed SelectionV1 + manager identity + prompt generation | 不移植 magic IDs |
| DAT_00683338 + 0x38 全局选择状态 | H3 checked manager borrow + finalAfterWrapper | 不移植全局状态 |
| Modal callback 返回 0/1/2 | H3 typed result/status + exact continuation | 不照搬 callback return ABI |
| Modal child current-first / sibling scan | H3Feature 当前借用 native Dialog，未发现同构自研 child tree | 不宣称等价；无新 UI tree 需求时停止 |
| Dialog Child list + owning vector | H3 Feature event owner / host callbacks / native lifetime gate | 不复制 2015 raw pointer owner vector |
| nested Modal | H3 busy/reentrant guard + callback lease + post-modal revalidation | H3 的安全合同更强 |
| informational message suppression | H3 DMapNoticeExecution phase / event incarnation / uncertain publication | H3 已有更严格的 typed notice contract |

唯一可能保留的 2015 行为参考是：若 G123 未来明确实现独立通用 Dialog child tree，可参考 current-child 优先、未消费时 sibling scan、child handler 与 owner callback 分层的行为顺序。但这不是当前 H3 代码缺失的已证事实，也不是继续扩张 2015 Ghidra 的理由。

## 7. 停止条件与下一步

- STOP：2015 0x7801/0x7802 全局 selection writer/reader census；除非出现明确 G123 compatibility defect。
- STOP：2015 Modal callback 的无目标全量 XREF 扩展；现有静态行为已足以完成价值判断。
- STOP：2015 ChatEdit / Dialog child ownership vector 的通用复刻研究；H3 已有更明确的 feature event owner / lifetime contract，且使用 native UI。
- KEEP OPEN：H3 当前 custom dialog child-tree 是否需要 G123 新建；只有产品需求明确后才重新评估 2015 child list 设计。
- KEEP OPEN：H3Net 3.45 native chat sender 的 exact COM slot / flags；需先固定准确 3.45 EXE，不能用 2015 2.0 或 Complete4 4.0 替代。
- 下一阶段返回 P1-A value gate：先比较 H3 现有 SpriteSheet / DEF / PCX / DDS / D3D12 texture cache / teardown，再决定是否继续 2015 资源逆向。
- R2.157 NOT STARTED；本轮 build/test/runtime/GPU/performance NOT RUN。

## 8. Evidence

2015：
- P3-OFFICIAL-HD2015-P0B-MODAL-CHILD-AND-TEXT-CONSUMER-EVENT-ROUTING-r01.md
- P3-OFFICIAL-HD2015-P0B-DIALOG-CALLBACK-AND-ADVANCEDOPTION-OWNER-r01.md
- P0B-chat-edit-owner-global-buffer-teardown-r42.txt
- P0B-chat-edit-parent-dialog-callbacks-r31.txt

H3：
- H3Feature/src/complete4_learning_native_v1.h
- H3Feature/src/d_native_adventure.h
- H3Feature/src/complete4_notice_native_v1.h
- H3Feature/src/native_admission.h
- H3Feature/tests/d_native_adventure_test.cpp
- H3Feature/tests/d_native_producer_leaves_test.cpp

## P1-A value gate superseding note

P1-A 已对照 H3HD Complete4 4.0 的 PCXHiDPIAssetStore、AsyncImageCache、HD Assets3X、Typed Cache、SpriteSheetGroupOwner、hardware cursor DEF parser 与 D3D12 sprite sink。H3 在资源配对、失败状态、预算、代际、pinned lease、atomic batch rollback、RLE bounds 和 teardown/quiescence 上已明显领先 2015。停止通用 2015 PCX/Bitmap/SpriteSheet/DDS cache/destructor 扩张；下一阶段 P1-B 只做 H3 D3D12 upload/present value gate。详细报告：P3-OFFICIAL-HD2015-R53-RESOURCE-PIPELINE-H3-VALUE-GATE-r01.md。

