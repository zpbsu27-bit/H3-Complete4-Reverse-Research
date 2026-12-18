# M12 + M15 — 冒险地图独立渲染、移动寻路与物件交互边界规范

[返回总目录](../README.md) · [H3HD开发边界](../H3HD开发指南.md) · [待补问题](../待补研究.md)

> 本章保留当前专项技术结论及方案；未经逐条复核的原作者推断仍按候选处理。若与总览或审核索引冲突，以后者为准；动态退栈不等于完整ABI或SAFE_REPLACE。

**补充裁定**：0x4ACBB0在0x4ACBDC调用0x50B230 RNG，需保留；0x4ACCA0 RET0xC。地图裁剪、规则写入及遮挡全状态仍需验证。

- **文档性质**：持续维护的正式结论文档（单源真值）
- **静态研究状态**：已有系统级研究；下列具体结论按确认范围消费。
- **运行时验收状态**：部分场景已有动态观测；不能由单次RET外推全系统。
- **H3HD 消费等级**：按实际入口及五轨验收判定；不授予整域 SAFE_REPLACE。

---

## 1. 实机验证的核心数据结构

- `g_AdvMgr (0x00699268, vtable 0x0063A678)`：`+0x3C` FPS 调试叠层开关、`+0x44 AdvMapDlg*`、`+0x48` 格网/寻路叠加 `u16*` 数组、`+0x4C` 寻路箭头/格网显示开关、`+0x58` 当前地形环境音索引、`+0x5C H3Map*`、`+0xE4/+0xE6` 有符号 10-bit 打包相机格坐标 `(cam_x, cam_y, z)`、`+0xF4/+0xF8` 像素偏移、`+0x1EC` 活跃英雄前景叠层标志、`+0x1F4` 移动朝向 `(0..7)`、`+0x1FC` 动画组 `(5..9)`、`+0x200` 移动帧号 `(0..7)`、`+0x208` 渲染状态标志、`+0x214` 视口脏标志、`+0x360..+0x388` 地形/飞行马蹄音效指针表、`+0x390` 移动中状态标志。
- `H3Map`：`+0xD0 H3MapItem* items`（步长 `0x26`，`+0x1E objType`、`+0x22 objSubtype`）、`+0xD4 mapSize`（索引公式 `((z * mapSize + y) * mapSize + x) * 0x26`，实机通过）。
- **战争迷雾 / 可见性位图**：`g_VisibilityMap = *(uint16_t**)0x006989F8`（`GetTileVisibilityMask 0x004F79B0, ret 0x04` / `GetTileVisibilityPtr 0x004F79E0`），每格 `uint16_t` 按玩家位掩码（`ds:0x0069CCBC`）存储探索/可见状态，索引公式 `((z * g_MapH + y) * g_MapW + x) * 2`。
- 全局变量：`g_MapRedrawFlag (0x006989C0)`、`g_MapW (0x006783C8)`、`g_MapH (0x006783CC)`、`g_Pathfinder (0x00699284)`、`g_CurrentPlayer (0x0069CCB0)`、`g_CurrentPlayerId (0x0069CCA8)`、`g_HeroSpeed[2] (0x00698758)`。

## 2. 冒险地图 9 层独立渲染管线（`DrawWorld 0x0040F3F0`）

