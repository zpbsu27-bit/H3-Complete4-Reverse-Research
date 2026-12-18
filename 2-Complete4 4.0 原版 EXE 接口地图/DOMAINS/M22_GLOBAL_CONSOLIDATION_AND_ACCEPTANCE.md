# M22 — H3HD 安全替代边界、五轨验收总账与 P0/P1 纠偏台账

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

**本次裁定**：r70基线日期为(0,0,0)、英雄指针NULL，与跳过组不等价，不可据此证明替代等价。P2仅实测短窗口，未通过完整性能/稳定性验收。

- **核心目标**：以 **“H3HD 能够安全关闭哪些原生工作”** 为唯一准绳，严格区分静态分析与实机五轨验收，杜绝过度声称。
- **动态验收双账本口径（严禁混同！）**：
  - **原 149 项候选清单 (`H3HD_SHORTLIST_149_VERIFIED.tsv`)**：当前实机退栈通过 **`102 / 149`**（基线 `102 / 149` + 本轮 Phase 2 实机新增晋升 5 项：`0x0044ACE0 Army::AddCreature ret 0x0C`、`0x0044AB60 Army::ClearSlot ret 0x04`、`0x0044AB00 Army::Clear ret 0x00`、`0x0047C0D0 CSprite::DrawGroupFrame_ShadowOnly ret 0x34`、`0x0044C590 Army::GetNativeTerrain ret 0x00`，全部 `nv_ok=true`），剩余 **`47 / 149`** 为 `STATIC_ONLY`（其中 15 项为 Class-B 通用 STL 模板/析构，32 项为 Class-A 条件触发分支如 `0x4B5920`/`0x461130`/`0x474040`）。注：`0x005FFC80` 与 `0x005FFD90` 仅属联机增量存档路径且**不在原 149 清单内**。
  - **全库累计动态退栈观测 (`LIVE_RET_REFERENCE.tsv`)**：已同步补齐原缺失的 12 项 `r65/r68` 清单实机项及清单外实机观测（含 `0x005FF020`/`0x0047BA40`/`0x0047BCD0`/`0x0047C120`/`0x005FF100`/`0x005FF1C0`/`0x004ACCA0`/`0x0044E250`/`0x00525E80` 等），全库累计 **`175`** 项独立 VA 观测，与 149 清单严格分账、互不充抵。

---

## 1. 六大 P0 审计反例修正总表（逐指令副作用与栈平衡裁定）

