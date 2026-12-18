# P1 — VCMI 全局功能与技术架构地图（第一版）

- 项目：Heroes III Complete4 / HD 4.0 高清引擎预研
- 阶段：P1 — VCMI 全局架构地图
- 状态：**DRAFT / SOURCE-STRUCTURE-CONFIRMED / RUNTIME-OPEN**

## 1. 全局架构结论

VCMI develop 是一个完整的 Heroes III 替代引擎，主要分成：

1. **共享游戏核心库**：游戏数据模型、规则、地图、战斗、状态、序列化、网络协议、资源/Mod/RMG 等。
2. **权威游戏服务端**：接收玩家请求、执行业务规则、推进权威状态、发布结果包。
3. **客户端逻辑和 UI**：玩家接口、地图/战斗界面、输入事件、UI 状态、网络包应用。
4. **媒体平台后端**：窗口、输入设备、音频/视频、Surface/Texture、SDL Renderer 和最终屏幕提交。
5. **扩展执行层**：Lua 脚本模块和多种 AI 实现。
6. **工具/外围程序**：Launcher、Map Editor、Lobby 服务、独立 Server、测试程序。

VCMI 的游戏规则与状态不属于渲染后端。客户端和服务端共享核心库，但服务端处理权威 gameplay；客户端主要呈现状态、发送请求并应用服务器结果。SDL2/SDL3 是媒体平台后端选择，不是游戏逻辑层。

## 2. 顶层目录与职责地图

| 顶层路径 | 架构职责 | 主要内容 / 边界 |
|---|---|---|
| `lib/` | 共享游戏核心 | `gameState`、`entities`、`mapObjects`、`mapping`、`battle`、`bonuses`、`spells`、`pathfinder`、`serializer`、`networkPacks`、`filesystem`、`modding`、`rmg`、`texts`、`scripting` 等 |
| `include/vcmi/`、`include/vstd/` | 公共接口和基础工具 | 已确认 Artifact/Creature/Entity/Faction/Hero/Skill/Resource/Player/ServerCallback/Services 等 service contracts，以及 events/scripting/spells 子域；本轮完成架构级目录索引，不逐接口审计 |
| `server/` | 权威 gameplay 服务层 | `CVCMIServer`、`CGameHandler`、server netpack visitors、activities、battle processors、turn/player processors |
| `serverapp/` | 独立服务端可执行程序 | `vcmiserver` 入口、库初始化、服务器启动与运行 |
| `client/` | 客户端逻辑与 UI | `GameEngine`、`GameInstance`、`Client`、`CServerHandler`、adventureMap、battle、mapView、gui、render、widgets、windows、replay、netlag |
| `clientsdl2/`、`clientsdl3/` | 可替换媒体平台实现 | events、media、render；SDL2/SDL3 由 CMake 选择其一 |
| `clientapp/` | 客户端可执行程序 | `vcmiclient` 主入口、命令行、启动/清理流程 |
| `luascript/` | Lua 运行时与 API 桥接 | Lua Context/Pool/Instance/Dispatcher、脚本类型和 API 注册；P1-E-02 细节见技术资料库附录 H |
| `AI/` | AI 实现集合 | EmptyAI、Nullkiller2、StupidAI、BattleAI、MMAI；通过 AI factory/接口供游戏客户端调用 |
| `mapeditor/` | 地图编辑器 | Qt UI、地图视图/图层/控制器、地图验证和资源提取；使用共享游戏数据/地图模型 |
| `launcher/` | 启动器与安装/Mod 管理 UI | Qt launcher、首次启动、Mod 管理、更新、启动游戏 |
| `vcmiqt/` | Qt 公共 UI 库 | Launcher/Editor 共享的 Qt 控件和界面基础 |
| `lobby/` | 独立联机大厅服务 | HTTP API、LobbyServer、SQLite 数据库、web UI；与单局权威 server 不同层 |
| `test/` | 自动化测试 | GTest/GMock，按 battle/game/map/serializer/server/AI/RMG/modding 等分域 |
| `Mods/`、`config/`、`scripts/` | 内容与运行配置 | 内置 Mod、配置、脚本数据；由资源系统装载 |
| `dependencies/`、`cmake_modules/`、`conanfile.py`、`Brewfile`、`CMakePresets.json` | 构建与第三方依赖 | Conan/Brew、CMake modules、preset/build profiles、external dependencies |
| `android/`、`ios/`、`osx/`、`win/`、`xcode/`、`nix/`、`docker/`、`rpm/`、`packaging/`、`updates/`、`vcmibuilder` | 平台/分发/更新 | 平台包装、容器、发行包、更新数据和构建辅助 |
| `CI/`、`.github/`、`docs/`、`.claude/`、`AGENTS.md`、`CONTRIBUTING.md`、`license.txt`、`AUTHORS.h` | 工程治理与文档 | CI/workflow、开发规范、许可和作者元数据；不属于 runtime gameplay 模块 |
| `Global.h`、`Version.cpp.in`、`Version.h` | 根级全局/版本支持 | 全局声明和版本生成输入；作为 build/runtime cross-cutting anchors |

## 3. 功能域与架构分层

| 功能域 | 核心归属 | 上游 / 下游关系 | 对 Complete4 预研的意义 |
|---|---|---|---|
| 资源与 VFS | `lib/filesystem`、`lib/modding`、`GameLibrary` | 配置/Mod → ResourceHandler/VFS → 各内容 Handler、地图/渲染/脚本 | 可参考资源来源、覆盖优先级和内容注册边界；不能照搬 GPL 实现 |
| 游戏数据与实体 | `lib/entities`、`lib/constants`、`lib/bonuses` | Mod 内容注册 → Library services → GameState / UI / AI | 说明 VCMI 把内容定义和运行时实体集中在共享核心库 |
| 地图与规则 | `lib/mapping`、`lib/mapObjects`、`lib/pathfinder`、`lib/events` | 地图加载/生成 → GameState → Server rules / Client view | 与高清渲染逻辑分离；地图/规则由核心库拥有 |
| 战斗与法术 | `lib/battle`、`lib/spells`、`server/battles`、`client/battle` | Server 计算战斗状态 → pack/event → Client 战斗界面 | Server processor 和 Client renderer 是不同责任 |
| 回合与活动编排 | `server/activities`、`server/processors` | 玩家请求/事件 → Activity/Processor → GameHandler | Lua/Activity 属于 gameplay orchestration，不是渲染线程 |
| 网络与同步 | `lib/network`、`lib/networkPacks`、`server`、`client` | Client request → Server validate/apply → result pack → Client update | 网络协议和权威状态不能由渲染层修改 |
| 存档与序列化 | `lib/serializer`、`lib/gameState`、`mapping` | GameState/Map → Serializer → save/load | P1-D 已有源码闭环；运行时仍 OPEN，见附录 E/F |
| 随机地图生成 | `lib/rmg` | 模板/seed/options → zone/placement/modifiers → map | P1-E-01 已有源码审查，runtime OPEN，见附录 G |
| Mod / Lua | `lib/modding`、`luascript`、`server/activities` | Mod/VFS/content → script service → dispatcher/activity → game callbacks | P1-E-02 已有源码审查，runtime OPEN，见附录 H |
| AI | `AI/`、`lib/callback`、`client/Client.cpp` | AI factory → player/battle interface → callback → server/game actions | 本轮只确认架构位置；P1-E-03 深入分析 DEFERRED |
| 图形与资源渲染 | `client/render`、`client/mapView`、`clientsdl2/3/render` | Map/UI → Canvas/Image → SDL Renderer/Texture → ScreenHandler | P1-A 已有第一轮调用链；不是 D3D12 实现 |
| 输入/窗口/音频/视频 | `clientsdl2/3/events`、`media`、`render/ScreenHandler` | OS/SDL events → InputHandler/Window/Screen → GameEngine/UI | 属于媒体平台层，不应和游戏规则状态合并 |
| Launcher / Editor / Lobby | 各独立顶层程序 | Qt/HTTP/SQLite → Shared Library 或 Lobby database | 外围工具和服务，不是游戏渲染主链 |

## 4. CMake target 与产品组合地图（P1-F 第一轮）

### 4.1 核心 target

