# 01 — LB引擎全局能力地图

currentness 基准：<H3HD-repo> 当前源码。

本文件正在按源码逐模块重建。当前已复核“H3HD 冒险地图画布与原生 8×7 侧栏”和“D3D12 HostUI/Present”；MapWorldScene/3X/WRE 已部分复核但存在 1 项测试失败。其他模块的旧能力数量、运行时边界和风险评级尚未按当前工作区复核；下表中的“待审”不是否定其功能，而是拒绝把旧报告当作当前事实。

## 一、源码仓模块清单与审计状态

| 源码模块 | 目录 | 本轮状态 | currentness 边界 |
|---|---|---|---|
| H3HD | H3HD/ | 部分复核 | 画布/Native8x7 与 D3D12 HostUI/Present 已复核；MapWorldScene/3X/WRE 部分复核且 1 项测试失败；FontOverlay、输入、Hook、玩法融合待审 |
| 玩法特性 | H3Feature/ | 待审 | 旧 113 项、15 组 G2/Roster、静态融合和热路径结论待重新逐项核对 |
| 联机客户端/服务端 | LuckbarNet/ | 待审 | 先核对当前 CMake 目标、C ABI、Go workspace 与部署路径，再确认导出和服务端模块 |
| 音频 | H3Audio/ | 待审 | 旧 Mss32 ABI、WASAPI、回调、生命周期结论待重新核对 |
| 共享底座 | shared/ | 待审 | 压缩、编解码、Hook、内存和 runtime contract 尚未逐项复核 |
| 工程控制面 | tools/ | 待审 | h3ctl 命令、构建入口、打包和部署校验尚未复核；tools/h3ctl/convert_bc7.go 有既存修改，本轮不覆盖 |

## 二、已复核能力：H3HD 当前已审子模块

### 2.1 画布布局与原生位点

- H3HD/src/complete4_hd_canvas.cpp 当前 kNativeCanvasSites 为 230 项；旧 P2 的 208 项已过期。源文件顶部的分组注释仍写 192，属于源注释漂移。
- ComputeAdvMapLayoutSpec 构造 AdvMapLayoutSpec，集中描述 viewport、sidebar、minimap、hero/town list、action buttons、InfoBox、status/resource/date bar 与 hero panel。
- Native8x7 模式在 canvasHeight >= 664 时启用；800×600 仍为 Vanilla5x5。
- ComputePhase2AdvMapItemGeometry 虽然读取 AdvMapLayoutSpec，但仍按坐标和尺寸阈值分类部分子控件，尚未做到完整的控件 ID/字段驱动布局。

### 2.2 1X/3X Chrome

- ADVMAP、ADROLLVR、ARESBAR 共用 PlanAdvMapChromeSlices。
- 1X Bitmap816 绘制路径与 3X 资源 Hook 使用相同的 Chrome 切片几何。
- 旧资料中“1X 退回时不切片、只有 3X 有切片”的判断已被当前源码 supersede。
- FillAdvMapExtendedBorderGapBgra 已不在当前 H3HD 树中；Present 后处理不再以程序化褐色块填充边框/侧栏/底栏。

### 2.3 Native8x7 与 roster

- 当前唯一侧栏控件实现为 complete4_native_sidebar_8x7.cpp；旧 complete4_sidebar_8x7_runtime.cpp 不在当前树。
- 原生侧栏声明 19 个立即数补丁、6 个 Hook 目标；8×7 rebuild 路径构建 39 个控件并包含校验、rollback 与生命周期保护。
- complete4_sidebar_roster_sync.cpp 是 roster snapshot、gesture epoch、native readback 和 hit-test 辅助层，并由 host_adventure_sidebar / host_adventure_roster 生产调用；不是第二套叠层绘制轨道。
- 仍未闭合：Compact hero panel 的 move/mana 与最后一行装备格有 10px 重叠候选；town list 仍保留上下箭头和 32px 行距；原生 dialog rebuild/rollback 没有找到专用 runtime 单测。

### 2.4 当前等级