`DrawWorld (0x0040F3F0, __thiscall, ret 0x14)` 内部包含 **9 个 `21×19` 格（`x ∈ [-1..19], y ∈ [-1..17]`）软件光栅 Pass + 四角边框绘制**，且中间穿插 `0x40F6ED..0x40F70F` 活跃英雄衔接桥：
1. `0x00412900` 地形 → 2. `0x00411B80` 河流 → 3. `0x00411D60` 道路 → 4. `0x00412470` 底层物件/地表平铺与阴影（`ds:0x6989F4 != 0` 时跳过 Pass 2..4）→ 5. `0x00411590` 主体物件与英雄（含 `DrawActiveHeroOrBoat 0x0047F860` / 阴影 `0x0047FB40`）→ 6. `0x00411F50` 寻路箭头（受 `[AdvMgr+0x4C] != 0 && 0x6989F4 == 0` 门控）→ 7. `0x00410C00` 物件前景/遮挡叠加（调 `0x40FB30` 扫描邻格城镇 `0x22` / 船只 `0x08`）→ 8. `0x004120B0` 格网/光标叠加（读 `[AdvMgr+0x48]` u16 数组，受 `[AdvMgr+0x4C] != 0 && 0x6989F4 == 0` 门控）→ **[衔接桥 `0x40F6ED..0x40F70F`：`AdvMgr+0x1EC` 维护 + `ActiveHeroOverlay (0x0047FC80)`]** → 9. `0x00412220` 战争迷雾/顶层覆盖（`0x6989F4 == 0`）→ `0x0040F2F0` 四角边框绘制（`4 × 0x47BCF0`）。
- **`ActiveHeroOverlay (0x0047FC80, REPLACE_VISUAL_SUBPATH, LIVE_PASS)`**：检查 `0x6989C0 != 0` 且 `0x6983F8 == 0`，以 `256×232px`（`0x100 × 0xE8`）中心视窗按 `g_MapW/g_MapH` 边界裁剪，检测活跃英雄乘船标志 `[hero+0x105] & 0x40000` 后绘制前景遮挡精灵；尾部 `0x47FF62..0x47FFD9` 含帧步进与马蹄循环音切换副作用，**严禁整体跳过**（见第 6.2 节与第 9 节安全切缝）。
- **纯视觉子路径判定**：上述 9 个格绘制 Pass、`0x40F2F0` 边框及 `ActiveHeroOverlay` 的光栅子路径（`0x47FCAD..0x47FF61`）可按各自边界核对。保留外层 `0x40F3F0` / `0x47FC80` 的状态与同步。`DrawMinimap (0x00412C40)` 的条件分支 `0x00412D06 -> 0x004CA780` 可设置 AdvMgr 的 `+0x38C` 屏蔽状态，整个入口不得作为纯绘制旁路。

## 3. 移动与物件交互的“规则权威 vs 纯视觉”分界（`MoveHeroLocal 0x004805E0, ret 0x1C`）

- **必须原样保留的权威规则链**：
  1. 可见性门控：`IsTileOrNeighborVisible (0x0041A750)` → `GetTileVisibilityMask (0x004F79B0)` 决定 `g_MapRedrawFlag (0x6989C0)`。
  2. 寻路消耗与扣移动力：`0x004B18C0` / `0x004B1880` 计算步进成本，`0x481188..0x481198` 扣减 `Hero+0x4D (movement)`，`0x004D9110` 获取待机动画组。
  3. 朝向写入与开雾：`0x480946` 写 `BYTE [Hero+0x47] = dir`；`0x481042` 调 `Hero::GetScoutingRadius (0x004E4070)` → **`0x48106B` 调 `GameState::RevealFog (0x0049D160)`**（先于 `MoveHeroStep` 执行开雾）。
  4. 回合事件队列记录：`0x0049C720` / `0x0049C900` / `0x0049CB20` / `0x0049C560` / `0x0049CD50` 向 `GameState+0x4E7AC` 向量追加回放/联机事件记录，以及坐标/格位占用提交 `0x004D76E0` / `0x004D75D0`。
  5. 坐标步进写入：`MoveHeroStep (0x00480380)` 头部 `0x4803F7`/`0x4803FA` 直接写入 `Hero->x / Hero->y`（见第 6.1 节）。
  6. 野外物件访问提交：`0x004ACCA0 (ret 0x0C)` → `VisitObjectSwitch (0x004A84F0)` → `0x004DA720` → 胜负判定 `0x005F1B10`/`0x005F1C80` → `0x004F2CE0`（M15 权威总提交口，`KEEP_NATIVE` + `OBSERVE_ONLY`）。
- **GPU 插值只接管像素。** `0x00480380` 的滚屏区间在 `0x00480487/0x00480573` 调 `0x0040F870`，并在 `0x00480593` 调原版帧步调等待，整段跳过会一起丢失这些调用。冒险地图光栅按 DW1/DW2/HO1 分界核验，访问物件过渡保留前置 RNG 和音效。
- **寻路缓存失效条件**：每次移动、切换英雄、开雾发现障碍或物件消失均触发 `0x004B18C0 → 0x004B1740 → 0x004B1A70 (RelaxCore)` 重算，H3HD 直接读取 `g_Pathfinder` 当前路径渲染箭头。

