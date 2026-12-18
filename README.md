# Heroes III Complete 4.0 Reverse-Engineering & Architecture Research

> **开源许可与免责声明（Open-Source & Legal Disclaimer）**
> - 本仓库采用 [MIT License](LICENSE) 开源，仅包含技术研究文档、ABI/虚表/接口地址地图与 C++17 头文件定义，**不包含任何受版权保护的游戏可执行文件、DLL、地图、音频、视频或美术资产（`.exe` / `.lod` / `.def` / `.pcx` / `.snd` / `.vid`）**。
> - 本项目为独立技术研究资料，与 Ubisoft Entertainment、The 3DO Company 或 New World Computing 无任何隶属、授权或背书关系。*Heroes of Might and Magic III* 及相关商标均归其各自权利人所有。
> - 本目录中的 VCMI 参考仅保留架构与设计对比结论（prior-art），不包含任何 GPL 源码摘录；所有资料仅供合法拥有正版游戏副本的开发者用于互操作性研究、兼容性维护与技术学习。

## 目录结构

### 1-LB自研引擎能力地图
- 高清渲染层模块映射、能力矩阵与 Hook 引擎静态审计参考。

### 2-Complete4 4.0 原版 EXE 接口地图
- 面向 *Heroes III Complete 4.0*（PE32/x86，2,732,032 bytes）的完整静态/动态接口地图、356/356 虚表全量确权表、渲染/UI/字体/音视频/战斗特效/网络传输层替换接缝规范与 C++17 SDK 头文件。
- 入口见目录内 `README.md` 与 `H3HD开发指南.md`。

### 3-官方 HD 2015  VCMI 参考
- `2015/`：官方 HD 2015 独立版本的静态接口映射与专题分析（与 Complete 4.0 地址与 ABI 严格隔离）。
- `VCMI/`：开源 VCMI 引擎的架构运行机制、资源管线与性能对比结论。
