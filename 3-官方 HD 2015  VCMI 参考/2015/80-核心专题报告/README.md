# 2015 HD Edition - 核心专题报告

本目录仅保留 Markdown 最终专题结论和 H3 value-gate 报告；raw、machine JSON sidecars、R2.156 过程证据和 Ghidra dumps 已退役。负责人直接阅读报告，不需要 machine receipt。

## 基础专题报告

1. P3-OFFICIAL-HD2015-FONT-GBK-TEXT-UI-CORE--r01.md
2. P3-OFFICIAL-HD2015-UI-TEXT-CONSUMER-AND-BITMAP-COMPOSITION-r01.md
3. P3-OFFICIAL-HD2015-RESOURCE-LOAD-AND-OWNERSHIP-CHAINS-r02.md
4. P3-OFFICIAL-HD2015-FONT-UI-TEXTURE-CACHE-SDL-UPLOAD-DRAW-PRESENT-r01.md
5. P3-OFFICIAL-HD2015-WINDOW-INPUT-COORDINATE-MODAL-r01.md
6. P3-OFFICIAL-HD2015-SDL2-ANGLE-MODULE-BINDING-r03.md

## R2.156 当前 P0-A / P0-B 静态增补

- P0-A：P3-OFFICIAL-HD2015-P0A-DAT694F10-ALL-XREF-IDENTITY-RECONCILIATION-r01.md
- P0-B：P3-OFFICIAL-HD2015-P0B-MODAL-CHILD-AND-TEXT-CONSUMER-EVENT-ROUTING-r01.md
- P0-B：P3-OFFICIAL-HD2015-P0B-DIALOG-CALLBACK-AND-ADVANCEDOPTION-OWNER-r01.md
- P0-B：P3-OFFICIAL-HD2015-P0B-CURRENT-CHILD-POINTER-AND-NOTIFICATION-LIFECYCLE--r01.md
- P0-B：P3-OFFICIAL-HD2015-P0B-CHAT-EDIT-OWNER-VECTOR-AND-SUBMIT-LIFECYCLE--r01.md

固定样本 SHA 与地址见 03-Research-Collections/P3-官方 HD 2015  VCMI 参考/2015/90-Evidence/2015基线与最小证据.md；与当前 H3 源码的对照见 03-Research-Collections/P3-官方 HD 2015  VCMI 参考/2015/07-对自研引擎的启发与未决事项.md。

- P0-B：P3-OFFICIAL-HD2015-P0B-DIALOG-CHILD-LINKED-LIST-ATTACH-AND-TEARDOWN-r01.md（R41-R43：FUN_005BC590 attach / Child+0x04 Parent pointer / FUN_005BCD30 bulk attach / detach 与 derived teardown）。

- P0-B Chat aggregate buffer / submit routing：P3-OFFICIAL-HD2015-P0B-CHAT-AGGREGATE-BUFFER-CONSUMER-AND-SUBMIT-ROUTING-r01.md — R48；STATIC PARTIAL；本地 buffer 消费与网络 packet 提交已分流，DPID 去重及释放边界已核实。

- * / R50 — P0-B Network Ring owner teardown、Chat DPID owner 与失败路径**：P3-OFFICIAL-HD2015-P0B-NETWORK-RING-OWNER-AND-CHAT-DPID-FAILURE-PATH-r01.md。Ring owner teardown 静态闭合；context slot failure rollback 与 null allocation hazards 已定位；outer DPID owner / action dispatcher OPEN。

- **/ H3 comparison-first rebaseline（R50 复核）**：P3-OFFICIAL-HD2015-H3-COMPARISON-FIRST-REBASELINE--r01.md。H3 字体/Atlas 与 Network owner/outbox 源码架构已先进，停止重复深挖；游戏内 Chat SendChatMessage 仍为 stub，R51 转向 ChatEdit/submit/packet contract。

- ** / R51 H3 Chat Value Gate**：P3-OFFICIAL-HD2015-R51-H3-CHAT-VALUE-GATE--r01.md。H3HD Complete4 4.0 的 IME Chat 输入已生产接入，停止重复逆向 2015 ChatEdit；H3Net 3.45 仅保留 native chat send slot/flags 对照，2015 Steam P2P packet 不移植。

- ** / R52 Modal / Dialog Value Gate**：P3-OFFICIAL-HD2015-R52-MODAL-DIALOG-VALUE-GATE-r01.md。H3 typed choice/notice event contract 已领先 2015 magic selection；停止无目标 2015 Modal callback/0x7801/0x7802 逆向，下一阶段转 P1-A 资源缓存与销毁对照。

- ** / R53 P1-A Resource Pipeline H3 Value Gate**：P3-OFFICIAL-HD2015-R53-RESOURCE-PIPELINE-H3-VALUE-GATE-r01.md。H3 PCX/HD overlay、async raster、typed SpriteSheet cache、atomic rollback、cursor DEF parser 已有更强 owner/failure contracts；停止通用 2015 资源逆向，下一步转 P1-B D3D12 upload/present 对照。

- ** / R54 P1-B Upload / Draw / Present H3 Value Gate**：P3-OFFICIAL-HD2015-R54-PRESENT-UPLOAD-H3-VALUE-GATE-r01.md。H3 D3D12 HostUI/FontAtlas/Sprite3X sinks 已有 generation/fence/upload lease/retire；停止通用 2015 SDL upload/present 逆向，下一步转 P2 window/input/device lifecycle 对照。

- ** / R55 P2 Window / Input / Device Value Gate**：P3-OFFICIAL-HD2015-R55-WINDOW-INPUT-DEVICE-H3-VALUE-GATE-r01.md。H3 Resize/DeviceLost/Recover/IME/modal/quiescence 已领先；High DPI 未找到双方直接证据，保持 UNKNOWN。

- ** / G123 Handoff**：G123-HANDOFF-2015-HD-H3-VALUE-GATE--r01.md。汇总 P0-A/P0-B/P1-A/P1-B/P2 的 H3 优先裁决；2015 只保留格式/像素兼容测试 oracle，不复制旧架构。

- P0-B / R56：P3-OFFICIAL-HD2015-R56-DIALOG-FOCUS-TAB-IME-UNICODE-H3-VALUE-GATE-r01.md（Dialog +0x3C / focus / Tab / IME / Unicode bounded value gate；CLOSED / STATIC-ONLY / NO NEW H3 REQUIREMENT）。

- ** / H3 当前源码复核与 2015 停止门槛**：P3-OFFICIAL-HD2015-H3-CURRENT-SOURCE-STOP-GATE-r01.md。H3 main d08af326；P0-A/P1-A/P1-B/P2 通用逆向 STOP；P0-B R56 无新 H3 requirement；High DPI UNKNOWN；Runtime/performance NOT RUN。
 process-artifact retirement

- 本目录保留 Markdown 结论；6 个重复 machine JSON sidecars 已删除。
- R2.156 raw/Ghidra/log/script/checkpoint workspace 已删除；不再引用 R2.156 子目录。
- P3 状态与 H3-first 停止门槛：P3-OFFICIAL-HD2015-H3-CURRENT-SOURCE-STOP-GATE-r01.md。
