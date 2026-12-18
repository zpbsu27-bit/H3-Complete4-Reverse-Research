# P1 — VCMI 全局功能与技术架构地图

- **资料归属：** P1 — VCMI 全局功能与技术架构地图
- **集合位置：** 03-Research-Collections/P3-官方 HD 2015  VCMI 参考/VCMI/
- **地图状态：** P1-G ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN
- **构建状态：** P1-F SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN
- **其他未决：** P1-C runtime BLOCKED/OPEN；P1-E-01/02 runtime OPEN；P1-E-03 AI DEFERRED
- **权威总报告：** 03-Research-Collections/P3-官方 HD 2015  VCMI 参考/VCMI/00-P1-VCMI全局架构地图.md
- **固定参考快照：** 03-Reference-Source/VCMI-develop-0e444096-full
- **源码身份：** 0e444096f634b6aa6fa17739e89d46e4fc0e4b13
- **许可证：** GPL-2.0-or-later；仅吸收架构和行为事实，不复制受 GPL 约束的实现代码进入闭源 Complete4。

## 1. P1 研究目标与边界

P1 的交付是 VCMI 全局功能与技术架构地图，覆盖：

- 顶层模块和功能域；
- 核心库、Client、Server、媒体后端和外围工具的依赖关系；
- 客户端启动、GameEngine 主循环、资源初始化、网络权威、存档、渲染与退出流程；
- 核心对象 owner、生命周期和线程/任务边界；
- CMake target、source/link/config/test graph；
- 已完成、OPEN、BLOCKED、DEFERRED 的架构和运行时边界。

P1 只形成参考架构地图，不宣称 VCMI 全量 build/test/runtime 已通过，也不作 Complete4 的迁移裁决。VCMI 的 SDL Renderer/Texture 不是 D3D12 实现；VCMI 源码实现不得复制进闭源 Complete4。

## 2. 顶层模块与职责

| 模块 | 主要职责 | 典型目录/对象 |
|---|---|---|
| Shared Game Core | 游戏数据模型、实体、地图、规则、Bonus、序列化、资源与 Mod 服务 | lib/、libFacade/、GameLibrary |
| Authoritative Server | 接收请求、校验和处理 gameplay、拥有权威状态并发布结果包 | server/、serverapp/、CVCMIServer、CGameHandler |
| Client Logic / UI | 应用 Server 状态包、管理玩家/战斗界面、输入与地图显示 | client/、clientapp/、GameInstance、GameEngine |
| Media Backend | Window、Input、Audio/Video、Canvas、Surface/Texture 和最终屏幕提交 | clientsdl2/、clientsdl3/ |
| Extension Execution | Mod/Lua/Activity 和 AI 执行层 | lib/modding/、luascript/、server/activities/、AI/ |
| Tools / Services | Launcher、Map Editor、Lobby、独立 Server、测试和发行辅助 | launcher/、mapeditor/、lobby/、test/、平台目录 |

游戏规则/权威状态与渲染后端分离。Client 发送请求并应用 Server 结果；Server 负责 gameplay mutation。

## 3. 功能域与依赖主线

| 功能域 | 主要模块 | 主体关系 |
|---|---|---|
| Resource / VFS / Mod | lib/filesystem、lib/modding、GameLibrary | 配置/Mod → ResourceHandler/VFS → 内容 handlers → 地图、渲染、脚本 |
| Entities / Game State | lib/entities、lib/constants、lib/bonuses、lib/gameState | 内容注册 → Library services → GameState / UI / AI |
| Map / Rules / Pathfinder | lib/mapping、lib/mapObjects、lib/pathfinder、lib/events | 地图加载/生成 → GameState → Server rules / Client view |
| Battle / Spells | lib/battle、lib/spells、server/battles、client/battle | Server 计算状态 → pack/event → Client battle UI |
| Turn / Activity | server/activities、server/processors | 玩家请求/事件 → Activity/Processor → GameHandler |
| Network / Sync | lib/network、lib/networkPacks、server、client | Client request → Server validate/apply → result pack → Client update |
| Save / Serialization | lib/serializer、lib/gameState、mapping | GameState/Map → Serializer → save/load |
| RMG | lib/rmg | template/seed/options → zone/placement/modifiers → map |
| Mod / Lua | lib/modding、luascript、server/activities | Mod/VFS/content → script service → dispatcher/activity → callbacks |
| AI | AI/、lib/callback、client/Client.cpp | AI factory → player/battle interface → callback → Server/game actions |
| Render / Media | client/render、client/mapView、clientsdl2/3/render | Map/UI → Canvas/Image → SDL Renderer/Texture → ScreenHandler |
| Input / Window | clientsdl2/3/events、media、render/ScreenHandler | OS/SDL events → InputHandler/Window/Screen → GameEngine/UI |