## 4. `H3MapItem (0x26 B)` 完整位域与 214 物件访问总表（M12/M15 双域升级至 L5/L6）

- **`H3MapItem` 逐字节渲染布局（已同步 SDK）**：`+0x00 setup (u32)`、`+0x04 terrainType` (`AdvMgr+0x60[t]`)、`+0x05 terrainSprite`、`+0x06 riverType` (`AdvMgr+0x88[r]`)、`+0x07 riverSprite`、`+0x08 roadType` (`AdvMgr+0x9C[rd]`)、`+0x09 roadSprite`、`+0x0C mirrorFlags`（`b0/b1` 地形 H/V、`b2/b3` 河流 H/V、`b4/b5` 道路 H/V）、`+0x0D` 物件交互标志（`& 0x10` 为可访问入口格）、`+0x12..+0x1D` 物件绘制向量、`+0x1E objectType`、`+0x22 objectSubtype`；路径箭头 DEF 位于 `AdvMgr+0xB0`。
- **邻格物件查询 vs 迷雾位图纠偏**：
  - `0x0040FB30 (ret 0x14, LIVE_PASS)` 实为 **`AdvManager::FindAdjacentObjectOfType(x, y, z, objType, outEntries)`**（扫描 `dx∈[-1,1], dy∈[0,1]` 检查 `H3MapItem+0x1E == objType && (H3MapItem+0x0D & 0x10)`），供 Pass 7 (`0x410C00`) 查询城镇/船只遮挡。
  - 真正的战争迷雾/可见性读取口为 **`GetTileVisibilityMask (0x004F79B0, __fastcall(ecx=x, edx=y, stack z), ret 0x04)`**，直接读取 `(*(uint16_t**)0x006989F8)[(z * g_MapH + y) * g_MapW + x]`。
- **M15 野外物件访问主分发机（`AdvManager::VisitObjectSwitch 0x004A84F0, ret 0x10, LIVE_PASS`）**：
  - `0x004A8524` 先计算 `objType - 2`，`0x004A8534` 从 `0x004AA95C` 取字节索引，`0x004A853A` 从 `0x004AA7E4` 取目标。母本 214 项共 94 个不同落点，其中 120 项落在默认分支 `0x004AA7CE`。
    - `Artifact(5) -> 0x004A865F`、`PandorasBox(6) -> 0x004A8686`、`Boat(8) -> 0x004A8715`、`Dwelling4(20) -> 0x004A8CF6`、`Event(26) -> 0x004AA7CE`、`Garrison(33) -> 0x004A9061`、`MonolithIn(43) -> 0x004A9515`、`Monolith2Way(45) -> 0x004A9582`。
    - `Mine(53) -> 0x004A978B`、`Monster(54) -> 0x004A97B2`、`Resource(79) -> 0x004A9D41`、`Scholar(81) -> 0x004A9DB2`、`SeaChest(82) -> 0x004A9DD9`、`SeersHut(83) -> 0x004A9E00`、`Shipyard(87) -> 0x004A9EE3`。
    - `Shrine1(88) -> 0x004A9F22`、`Shrine2(89) -> 0x004A9F57`、`Shrine3(90) -> 0x004A9F8B`、`SpellScroll(93) -> 0x004AA09D`、`Town(98) -> 0x004AA28F`、`TreasureChest(101) -> 0x004AA314`、`SubGate(103) -> 0x004AA35E`。
  - 仅在有真实状态提交的路径观察地图失效。命中此分派入口或默认分支不能作为物件已经变化的凭证。规则语义和其他触发路径按 MapItem 实例与调用者分别确认。

## 5. 地图物件模板数组与 Pass4/Pass5 遮挡分层规则（`0x4125C0` / `0x411780`）

