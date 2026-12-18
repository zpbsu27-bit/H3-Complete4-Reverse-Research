# P3 — Official HD 2015 与 VCMI 最终研究结论

P3 仅保留两个研究分支的最终结论、接口地址、固定样本/源码身份和必要证据。

## Official HD 2015
- 固定样本：HOMM3 2.0.exe，3,595,896 bytes，SHA-256 B494418D26AB8A83DCF2526153B2BE72DE991F88A01281D0B3B078646D618358。
- 唯一地址入口：2015/06-原生接口映射表.md。
- 最终专题结论：2015/80-核心专题报告/。
- H3 stop gate：2015/80-核心专题报告/P3-OFFICIAL-HD2015-H3-CURRENT-SOURCE-STOP-GATE-r01.md。

## VCMI prior-art
- 固定 develop commit：0e444096f634b6aa6fa17739e89d46e4fc0e4b13。
- 固定 upstream selected snapshot：948333932fdf91abda780906bf2d18eec9aa0fc1。
- 资源/Mod/cursor selected-source baseline：5d048de14cb4d56e8cbfe3a221e10e88d9332e36。
- 最终架构地图：VCMI/00-P1-VCMI全局架构地图.md。
- 完整只读源码快照位于根目录 03-Reference-Source。

## 版本边界
- 2015 地址只适用于 HOMM3 2.0.exe 固定 SHA。
- VCMI 是 GPL-2.0-or-later 架构/行为 prior-art，不提供 Complete4 ABI 或 4.0 VA。
- 3.45 与 4.0 由 P4 分别固定身份并独立映射。
- Static research 不等于 runtime/game acceptance。