| Target | 定义位置 | 类型 | 架构职责 |
|---|---|---|---|
| `vcmiMain` | `lib/CMakeLists.txt:894` | OBJECT | 共享游戏核心源码集合 |
| `vcmiLua` | `luascript/CMakeLists.txt:128` | OBJECT | Lua runtime / API 实现，依赖核心库 |
| `EmptyAI`、`StupidAI`、`BattleAI`、`MMAI`、`Nullkiller2` | `AI/*/CMakeLists.txt` | OBJECT | 不同 AI 实现；Nullkiller2 明确链接 `vcmiMain` 与 TBB |
| `vcmi` | `libFacade/CMakeLists.txt:20-29` | SHARED 或 STATIC | 聚合 facade，将 `vcmiMain`、Lua 和启用的 AI object libraries 组合为共享/静态核心库 |
| `vcmiservercommon` | `server/CMakeLists.txt:74` | STATIC | 权威 server 业务和 processor/activities |
| `vcmiclientcommon` | `client/CMakeLists.txt:451` | STATIC | 客户端 UI/gameplay/network glue；链接 servercommon、vcmi 和媒体后端 |
| `vcmisdl2` / `vcmisdl3` | `clientsdl2/3/CMakeLists.txt` | STATIC | 平台媒体 backend |
| `vcmiclient` | `clientapp/CMakeLists.txt:36` | EXECUTABLE | 客户端程序 |
| `vcmiserver` | `serverapp/CMakeLists.txt:11` | EXECUTABLE | 独立服务器程序 |
| `vcmieditor` | `mapeditor/CMakeLists.txt` | EXECUTABLE | 地图编辑器 |
| `vcmilauncher` | `launcher/CMakeLists.txt` | EXECUTABLE | 启动器 |
| `vcmilobby` | `lobby/CMakeLists.txt` | EXECUTABLE | SQLite-backed lobby service |
| `vcmitest` | `test/CMakeLists.txt:286` | EXECUTABLE | GTest/GMock 测试集合 |

### 4.2 目标依赖关系

```mermaid
flowchart TD
  Core[vcmiMain OBJECT\nlib: rules / state / map / battle / serializer / VFS]
  Lua[vcmiLua OBJECT\nLua runtime]
  AI[AI OBJECT libraries\nEmpty / Nullkiller2 / Battle / Stupid / MMAI]
  Facade[vcmi SHARED or STATIC\nlibFacade aggregator]
  ServerCommon[vcmiservercommon STATIC]
  ClientCommon[vcmiclientcommon STATIC]
  SDL[ vcmisdl2 OR vcmisdl3 STATIC ]
  Client[vcmiclient executable]
  Server[vcmiserver executable]
  Editor[vcmieditor executable]
  Launcher[vcmilauncher executable]
  Lobby[vcmilobby executable]
  Tests[vcmitest executable]

  Core --> Facade
  Lua --> Facade
  AI --> Facade
  Core --> ServerCommon
  ServerCommon --> ClientCommon
  Facade --> ClientCommon
  SDL --> ClientCommon
  ClientCommon --> Client
  ServerCommon --> Server
  Facade --> Editor
  Facade --> Launcher
  Tests --> Core
  Tests --> ServerCommon
  Tests --> AI
```

**关键架构事实：**
- `lib` 被无条件加入根工程；`AI` 仅在 `ENABLE_CLIENT OR ENABLE_TEST` 时加入；`luascript` 在非 `ENABLE_MINIMAL_LIB` 时加入；`libFacade` 总是加入。
- `server` 在 `ENABLE_CLIENT OR ENABLE_SERVER` 时加入；`client`、媒体后端、`clientapp` 由 `ENABLE_CLIENT` 控制；`serverapp` 由 `ENABLE_SERVER` 控制；`test` 由 `ENABLE_TEST` 控制。
- `ENABLE_SDL3` 选择 `clientsdl3`，否则选择 `clientsdl2`。SDL3 availability 通过 SDL3 / image / mixer / ttf package 探测；显式 CMake option 优先。
- `vcmiclientcommon` 与所选媒体 backend 之间存在相互依赖的静态库耦合（CMake 注释明确说明 backend 使用 GameEngine/gui，clientcommon 又依赖 backend）。这是构建图中的特殊边，不应误画成单向、完全独立的层。
- `vcmi` 是聚合 facade，不是全部 gameplay 逻辑的唯一源码目录；核心实现主要在 `vcmiMain`。
- `vcmitest` 直接链接核心 object libraries / servercommon / 可选 AI 与 Lua，并用 GTest/GMock；`gtest_discover_tests` 负责发现测试。源码定义 test target 不等于本轮已经执行测试。

### 4.3 外部依赖（根 CMake 第一轮）

已从根 CMake 识别的主要依赖类别：
- 基础/数据：Boost（filesystem、program_options 等）、ZLIB、minizip、Iconv。
- 并行：TBB（非 minimal lib）。
- 脚本：LuaJIT 优先，缺失时回退 Lua。
- 客户端媒体：SDL2 或 SDL3、SDL_image、SDL_mixer、SDL_ttf。
- UI/工具：Qt Widgets；模板编辑器可选 Svg/Xml/SvgWidgets。
- 服务/下载/音视频：SQLite3（Lobby）、CURL（按 Launcher 配置）、FFmpeg（视频可选）。
- 图像/纹理：libsquish。
- 测试：GoogleTest / GoogleMock。

本轮只核对 CMake 声明和链接片段，没有验证本机包版本、实际解析到的 imported targets、编译定义最终值或生成器表达式展开。

## 5. 关键运行流程地图

### 5.1 客户端启动与退出

源码入口：`clientapp/EntryPoint.cpp`。

1. `main` 解析命令行、设置工作目录和日志（约 line 145 起）。
2. 创建 `GameLibrary`，调用 `initializeFilesystem(false)`，加载 filesystem config、settings、Mod 文件系统并校验必要数据（line 266 起；具体装载在 `lib/GameLibrary.cpp:154-225`）。
3. 非 headless 模式创建 `GameEngine`（line 338）；创建 `GameInstance`（line 341）。
4. `init` 在独立 loading thread 执行 `GameLibrary::initializeLibrary`（line 91、thread join 周边）；完成后设置全局 `LIBRARY`。
5. 创建 Graphics、通知 RenderHandler library loading finished、初始化 message/cursor；设置 GameInstance 为 Engine user。
6. 进入 main menu 或测试 map/save 路径，最终进入 `ENGINE->mainLoop`（line 431）。
7. ScopeGuard cleanup 结束 gameplay/network、清 UI、释放 GAME/graphics、等待 async tasks、销毁 ENGINE 和 LIBRARY（line 445 起）。

### 5.2 GameEngine 主循环与画面提交

源码：`client/GameEngine.cpp:112-154`。

- 主循环先 fetch input events。
- 根据 `engineUser->wantsFrameRendered` 与 max frame skip 决定是否跳帧。
- `updateFrame` 在 `interfaceMutex` 下执行：回收被淘汰资源、engineUser update、处理事件、清理 released layers、窗口 redraw、performance overlay、更新 screen texture、cursor update。
- 然后调用 `ScreenHandler::presentScreenTexture` 并执行 FPS delay。
- 这说明 GUI/update/redraw/screen update 与 final present 位于客户端引擎循环；不应把它和 Server 的 gameplay authority 合并。

### 5.3 本地/远程游戏连接与权威 Server

代表性源码：
- `client/CServerHandler.cpp:207-234`：本地 Server 启动/连接与远程连接入口。
- `client/ServerRunner.cpp:38,115`：可在线程或独立进程启动本地 Server。
- `serverapp/EntryPoint.cpp:347-387`：独立 server 初始化 GameLibrary，创建 `CVCMIServer`，执行 `prepare` 与 `run`。
- `server/CVCMIServer.cpp:101,144,216`：Server prepare、网络包接收和主运行。
- `server/CGameHandler.cpp:433,515,579`：接收 gameplay pack、初始化游戏和回合推进。
- `client/Client.cpp`：客户端侧处理 server packs、安装玩家/战斗 AI interface、向 server 发送 request。

架构链（概念层）：

```mermaid
flowchart LR
  UI[Client UI / Player Interface] --> SH[CServerHandler]
  SH --> Runner[ServerRunner\nthread or process]
  Runner --> Net[CVCMIServer]
  Net --> GH[CGameHandler]
  GH --> GS[Authoritative CGameState]
  GH --> Packs[Result / state netpacks]
  Packs --> CC[CClient::handlePack]
  CC --> UI
  AI[AI interfaces] --> Callback[Callback API]
  Callback --> GH
```

这张图表达责任关系，不替代每种 netpack 的完整 caller/callee 追踪；网络与序列化细节沿用既有附录 E/F。

### 5.4 资源与内容初始化

源码：`lib/GameLibrary.cpp:154-250`。

1. `CResourceHandler::initialize` 与 `config/filesystem.json` 建立资源加载层。
2. settings / persistent storage / key bindings 初始化。
3. `CModHandler` 创建 Mod filesystems，并建立 identifier storage。
4. 识别游戏数据模式（RoE/SoD/demo）。
5. 建立配置、文本、实体、技能、法术、对象、战场、障碍、模板等 handlers。
6. 建立 Lua scripting service，安装脚本类型；执行 Mod load / afterLoad。
7. 建立 map format settings，完成必要的实体派生数据初始化。

因此 VFS/Mod/内容注册是共享核心 Library 初始化的一部分，不是渲染 backend 的附属功能。Mod 优先级和 Lua 具体执行生命周期分别引用附录 H。

### 5.5 渲染与媒体后端