- **`H3Map` 物件渲染三数组**：`H3Map+0x04` 物件模板表（`+0x24` 为 6×8 通行位图、`+0x38` `objType`、`+0x40` `isOverlay` 平铺/地表标志）；`H3Map+0x14` 地图物件实例数组（`+0x08` `uint16_t templateIdx`、`+0x10/+0x11` `int8_t relX/relY`，渲染偏移 `<< 5` 即 `×32px`）；`H3Map+0x24` 已加载 `H3LoadedDef*` 数组。
- **Pass4 vs Pass5 分流**：`Pass4 (0x412470)` 经跳表 `0x412898` 绘制地表平铺层与阴影；`Pass5 (0x411590)` 经跳表 `0x411B3C` 绘制立体物件、旗帜与英雄，读取 `AdvMgr+0xE0/+0x100/+0x218..+0x220` 渲染活跃英雄与船只。

## 6. P0 审计纠偏：`0x480380` / `0x47FC80` / `0x40F3F0` 精确副作用与可替代子路径

> **严格禁令**：以下三个函数均包含非视觉副作用，**严禁整体跳过或标为 `SAFE_REPLACE`**（在 Phase 2 完成完整状态/RNG/性能闭环前统一保持 **`REPLACE_VISUAL_SUBPATH`**）！必须按精确指令区间切分。

### 6.1 `0x00480380`（`AdvMgr::MoveHeroStep`, `ret 0x10`）— 分类：**`REPLACE_VISUAL_SUBPATH`**
- **必须保留的原生行为（`0x00480380..0x00480480` 与 `0x004805A4..0x004805B8`）**：
  1. `0x480391..0x4803E3`：清零像素偏移 `AdvMgr+0xF4/+0xF8`，写朝向 `AdvMgr+0x1F4 = dir (0..7)` 并经跳表 `0x4805BC` 设置动画组 `AdvMgr+0x1FC (5..9)`。
  2. **`0x4803F0..0x4803FD`（核心规则状态写入！）**：置移动中标志 `BYTE [AdvMgr+0x390] = 1`，并在 **`0x4803F7` (`66 01 1F` `add word ptr [edi], bx`) 与 `0x4803FA` (`66 01 47 02` `add word ptr [edi+2], ax`) 直接修改英雄格坐标 `Hero->x / Hero->y`**！
  3. `0x4803FE..0x480480`：若 `g_MapRedrawFlag (0x6989C0) == 0` 直接跳 `0x4805A4`；否则调用 `Player::IsHuman (0x4BAD80)` 查速度档 `ecx = ds:[isHuman*4 + 0x698758]`，同步更新 10-bit 打包视口中心格坐标 `AdvMgr+0xE4 = (x-9)&0x3FF`、`AdvMgr+0xE6 = ((y-8)&0x3FF) | ((z&0xF)<<10)` 并置 `AdvMgr+0x214 = 1`。
  4. `0x4805A4..0x4805B8`：清理 `BYTE [AdvMgr+0x390] = 0` 与 `BYTE ds:0x006968E8 = 0` 并 `ret 0x10`。
- **可消除/替代的原生工作（精确区间 `0x00480481..0x004805A3`）**：
  - 瞬间移动分支 (`ecx == 4`, `0x480483..0x4804A5`) 与步进插值循环 (`0x4804AA..0x4805A3`，读表 `0x63D6DC` 延迟 ms、`0x63D6C8` 每帧像素步长、`0x63D6F4` 初始像素偏移，迭代调用 `0x40F870` 刷新地图 + `0x602BD0` 呈现 + `0x4F82F0` 毫秒等待)。
  - **等价接管要求**：H3HD 在 `0x480481` 用 GPU 平滑插值替代软件逐帧重绘，非瞬间档 (`ecx != 4`) 须维持与 `(32 / stepPx) * stepDelayMs` 等效的输入泵 (`0x4ED490`) 与节拍，且跳回 `0x4805A4` 前必须确保 `AdvMgr+0xF4/+0xF8 == 0`。