| 入口 VA | 函数名 | 修正前误判 | 修正后分类 | 必须保留的原生行为 | 可安全消除的原生工作及实机验证切缝 |
|---|---|---|---|---|---|
| `0x00480380` | `AdvMgr::MoveHeroStep` (`ret 0x10`) | 误标纯视觉滚屏 | **`REPLACE_VISUAL_SUBPATH`** | `0x4803F7/FA` 修改英雄坐标、`0x480391..0x48047F` 朝向/视口/`+0x390` 状态、`0x4805A4..0x4805B4` 清理 | `0x480481 -> 0x4805A4` 软件逐帧插值重绘（保留等效节拍与 `0x4ED490` 轮询） |
| `0x00494440` | `CombatMgr::UpdateOrShowUI` (`ret 0x18`) | 误标 100% 纯视觉 | **`REPLACE_VISUAL_SUBPATH`** | `0x46A4A0` 快速战斗门控、`[esi+0x53B8]=1`、`0x494A62` 输入轮询 `0x4ED490`、`0x494ACE..0x494B05` 帧节拍、`0x473290` 同步、`+0x13D30` 脏标志 | `0x4944B8..0x4945C4` 背景拷屏 + `0x4945C5 -> 0x494AA4` 11 行 CPU 光栅（须保 `0x4ED490` ≥1次）+ `0x602BD0` 呈现 |
| `0x0047FC80` | `AdvMgr::DrawActiveHeroOverlay` (`ret 0x00`) | 误标可整体跳过 / 旧切缝 `0x47FCA5` 漏 `push ebx` | **`REPLACE_VISUAL_SUBPATH`** | `0x47FCAC push ebx`（配对 `0x47FF68 pop ebx`）+ `0x47FF62..0x47FFD9` 移动帧步进 `AdvMgr+0x200` 及马蹄/划船循环音 (`0x599E80` / `0x59A210`) | **`Seam-HO1`**: `0x47FCAD -> 0x47FF62`（7B `E9 B0 02 00 00 90 90`，实机 PASS，跳过 2 次 `CSprite::Draw 0x47C120`） |
| `0x005FFE70` | `WinMgr::PresentRect` (`__fastcall ret 0x00`) | 误以为跳 `0x600164` 可安全复用 `0x44E250` | **`REPLACE_VISUAL_SUBPATH`** | 持久 16bpp 后备缓冲绑定（`WinMgr+0x40` 与 `0x6AAC70` `keep_buffer=1`）及最小化门控；`0x600169 pop edi` 不可裸跳 | **`Seam-PR1`**: `0x5FFEB8 -> 0x6001C7`（5B `E9 0A 03 00 00`，实机 PASS，栈严格平衡，跳过 Unlock/软件光标/Blt/Lock） |
| `0x0040F3F0` | `AdvMgr::DrawWorld` (`ret 0x14`) | 误以为 8 层单切缝 | **`REPLACE_VISUAL_SUBPATH`** | 入口/出口 `0x4ED490`、AI 门控、`0x40F6ED..0x40F70F`（含 `0x47FC80` 音频/帧步进）、`0x553D00`/`0x403F20` 同步、`0x415DE0` 侧栏时钟 | **双切缝实机 PASS**：`Seam-DW1` `0x40F478 -> 0x40F6ED` + `Seam-DW2` `0x40F710 -> 0x40F769`（跳过全部 9 层 `21×19` 软件光栅 + 边框 `0x40F2F0`） |
| `0x005FF100` (`0x5FF124`) | `H3BaseDlg::CaptureBackground` (`ret 0x00`) | 误以为可让 `0x5FF124` 返回 NULL | **`REPLACE_VISUAL_SUBPATH`** | `0x5FF100` 无空指针检查即调 `0x44E3F0`（解引用 `[edx+0x24]`）；并与 `0x5FF1C0`/`0x5FF240`/`0x5FEA80` 共用 `this+0x44` | 仅在 H3HD 全量接管 GPU UI 栈重绘时于 **`0x5FF100` 入口短路 `ret 0`**（严禁让 `0x5FF124` 返回 NULL） |

---

## 2. 八大 H3HD 开发专项安全替代边界与五轨验收矩阵

> 分类标准：`KEEP_NATIVE` | `OBSERVE_ONLY` | `REPLACE_VISUAL_SUBPATH` | `REPLACE_WHOLE_CANDIDATE` | `SAFE_REPLACE`（**仅经完整副作用审计 + 实机行为等价性证明后才可标 `SAFE_REPLACE`**）。