代表性源码：
- `client/GameEngine.cpp`：拥有 RenderHandler / ScreenHandler / InputHandler / WindowHandler 等接口实例。
- `clientsdl3/render/Canvas.cpp`：同时支持 SDL_Surface-backed Canvas 和 SDL_Texture render-target Canvas；纹理路径使用 `SDL_RenderTexture`。
- `clientsdl3/render/SDLImage.cpp`：SDL3 surface/texture、palette version 和 texture cache。
- `clientsdl3/render/ScreenHandler.cpp`：screen/layer texture 与最终 screen presentation（既有 P1-A 证据）。

**重要的源码不一致：** `clientsdl3/CMakeLists.txt` 存在注释称 sources 仍是未修改 SDL2 implementation、是 SDL3 port 起点而非 working backend；但本目录当前 `Canvas.cpp` / `SDLImage.cpp` 明确 include SDL3 headers，并调用 SDL3 的 `SDL_RenderTexture`、`SDL_RenderTextureRotated`、`SDL_SetPaletteColors`。本轮不以旧注释或单个 API 命中决定“完整可运行”；暂记为 **SDL3 source/API port confirmed; backend runtime completeness OPEN**，需后续查 CMake comment 是否过时并核验实际配置/构建/运行。

## 6. 线程、对象 owner 与生命周期（架构级）

| 对象/责任 | 当前源码证据 | 本轮可确认的架构事实 | 未完成边界 |
|---|---|---|---|
| `LIBRARY` / GameLibrary | `clientapp/EntryPoint.cpp`、`lib/GameLibrary.cpp` | 进程级共享内容/配置/实体服务入口；client/server 启动都初始化它 | 所有 handler 的完整 owner graph 不在本轮展开 |
| `GAME` / GameInstance | `clientapp/EntryPoint.cpp`、`client/GameInstance.cpp` | 客户端游戏实例容器，承载 server handler、map/interface 等实例关系 | 成员全生命周期表后续按需补 |
| `ENGINE` / GameEngine | `client/GameEngine.cpp` | 客户端 UI/render/event 主循环 owner；持有各类 handler；有 interface mutex 和 async runner | 所有回调线程归属需增量补图 |
| `CVCMIServer` / `CGameHandler` | `server/CVCMIServer.cpp`、`server/CGameHandler.cpp` | Server 网络入口与权威 gameplay handler 分层 | server worker/thread 与每种 pack 的同步细节需单独补 |
| Lua Context / Pool / Dispatcher | 技术资料库附录 H | Mod scripts 与 map-event coroutine 使用不同执行模型 | runtime thread stress / save-reload 未验证 |
| RMG / TBB | 技术资料库附录 G、AI CMake | RMG/AI/资源处理存在并行能力与 TBB 构建依赖 | 本轮不核验具体 scheduler runtime |
| SDL GPU resources | `clientsdl3/render/Canvas.cpp`、`GpuResources` | texture generation / deferred destruction 已进入 SDL3 render 源码 | device/backend runtime 与失败恢复未在本轮执行 |

线程和 owner 是横切维度，不能把“有 mutex / 有 TBB / 有 async runner”概括成整个引擎统一线程模型。本轮只给出模块归属和已知主线程边界；细节继续按现有 P1-A/C/D/E 证据补齐。

## 7. 测试分层

- 根工程通过 `ENABLE_TEST` 控制是否加入 `test/`。
- `test/CMakeLists.txt` 创建单一 `vcmitest` 可执行目标，源文件按 battle、bonus、entity、events、filesystem、game、json、map、modding、netpacks、nullkiller2、quest、rmg、serializer、server、spells、texts 等领域组织。
- 使用 GoogleTest/GoogleMock；`gtest_discover_tests(vcmitest)` 发现测试；测试数据被复制到 build tree 的 testdata 目录。
- CMake 注释提醒不建议逐个用 CTest 单独运行测试，因为 VCMI 有较慢的全局初始化。
- 这些是测试目标/组织方式的源码事实；本轮没有执行测试，没有记录 PASS。

## 8. 架构覆盖状态与待补齐项

| 领域 | 当前覆盖 | 证据入口 | 下一步 |
|---|---|---|---|
| 顶层目录 / 模块职责 | 第一版已建立 | 根目录清单、根 CMake、各模块 CMake | 补公共 include API 与外围平台目录索引 |
| 核心库与游戏数据模型 | 架构边界已建立 | `lib/CMakeLists.txt`、`GameLibrary.cpp`、既有附录 E/F/G/H | 只补模块依赖总览，不重复已完成专题 |
| Server / Client 分层 | 第一版已建立 | client/server/serverapp 入口与 target | 补 network pack 的总体类别图，不逐 pack 深挖 |
| Render / Media backend | 第一版已建立 | GameEngine、clientsdl3 Canvas/SDLImage、P1-A | 核对 SDL3 CMake 注释与实际 target/runtime 状态 |
| Mod / Lua / Activity | 组件级已完成 | 技术资料库附录 H | 不重复审查；runtime OPEN 保留 |
| RMG | 组件级已完成 | 技术资料库附录 G | 不重复审查；runtime OPEN 保留 |
| AI | 仅确认架构位置 | `AI/CMakeLists.txt`、`client/Client.cpp`、`libFacade/CMakeLists.txt` | E-03 仅在 P2/P3 证明 AI 与 Complete4 能力/依赖有关时再评估 |
| Save / network | 组件级源码闭环 | 技术资料库附录 E/F | runtime/build/test 仍 OPEN |
| CMake / build / test graph | SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN | 根 CMake、核心 target/link/compile definitions、平台条件、test_SRCS 和 5 个未接线测试源已映射，见 §§12–14 |
| 线程 / owner / lifecycle | 架构级初图 | GameEngine、GameLibrary、Server、附录 G/H | 补跨层线程/owner 总图，不启动无关压力测试 |

### 当前明确未做

1. 未执行 CMake configure、编译、链接或 install/package。
2. 未执行 VCMI unit/integration tests、runtime、TSAN 或故障注入。
3. 未证明 SDL3 backend 在本机目标配置下完整可运行；CMake 注释与当前 SDL3 API 源码存在矛盾。
4. 未完成全部 CMake compile definitions、platform conditions、link interface、transitive dependency 的闭包。
5. 未完成 AI 的 decision/goal/behavior → callback → server mutation 专项调用图。
6. 未完成所有 public interface、所有核心对象字段、所有线程锁的逐项地图；这些不属于本轮全局架构粒度。

## 9. 对 Complete4 的阶段边界（不是 P3 裁决）

本阶段只形成后续映射坐标，不提前决定迁移方案：

- VCMI 的 `lib` / Server / Client / SDL backend 分层可用于对照 Complete4 的职责划分。
- VCMI 的 SDL_Renderer / SDL_Texture 是媒体后端参考，**不是 D3D12 实现**；Complete4 目标仍按总账规定以原版 EXE 为逻辑/状态 owner、D3D12 为自有高清渲染目标。
- VCMI 的独立 Server 权威模型不能直接套到 Complete4；Complete4 必须以原版 EXE 真实调用合同为准。
- VCMI 的 Mod/Lua/RMG/AI/serializer 机制只有在 P2/P3 阶段与 Complete4 真实能力对照后，才能给出 KEEP ORIGINAL / PORT IDEA / REWRITE / OUT OF SCOPE / NEED EXE EVIDENCE。
- VCMI GPL-2.0-or-later；本报告记录架构事实，不将其源码实现复制到闭源 Complete4。

## 10. 关键源码 SHA-256（本轮固定）

以下 SHA-256 由本机 PowerShell `Get-FileHash -Algorithm SHA256` 读取固定快照中的文件所得：

| 文件 | SHA-256 |
|---|---|
| `CMakeLists.txt` | `CEAE314A32DAA694E4C2432707AFED7B3B27A96FA6329A162A74B641F0F9B5EC` |
| `lib/CMakeLists.txt` | `50542AE25D6FD1BF8B2EF2ADA35A31F24D825D28333422041C066B434B0C08D9` |
| `libFacade/CMakeLists.txt` | `2A5883B663FDA42B60FCE617944249CCBBAC8CF9E357DB6E9D6DF4EB6DA76719` |
| `client/CMakeLists.txt` | `48F1EA78FF292447A3A80D04C7A145D61CD42CBB8FAA19D1DC10B65BC2ECE77C` |
| `clientapp/EntryPoint.cpp` | `6778B5C8E7EE215CDB9CEE6DE3AE6398C77048857A950AD13783A2536CD56E31` |
| `client/GameEngine.cpp` | `1A69265950C246C00CDD0FF204F07326652EE53BFFE858700A417ADF7673C849` |
| `lib/GameLibrary.cpp` | `0B05A232C31FB35E93DF36F7AE1249598593E4F8A417E34EF6EFAC39A2760A86` |
| `server/CMakeLists.txt` | `3C083E4061B93EFBE0ED725F055111112CFF8027E9C4D379FDA94CB70D604B3C` |
| `serverapp/EntryPoint.cpp` | `6A16921374B0C7CA8042F6C2DC485FED8468B81372C434CCB0B4E0967515534C` |
| `server/CVCMIServer.cpp` | `01364DBEB2177C68EFC855F5FB34A5BEA10A8EE763B7964802FA4A483BB1764E` |
| `server/CGameHandler.cpp` | `AD7F0F1A6A18210870BBFAF67F9EEED6F73AF544533CF5508B0D8AB435AC1E28` |
| `clientsdl3/CMakeLists.txt` | `4FD79BD6C7C7CD6A3E8DB4C8B320C051F87A180883D271D319AFD38F242BC4AD` |
| `clientsdl3/render/Canvas.cpp` | `3B726AD2176CFC9C7DAB5A176F3565D44947540F77D388208D30E68266C2FF1D` |
| `AI/CMakeLists.txt` | `9EAC2FEA4E1FEAF79F1800555C9CD0057DEEE6A1C2B09699CF81CE70745BAAA5` |
| `test/CMakeLists.txt` | `7E0049353BA9348615C2A32901DEA12251AF322AF709ABA49D9B94443D0C3739` |

