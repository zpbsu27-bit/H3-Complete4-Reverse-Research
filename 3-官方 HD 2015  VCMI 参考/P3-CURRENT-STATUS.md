# P3 当前状态 — 最终索引

P3 只保留 Official HD 2015 与 VCMI 两条研究线的最终结论、固定身份和必要证据。旧式 handoff 已退役，结论直接写入最终专题报告、接口映射和 evidence index。

## Official HD 2015
- 固定样本：HOMM3 2.0.exe，3,595,896 bytes。
- SHA-256：B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- 唯一地址入口：2015/06-原生接口映射表.md。
- P0-A Font/Glyph/Atlas：STATIC CLOSED。
- P0-B Chat/Modal/IME：STATIC PARTIAL；R56 无新 H3 requirement。
- P1-A/P1-B/P2 通用架构：STOP。
- High DPI：UNKNOWN。
- R2.157 NOT STARTED；R290 bounded Texture→Renderer owner→Image9/Image11→Renderbuffer helper path：STATIC COMPLETE（恢复摘要，不是原始证据包）。
- Runtime / GPU capture / performance / pixel equivalence / game acceptance：NOT RUN。
- 最终 H3 stop gate：2015/80-核心专题报告/P3-OFFICIAL-HD2015-H3-CURRENT-SOURCE-STOP-GATE-r01.md。

原始样本与部分派生 PE 不在当前库存；只使用保留的静态报告和恢复摘要，不声称可从当前库存重做反编译。

## VCMI
- develop snapshot：0e444096f634b6aa6fa17739e89d46e4fc0e4b13。
- upstream selected snapshot：948333932fdf91abda780906bf2d18eec9aa0fc1。
- selected resource/Mod/cursor baseline：5d048de14cb4d56e8cbfe3a221e10e88d9332e36。
- VCMI 是 GPL-2.0-or-later prior-art；只吸收架构和行为事实，不复制实现代码进入闭源 Complete4。

## 版本纪律
2015、VCMI、HD 3.45 与 Complete4 4.0 的地址、ABI、对象结构和运行时结论严禁混用。P3 不覆盖 P4 主线。