### 6.2 `0x0047FC80`（`AdvMgr::DrawActiveHeroOverlay`, `ret`）— 分类：**`REPLACE_VISUAL_SUBPATH`**
- **必须保留的原生行为（`0x0047FC80..0x0047FCAC` 与 `0x0047FF62..0x0047FFD9`）**：
  - 入口门控 `0x47FC86..0x47FCA4`（`0x6989C0 != 0 && 0x6983F8 == 0`）与 **`0x47FCAC: push ebx`（关键栈平衡点！）**。
  - 尾部 `0x47FF62..0x47FFD9`：读取 `BYTE [AdvMgr+0x390]` 后执行 **`0x47FF68: pop ebx`**；当 `AdvMgr+0x390 != 0`（移动中）时递增 `AdvMgr+0x200 = (frame + 1) & 7`；当帧号回绕至 `0` 且 `ds:0x006968E4 != 0` 时，调 **`SoundManager::StopLoop (0x00599E80)`** 停止旧马蹄/划船循环音并调 **`SoundManager::PlayLoop (0x0059A210)`** 切换新地形循环音，更新 `0x6968E0` 并清零 `0x6968E4`；当 `AdvMgr+0x390 == 0` 时清零 `AdvMgr+0x200 = 0`。
- **可消除的原生工作（精确安全切缝区间 `0x0047FCAD..0x0047FF61`）**：
  - **高危栈陷阱纠偏**：严禁从 `0x0047FCA5` 直接跳至 `0x0047FF62`（会跳过 `0x47FCAC push ebx` 却执行 `0x47FF68 pop ebx`，造成 `ESP +4` 栈破坏崩溃）！必须从 **`0x0047FCAD`** 跳至 `0x0047FF62`，即可 100% 跳过像素裁剪与 2 次 `CSprite::Draw (0x47C120)`，同时保证栈平衡与音频/帧步进完整。

### 6.3 `0x0040F3F0`（`AdvManager::DrawWorld`, `ret 0x14`）— 分类：**`REPLACE_VISUAL_SUBPATH`**
- **必须保留的原生行为（入口/中桥/出口）**：
  1. `0x40F3F9`：入口 `InputManager::Poll (0x004ED490)`。
  2. `0x40F3FE..0x40F451`：AI/联机渲染可见性门控（`0x6989C0` / `0x69954C` / `0x5537A0` / `0x696A04` / `0x6989F4`）。
  3. `0x40F452..0x40F477`：坐标参数装载（`ds:0x699538` 覆盖检查）与 `AdvMgr+0x208 = 0`。
  4. **`0x40F6ED..0x40F70F`（中桥！）**：若 `g_CurrentPlayer (0x69CCB0)->+0x04 == -1` 则清零 `BYTE [AdvMgr+0x1EC]`；若 `[AdvMgr+0x1EC] != 0` 则调 `0x47FC80` 执行尾部帧步进/音频切换（见 6.2）。
  5. `0x40F769..0x40F822`：FPS 调试叠层门控（`BYTE [AdvMgr+0x3C]`，默认 0 直跳 `0x40F823`）。
  6. `0x40F823`：出口 `InputManager::Poll (0x004ED490)`。
  7. `0x40F833..0x40F851`：小地图/状态栏更新 (`0x553D00`) 与主界面刷新 (`0x403F20`)。
  8. `0x40F852..0x40F865`：当 `arg5 ([ebp+0x18]) != 0` 时调用 **`0x00415DE0`**。右下信息区在此按 `timeGetTime 0x4F82E0` 与 `AdvMgr+0x39C` 判断 `+0x398` 状态是否到期，再分派刷新。
- **可消除的原生工作（必须双切缝！精确区间 `0x40F478..0x40F6EC` + `0x40F710..0x40F768`）**：
  - **切缝 DW1 (`0x40F478 -> 0x40F6ED`)**：跳过 Pass 1..8（`0x412900` / `0x411B80` / `0x411D60` / `0x412470` / `0x411590` / `0x411F50` / `0x410C00` / `0x4120B0`）。
  - **切缝 DW2 (`0x40F710 -> 0x40F769`)**：跳过 Pass 9（`0x412220` 迷雾/顶层）与 `0x40F2F0` 四角边框绘制（`4 × 0x47BCF0`）。若仅打 DW1 漏打 DW2，仍会执行 `399 × 0x412220` + 四角边框软件光栅！

## 7. 九层地图 Pass 零副作用实证与 `0x4ACBB0`/`0x4ACCA0` 入口纠偏