## 4. 启动、主循环、权威状态和资源流程

### 4.1 Client 启动与退出

1. clientapp/EntryPoint.cpp::main 解析命令行、设置工作目录和日志。
2. 创建 GameLibrary，执行 initializeFilesystem(false)，读取 filesystem config、settings 和 Mod filesystems。
3. 非 headless 模式创建 GameEngine 与 GameInstance。
4. loading thread 执行 GameLibrary::initializeLibrary；完成后 join 并发布 LIBRARY。
5. 创建 Graphics，通知 RenderHandler library loading finished，初始化 message/cursor。
6. 进入 main menu 或 map/save 路径，最终调用 ENGINE->mainLoop。
7. ScopeGuard cleanup 结束 gameplay/network、清理 UI、释放 GAME/graphics、等待 async tasks，再销毁 ENGINE 和 LIBRARY。

### 4.2 GameEngine 主循环与 Present

client/GameEngine.cpp:112-154 的主循环先 fetch input events，再按 wantsFrameRendered 和 max frame skip 决定是否渲染。updateFrame 在 interfaceMutex 下执行 engineUser update、事件处理、layer 清理、窗口 redraw、performance overlay、screen texture 更新和 cursor update；之后调用 ScreenHandler::presentScreenTexture 并执行 FPS delay。

这证明客户端 GUI/update/redraw/screen update/final present 的源码责任链，不代表实际帧率、GPU 或完整 runtime 已验收。

### 4.3 Client / Server 权威边界

- CServerHandler 管理本地/远程连接入口。
- ServerRunner 可在线程或独立进程启动本地 Server。
- CVCMIServer 负责 Server 网络入口和运行。
- CGameHandler 负责 gameplay pack、规则处理和服务端状态。
- CClient 处理 Server packs，更新客户端状态并驱动 Player/Battle interfaces。

InternalConnection 与 NetworkConnection 是不同传输实现；VCMI TCP framing/CPack 不等于原版 DirectPlay 4 wire。

### 4.4 Resource / Mod 初始化

GameLibrary.cpp 建立 ResourceHandler 和 filesystem、settings/persistent storage、Mod filesystems、游戏数据模式、配置/文本/实体/技能/法术/对象/战场/模板 handlers、Lua scripting service 和 map format settings。VFS/Mod/内容注册属于共享核心 Library 初始化，不是渲染 backend 的附属功能。

## 5. Owner、生命周期与线程边界

| 对象/责任 | Owner 关系 | 已知边界 |
|---|---|---|
| LIBRARY / GameLibrary | 进程级共享内容/配置/实体服务；LibraryHandlerPtr 管理 handlers | filesystem 初始化先于 library handlers；client/server app 都使用 |
| ENGINE / GameEngine | 客户端 GUI/render/input 主循环 owner；持有 Window/Screen/Render/Input/Cursor/AsyncRunner 和 interface mutex | 主 UI/render loop 责任已确认；所有 callback 线程归属未穷尽 |
| GAME / GameInstance | 客户端 session owner；持有 ServerHandler、map/interface 关系 | end session 释放 map/server/interface 相关资源 |
| CVCMIServer | Server 网络入口、连接生命周期和 CGameHandler owner | Server worker 与各类 callback 线程细节仍 OPEN |
| CGameHandler | Server authoritative gameplay handler；持有 GameState 引用和 processors | 不与客户端 Render owner 混为一体 |
| CClient | 客户端状态访问、网络包应用、Player/Battle interfaces | thread/process/remote 模式下对象身份边界需分别核验 |
| ServerRunner | ServerThreadRunner 或 ServerProcessRunner | thread 模式与独立进程模式不是同一内存模型 |
| Lua / RMG / SDL resources | Lua Context/Pool/Dispatcher、TBB/RMG、Surface/Texture/GpuResources | runtime thread stress、save/reload、device recovery 未验证 |

线程/owner 是横切维度；不能因为存在 mutex、TBB 或 async runner 就推断全引擎采用统一线程模型。

