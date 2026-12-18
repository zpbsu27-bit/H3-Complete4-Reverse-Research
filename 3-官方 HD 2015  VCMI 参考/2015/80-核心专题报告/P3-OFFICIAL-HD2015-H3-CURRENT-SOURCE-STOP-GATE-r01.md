# P3 Official 2015 HD — H3 当前源码复核与停止门槛

- 日期：本文件是 H3 source refresh / stop gate，不是新的 2015 反编译轮次。
- 2015 固定样本：HOMM3 2.0.exe，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- H3 当前 pin：main；上次本报告对照 pin：d08af326097bf61fe50eeb111eddfdbb87558263；R57 旧 pin：ab4bb4c327639eac4efff7642260d874bdb4c89f。
- 只读边界：未修改 H3，未 build/test/stage/deploy/启动/注入。

## 1. 决策

用户明确只需要最终接口、地址、ABI、结构偏移、调用关系和必要证据，不需要为了“逆向未完成”而保留反编译工程、函数分析状态或中间对象数据库。

因此，H3-first value gate：
1. H3 已有更强或更明确的 owner/failure/lifecycle contract：停止对应领域的通用 2015 逆向。
2. 2015 只保留最终地址、接口、ABI、结构、调用关系、版本 SHA 和兼容行为结论。
3. 只有具体 H3 缺口、真实兼容差异或可复现故障，才重开 bounded 2015 task。
4. 不以“Ghidra 尚未逆完”作为继续研究或保留数据库的理由。
5. R2.157 不启动；R290 bounded scope STATIC COMPLETE。

## 2. H3 当前源码证据

R57 之后已提交的相关改进：
- 54926700：RMG text batches 接入 3X font hook。
- 00a9a3d5：TextDraw submission 非阻塞生命周期。
- 62cf5450：Font provider compare-and-swap。
- 4bb80bf9：attach retry 原子发布与 generation ticket。
- 576fd1f2：glyph in-place crop / overflow 修正。
- 7d0cf61e：borrowed DirectDraw receiver lease drain。
- a8ed041e：D3D12 window lease / multi-queue retirement。

当前 H3 工作树有 d3d12_frame_backend.h 未提交修改和未跟踪审计文档；本报告不把这些 WIP 纳入结论。以下均为 HEAD 文件 SHA：

| 文件 | SHA-256 |
|---|---|
| complete4_font_pipeline.h | DE237CA6C89562A162557839AAE708D7DC98F2A1566D53A4811D91A2E9661D5C |
| complete4_font_cpu_atlas.cpp | A766C499A4D15C2F3A5F21B2B34AAFCA8E96097BC6E2AF6DD007D58612D60A74 |
| complete4_font_textdraw_hook.cpp | 0D3F6927C721B90301E7F169C74ACFF3F9E5AF8D6367A1A9FD5C1B9018CEFFBA |
| hd_font_cpu_bridge_runtime_v1.cpp | 4608069EBEF353D8CD8D8265C29D50849800EA17F80B61A2FA85E740EB107FEA |
| complete4_textdraw_attach_ticket.h | 5427EC6B3449E9CF1D8DE81DFC16D38D452C7ACC6B5A86E042F232698A876926 |
| d3d12_font_atlas_sink_v1.cpp | 494F3C688A1BF119BA3DD2B683B5AE186CB1427ED3BCFAE91EF7A8D2187433CD |
| complete4_d3d12_bootstrap_bridge.cpp | AB924F55E6E092A99320067417D284974B3820EE6B63FBCAB5D4E0D16A534891 |

源码可见：
- DWriteCore / FontChain / TextLayoutPlan / CPU A8 Glyph Atlas / FontBridge V1。
- TextDraw、FontLines、MaxLineWidth、MaxWordWidth、FontSplit 五个原生消费者 hook。
- active detour admission/quiescence、submissionMutex、submission lease/borrowed count；Shutdown 在借用或锁不可得时 fail-closed，允许安全重试。
- Attach retry ticket 以 runtime pointer + generation 原子发布；旧 handler 不能清除新 runtime ticket，generation 不允许回绕。
- Font Atlas Sink 的 RetainUnfenced 保留 in-flight resources 与 mapped ring；Retire 只释放已越过 completed fence 的资源；Release 汇总 maxRequiredFence，未退休资源进入 quarantine；仅设备移除或同一 Direct Fence 越过目标后才能销毁。
- Bootstrap 关闭顺序：Win32CoordHooks drain → TextDrawHook shutdown → HostUiRuntime StopAndDrain → FontBridge shutdown；超时 fail-closed。

测试源存在：
- H3HD/tests/complete4_font_textdraw_hook_test.cpp SHA FA1CE32F28F247AD9651DD2A7AF2062867B5004E1276A4C7E19C66B41AF4A1F8。
- H3HD/direct-launch/render/d3d12/tests/d3d12_font_atlas_sink_v1_unit.cpp SHA D2AA7DEAB2BA8A8CDEA51E5F4F6F2C98E9034345F0AF3A6C6D8BED14DA2D068D。
本轮只确认测试源存在，未执行测试/构建/游戏运行；SOURCE 不等于 TEST、ARTIFACT、DEPLOY、RUNTIME 或 GAME ACCEPTANCE。

## 3. 2015 研究停止矩阵