---

## 11. 本轮结论

**P1-G 全局架构地图交付物已核销；P1-C/P1-E runtime 仍保持独立 OPEN，不将源码研究写成运行时通过。**

P1-F 的 CMake 静态 target/source/link/config/test graph 已核销；P1-G 的 P1-A 至 P1-F 证据索引、线程/owner/lifecycle 总图、模块相关性和未决问题均已汇总。P1-C/P1-E runtime 作为独立 OPEN 保留。

**下一步唯一优先任务：P2 Complete4 当前源码、构建与生产调用链能力地图；P1-E-03 AI 仅在 P2/P3 证明相关时再评估。**

## 12. P1-F 第二轮：target → source → library → executable/test 闭合

### 12.1 Target 与源码归属

| Target | 源码集合 / 来源 | 条件与说明 |
|---|---|---|
| vcmiMain OBJECT | lib/CMakeLists.txt 中 lib_SRCS + lib_HEADERS；完整 gameplay 主要在 lib_MAIN_SRCS | lib_MAIN_SRCS 仅在 NOT ENABLE_MINIMAL_LIB 时并入；基础文件系统/JSON/logging/network/text/config 等仍属于基础库 |
| vcmiLua OBJECT | luascript/CMakeLists.txt 的 lualib_SRCS / lualib_HDRS | NOT ENABLE_MINIMAL_LIB 时加入；LuaJIT 优先，随后 Lua target fallback；依赖 vcmiMain |
| EmptyAI / StupidAI / BattleAI / MMAI / Nullkiller2 OBJECT | AI 子目录各自的源码列表 | Stupid/Battle/MMAI/Nullkiller2 受各自 ENABLE_* 开关；EmptyAI 在 AI 聚合目录中无条件加入；AI 目录只在 ENABLE_CLIENT OR ENABLE_TEST 时加入 |
| vcmi STATIC/SHARED | libFacade/Facade.cpp + object libraries | ENABLE_STATIC_LIBS 决定 STATIC/SHARED；链接 vcmiMain、非 minimal 的 vcmiLua，以及启用的 AI object libraries |
| vcmiservercommon STATIC | server/CMakeLists.txt：activities、battles、processors、CVCMIServer、CGameHandler、netpack visitors 等 | 只在 ENABLE_CLIENT OR ENABLE_SERVER 时加入 |
| vcmiclientcommon STATIC | client/CMakeLists.txt：adventureMap、battle、gui、lobby、mainmenu、mapView、netlag、render、replay、widgets、windows、Client/GameEngine/GameInstance 等 | ENABLE_CLIENT 时加入；包含共享 UI/gameplay glue，不含具体 SDL2/SDL3 backend 实现 |
| vcmisdl2 / vcmisdl3 STATIC | 各自 events、media、render 源码集合 | ENABLE_CLIENT 时二选一；SDL3 需要 SDL3 + image + mixer + ttf 全套 package |
| vcmiclient | clientapp 源码 | 通常 EXECUTABLE；ANDROID 时 SHARED library；ENABLE_SINGLE_APP_BUILD 可把 launcher/editor 对象并入 |
| vcmiserver EXECUTABLE | serverapp/EntryPoint.cpp 等 | ENABLE_SERVER 时加入，链接 vcmiservercommon |
| vcmilauncher | launcher 源码 | 通常 EXECUTABLE；ENABLE_SINGLE_APP_BUILD 或 ANDROID 时以 OBJECT 形式并入单一 app |
| vcmieditor | mapeditor 源码 | 通常 EXECUTABLE；ENABLE_SINGLE_APP_BUILD 或 ANDROID 时以 OBJECT 形式并入单一 app |
| vcmiqt STATIC/SHARED | vcmiqt 源码 | ENABLE_SINGLE_APP_BUILD、ENABLE_STATIC_LIBS 或没有同时启用 Editor+Launcher 时为 STATIC；否则 SHARED |
| vcmilobby EXECUTABLE | lobby HTTP API / LobbyServer / SQLite storage | ENABLE_LOBBY 时加入；独立于单局 CVCMIServer |
| vcmitest EXECUTABLE | test/test_SRCS + headers + mocks + GTest/GMock | ENABLE_TEST 时加入；按测试域组织，部分 AI tests 条件加入 |

### 12.2 核心链接边

| From | To | 可确认关系 |
|---|---|---|
| vcmi | vcmiMain | PRIVATE；并向使用者传播 vcmiMain 的 include/link/compile-definition interface |
| vcmi | vcmiLua | NOT ENABLE_MINIMAL_LIB 时 PRIVATE |
| vcmi | EmptyAI / Nullkiller2 / StupidAI / BattleAI / MMAI | ENABLE_CLIENT OR ENABLE_TEST 后按各 ENABLE_* 开关聚合 object libraries |
| vcmiservercommon | vcmiMain interface properties | 从 vcmiMain 读取 INTERFACE_LINK_LIBRARIES、INTERFACE_INCLUDE_DIRECTORIES、INTERFACE_COMPILE_DEFINITIONS；不直接拉入 vcmi facade，避免把 facade object 集合重复带入 |
| vcmiclientcommon | vcmiservercommon | PRIVATE |
| vcmiclientcommon | vcmi + VCMI_MEDIA_BACKEND | PUBLIC；backend 是 vcmisdl2 或 vcmisdl3 |
| vcmisdl2 / vcmisdl3 | vcmiclientcommon + vcmi + SDL packages | PUBLIC；CMake 注释明确说明 clientcommon 与 backend 相互依赖：backend 需要 GameEngine/gui，clientcommon 又使用 backend |
| vcmiclient | vcmiclientcommon + SDL core | PRIVATE；单一 app 模式可附加 vcmilauncher / vcmieditor |
| vcmiserver | vcmiservercommon + minizip | PRIVATE |
| vcmilauncher | vcmi + vcmiqt + Qt Widgets + SDL core | 按平台/SDL 版本选择；可选 innoextract、Discord |
| vcmieditor | vcmi + vcmiqt + Qt Widgets | 模板编辑器可额外链接 Qt Svg/Xml/SvgWidgets |
| vcmiqt | vcmi + Qt Core/Widgets | PUBLIC/target interface 由 Qt target 提供 |
| vcmilobby | SQLite3 | PRIVATE；独立 lobby database |
| vcmitest | gtest + gmock + vcmiMain + vcmiservercommon + SYSTEM_LIBS | 可选 vcmiLua / EmptyAI / StupidAI / MMAI / TBB；Nullkiller2 object files 在 ENABLE_NULLKILLER2_AI 时通过 target_sources 直接加入 |

**重要构建结构：** vcmiclientcommon 与 SDL backend 不是完全独立的单向层，而是静态库相互引用。Server common 和 Test 刻意绕过 vcmi facade，直接消费 vcmiMain 的 object/interface，以避免重复聚合全局对象。这是 target graph 的关键结构，不可用简单的 Client → Backend → Core 单向图代替。

### 12.3 配置开关与产品组合

根 CMake 的默认/条件行为：