- **9 个地图格绘制 Pass 全量传递审计**（`0x412900` 地形、`0x411B80` 河流、`0x411D60` 道路、`0x412470` 地表、`0x411590` 物件、`0x411F50` 路径箭头、`0x410C00` 遮挡前景、`0x4120B0` 网格、`0x412220` 迷雾/顶层）：
  - **全局写入 = 0**；全部子调用限定在 `0x4B1330`（格位查询）、`0x40FB30/FD20/FE30`（只读邻格/掩码查询）、`0x41B410/4FEC30`（模板查表）及 `0x47B*` DEF 绘制族。确认双切缝跳过 `0x40F478..0x40F6EC` 与 `0x40F710..0x40F768`（保留 `0x40F6ED..0x40F70F`）**无任何规则、RNG、输入或音频副作用**。
- **`0x004ACBB0` vs `0x004ACCA0` 入口纠偏（含隐藏 RNG 副作用！）**：
  - `0x004ACBB0 (ret 0x04)` 为物件交互时的屏幕特效/音效过渡函数，但 **`arg1 == 1` 分支（`0x4ACBD2..0x4ACBDC`）调用 `RNG::RandRange (0x0050B230, 1, 7)` 随机拼装 WAV 音效名**！随后调 `0x59A590` PlayWav、`0x50D540` 隐藏光标、`0x602CC0` `BlitRect_DDraw`、`0x40F870` 重绘地图、`0x602DC0` 淡入、`0x50D5B0` 显示光标 → **`REPLACE_VISUAL_SUBPATH`**（**严禁整体跳过**！仅可从 `0x4ACC2E` 跳至 `0x4ACC8F`，保留 RNG 与 `PlayWav`）。
  - 真正的野外物件访问提交入口位于 **`0x004ACCA0 (ret 0x0C)`**：清除已到达的目的地 (`Hero+0x35/+0x39/+0x3D`)、扣 1 点移动力下限归零 (`Hero+0x4D`)、调 `0x4A84F0` `VisitObjectSwitch` → 存活检查后调 `0x4DA720` → 调 `0x5F1B10`/`0x5F1C80` 胜负条件判定并在触发时调 `0x4F2CE0` → **`KEEP_NATIVE` + `OBSERVE_ONLY`**。

## 8. 专项 #1（M12）移动与渲染协同关键路径总结

- **单步移动完整权威时序（`MoveHeroLocal 0x004805E0`）**：
  `IsTileOrNeighborVisible (0x41A750 → 0x4F79B0)` → `PathCost (0x4B18C0/0x4B1880)` → 写朝向 `Hero+0x47` → **`RevealFog (0x0049D160)`** → **`MoveHeroStep (0x00480380)` 写 `Hero->x/y` + 相机 `+0xE4/+0xE6` + 滚屏** → 扣减 `Hero+0x4D` → 地形环境音/马蹄循环音切换 (`0x59A1E0` / `0x599E80` / `0x59A210`，若 `AdvMgr+0x200 != 0` 则暂存 `0x6968E4` 待 `DrawActiveHeroOverlay` 回绕切换) → 终点物件交互 (`0x480090` / `0x4A0ED0` / `0x4ACCA0`)。
- **为什么单跳过 `DrawWorld` 无法降载 CPU**：实机 `r70` 已证单跳 `DrawWorld` 仍占 `96.9%` 单核，因为主循环与移动等待仍全速跑在 **`WinMgr::PresentRect (0x005FFE70)`** 的 DirectDraw Unlock/Blt/Lock 与 **`SleepWithPump (0x004F82F0)` / `App::IdleTick (0x004F7FB0)`** 的无节拍忙等循环中；必须三者协同验证才能闭环性能验收。

## 9. 专项 #1 升级 `SAFE_REPLACE` 前置验收条件与 Phase 2 实机对照参数

> **当前分类锁定**：`0x0040F3F0`、`0x0047FC80`、`0x00480380` 全部保持 **`REPLACE_VISUAL_SUBPATH`**。仅当 Phase 2 实机对照脚本在同一存档/固定操作序列下**全部通过**以下 5 项硬门槛，方可升级为 `SAFE_REPLACE`：