| 领域 | H3 价值门槛 | 2015 后续决定 |
|---|---|---|
| P0-A Font/Glyph/Atlas | DWriteCore、A8 Atlas、FontBridge、TextDraw Hook、submission lease、D3D12 fence quarantine | 停止通用 Glyph Map / Atlas wrapper / teardown 逆向 |
| P0-B Chat/Modal/IME | R51/R52/R56 已完成 H3 value gates；R56 无新 H3 requirement | 停止通用 ChatEdit / magic selection / modal callback 逆向 |
| P1-A PCX/DEF/SpriteSheet/cache | R53：AssetStore、AsyncImageCache、HD Assets3X、typed owner、budget、rollback | 停止通用 loader/cache/destructor census |
| P1-B Upload/Draw/Present | R54：D3D12 HostUI、FontAtlas/Sprite3X Sink、generation/lease/fence | 停止通用 SDL/ANGLE/EGL/D3D9 upload/present 逆向 |
| P2 Resize/DeviceLost/Input/Modal | R55/R56：H3 lifecycle/quiescence 与 input/focus value gates | 停止通用逆向 |
| High DPI | 双方缺少可直接闭合的证据 | UNKNOWN；具体需求/故障触发才重开 |
| Runtime/performance/pixel equivalence | 未做隔离副本实测 | NOT RUN，不作性能/像素等价结论 |

边界：
- P1-A 不代表 H3 AssetStore 已替换原版 PCX/DEF/DDS 的所有消费者。
- P1-B 只覆盖自研 UI/HD overlay，不宣称整个原生 renderer 已全部替换。
- H3 typed Modal 与 2015 child vtable 不是地址/ABI 一一对应；2015 只作兼容行为 oracle。
- H3Net 3.45 必须等 exact EXE identity 固定后单独对照；2015 2.0 VA 不可替代 3.45 证据。

## 4. Ghidra 数据库处置边界

Ghidra .gpr/.rep/.gbf 是可恢复的中间分析状态，不是最终接口成果。P3 2015 专项停止后，不因“没逆完”而保留 P3 专属工程。最终保留固定样本 SHA、已核实接口/地址/ABI/结构/调用关系、最终专题报告和 G123 handoff。

P4 Complete4 4.0 仍 ACTIVE / PARTIAL-HOLD，且与 P3 共用 02-Analysis/Ghidra。R50/R51/R53/R54/R55/R68 等 P4 活动工程必须与 P3 2015 清理范围分离，不得一刀切。

## 5. 最终裁决

- P3 2015：VALUE-GATED / NO-GENERIC-REVERSE / STATIC-ONLY / RUNTIME OPEN。
- P0-A STATIC CLOSED；P0-B STATIC PARTIAL 但 R56 NO NEW H3 REQUIREMENT。
- P1-A/P1-B/P2 通用逆向 STOP；High DPI UNKNOWN。
- R290 STATIC COMPLETE；R2.157 NOT STARTED。
- Runtime/performance/pixel equivalence NOT RUN。
- P4 Complete4 4.0 全量接口逆向独立继续，不受本 P3 停止门槛影响。
## 
## 6. H3 最新源码复核（upersedes d08af326）

当前 H3 main 。

R57 旧 pin 之后、d08af326 之后，H3 已提交：
- ffd7ecf2：D3D12 frame backend header alignment / crypto digest test temporary-buffer wipe。
- 15c8514：D3D12 quarantine upload-fence hardening；同时包含 H3Net auth timestamp overflow 与 secret wiping。

本次核对的 D3D12 变化：
- quarantine retirement 必须同时满足 Direct Fence、Upload Fence、SharedUpload Fence 已完成；任一 upload fence 落后都不得释放资源。
- removed-device sentinel / unfenced 状态继续 fail-closed。
- d3d12_frame_backend_unit.cpp 新增六个源码测试断言，覆盖 upload fence 落后、shared-upload fence 落后、三 fence 全完成、unfenced、upload removed sentinel、shared-upload removed sentinel。
- 本次只读确认测试源与代码存在；没有 build、执行测试、部署或游戏运行，不能标为 TEST PASS。

当前相关文件 SHA-256：
- d3d12_frame_backend.cpp：F6CD66F123BD4888D4BE560F1C080EDBE85B57350B960C1766FD81FC2C0A3CC0
- d3d12_frame_backend.h：892FD3BDE40293DA0D79BBFD141EECDA96ECF0F98DABE6EA91774F8D2C112783
- d3d12_frame_backend_unit.cpp：D0550F74A7A0EB215A8DA7BB9BD6759512D09F015562C6EEC3AD4733268D895E
- verify_d3d12_backend.py：52E62C7D6AF7CD5AC0FD3980F417C3C77E0B2982BEE115A8B35D5A693F9F1F49

Font pipeline / CPU A8 atlas / TextDraw hook / FontBridge / FontAtlasSink / bootstrap bridge / attach ticket 的 SHA 与本报告第 2 节一致，未被这两个 D3D12 commit 改动。H3 工作树只有未跟踪 H3_FULL_STATIC_AUDIT_REPORT.md；该文件不纳入本次已提交源码证据。

决策不变：H3 的 Font/Atlas/Present 与资源生命周期架构已明显超出 2015 通用机制；D3D12 新提交又强化了三队列 fence retirement。停止通用 2015 P1-B 逆向。若 H3 自身仍有 bug，应在 H3 源码工程修复，不应为此重启 2015 逆向。