- 默认 ENABLE_CLIENT=ON、ENABLE_VIDEO=ON、ENABLE_TRANSLATIONS=ON、ENABLE_LAUNCHER=ON、ENABLE_EDITOR=ON、ENABLE_SERVER=ON；ENABLE_TEST=OFF、ENABLE_LOBBY=OFF、ENABLE_MINIMAL_LIB=OFF、ENABLE_SINGLE_APP_BUILD=OFF、ENABLE_STATIC_LIBS=OFF。
- ENABLE_NULLKILLER2_AI、ENABLE_STUPID_AI、ENABLE_BATTLE_AI、ENABLE_MMAI 默认 ON；Discord 默认 ON。
- IOS/ANDROID 平台会调整组合：启用静态库/单一 app 构建，并关闭 dedicated server 与 tests；因此不能把桌面 target 形态推广到所有平台。
- ENABLE_MINIMAL_LIB 会省略 lib_MAIN_SRCS，并跳过 Lua target；它是 minimal/lobby-oriented library configuration，不代表完整游戏逻辑构建。
- ENABLE_CLIENT OR ENABLE_TEST 才加入 AI；ENABLE_CLIENT OR ENABLE_SERVER 才加入 server common。
- ENABLE_CLIENT 控制 clientcommon、媒体 backend 和 clientapp；ENABLE_SERVER 控制 serverapp；ENABLE_EDITOR / ENABLE_LAUNCHER 分别控制编辑器/启动器；ENABLE_LOBBY 控制独立大厅；ENABLE_TEST 控制 vcmitest。
- ENABLE_SINGLE_APP_BUILD 会把 Launcher/Editor 从独立可执行程序切换成 object-library 组成部分，并由 client app 聚合。
- ENABLE_STATIC_LIBS 会改变 vcmi 和相关 Qt library 的 STATIC/SHARED 形态。
- ENABLE_SDL3 默认值由 SDL3 + SDL3_image + SDL3_mixer + SDL3_ttf 是否全部可用探测；显式 -DENABLE_SDL3=ON/OFF 优先。SDL3 依赖不完整而显式开启时 CMake fatal；否则选择 SDL2 backend。
- ENABLE_LIBCURL 跟随 ENABLE_LAUNCHER；ENABLE_TEMPLATE_EDITOR 依赖 ENABLE_EDITOR；ENABLE_INNOEXTRACT 依赖 ENABLE_LAUNCHER；ENABLE_VIDEO 控制 FFmpeg 视频支持。

### 12.4 Compile definitions / platform interface

- vcmiMain 定义 VCMI_DLL=1；PUBLIC 链接 minizip、ZLIB、Iconv、SYSTEM_LIBS、Boost；非 minimal 时 PUBLIC 链接 TBB；iOS 加 iOS_utils；启用 CURL 时加 CURL；Windows MinGW 追加 ws2_32/mswsock/dbghelp；PortMaster/Flatpak 条件追加对应宏。
- vcmiLua 定义 VCMI_DLL=1；按 LuaJIT/Lua target 选择链接；依赖 vcmiMain。
- Nullkiller2 定义 VCMI_DLL=1，PUBLIC include 自身目录，PUBLIC 链接 vcmiMain + TBB。
- vcmiservercommon 继承 vcmiMain 的 interface compile definitions/include/link libraries；Windows MinGW 追加 ws2_32；FreeBSD/Haiku 追加 execinfo。
- vcmiclientcommon：Windows 添加 WINDOWS_IGNORE_PACKING_MISMATCH；SDL3 时 PUBLIC 定义 VCMI_SDL3；视频时 PRIVATE 定义 ENABLE_VIDEO；PortMaster/Discord 各有条件宏。
- vcmisdl2/3：Windows 添加 WINDOWS_IGNORE_PACKING_MISMATCH；视频启用时 PRIVATE 定义 ENABLE_VIDEO 并链接 FFmpeg；SDL3 target 必须同时解析四个 SDL3 package。
- client app：SDL3 时定义 VCMI_SDL3；Windows 添加 WINDOWS_IGNORE_PACKING_MISMATCH；Android 的 target type 和资源/入口规则不同。
- Launcher：SDL3 时定义 VCMI_SDL3；按 update channel、Flatpak、InnoExtract、Discord 等功能追加宏；与 vcmiqt 的 STATIC/SHARED 形态需要一致。
- Editor：模板编辑器、translations、Qt no-emit、VCMIQT_STATIC 等宏受功能和 target 组合控制。
- 以上是源码级 target property 证据；本轮未运行 CMake configure，未证明 generator expression 在特定编译器/平台配置下最终展开值。

### 12.5 Test target 映射

- vcmitest 是单一 GTest/GMock executable；test_SRCS 按 battle、bonus、combatScripts、entity、events、filesystem、game、json、map、modding、netpacks、quest、serializer、server、spells、texts 等功能域组织。
- ENABLE_BATTLE_AI 时追加 BattleAI 相关源码和 BattleEvaluator / SpellTargetsEvaluator tests。
- ENABLE_NULLKILLER2_AI 时追加 Nullkiller2 的 gateway、utility、analyzer、behavior、engine、goal、helper、pathfinding tests；Nullkiller2 object files 直接注入 vcmitest。
- 测试链接 vcmiMain 与 vcmiservercommon，而不是 vcmi facade；CMake 注释说明这样可以保持 lib globals 单实例，并让测试可直接链接内部符号。
- gtest_discover_tests(vcmitest) 负责发现测试；testdata 在构建阶段复制到 build/bin/test/testdata。
- test target 存在/测试可被发现不等于本轮实际执行；本轮没有 configure/build/ctest，也没有任何测试 PASS。

### 12.6 本轮 P1-F 核销边界

已完成：主要 target、源码根目录、关键 link edges、默认功能开关、SDL backend 选择、核心 compile definitions、测试 target 组织的源码级映射。

仍 OPEN：
1. 未执行 CMake configure，未固定某个具体平台 preset 下最终 target graph 和 generator expression 展开值。
2. 未枚举所有 target 的完整 source file 清单；当前按模块源集合/目录归属建图，逐文件 manifest 不属于全局架构阶段。
3. 未闭合所有平台的 install/package/deploy target 与运行时依赖复制关系。
4. 未实际构建或运行 vcmitest；不把 test target presence 记为 TEST PASS。
5. SDL3 CMake 注释与 SDL3 API 源码之间的矛盾仍需作为 source comment drift 单独核对；backend runtime completeness OPEN。

**P1-F 状态：SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN。** target/source/link/config/test graph 的静态核验已完成；没有 configure/build/runtime 证据，因此不标 BUILD PASS 或 TEST PASS。

## 13. P1-F 补充：test source wiring audit 与 P1-A–P1-E 测试映射

### 13.1 test/ 源文件接线核验

对固定快照的 test/ 目录执行只读枚举：排除第三方 googletest 子树后，共发现 164 个 .cpp；其中 159 个文件路径能在 test/CMakeLists.txt 中找到，另有 5 个文件没有进入当前 vcmitest 的 test_SRCS，也没有发现其他 CMake 对这些文件的引用：

| 未接线文件 | 当前判断 |
|---|---|
| test/nullkiller2/Engine/ResourceTraderTest.cpp | NOT WIRED；当前 CMake list 中有 ResourceTradingTurnTest.cpp，但没有 ResourceTraderTest.cpp |
| test/rmg/CRmgTemplateTest.cpp | NOT WIRED；文件存在于 test/rmg，但没有进入 test_SRCS |
| test/vcai/mock_ResourceManager.cpp | NOT WIRED |
| test/vcai/mock_VCAI.cpp | NOT WIRED |
| test/vcai/ResourceManagerTest.cpp | NOT WIRED |

test/rmg 与 test/vcai 目录当前只见源文件，没有各自的 CMakeLists.txt；test/CMakeLists.txt 没有 add_subdirectory(rmg/vcai)，也没有上述文件名引用。当前只将其标记为 CMake test target 未接线，不推断它们在历史版本中的用途，也不删除或修改这些历史源码。

注意：159 个被 CMake 引用的 test-local .cpp 仍可能受 ENABLE_BATTLE_AI / ENABLE_NULLKILLER2_AI 等条件控制；“被列入 CMake”不等于每种构建配置都编译它们，更不等于测试实际执行。

### 13.2 P1-A 至 P1-E 对应测试 target 的映射

| 预研域 | 生产/源码模块 | test/CMakeLists 当前接线 | 结论 |
|---|---|---|---|
| P1-A 图形/资源/渲染 | client/render、client/mapView、clientsdl2/3 | 未发现 Canvas、ScreenHandler、SDL Renderer、字体 raster、MapRenderer 专项 test_SRCS | 当前 vcmitest 没有明显 renderer/backend 测试闭环；既有 P1-A 静态样本差分是独立离线证据，不是 vcmitest |
| P1-B DEF 格式静态差分 | client/render/CDefFile、资源解码 | 未发现 DEF/CDefFile 专项 test_SRCS | 既有 10,336 帧静态差分属于独立离线研究证据，不等于构建内测试 |
| P1-C 字体/文本/输入/窗口 | client/render、clientsdl2/3/events/media、lib/texts | 有 texts/TextOperationsTest.cpp；未发现字体绘制、GBK/CJK wrap、SDL input/window runtime test 接线 | 文字工具函数测试不覆盖完整字体 raster / 输入 / 窗口运行时链 |
| P1-D GameState/Server/Network/Serializer | lib/gameState、lib/networkPacks、lib/serializer、server | SaveGameTest、SaveFileTest、NetPackFixture、server/battles、server/activities、server/lobby tests | 有源码级 test target 接线；本轮未执行 |
| P1-E-01 RMG | lib/rmg | test/rmg/CRmgTemplateTest.cpp 存在但未接入 vcmitest | RMG 专项 CMake test 当前缺口；不能将文件存在写成测试覆盖 |
| P1-E-02 Mod/Lua/Activity | lib/modding、luascript、server/activities | ModDescriptionTest、MapScriptTest、ActivityProcessorTest 等已接线 | 有部分测试接线，不等于 Lua Context/Pool/coroutine save-resume 的完整 runtime 验证 |
| P1-E-03 AI | AI/、lib/callback、client/Client | BattleAI 测试受 ENABLE_BATTLE_AI 控制；Nullkiller2 测试受 ENABLE_NULLKILLER2_AI 控制；vcai 旧测试文件未接线 | AI 部分测试接线明确；详细 AI 专项仍 DEFERRED，且 test target 未执行 |