### 9.1 升级 `SAFE_REPLACE` 五项前置验收门槛
1. **英雄坐标与移动状态零偏差**：每次单步移动、跨地形移动、拾取资源/访问物件及结束回合后，对比基线与切缝实验组的 `Hero->x/y/z`、`Hero->facing (+0x47)`、`Hero->movement (+0x4D)`、`AdvMgr+0xE4/+0xE6`、`AdvMgr+0xF4/+0xF8 (退出为0)`、`AdvMgr+0x390 (退出为0)` 100% 一致。
2. **战争迷雾可见性位图零偏差**：每步移动开雾后与跨日后，对 `g_VisibilityMap (*(uint16_t**)0x006989F8)` 整块内存（`levels * g_MapW * g_MapH * 2` 字节）计算 SHA-256，基线与实验组 100% 一致。
3. **RNG 与回合/日期状态零偏差**：主线程 CRT TLS 种子 `ptd+0x14`（`CRT::rand 0x00617E5C` 调用计数与返回值序列哈希）及 `GameState` 日期 `(day/week/month)`、当前玩家 ID、物件访问 `0x4ACCA0` 返回状态 100% 一致。
4. **音频状态机与栈平衡零异常**：移动期间 `AdvMgr+0x200` 正常 `0..7` 循环、跨地形时 `0x6968E0` 正常切换且 `0x6968E4` 归零；连续 50+ 步移动 + 滚屏 + 结束回合无崩溃、无输入卡死、无 ESP 失衡。
5. **原生 CPU / 调用次数 / 帧时间协同达标**：在挂载 `0x0040F3F0` + `0x005FFE70` + `0x004F82F0`/`0x004F7FB0` 观测探针下，记录 `DrawWorld`、`PresentRect`、`SleepWithPump`/`IdleTick` 的调用次数、QPC 单次耗时与 3s 窗口进程 CPU 时间（`GetProcessTimes`）：
   - 仅开专项 #1 切缝（DW1+DW2+HO1+MS1）：`DrawWorld` 单次 CPU 耗时降幅 ≥ 85%（验证 9 层软件光栅与精灵绘制被彻底消除）；
   - 配合 `0x5FFE70` 呈现接管 + `0x4F82F0`/`0x4F7FB0` 帧节拍限流（60fps VSync/WaitableTimer）：冒险地图空载 3s 单核 CPU 从原生基线 **`98.8%`** 降至 **≤ 15%**，连续滚屏从 **`92.2%`** 降至 **≤ 20%**。

### 9.2 Phase 2 实机对照脚本关键内存监视偏移（Complete 4.0, ImageBase `0x00400000`）

| 监视维度 | 基址 / 指针链 | 偏移与类型 | 说明 |
|---|---|---|---|
| **英雄坐标/状态** | `gs = *(u32*)0x006994E8`; `p = *(u32*)0x0069CCB0`; `hid = *(i32*)(p+0x04)`; `hero = gs + 0x21620 + hid * 0x492` | `+0x00 i16 x`, `+0x02 i16 y`, `+0x04 i16 z`, `+0x47 u8 facing`, `+0x4D i32 movement`, `+0x105 u32 flags` | `flags & 0x40000` 为乘船标志；`hid == -1` 无选中英雄 |
| **视口与移动机** | `adv = *(u32*)0x00699268` | `+0xE4 u16 camX_p`, `+0xE6 u16 camYZ_p`, `+0xF4/+0xF8 i32 pixOff`, `+0x1EC u8 heroOvl`, `+0x1F4 i32 dir`, `+0x1FC i32 grp`, `+0x200 i32 frm`, `+0x214 i32 dirty`, `+0x390 u8 moving` | `camX = signext10(camX_p)`, `camY = signext10(camYZ_p)`, `z = (camYZ_p >> 10) & 0xF` |
| **回合 / 日期** | `gs = *(u32*)0x006994E8` | `+0x1F63E u16 day`, `+0x1F640 u16 week`, `+0x1F642 u16 month`; 全局 `0x0069CCA8 i32 curPlayerId` | 跨日触发 `0x004C7FE0` |
| **RNG Seed** | 主线程 `_getptd (0x0061D303)` 返回 `ptd` | `*(u32*)(ptd + 0x14)`（LCG `s = s*0x343FD + 0x269EC3`）；挂钩 `0x00617E5C` / `0x0050B230` 计次+哈希 | `0x0067FB94` 仅为影子记录，不可替代 `ptd+0x14` |
| **战争迷雾位图** | `vis = *(u16**)0x006989F8` | 尺寸 `W = *(u32*)0x006783C8`, `H = *(u32*)0x006783CC`；每格 `u16`，索引 `((z*H + y)*W + x)*2` | 全表 SHA-256 逐回合比对；玩家掩码 `*(u8*)0x0069CCBC` |
| **马蹄音频/门控** | 静态全局 | `0x006968E0 u32 loopSnd`, `0x006968E4 u32 pendSnd`, `0x006968E8 u8`, `0x006989C0 i32 mapRedrawFlag` | 验证 `DrawActiveHeroOverlay` 尾部音频副作用完整保留 |