## 6. P1-A 至 P1-G 状态矩阵

| 子项 | 主题 | 当前状态 | 证据边界 |
|---|---|---|---|
| P1-A | 图形、资源、动画、缓存、Canvas、Present | 源码主链已建立；RUNTIME OPEN | 未发现完整 renderer/SDL Canvas 专项 vcmitest；不代表 GPU/runtime PASS |
| P1-B | DEF 格式与真实样本差分 | 静态差分完成 | 10,336 帧 / 54,118,674 像素离线静态差分；不是 GPU/render runtime |
| P1-C | 字体、文本、输入、窗口、DPI | SOURCE 部分闭环；RUNTIME BLOCKED/OPEN | TextOperationsTest 已接线；字体 raster、GBK/CJK wrap、SDL input/window runtime 未完整验证 |
| P1-D | GameState、Server、Battle、Network、Serializer | SOURCE-CLOSED / RUNTIME-OPEN | SaveGame/SaveFile/NetPack/server test source 已接线；没有由此推断实际测试通过 |
| P1-E-01 | RMG | SOURCE-REVIEW COMPLETE / RUNTIME-OPEN | 组件源码审查已完成；RMG test 文件未接入 vcmitest |
| P1-E-02 | Mod / Lua / Activity | SOURCE-REVIEW COMPLETE / RUNTIME-OPEN | 组件研究已完成；不重复展开；Lua Context/Pool/coroutine runtime 未验收 |
| P1-E-03 | AI | DEFERRED | 只确认架构位置；只有 P2/P3 证明 AI 是 Complete4 目标能力或关键依赖时才评估 |
| P1-F | CMake / build / test graph | SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN | target/source/link/config/test graph 已映射；未 configure/build/ctest |
| P1-G | 全局架构图、模块关系、流程、owner/lifecycle | ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN | P1 全局地图交付已核销；独立 runtime/open 项继续保留 |

补充边界：
- P1-F 统计 164 个 test-local .cpp 中 159 个进入 test/CMakeLists，5 个未接线；没有执行完整 vcmitest。
- P1-C-03 source contract checker 22/22 PASS 只验证源码结构，不是 runtime PASS。
- 后续 R41 隔离 MinGW/SDL2 参考实验的 1,147/1,147 enabled CTest PASS 属于带研究性 cursor/MinGW compatibility patches 的隔离工作区，不等于未修改 upstream 构建或完整游戏运行；SDL3 未验证。
- P1-C runtime 与 P1-E runtime 不因 P1-G 地图关闭而自动关闭，也不应伪装成 PASS。

## 7. P1-G OPEN / BLOCKED / DEFERRED 清单

1. VCMI 快照无 .git 元数据：沿用既有下载/归档身份，不声称本轮可从快照重新 git rev-parse。
2. SDL3 CMake 注释与 SDL3 API 源码不一致：source/API port confirmed；backend runtime completeness OPEN。
3. 5 个 test-local .cpp 未接入 vcmitest：保留并登记，不自动加回 CMake。
4. P1-C SDL3/font/input runtime 与 FSC-01 runtime：BLOCKED，等待明确测试准入、有效 FixtureLease 和隔离运行环境。
5. P1-E-01 RMG、P1-E-02 Mod/Lua/Activity runtime：OPEN；保留源码审查结论，不重复审查。
6. P1-E-03 AI 深入源码：DEFERRED。
7. VCMI configure/build/test：原 P1-F 为 BUILD-OPEN；后续隔离 R41 结果不能升级为 upstream 或完整游戏 runtime。
8. Complete4 全局能力地图属于 P2，不由 P1 提前裁决。
9. 原版 EXE / 5.8 DLL 不属于 P1；需按后续阶段门单独授权。

## 8. P1 权威资料入口

- 全局地图原件：03-Research-Collections/P3-官方 HD 2015  VCMI 参考/VCMI/00-P1-VCMI全局架构地图.md。
- 长期技术论证：高清引擎自研-调研全集.md；附录 D 为 P1-C-04 字体系统，附录 E 为 P1-D-02 Gameplay/Savegame，附录 G 为 P1-E-01 RMG，附录 H 为 P1-E-02 Mod/Lua/Activity。
- P3 的 VCMI/Complete4 crosswalk 历史资料另列在 04-Complete4交叉映射与遗留边界.md，不是 P1 阶段交付，也不代表当前 P3 已启动。