画布/Chrome：L3（生产接线 + 对应离线/PE 单测通过）。  
Native8x7/roster：L3（生产接线 + 纯几何/PE 检查通过，dialog 实际重建与交互未验证）。  
实机画面、交互、稳定性与性能：L4 未验证。

详细证据见 06-逐模块源码复核记录.md 和 90-Evidence/H3HD-ADV-MAP-CANVAS-SIDEBAR-r01.md。

### 2.5 D3D12 HostUI 与 Present

- DirectDraw Host 通过 SetCooperativeLevel 将 HWND owner thread 绑定到 HostUiRuntime；Primary Blt/Unlock 通过 receiver 提交 dirty rect。
- HostUiRuntime/FrameIngress 使用 2-slot immutable frame lease、16ms dirty coalesce、persistent BGRA base 和 dirty-rect incremental conversion。
- PresentOwner 以 HWND/owner thread/viewport epoch/lease 保护窗口生命周期；FrameBackend 使用独立 upload COPY queue（可用时）、direct/upload/copy fence、FLIP_DISCARD swapchain 和可选 Present1 dirty rect。
- async Present 为单槽 latest-wins，仅在无 overlays/menu surround/resize/recovery 等约束时启用；其余路径同步 fallback。
- StopAndDrain 在 receiver、worker、ingress writer 和 GPU fence 未排空时 fail-closed，不强制释放活体资源。
- 当前 L3：对应 DDraw/HostUI/Present 单元与集成测试已通过；真实游戏 L4 未验证。生产 GPU timestamp/event markers 关闭，不能声称生产 GPU P95 已采集。
### 2.6 MapWorldScene / 3X / WRE（部分复核，未通过）

- Native40 gate 后安装 DEF/PCX/CSprite hooks；AdvManager Draw 用 TilePhaseTransaction 捕获 map session、camera、viewport、tile identity。
- MapWorldScene 使用 packet key、heroPacketKeys_ 与 8×8 spatial chunks，Present 时按 session/camera/viewport/resolver/device/target generation 做可见 packet 提取和缓存。
- HEAD hero index/packets_ 几何增长优化已读；但 IsPacketIndexConsistentForTesting 没有被测试调用。
- fullchain matrix 6430 项检查有 1 项失败：pending animated terrain draws 未反映到 EstimatedMemoryBytesLocked 快路径缓存，可能削弱 kMaxCacheBytes admission。
- Asset index/decode micro test 与 D3D12 streaming residency unit 通过；完整 HdAssets3XRuntime/3X sink 没有端到端 CTest。
- Combat state 有生产接线并冻结 eviction/限制 disk I/O，但 active/adjacent creature tier pinning 和 transient purge 未接入当前 upload descriptors；不能称为完整 combat residency。
- 当前 MapWorldScene L2/阻断，asset index/decode 与 streaming manager 各自 L3 unit；完整 3X/WRE 集成 L2，L4 未验证。详见 H3HD-MAP-WORLD-SCENE-3X-WRE-r01.md。
## 三、尚待逐项确认的模块边界

下列名称仅表示源码目录存在，不代表本轮已验证其运行时形态：

- H3HD：MapWorldScene/3X/WRE 尚有 memory accounting 测试失败与 combat tier 集成缺口；FontOverlay/DirectWrite/Sprite3X sink 内部、本地化、窗口输入、冒险地图宿主、玩法融合、PvP、Hook 协调与退出生命周期仍待逐项审计。
- H3Feature：特性清单、静态宿主链接、生产调用方、配置/持久化、测试和实机验收。
- LuckbarNet：C ABI 导出、DirectPlay/IPC、netcore/server/agent/node、锁/队列/重连、存档与 PvP 状态机。
- H3Audio：Miles ABI、设备创建/恢复、WASAPI 回调、解码/喂数线程、DllMain 与卸载生命周期。
- shared/tools：共享库 ABI、内存/PE 工具、压缩编解码、h3ctl 构建/测试/打包/部署。

未完成深读前，不复用旧文档中的 LOC、导出数量、Hook 组数、特性总数或性能风险评级。