### 13.3 对 P1-F 的影响

1. test target 的源码列表与实际 test/ 目录存在明确差异；未接线文件保留，不擅自删除或自动加回 CMake。
2. P1-E-01 的 CRmgTemplateTest.cpp 未接入 vcmitest，应作为测试接线缺口记录，不能把它计为 RMG 自动化覆盖。
3. P1-A/P1-B/P1-C 的 renderer/DEF/font runtime 主要依赖既有独立研究和待补 runtime 验证，不能用通用 texts tests 代替。
4. P1-D/P1-E 的已接线测试只证明测试源被列入 target；本轮未 configure/build/run，仍无 TEST PASS。

## 14. P1-F additional CMake source identity

本轮新增固定的 CMake 文件 SHA-256（均来自固定 VCMI 解压快照）：

| 文件 | SHA-256 |
|---|---|
| AI/CMakeLists.txt | 9EAC2FEA4E1FEAF79F1800555C9CD0057DEEE6A1C2B09699CF81CE70745BAAA5 |
| AI/Nullkiller2/CMakeLists.txt | 87A9053A65DB640C3252F29DC1E82F66299028BDB7A9C4866A87A66D183F2B6A |
| luascript/CMakeLists.txt | 2786CF0FD6D2C973BE4C9A9278C5F4C699AFF5B71231F293EDDB76D7DD5B717D |
| clientsdl2/CMakeLists.txt | E8D75D41BBB54F0B72764D07CA113F933B3E3E44528745B5C1C36B7E6AE9EAAE |
| clientsdl3/CMakeLists.txt | 4FD79BD6C7C7CD6A3E8DB4C8B320C051F87A180883D271D319AFD38F242BC4AD |
| clientapp/CMakeLists.txt | 6600272EEAFF6F382C2146887927ABD194C80B007D5203C517E71C91DB1120EB |
| serverapp/CMakeLists.txt | 9231DE69E067A87490800558CFF3958465A197DBCDBA47B3F2106416EACEDE4A |
| launcher/CMakeLists.txt | 7299FA06EC87F11B4A80445EB71930902AB2E3681B12D67071162B6583247D39 |
| mapeditor/CMakeLists.txt | 792163A096EE20F429725CEE439EEE922D7D52BD0DE1B21E864E2A4FFF610769 |
| vcmiqt/CMakeLists.txt | 2650B5C6A2DAFA80669FB7315A11A5A0A13212E3154D48811BF81C92DAF20E74 |
| lobby/CMakeLists.txt | 260593D287A0820B50D4A52C7B488827219DE6E1E362D7FDB431366C25E263EB |
| test/CMakeLists.txt | 7E0049353BA9348615C2A32901DEA12251AF322AF709ABA49D9B94443D0C3739 |

## 15. P1-G 全局汇总图与机制索引（第一轮）

### 15.1 全局 target / runtime 架构图

```mermaid
flowchart TB
  subgraph Apps[应用与外围程序]
    ClientApp[vcmiclient]
    ServerApp[vcmiserver]
    Launcher[vcmilauncher]
    Editor[vcmieditor]
    Lobby[vcmilobby]
    Tests[vcmitest]
  end
  subgraph Shared[共享核心与业务库]
    Core[vcmiMain]
    Facade[vcmi facade]
    Lua[vcmiLua]
    AI[AI object libraries]
    ServerCommon[vcmiservercommon]
    ClientCommon[vcmiclientcommon]
  end
  subgraph Media[媒体平台后端]
    SDL[vcmisdl2 OR vcmisdl3]
  end
  ClientApp --> ClientCommon
  ClientCommon --> ServerCommon
  ClientCommon --> Facade
  ClientCommon <--> SDL
  ServerApp --> ServerCommon
  ServerCommon --> Core
  Facade --> Core
  Facade --> Lua
  Facade --> AI
  Launcher --> Facade
  Editor --> Facade
  Tests --> Core
  Tests --> ServerCommon
  Lobby --> SQLite
```

说明：图表示主要 CMake/runtime 责任边，不表示每个 target 的完整静态链接顺序；clientcommon 与媒体 backend 存在双向静态库引用，详见 §12.2。Launcher/Editor 在 single-app/mobile 配置下可能变为 object libraries，不总是独立 executable。

### 15.2 关键运行时机制总索引

| 机制 | VCMI 主要 owner / 源码锚点 | 关键流向 | 已有专项证据 | 当前状态 |
|---|---|---|---|---|
| Library / VFS / Mod content | GameLibrary、CResourceHandler、CModHandler | filesystem config → Mod filesystems → content handlers → game data | 附录 H；本报告 §5.4 | SOURCE-REVIEWED / RUNTIME-OPEN |
| Game state / map | CGameState、CMap、lib/gameState、lib/mapping | load/generate → state/model → server mutation/client view | 附录 E/F/G | SOURCE-CLOSED / RUNTIME-OPEN |
| Gameplay authority | CVCMIServer、CGameHandler、server/processors、activities | request pack → validation/processor → authoritative state → result pack | 附录 E/F；本报告 §5.3 | SOURCE-REVIEWED / RUNTIME-OPEN |
| Client state / player interface | CClient、CServerHandler、GameInstance | server packs → client apply/visitor → player interface/UI | 附录 E/F；本报告 §5.1/5.3 | SOURCE-REVIEWED / RUNTIME-OPEN |
| Render / Present | GameEngine、RenderHandler、Canvas、ScreenHandler、SDL backend | map/UI draw → Canvas/Texture → screen layer → SDL present | P1-A、附录 A；本报告 §5.2/5.5 | SOURCE-REVIEWED / RUNTIME-OPEN |
| Save / load | serializer、GameState、map format handlers | object/state → chunk serialize → save; reverse on load | 附录 E | SOURCE-CLOSED / RUNTIME-OPEN |
| RMG | lib/rmg、CMapGenerator、Zone/Modifier pipeline | options/seed → zone/placement/modifiers → CMap | 附录 G | SOURCE-REVIEWED / RUNTIME-OPEN |
| Lua / Activity | luascript、ScriptHandler、LuaMapEventDispatcher、server activities | Mod/map scripts → context/dispatcher → activity/callback | 附录 H | SOURCE-REVIEWED / RUNTIME-OPEN |
| AI | AI object libraries、AIFactory、CCallback、Client | AI decision → callback/request → server action | 本轮仅架构定位；E-03 任务卡 | DEFERRED |
| Lobby | lobby HTTP service / SQLite | launcher/network discovery → lobby API/database | lobby CMake and source root | SOURCE-STRUCTURE-ONLY |

### 15.3 对 Complete4 高清引擎的初步相关性

| VCMI 功能域 | 初步相关性 | 使用边界 |
|---|---|---|
| Canvas / layer / resource cache / screen composition | CONCEPT ONLY | 可借鉴职责分层、资源生命周期和提交边界；不复制 SDL 实现，Complete4 目标为自有 D3D12 |
| DEF / sprite / animation / asset loading | CONCEPT ONLY | 可参考资源组织与格式研究方法；原版 Complete4 EXE 和官方资产决定真实格式/调用合同 |
| Font / text / input / DPI | NEED EXE EVIDENCE | VCMI 提供概念模型；真实 Complete4 字体、输入坐标和 Hook 入口必须以原版 EXE 为准 |
| GameState / battle / map rules / server authority | OUT OF SCOPE for HD render engine | 不建立第二套 H3 gameplay state machine；原版 Complete4 EXE 保持逻辑/状态 owner |
| Network / savegame / serializer | OUT OF SCOPE for HD render engine | 不以 VCMI 协议或存档格式替换 Complete4；只借鉴职责边界 |
| RMG / Mod / Lua / AI | OUT OF SCOPE for HD render engine; CONCEPT ONLY for content boundaries | 不把 gameplay subsystem 迁入 D3D12 renderer；是否属于 Complete4 产品能力留待 P2/P3 核对 |
| SDL2 / SDL3 platform backend | CONCEPT ONLY | 只参考窗口/输入/音频/渲染 API 的抽象边界；SDL Renderer 不等于 D3D12 |
| Launcher / Map Editor / Lobby | OUT OF SCOPE for in-game renderer | 属于外围工具/服务，不进入实时地图/战斗渲染主链 |