| H3HD 专项 | 核心入口 | 替代分类 | 动态退栈 | 完整 ABI | 业务行为 | 替代等价性 | 性能验收 |
|---|---|---|---|---|---|---|---|
| **1. 冒险地图独立渲染** | `0x40F3F0` / `0x47FC80` / `0x480380` | `REPLACE_VISUAL_SUBPATH` | `PASS` | `PASS (p2_live nv_ok)` | `PASS (D1->D2->D3 推进)` | `PASS (C1/C2/C3 零异常)` | `PASS (C3 主线程 97.2% -> 0.0%)` |
| **2. 战斗独立渲染** | `0x494440` / `0x493CF0` / `0x495BF0` / `0x43E140` / `0x474040` | `REPLACE_VISUAL_SUBPATH` | `PASS (4/5)` | `PARTIAL` | `PASS (实战栈; 0x474040 含 RNG)` | `PENDING` | `PENDING` |
| **3. LOD 资源脱钩** | 8 工厂 `0x55A800..0x55C7B0`（含 `0x55BDD0 LoadTextFile`） / `0x4FAA70` / `0x4FAB20` | `OBSERVE_ONLY` + `REPLACE_VISUAL_SUBPATH` | `PASS (6/8+LOD)` | `PARTIAL` | `PASS (树/引用/M03 B类移交)` | `PENDING` | `PENDING` |
| **4. DEF 动画系统** | `0x47C570` / `0x47BCF0` / `0x47C120` / `0x47C0D0` / `0x47BCD0` / `0x47BA40` / `0x5FFE20` / `0x522950` | `REPLACE_WHOLE_CANDIDATE` + `OBSERVE_ONLY` | `PASS` | `PASS (p2_live nv_ok)` | `PASS (旗色/9+2区间轮转)` | `PENDING` | `PENDING` |
| **5. 字体光栅化替代** | `0x4B51A0` / `0x4B5260` / `0x4B5490` / `0x4B5820` / `0x4B5920` / `0x4B5990` | `REPLACE_WHOLE_CANDIDATE`（成对替换） | `PASS (5/6)` | `PARTIAL` | `STATIC (0x4B5920 含 \n 死循环)` | `PENDING` | `PENDING` |
| **6. 事件驱动 UI** | `0x4B0B20/BF0` / `0x5FEFF0 (GetItemById)` / `0x5FF020 (Redraw)` / `0x5FF100/1C0` | `OBSERVE_ONLY` + `REPLACE_VISUAL_SUBPATH` | `PASS` | `PASS (p2_live nv_ok)` | `PASS (0x5FF020 含 Poll/Video)` | `PENDING` | `BASELINE (城镇 13.5% 核)` |
| **7. 脏区与呈现消除** | `0x602BD0` / `0x602CC0` / `0x602DC0` / `0x5FFE70` / `0x44E250` / `0x4F82F0` / `0x4F7FB0` | `REPLACE_VISUAL_SUBPATH` | `PASS` | `PASS (p2_live nv_ok)` | `PASS (缓冲重绑 + C3 节拍让权)` | `PASS (C2/C3 零异常)` | `PASS (C3 进程 CPU 99.8% -> 3.6%)` |
| **8. 生命周期与线程静默** | `0x4EDB40` / `0x4F3690` / `0x4C7FE0` / `0x4BC750` / `0x525E80` | `KEEP_NATIVE` + `OBSERVE_ONLY` | `PASS` | `PARTIAL` | `PASS (NewDay/AI/SEH)` | `PENDING` | `PENDING` |

---

## 3. 关键静态纠偏与实机退栈核实（Phase 1 + Phase 2）

1. **`0x005FEFF0` vs `0x005FF020` 彻底纠偏（实机双确认）**：
   - **`0x005FEFF0`**（`__thiscall`, `ret 0x04`, `retSite=0x004FBA9C`, `nv_ok=true`）是 **`H3BaseDlg::GetItemById`**（纯只读查找，TSV 第 4 行原本正确）。
   - **`0x005FF020`**（`__thiscall`, `vtable[5]`, **`ret 0x0C`**, `retSite=0x005FEBD4`, `nv_ok=true`）才是真正的 **`H3BaseDlg::Redraw`**（内部调用 `0x4ED490` 输入轮询、`0x597740 Video::DoFrame`、`0x602BD0`），属 **`REPLACE_VISUAL_SUBPATH`**。