### 9.3 Phase 2 实机对照精确切缝字节与探针入口表

| 代号 | 所在函数 | 精确 VA | 长度 | 原版完整字节（校验必对） | 最小跳过补丁字节 | 目标地址与约束说明 |
|---|---|---|---|---|---|---|
| **Seam-DW1** | `AdvMgr::DrawWorld` (`0x0040F3F0`) | `0x0040F478` | 7B | `C7 45 14 FF FF FF FF` | `E9 70 02 00 00 90 90` | `jmp 0x0040F6ED`（跳过 Pass 1..8，保留 `0x40F6ED..0x40F70F` 中桥） |
| **Seam-DW2** | `AdvMgr::DrawWorld` (`0x0040F3F0`) | `0x0040F710` | 5B | `A1 F4 89 69 00` | `EB 57 90 90 90` | `jmp short 0x0040F769`（跳过 Pass 9 `0x412220` + 边框 `0x40F2F0`，保留出口 `Poll`/`0x553D00`/`0x403F20`/`0x415DE0`） |
| **Seam-HO1** | `AdvMgr::DrawActiveHeroOverlay` (`0x0047FC80`) | `0x0047FCAD` | 7B | `66 C1 E0 06 0F BF C8` | `E9 B0 02 00 00 90 90` | `jmp 0x0047FF62`（**紧跟 `0x47FCAC push ebx` 之后**，与 `0x47FF68 pop ebx` 严密配对，保留帧步进与马蹄循环音） |
| **Seam-MS1** | `AdvMgr::MoveHeroStep` (`0x00480380`) | `0x00480481` | 6B | `75 27 6A 00 8B CE` | `E9 1E 01 00 00 90` | `jmp 0x004805A4`（Phase 2 瞬间等价验证最小补丁；生产版接管需在 `ecx!=4` 时保留等效节拍与 `0x4ED490` 轮询，且退出前 `+0xF4/+0xF8 == 0`） |
| **Seam-VO1** | `AdvMgr::ObjectTransitionFx` (`0x004ACBB0`) | `0x004ACC2E` | 6B | `8B 0D 60 92 69 00` | `EB 5F 90 90 90 90` | `jmp short 0x004ACC8F`（可选：保留 `0x4ACBD2` RNG 与 `0x4ACC29 PlayWav`，仅跳过光标隐藏与 DDraw Blit/淡入） |
| **Probe-P1** | `WinMgr::PresentRect` (`0x005FFE70`) | `0x005FFE70` / `0x005FFEB8` | 9B / 5B | 入口 `55 8B EC 81 EC 10 01 00 00`；DDraw 段 `A1 C0 AC 6A 00` | 计时探针 / 专项 #7 协同切缝 | 统计 DDraw 呈现次数/耗时；协同降载时须保留 `0x60018A`/`0x6001AD` 缓冲重绑 |
| **Probe-P2** | `SleepWithPump` (`0x004F82F0`) / `IdleTick` (`0x004F7FB0`) | `0x004F82F0` / `0x004F7FB0` | 6B / 6B | `55 8B EC 83 EC 20` / `55 8B EC 83 EC 1C` | 计时探针 / 帧节拍限流挂钩 | 统计忙等调用次数与帧时间；协同限流时须保留 `0x6995B8` 重入守卫与消息泵 |
| **Watch-Obj** | `AdvMgr::CommitVisitObject` (`0x004ACCA0`) | `0x004ACCA0` | 6B | `55 8B EC 8B 55 10` | **禁改（仅观察探针）** | 观测野外物件提交次数与退出态，`KEEP_NATIVE` + `OBSERVE_ONLY` |