以上是 P1 架构相关性标记，不是 P3 的最终 KEEP ORIGINAL / PORT IDEA / REWRITE / OUT OF SCOPE / NEED EXE EVIDENCE 决策。

### 15.4 P1-G 未决项索引

1. VCMI 快照没有 .git 元数据；commit 身份沿用既有归档记录，不可声称本轮 git 验证。
2. P1-C SDL3/font/input runtime 与 FSC-01 runtime 仍 BLOCKED/OPEN；不影响架构地图，但不能标 runtime closed。
3. P1-E-01 RMG、P1-E-02 Mod/Lua/Activity 已完成源码审查但 runtime OPEN；E-03 AI 暂缓。
4. test/rmg/CRmgTemplateTest.cpp、test/vcai 的三份 .cpp、test/nullkiller2/Engine/ResourceTraderTest.cpp 未接入当前 CMake test target；历史文件保留。
5. SDL3 CMake 注释与当前 SDL3 API 源码存在矛盾；runtime completeness 未验证。
6. P1-F 为 CMake 静态 target/source/link/config/test graph 审查；未 configure/build/run，不能标 BUILD PASS 或 TEST PASS。
7. P1-G 架构地图已核销；P1-C/P1-E runtime OPEN 与 P1-F BUILD-OPEN 已明确列为独立验证债务，不代表地图未完成。

**P1-G 状态：ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN。** 本节形成全局总图和机制索引；P1-C/P1-E runtime 保持独立 OPEN，P2 可按阶段门启动。
## 16. P1-G 补充：核心对象 owner、生命周期与线程边界

### 16.1 核心对象 owner 表（头文件字段级证据）

| 对象 | 主要 owner / 字段 | 架构职责与生命周期 | 证据 |
|---|---|---|---|
| LIBRARY / GameLibrary | 进程级全局 const GameLibrary*；LibraryHandlerPtr 管理各 service handler；持有 CModHandler | 进程内容/配置/实体服务入口；filesystem 初始化先于 library handlers 初始化，client/server app 都使用 | lib/GameLibrary.h:67,112,159；lib/GameLibrary.cpp:154-225 |
| ENGINE / GameEngine | 进程级 unique_ptr<GameEngine>；拥有 WindowHandler、ScreenHandler、RenderHandler、InputHandler、CursorHandler、AsyncRunner；持有 interfaceMutex | 客户端 GUI/render/input 主循环 owner；headless 模式不创建 | client/GameEngine.h:33,42-55,72,147；client/GameEngine.cpp:112-154 |
| GAME / GameInstance | 进程级 unique_ptr<GameInstance>；拥有 CServerHandler、CMapHandler、CompositeTranslator；持有 CMainMenu shared_ptr 和 CPlayerInterface* | 客户端游戏 session owner；ENGINE 通过 IGameEngineUser 回调 GAME；end session 时释放 map/server/interface 相关资源 | client/GameInstance.h:38-42,73；client/GameInstance.cpp |
| CVCMIServer | unique_ptr<INetworkHandler>、unique_ptr<INetworkServer>、activeConnections、shared_ptr<CGameHandler> gh | server 网络入口、连接生命周期和 gameplay handler owner | server/CVCMIServer.h:39,41,79,95；server/CVCMIServer.cpp:101,144,216 |
| CGameHandler | shared_ptr<CGameState> gs；unique_ptr Battle/Activity/Turn/PlayerMessage/Randomizer 等 processors | server authoritative gameplay handler；组合规则处理器并持有服务端状态引用 | server/CGameHandler.h:64-80；server/CGameHandler.cpp:433,515,579 |
| CClient | shared_ptr<CGameState> gamestate；playerint、battleints、playerEnvironments 等 maps | 客户端状态访问/网络包应用/玩家和战斗 interface 管理；newGame/loadGame 建立状态和 interfaces，endGame 清理 | client/Client.h:115-120；client/Client.cpp:newGame/loadGame/endGame |
| ServerRunner | ServerThreadRunner 持有 CVCMIServer 并启动 std::thread；可选 ServerProcessRunner 启动独立 child process | 本地单机/多人游戏可在同进程线程或独立 server 进程运行；连接层对两种模式做抽象 | client/ServerRunner.cpp:38,115 |

### 16.2 Owner / 生命周期关系图

```mermaid
flowchart TD
  Entry[clientapp EntryPoint main]
  Library[LIBRARY / GameLibrary]
  Engine[ENGINE / GameEngine]
  Instance[GAME / GameInstance]
  ServerHandler[CServerHandler]
  Runner[ServerThreadRunner OR ServerProcessRunner]
  Server[CVCMIServer]
  Handler[CGameHandler]
  ServerState[server-side CGameState]
  Client[CClient]
  ClientState[client-side CGameState handle]
  Interfaces[Player / Battle Interfaces]
  Render[RenderHandler / ScreenHandler / Canvas]
  Backend[SDL2 or SDL3 backend]
  Entry --> Library
  Entry --> Engine
  Entry --> Instance
  Engine --> Instance
  Instance --> ServerHandler
  Instance --> Render
  Render --> Backend
  ServerHandler --> Runner
  Runner --> Server
  Server --> Handler
  Handler --> ServerState
  Server --> Client
  Client --> ClientState
  Client --> Interfaces
```

图中 Server → Client 表示连接/网络包/状态交付关系，不声明 CGameState 两个 shared_ptr 必然是同一对象。CClient::newGame/loadGame 接收 shared_ptr<CGameState>，CGameHandler 自己也持有 shared_ptr<CGameState>；local internal connection 与独立 server process 的对象身份/序列化边界需以具体启动模式分别验证，当前标 OPEN。

### 16.3 线程 / 任务边界（架构级）

| 执行域 | 已确认事实 | 当前边界 |
|---|---|---|
| Client GUI/main loop | GameEngine::mainLoop → updateFrame；updateFrame 在 interfaceMutex 下处理 engineUser update、events、GUI redraw、screen texture update，再 present | 主 UI/render loop 的责任边界已确认；不将 server gameplay 逻辑放进 render backend |
| Library loading | clientapp 启动流程在 loading thread 执行 GameLibrary::initializeLibrary，完成后 join 并发布 LIBRARY | 具体每个 handler 的内部初始化线程不在本轮展开 |
| Local server thread | ServerThreadRunner::start 创建 std::thread，线程名 runServer，执行 CVCMIServer::prepare/run | 本地线程模式的启动边界已确认；每类 network callback 的线程上下文需单独核验 |
| Local server process | ENABLE_SERVER_PROCESS 下 ServerProcessRunner 可启动独立 server executable | process 模式与 internal connection 的对象身份不同；不假设和 thread 模式完全同一内存模型 |
| AI parallel work | Nullkiller2 target PUBLIC link TBB::tbb；AI 模块由 object libraries 组合 | 只确认构建/并行依赖，不推断每个 AI 算法的调度线程；E-03 DEFERRED |
| Lua execution | 附录 H 已确认 Mod script Pool/Context 与 map-event Dispatcher 的不同模型 | 线程隔离和 save/resume 风险为 SOURCE-REVIEWED，runtime OPEN |
| Render resource lifecycle | SDL2/SDL3 backend 管理 Surface/Texture/GpuResources；既有 P1-A 有 cache/generation/deferred destruction 证据 | 不将 SDL Renderer 抽象等同 D3D12 device/queue/fence 设计 |

### 16.4 生命周期主链

1. **Process bootstrap：** clientapp/serverapp 创建 GameLibrary；initializeFilesystem 建立资源文件系统和 Mod mount；initializeLibrary 建立各类内容 handlers；客户端 GUI 模式再创建 GameEngine 与 GameInstance。
2. **Game session start：** CServerHandler 启动本地 ServerThreadRunner/ServerProcessRunner 或连接远程 Server；CVCMIServer prepare/run；CGameHandler 建立 authoritative gameplay services/state。
3. **Client session attach：** CClient::newGame/loadGame 收到 GameState handle，preInit Library services，创建 CMapHandler、PlayerEnvironment 和 Player/Battle interfaces。
4. **Active loop：** GameEngine 驱动 input/update/redraw/present；CServerHandler 与 CVCMIServer 负责网络；CGameHandler 处理权威动作并发出结果；CClient 应用 pack 并驱动 player interfaces。
5. **Session teardown：** CClient::finishGameplay 请求 waitingRequest termination 并通知 interfaces finish；endGame 移除 GUI、释放 map handler、battle/player interfaces、callbacks/environments 和 client gamestate；ServerRunner shutdown/wait；process cleanup 最后释放 GAME/ENGINE/LIBRARY。
6. **资源 teardown：** Render/backend resources 在 layer/texture/cache 生命周期中释放；具体 SDL renderer generation 与 platform destroy 细节引用 P1-A，不在此重复。

### 16.5 P1-G owner/lifecycle 尚未证明的边界