2. **`0x0055BDD0` 确认为第 8 个缓存加载器**：实机验证为 **`H3ResourceManager::LoadTextFile`**（`__fastcall`, `ret 0x00`, `retSite=0x005B90FA`, `nv_ok=true`），并非 `FindLODItem`。
3. **`0x004ACBB0` 含 RNG 副作用 & `0x004ACCA0` 为真正访问分发**：`0x004ACBB0 (ret 0x04)` 在 `arg1==1` 分支调用 `RNG::RandRange (0x50B230, 1, 7)`，严禁整体跳过（安全切缝 `0x4ACC2E -> 0x4ACC8F`）；真正地图物件访问分发为 **`0x004ACCA0 (ret 0x0C)`**。
4. **`0x00602CC0` / `0x00602DC0` 确认为过渡快照对**：`0x00602CC0 (ret 0x10)` 为 `CaptureTransitionSnapshot`（写 `[WinMgr+0x4C]`，零 DDraw 调用），配对 `0x00602DC0 (ret 0x14)` `CrossFadeFromSnapshot`，均属 `REPLACE_VISUAL_SUBPATH`。
5. **`0x00474040 (CombatMgr::TickAnimations)` 确认为 `REPLACE_VISUAL_SUBPATH`**：仅 2 调用点（`0x5A3081` 选格、`0x5A3286` 施法瞄准），内部调 `0x4960D0 -> 0x50B1D0` 消费单机 `CRT::rand`，且 `0x6179D4` 为 `__ftol`（原误标已纠偏）。

---

## 4. Phase 2 冒险地图 A/B/C/D 实机等价性与真实 CPU 降载对照

- **测试条件**：`<HoMM3-Complete>/Heroes3.exe`（Complete 4.0 原版 2,732,032B），载入 `AUTOSAVE.GM1`（`36×36` 地图，英雄 `hid=22` 位于 `(3,5,0)`），在冒险地图稳态下对同一会话依次执行 4 组 `3000ms` 实测窗口（`GetThreadTimes` 主线程真实 CPU + `GetProcessTimes` 进程总 CPU + `DrawWorld`/`PresentRect` 真实调用计数）：

| 实验组 | 激活切缝 | 实测墙钟 (ms) | 主线程 CPU (ms / %) | 进程 CPU (ms / %) | `DrawWorld` 次数 | `PresentRect` 次数 | 状态一致性 |
|---|---|---:|---:|---:|---:|---:|---|
| **`C0_NATIVE_BASELINE`** | 无（原版基线） | `3004.7` | `2921.9 ms (97.2%)` | `3000.0 ms (99.8%)` | `17` | `18` | `D2`, 英雄 `(3,5,0)` |
| **`C1_SKIP_9LAYER_RASTER`** | `DW1 (0x40F478->0x40F6ED)` + `DW2 (0x40F710->0x40F769)` + `HO1 (0x47FCAD->0x47FF62)` | `3008.0` | `2843.8 ms (94.5%)` | `2984.4 ms (99.2%)` | `17` | `17` | `D2`, 英雄/缓冲一致 |
| **`C2_SKIP_RASTER_AND_PRESENT`** | `C1` + `PR1 (0x5FFEB8->0x6001C7)` | `3001.7` | `2953.1 ms (98.4%)` | `2984.4 ms (99.4%)` | `16` | `16` | `D2`, 英雄/缓冲一致 |
| **`C3_SKIP_PRESENT_AND_PACING_YIELD`** | `C2` + `0x4F83B1` (`SleepWithPump`) & `0x4F804C` (`IdleTick`) `Sleep(1)` 让权 | `3014.7` | **`0.0 ms (0.0%)`** | **`109.4 ms (3.6%)`** | `17` | `17` | **`D2 -> D3` 结束回合 PASS，0 异常** |

- **核心结论**：
  1. `C1`（双切缝跳过 9 层地图光栅 + 英雄叠加）与 `C2`（叠加跳过 `0x5FFE70` DDraw 呈现）均零崩溃、保持 `WinMgr+0x40` 有效，但单靠 `C1`/`C2` 无法拉低稳态 CPU 占用（仍 `94.5%~98.4%`），因为释放的算力会立即被 `0x4F82F0`/`0x4F7FB0` 的忙等自旋泵吞噬。
  2. **`C3` 叠加节拍让权后，主线程 CPU 由 `97.2%` 降至 `0.0%`（低于 15.6ms 计时量子），进程总 CPU 由 `99.8%` 降至 `3.6%`（`-96.4%`）**，且保持原版 `~5.7 Hz` 动画节拍（`17` 次/3s），按 `E` 结束回合正常推进至 `D3`，英雄坐标与战争迷雾指针完全一致、零异常/零死锁。
