# P3 / Official HD 2015 — R57 H3 Current Font Owner / Teardown Source Refresh

- 队列：R2.156 / P0-A current-source value-gate refresh
- 状态：CLOSED / STATIC-ONLY / NO NEW H3 REQUIREMENT
- 2015 固定样本：官方 HOMM3 2.0.exe，3,595,896 bytes，SHA-256 **B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358**
- 2015 静态解密映像：3,595,896 bytes，SHA-256 **229E843392D91DA6CAA25C0B27F52E397494E79C3B899BE1F81CC34BFFF391AF**
- H3 当前对照：H3 source workspace，branch main，HEAD **ab4bb4c327639eac4efff7642260d874bdb4c89f**
- 本报告只刷新 H3 当前源码身份和 P0-A 价值门槛；没有重跑 2015 Ghidra、没有修改 H3、没有启动游戏。

## 1. 本轮问题与边界

R56 使用的 H3 source pin 为 **f9798cbb1ac9ffa277682b0d8d17360a981aca13**， G123 总 handoff 的 H3 pin 更早。H3 main 后续已推进 R93 和新的 D3D12 bridge commit，旧 pin 不能继续作为当前源状态。

本轮只核对：
1. 当前 H3 字体 pipeline / CPU Atlas / TextDraw / FontBridge / D3D12 Font Sink 的 owner 与 teardown；
2. 最新 Bootstrap Bridge 的 font shutdown order；
3. 当前 H3 source 与已关闭的 2015 P0-A 证据之间是否出现新的可吸收差异。

不做：
- 不重复扫描 DAT_00694F10；
- 不把 Complete4 4.0 的 VA/ABI 当成 2015 2.0 证据；
- 不复制 2015 global font registry / static destructor / SDL texture wrapper；
- 不修改 H3 / H3HD / H3Feature / H3Net / Main；
- 不 build、test、launch、inject、GPU capture、pixel diff 或 performance measure。

## 2. 当前 H3 source identity

