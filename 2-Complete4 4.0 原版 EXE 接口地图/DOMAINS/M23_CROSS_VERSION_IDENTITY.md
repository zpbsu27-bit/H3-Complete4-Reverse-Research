# M23 — 版本身份与跨版本接口差异边界说明

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

- **文档性质**：持续维护的独立对照文档（不阻塞原版 4.0 主线开发）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。

---

## 1. 原版 Complete 4.0 稳定身份锚点

- 唯一主线开发基线为本地样本 `Heroes3.exe`（Complete 4.0, PE32 x86, `ImageBase = 0x00400000`, `.text = 0x00401000..0x00639611`）。
- 本知识库中全部 VA、结构体偏移、虚表地址及 140 项实机动态验收结果均严格绑定此 4.0 样本，不依赖任何第三方补丁（如 HD Mod / SoD_SP / HotA / WoG）的运行时修改。

## 2. 跨版本 / HD 3.45 差异隔离原则

- 历史上存在的 `HD 3.45` 或其他发行版（SoD 3.2 / GOG / 俄版）在未取得对应二进制签名与独立反汇编实证前，**严禁推测或复用 4.0 绝对地址**。
- H3HD 使用本目录的 `DOMAINS` 及项目的 `shared/native/complete4_profile.h` 核对样本与入口字节。用 ReverseResearch 比对两份补充样本 `H3-345-current-FFB.exe` 与 `H3-345-historical-560.exe`，均为 PE32 且入口 RVA 为 `0x0021A884`。两份文件的 SHA 匹配各自清单，复用下表 4.0 原始文件偏移时均为 0/15 组匹配。样本的发行来源仍无原始发行凭证。

## R12-2 Complete 4.0 全量 PE 指纹与 15 处注入前字节校验门禁

H3HD 启动器在注入任何 Hook/Patch 前，须先校验以下 PE 身份与 15 处原始字节（均已直接对 `Heroes3.exe` 二进制核验）：

- **PE 身份**：大小 `2,732,032` bytes (`0x0029B000`) · `/LARGEADDRESSAWARE` 未置位（2 GiB VAS）· `TimeDateStamp = 0x39B83835` · `AddressOfEntryPoint = 0x0021A2B4` · `SizeOfImage = 0x002B6000` · `CheckSum = 0x002A540C`
- **SHA-256**：`aac39e8cf7ff46fb009057bd53716f4be46a88a49b857165b8d19e04df9d3d7d`
- **MD5**：`e89e4ebff85a8b98050d30935b9a8d42`

| 接缝标识 | VA | 文件偏移 | 原始字节（Hex） |
|---|---|---|---|
| `S1_PresentRect` | `0x005FFE70` | `0x1FFE70` | `55 8B EC 81 EC 10 01 00 00 A1 00 96` |
| `S1_SkipEntry` | `0x005FFEB2` | `0x1FFEB2` | `0F 8E 0F 03 00 00 A1 C0 AC 6A 00 6A` |
| `S1_SkipResume` | `0x006001C7` | `0x2001C7` | `5E 8B E5 5D C3 90 90 90` |
| `S2_BlitPcx16` | `0x006001D0` | `0x2001D0` | `55 8B EC 83 EC 14 53 56 57 8B 7D 0C` |
| Bink 直写 DDraw 分支 | `0x00597BE4` | `0x197BE4` | `A1 C0 AC 6A 00 89 5D D0 89 5D D4 89` |
| DirectDraw 表面释放内部分支 | `0x00601900` | `0x201900` | `3B C6 74 0C 8B 10 50 FF 52 08 89 35` |
| `IdleYield_Wait` | `0x004EC61A` | `0x0EC61A` | `89 75 E0 89 75 E8 89 75 E4 89 75 EC` |
| `WinMode_50B370` | `0x0050B370` | `0x10B370` | `23 F1 3B C2 89 3D AC 87` |
| `WinMode_6014A9` | `0x006014A9` | `0x2014A9` | `0F 94 C0 5E C3 32 C0 5E` |
| `DW1_DrawWorld` | `0x0040F3F0` | `0x00F3F0` | `55 8B EC 83 EC 08 56 8B F1 E8 92 E0` |
| `CB1_DrawBattle` | `0x0049448C` | `0x09448C` | `A0 C4 D7 69 00 84 C0 75 09 A0 D4 D7` |
| `TW1_DrawTown` | `0x005D5410` | `0x1D5410` | `55 8B EC 83 EC 20 56 8B F1 57 B9 80` |
| `ResSkip_55C93F` | `0x0055C93F` | `0x15C93F` | `8B 4E 14 83 C4 04 8B F8 51 8B 4D F0` |
| `Net_ReceivePump` | `0x005546B0` | `0x1546B0` | `55 8B EC 83 EC 14 A1 B8 72 69 00 85` |
| `Font_DrawText` | `0x004B5490` | `0x0B5490` | `55 8B EC 83 EC 18 8B 55 08 53 56 33` |