- CGameHandler::gs 与 CClient::gamestate 在 internal thread mode 下是否共享同一对象身份、在 process/remote mode 下如何序列化/恢复，需要按模式追踪；本轮不猜测。
- CVCMIServer network callbacks、CGameHandler processors、Activity coroutine 和 AI/TBB task 的全部线程亲和性与锁顺序尚未形成逐项图；保留在 P1-C/P1-D/P1-E 专项 evidence 中按需引用。
- GameLibrary handlers 的构造/销毁顺序、GPU resource generation 的全部 failure rollback 和 SDL device lifecycle 仍有独立 runtime/open items。
- 本图是架构 owner map，不是逐字段、逐锁或全量 destructor 审计；不以此宣称无竞态、无死锁或资源零泄漏。
## 17. P1-G 未决事项责任与下一步登记

| ID | 状态 | Owner | 下一步 | 对 Complete4 / P1 的影响 |
|---|---|---|---|---|
| P1-G-OPEN-01 VCMI 快照无 .git 元数据 | OPEN | 预研负责人 | 查找原始下载/归档 manifest 与 SHA 收据；在找到前沿用既有 commit 身份，不宣称本轮 git 验证 | VCMI source identity 依赖历史归档收据；不影响当前目录架构阅读 |
| P1-G-OPEN-02 SDL3 CMake 注释与 SDL3 API 源码不一致 | OPEN | 预研负责人 | 记录 comment drift；只有后续需要确认 backend 可用性时，才在隔离构建环境核对 configure/build/runtime | SDL3 backend 当前只能标 source/API port confirmed，不能标 runtime ready |
| P1-G-OPEN-03 5 个 test-local .cpp 未接入 vcmitest | OPEN | 预研负责人 | 保留文件；后续查历史/用途并判断是否有意弃用或漏接；未经证据不自动加回 CMake | RMG 与部分 VCAI/Nullkiller 旧测试不能计入当前自动化覆盖 |
| P1-G-OPEN-04 P1-C SDL3/font/input runtime 与 FSC-01 runtime | BLOCKED | Main owner / FixtureLease authority；预研负责人跟踪证据 | 取得明确测试准入、有效 FixtureLease 和隔离运行环境后再执行对应 runtime matrix | 不能把源码闭环写成字体/窗口/输入 runtime PASS |
| P1-G-OPEN-05 P1-E-01 RMG、P1-E-02 Mod/Lua/Activity runtime | OPEN | 预研负责人 | 保留 SOURCE-REVIEW COMPLETE；仅当影响 P2/P3 能力判断时建立独立 runtime 问题单，不重复源码审查 | 当前结论仅源码级；!save/coroutine 风险尚未运行时复现 |
| P1-G-OPEN-06 P1-E-03 AI 深入源码 | DEFERRED | 预研负责人 | 仅当 P2/P3 证明 AI 与 Complete4 目标能力或关键依赖有关时，再定义最小研究问题 | 不让 AI 局部细节偏离 Complete4 能力盘点主线 |
| P1-G-OPEN-07 VCMI configure/build/test 未执行 | DEFERRED | 预研负责人 | 只有 target 静态关系存在歧义或确有后续复现需求时，才建立隔离 configure/build/test 任务 | 当前 P1-F 是 SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN，不代表可构建或运行 |
| P1-G-OPEN-08 Complete4 全局能力地图 | IN PROGRESS | 预研负责人 | 当前执行 P2：刷新 Main branch/HEAD/status/file manifest，随后建立模块/能力矩阵 | P2 尚未形成能力裁决；不提前给出 KEEP ORIGINAL/REWRITE 等最终决策 |
| P1-G-OPEN-09 原版 EXE / 5.8 DLL 证据 | DEFERRED | 预研负责人 | P3 能力矩阵明确 NEED EXE EVIDENCE 后再做 P4；5.8 仅在 P4 仍无法回答时启动 P5 | 不允许从 VCMI 单点问题直接跳入逆向 |

## 18. P1-A 至 P1-G 证据交叉索引

| 阶段 | VCMI 架构位置 / 目标映射 | 测试/验证证据 | 详细证据入口 | 当前状态与边界 |
|---|---|---|---|---|
| P1-A 图形/资源/动画/缓存/Canvas/Present | lib/filesystem、client/render、client/mapView、clientsdl2/3/render；核心落在 vcmiMain + vcmiclientcommon + media backend | 当前 vcmitest 未发现 renderer/SDL Canvas 专项测试 | 技术资料库 §2.3–2.6、§2.10、附录 A；本报告 §3、§5.2、§5.5 | 第一轮源码图已完成；runtime/backend 仍 OPEN |
| P1-B DEF 格式与真实样本差分 | DEF/CDefFile 与 LOD resource path，属于资源解析/渲染输入链 | 10,336 帧/54,118,674 像素离线静态差分；未接入 vcmitest | 03-Research-Collections/P3-官方 HD 2015  VCMI 参考/VCMI/90-Evidence/DEF/DEF-samples、03-Research-Collections/P3-官方 HD 2015  VCMI 参考/VCMI/90-Evidence/DEF/DEF-Sample-Validation、总账 §4 P1-B | 静态差分完成；不是 GPU/render runtime |
| P1-C 字体/文本/输入/窗口/DPI | lib/texts、client/render、clientsdl2/3/events/media | TextOperationsTest 已接线；字体 raster/GBK/CJK wrap/SDL input/window runtime tests 未见完整接线 | 技术资料库附录 D 及 P1-C-02/03/04 记录；本报告 §13.2 | SOURCE 部分闭环；runtime BLOCKED/OPEN |
| P1-D GameState/Server/Battle/Network/Serializer | lib/gameState、lib/serializer、lib/networkPacks、server/processors/activities/battles、client/Client | SaveGame/SaveFile/NetPack/server tests 在 vcmitest source list 中 | 技术资料库附录 E/F；本报告 §5.3、§6、§13.2、§16 | SOURCE-CLOSED / RUNTIME-OPEN |
| P1-E RMG/Mod/Lua/Activity/AI | lib/rmg、lib/modding、luascript、server/activities、AI object libraries | Mod/MapScript/Activity tests 部分接线；RMG test 文件未接线；AI tests 条件接线 | 技术资料库附录 G/H；本报告 §3、§13、§15.2 | E-01/E-02 SOURCE-REVIEW COMPLETE / RUNTIME-OPEN；E-03 DEFERRED |
| P1-F CMake/build/test graph | 根 CMake、lib/libFacade/AI/luascript/server/client/clientsdl2/3/app/editor/launcher/lobby/test | 164 test-local cpp 中 159 个出现在 test/CMakeLists，5 个未接线；未执行 vcmitest | 本报告 §4、§12–14 | SOURCE/CMAKE-STATIC-CLOSED / BUILD-OPEN |
| P1-G 全局架构图与阶段汇总 | 顶层模块、功能域、target graph、启动/游戏/资源/渲染/退出流程、对象 owner/lifecycle | 测试接线和未接线文件已登记；所有 runtime/build/test 限制明确 | 本报告 §1–19 | ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN；P1-C/P1-E runtime 独立 OPEN |

本索引仅用于 P1 全局导航和证据追踪；不取代 P2 的 Complete4 能力盘点，也不提前作 P3 的最终迁移决策。
## 19. P1-G 架构地图核销结论（不等于 P1 runtime 全部关闭）

**ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN**

本报告 §§1–18 已覆盖固定 VCMI 快照的顶层目录、功能域、主要 target/source/link/config/test graph、客户端/服务端/资源/渲染/退出主流程、核心对象 owner/lifecycle、架构级线程边界、测试接线、Complete4 初步相关性和未决事项责任表。根目录全量清单已逐项归类；关键 CMake 和入口源码 SHA-256 已固定。P1-G 的架构地图交付物达到核销标准。

**核销边界：**
- P1-G 仅关闭“VCMI 全局架构地图”这一交付物；不宣称 P1-C 的字体/输入/SDL3 runtime 已通过，也不宣称 P1-E 的 RMG/Mod/Lua runtime 已通过。
- P1-C runtime、P1-E runtime、SDL3 comment drift、5 个未接线测试文件、VCMI configure/build/test 等事项仍按 §17 保持 OPEN/BLOCKED/DEFERRED；不得把这些状态改写为 PASS。
- P1-F 仅 SOURCE/CMAKE-STATIC-CLOSED，BUILD-OPEN；本轮没有 configure/build/ctest。
- P1-E-03 AI 继续 DEFERRED；只有 P2 的 Complete4 能力地图证明 AI 是相关能力或关键依赖时，才决定是否另开最小专项。
- 依据用户确定的顺序，P1-G 架构地图完成后，下一阶段进入 P2：Complete4 已实现、未实现、半成品、旧 3.45 遗留和待迁移能力盘点。P2 不做原版 EXE 逆向；P3 映射后才进入 P4 EXE，P5 5.8 DLL 仍是条件触发。

**结论：P1-G = [x] ARCHITECTURE-MAP-CLOSED / RUNTIME-OPEN；P1-C/P1-E runtime 项保持独立 OPEN，不阻塞按既定顺序启动 P2。**