main 最近提交：
- ab4bb4c3 — H3HD: 修复随机地图下拉遮挡高清内容（本轮 HEAD）
- d165ddf6 — H3(R93): 融合三路整改、落地全栈审计修复 (#13–#22) 并闭环 V35 R3 与八项门禁
- f9798cbb — H3(R91): fuse all 5 WIP slices, wire DPI/Wave4Load hooks, align tests, and pass V35 build
- 字体历史：155c09f0 — H3(R89): ... and 3X supersample fonts

R93 commit message 对 V35 R3 / 八项门禁的描述是历史提交信息；本轮没有独立运行其 build/test，也不把该消息当作本轮验收。

### 当前源码 SHA-256

| 文件 | bytes | SHA-256 | 本轮工作树状态 |
|---|---:|---|---|
| H3HD/src/complete4_font_pipeline.h | 59,625 | DE237CA6C89562A162557839AAE708D7DC98F2A1566D53A4811D91A2E9661D5C | clean |
| H3HD/src/complete4_font_cpu_atlas.cpp | 29,884 | A766C499A4D15C2F3A5F21B2B34AAFCA8E96097BC6E2AF6DD007D58612D60A74 | clean |
| H3HD/src/complete4_font_textdraw_hook.cpp | 269,711 | 4D186170BAB1EEE4D495D741A14F1F14D70B7B837925DBCD925FC8E6C8617672 | clean |
| H3HD/src/hd_font_cpu_bridge_runtime_v1.cpp | 21,311 | 4608069EBEF353D8CD8D8265C29D50849800EA17F80B61A2FA85E740EB107FEA | clean |
| H3HD/direct-launch/render/d3d12/d3d12_font_atlas_sink_v1.cpp | 116,120 | 54F74201A4461FE496088E41399E6539E8230A8D16685329E3C6E9ECFEBF63D7 | clean |
| H3HD/direct-launch/render/d3d12/complete4_d3d12_bootstrap_bridge.cpp | 180,067 | FEDC67E2AADC372746CB10828BE60140FB94E5A67E9E3A17328BECDAEAC164AB | clean |
| H3HD/direct-launch/render/d3d12/d3d12_frame_backend.cpp | 182,695 | BAA540D56EEF45B3AA1766582DD5090275744A31166E89D3A165A53F670A3D64 | modified by another owner |

d3d12_frame_backend.cpp 的工作树有未提交修改。本轮没有把其工作树内容当作 HEAD 证据；使用 git show HEAD: 复核了 HEAD 中的 D3D12FontAtlasSinkV1 fontSink 与 State::ReleaseAll 的 fontSink.Release 调用，且当前 diff 未触及该调用。该文件不在本轮修改范围内。

## 3. 当前 H3 字体与 Atlas ownership

### 3.1 Glyph cache 与 CPU Atlas

complete4_font_pipeline.h：
- A8GlyphCache::Entry 持有 std::shared_ptr<const A8Glyph>；
- ResetEpoch 在 epoch 变化时推进 generation，清空 entries / LRU / byte count；
- GetOrCreate 先捕获 epoch / generation，在锁外执行 glyph generation，回锁后再次验证 epoch 与 generation，才允许 commit；
- 缓存具有 byte budget 与 glyph count limit；当前 FontBridge RuntimeResources 配置为 24 MiB / 8192 glyph。

complete4_font_cpu_atlas.cpp：
- CpuFontAtlas::Shutdown 在清理前推进 invalidation generation；
- 随后清空 entries_ / pages_，归零尺寸、fontEpoch、contentRevision 并设置 initialized_=false。

这形成了“旧 generation 的在途生成不能写回已销毁 Atlas”的明确边界。

### 3.2 FontBridge RuntimeResources owner

hd_font_cpu_bridge_runtime_v1.cpp 中 RuntimeResources 是显式生命周期 owner，不依赖 CRT/static destructor。析构顺序为：

1. producer.reset
2. atlas.Shutdown
3. cache.ResetEpoch(0u)
4. font.Close
5. packageLease.reset

packageLease 最后释放，确保已验证字体文件/目录在 DWriteCore 关闭之前仍保持 pinned。

FontBridge shutdown 通过显式 lifecycle mutex / shared runtime mutex 管理运行时资源，不在进程 detach 时依赖静态析构执行 COM / FreeLibrary 清理。

### 3.3 TextDrawHook owner 与 detour quiescence

complete4_font_textdraw_hook.cpp 的 Complete4TextDrawHook::Shutdown：
- 先把 runtime pointer 置空、关闭 initialized 状态；
- gAcceptingDetours=false，清除 surface observer；
- 从 HostUiRuntime detach FontOverlayProvider；
- disable 五类 TextDraw 相关 hooks；
- 等待 gActiveDetours 归零；超时返回 false，不提前释放 retained resources；
- 禁用的 MinHook trampolines 保留到进程结束，避免 MH_RemoveHook 造成 EIP UAF；
- 只有在 detour drain 成功后，才取得 submissionMutex + state mutex，清空 retained entries、merged quads、active batch cache、pending delta 和 committed version 状态。

PrepareSubmission / CommitPresentationResult / Shutdown 通过 submissionMutex 串行化，避免 Atlas snapshot 与 teardown 并发。

## 4. D3D12 Font Sink 与最终 teardown

d3d12_font_atlas_sink_v1.cpp：
- RetainUnfenced 把未完成的 in-flight resources 和 mapped atlas ring 保留在 sink State；
- Retire(completedFence) 只回收 fence 已完成的 in-flight batch、retired resource、retired page 和 atlas ring span；
- Release 汇总 in-flight / retired resource / page / ring span / cached vertex upload 的最大 fence；
- 若存在 unfenced work 或最大所需 fence 大于 completed fence，则将整个 State 通过 intrusive global quarantine 保留，不提前 Unmap / Reset；
- SweepQuarantineForTesting 只有在 device lost 或 fence 已完成且该节点不属于 unfenced quarantine 时才 delete State。

d3d12_frame_backend.cpp 的 HEAD State::ReleaseAll 调用 fontSink.Release；本轮只通过 git show HEAD: 核对该调用，没有使用该文件的未提交修改。

### Bootstrap Bridge 的四阶段顺序

complete4_d3d12_bootstrap_bridge.cpp 明确记录并实现：

1. ShutdownHostWin32CoordHooks 完成 Win32 coordinate hooks 的 quiescence drain / removal；
2. Complete4TextDrawHook::Shutdown 停止 TextDraw Detour 并排空活动调用；
3. HostUiRuntime::StopAndDrain 等待 HostUI / target drain；backend shutdown 随后释放 FontAtlas Sink；
4. ShutdownFontBridgeV1(Prewarm) 最后销毁 CPU font runtime。

任一 drain / shutdown 超时均 fail-closed：保留未排空 owner，返回 false，允许 owner-thread retry，不提前释放 FontBridge 或 in-flight resources。

## 5. 与 2015 P0-A 的价值门槛

2015 P0-A 正式报告已经闭合：
- DAT_00694F10 是 dotemu_fonts std::map/tree sentinel，不是 Renderer GPU texture-tree root；
- 44 条 XREF = 42 READ / 1 static initializer WRITE / 1 immediate pseudo-reference；
- static destructor 0x005FED50 调用 FUN_0048F120 清理字体注册表；
- per-font release loop FUN_0048ADC0 分别释放 texture wrapper FUN_0049ED00 与 Glyph Map FUN_0046AAD0；
- per-font Glyph Map / Atlas Wrapper owner、teardown 与 draw path 已有既有 P0A receipt 支持为 STATIC CLOSED。

当前 H3 的 DWriteCore + A8 Glyph Cache + CPU Atlas generation + TextDrawHook quiescence + D3D12 fence/quarantine + explicit FontBridge lifecycle owner，已经提供比 2015 全局 registry / static destructor 更明确的 owner 与 teardown 合同。

**G123 决策：不复制 2015 dotemu_fonts map sentinel、per-font raw wrapper 或 static atexit teardown；继续沿用 H3 当前 typed owner / generation / budget / pinned package lease / detour quiescence / fence retirement。** 2015 仅保留 font metrics、GBK/codepage、baseline、wrap、clip、fallback 等兼容测试 oracle。

## 6. 当前 P3 状态与停止条件

- P0-A：STATIC CLOSED；RUNTIME OPEN。
- P0-B：STATIC PARTIAL；R56 bounded focus / Tab / IME / Unicode 已关闭，NO NEW H3 REQUIREMENT；RUNTIME OPEN。
- P1-A / P1-B：H3 generic resource / upload / Present value gate CLOSED；仅具体 legacy format / pixel discrepancy 可重开。
- P2：Resize / DeviceLost / Recover / Input / Modal 通用 reverse STOP；High DPI UNKNOWN。
- Runtime / performance / GPU capture / pixel diff：NOT RUN。
- R2.157：NOT STARTED。

当前可访问的 PreResearch 02-Analysis/P3-HeroFrameReuse 与 state/tmp 是静态分析资料，不是隔离可运行游戏副本。基线游戏目录未启动、未注入、未修改。下一步若要做 P3 runtime/performance，必须先指定隔离副本并获得明确授权；未获授权前只可准备可重复测试设计。

## 7. 本轮证据与验证边界

- 2015 身份与 P0-A 证据：见 P3-OFFICIAL-HD2015-P0A-DAT694F10-ALL-XREF-IDENTITY-RECONCILIATION-r01.md。
- P0-B 最新 bounded gate：见 P3-OFFICIAL-HD2015-R56-DIALOG-FOCUS-TAB-IME-UNICODE-H3-VALUE-GATE-r01.md。
- H3 source hashes / line ranges / git pin：见本报告配套 R57 receipt 与 raw evidence。
- 本轮只读 H3 source；未修改 H3 / H3HD / H3Feature / H3Net / Main / game binary / resource。
- Build / tests / runtime / GPU capture / performance / pixel diff / game acceptance：本轮 NOT RUN。
- 本报告不吸收上一轮 Complete4 4.0 Heroes3.exe 的 R07 地址或 ABI；2015 2.0 与 Complete4 4.0 保持独立证据链。
