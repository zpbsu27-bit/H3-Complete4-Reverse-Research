# 核心结构体与关键偏移参考

目标为 32 位 x86。所有偏移均相对于对象起始地址；指针宽度为 4 字节。字段名仅用于已有静态证据的成员，padding 仍然未知。

## 1. 主要对象尺寸

| 类型 | 尺寸 | 备注 |
|---|---:|---|
| GameState | 0x4E7D0 | 全局对象 0x006994E8 |
| CombatManager | 0x140EC | 全局对象 0x006993D0 |
| BattleStack | 0x548 | 战斗栈对象 |
| BattleHex | 0x70 | 战场格，187 个 |
| Hero | 0x492 | GameState 中 156 个 |
| Player | 0x168 | GameState 中 8 个 |
| Town | 0x168 | GameState vector 管理 |
| Army | 0x38 | 7 个兵种槽 + 7 个数量槽 |
| AdvManager | 0x3B8 | 全局对象 0x00699268 |
| TownManager | 0x1D8 | 全局对象 0x006994FC |
| InputEventQueue | 0x960 | 全局对象 0x006994E0 |
| MouseManager | 0x90 | 全局对象 0x00699260 |
| HeroWindowManager | 0x60 | 全局对象 0x00699280 |
| SoundManager | 0xD8 | 全局对象 0x006993C4 |
| HiScoreManager | 0x8D4 | 全局对象 0x006993CC |

## 2. GameState 内部主要数组

| 成员 | GameState 偏移 | 数量 | 单项尺寸 |
|---|---:|---:|---:|
| Player[8] | +0x20AD0 | 8 | 0x168 |
| Town vector 控制区 | +0x21610 | 动态 | MSVC6 vector triplet |
| Hero[156] | +0x21620 | 156 | 0x492 |

GameState 基址为 0x006994E8。Town 并非固定长度内嵌数组，应按 vector 结构读取。

## 3. Army

| 偏移 | 类型 | 含义 |
|---|---|---|
| +0x00..+0x1B | int32_t[7] | creature type；空槽通常为 -1 |
| +0x1C..+0x37 | int32_t[7] | 对应兵种数量 |

总尺寸 0x38。

## 4. Player

| 偏移 | 类型 | 含义 |
|---|---|---|
| +0x00 | int8_t | owner_id |
| +0x01 | int8_t | num_heroes |
| +0x04 | int32_t | selected_hero_id |
| +0x08..+0x27 | int32_t[8] | hero_ids |
| +0x3E | int8_t | num_towns |
| +0x3F | int8_t | selected_town_id |
| +0x40..+0x6F | int8_t[48] | town_ids |
| +0x9C..+0xB7 | int32_t[7] | resources |
| +0xCC..+0xE0 | char[21] | name |
| +0xE2 | uint8_t | is_human |

总尺寸 0x168；位于 GameState + 0x20AD0，数量 8。

## 5. Hero

| 偏移 | 类型 | 含义 |
|---|---|---|
| +0x000/+0x002/+0x004 | int16_t | 地图坐标 x/y/z |
| +0x018 | int16_t | spell_points |
| +0x01A | int32_t | id |
| +0x022 | int8_t | owner |
| +0x030 | int32_t | hero_class |
| +0x055 | int16_t | level |
| +0x091..+0x0C8 | Army | 7 槽部队 |
| +0x0C9..+0x0E4 | uint8_t[28] | 副技能等级 |
| +0x0E5..+0x100 | uint8_t[28] | 副技能顺序 |
| +0x101 | int32_t | num_sec_skills |
| +0x12D..+0x1C4 | ArtifactSlot[19] | 装备槽，每项 0x08 字节 |
| +0x3EA..+0x42F | uint8_t[70] | spells_learned |
| +0x430..+0x475 | uint8_t[70] | spells_avail |
| +0x476..+0x479 | int8_t[4] | primary_skills |

总尺寸 0x492；位于 GameState + 0x21620，数量 156。

## 6. Town

| 偏移 | 类型 | 含义 |
|---|---|---|
| +0x00 | int8_t | id |
| +0x01 | int8_t | owner |
| +0x04 | int8_t | faction |
| +0x05/+0x06/+0x07 | uint8_t | 地图坐标 x/y/z |
| +0x0C | int32_t | garrison_hero_id |
| +0x10 | int32_t | visiting_hero_id |
| +0xD4..+0xDF | uint32_t[3] | spell_mask |
| +0x158..+0x15F | uint32_t[2] | built_mask |

总尺寸 0x168。

## 7. BattleStack

| 偏移 | 类型 | 含义 |
|---|---|---|
| +0x000 | uint8_t | acted_flag |
| +0x002 | uint8_t | anim_action_id |
| +0x034 | int32_t | creature_id |
| +0x038 | int32_t | hex_pos |
| +0x044 | int32_t | orientation |
| +0x04C | int32_t | count_current |
| +0x054 | int32_t | count_temp_deduct |
| +0x058 | int32_t | hp_lost |
| +0x05C | int32_t | army_slot |
| +0x084 | uint32_t | flags |
| +0x0C0 | int32_t | max_hp |
| +0x0C8/+0x0CC | int32_t | base_attack / base_defense |
| +0x0F4 | int32_t | side |
| +0x0F8 | int32_t | index |
| +0x164 | H3_PTR32 | def_anim |
| +0x23C | int32_t | hero_spec_flag |
| +0x244/+0x248 | int32_t | spell_atk_melee_on / spell_atk_range_on |
| +0x274/+0x278 | int32_t | slayer_active / frenzy_active |
| +0x284/+0x288 | int32_t | attack_dir_state / hypnotize_active |
| +0x48C | int32_t | slayer_level |
| +0x498 | float | frenzy_coeff |
| +0x4EC | int32_t | luck_value |

总尺寸 0x548。

## 8. BattleHex 与 CombatManager

- BattleHex 尺寸 0x70；CombatManager + 0x1C4 开始存放 187 个格子。
- CombatManager + 0x54CC 开始存放 2×21 个 BattleStack 槽位。
- CombatManager 全局基址 0x006993D0。
- CombatManager + 0x3C 在不同研究批次中出现 actionType / combatActionState 等命名差异，必须结合读写点复核。
- BattleHex 的具体字段仍需按统一偏移表审核；不要把 Round 03/04/10 的冲突候选直接写入 SDK。

## 9. 使用限制

- static_assert 证明尺寸，不证明所有成员语义。
- 结构体偏移以对应 SDK 头文件、字段读写证据和未决冲突表交叉确认。
- 不要在 64 位进程中直接按原版指针解引用。
- 完整结构体定义见 sdk/H3_COMPLETE4_ENTITIES.h、H3_COMPLETE4_COMBAT_STRUCTS.h 和 H3_COMPLETE4_STRUCTS_V2.h。

## 10. Phase 1 字段冲突裁定

下表同步 phase1_conflicts_resolved.json 的 54 项裁定。状态是来源报告的静态裁定等级；尚未逐项回写所有 SDK 成员。OPEN 项不得作为正式字段使用。

| 类型 | 偏移 | 规范名称 | 类型 | 来源状态 | 说明 |
|---|---:|---|---|---|---|
| CombatHex | 0x0 | refX | int16_t | CONFIRMED | Battlefield hex reference X coordinate. |
| CombatHex | 0x10 | flags | uint32_t | CONFIRMED | Obstacle, moat, wall, and passability bitflags. |
| CombatHex | 0x18 | stackSide | int8_t | CONFIRMED | Occupying stack side (0 attacker, 1 defender, -1 empty). |
| CombatHex | 0x19 | stackIndex | int8_t | CONFIRMED | Occupying stack index within side. |
| CombatHex | 0x1A | stackPart | int8_t | CONFIRMED | 0 primary hex, 1 secondary hex for 2-hex creatures. |
| CombatManager | 0x3C | actionType | int32_t | CONFIRMED | Pending combat action type (1..12). |
| CombatManager | 0x44 | actionTargetHex | int32_t | CONFIRMED | Target hex index for pending action or spell. |
| CombatManager | 0x1C4 | hexes | CombatHex[187] | CONFIRMED | 11x17 battlefield hex grid. |
| CombatManager | 0x5394 | terrainType | int32_t | CONFIRMED | Battlefield terrain type index. |
| CombatManager | 0x53A9 | isFortressMoat | uint8_t | INFERRED | Non-zero when outer/fortress moat is active. |
| CombatManager | 0x53B8 | field_53B8 | int32_t | OPEN | CONFLICT: optionsDialogPending vs hoverOverlayFlag. |
| CombatManager | 0x53C0 | specialTerrainType | int32_t | CONFIRMED | Special terrain overlay (Cursed Ground, Magic Plains, etc.). |
| CombatManager | 0x53C4 | isSpecialObjectBattle | uint8_t | INFERRED | Special object/anti-magic garrison battle flag. |
| CombatManager | 0x53C8 | siegeTown | Town* | INFERRED | Pointer to town under siege (verify vs +0x53FC). |
| CombatManager | 0x53DC | friendlyFireFlag | uint8_t[2] | INFERRED | Per-side friendly-fire flag. |
| CombatManager | 0x53FC | field_53FC | uint32_t | OPEN | CONFLICT: siegeTown vs lastIdleCheckTime. |
| CombatManager | 0x54A4 | isHumanSide | uint8_t[2] | INFERRED | Per-side human control flag. |
| CombatManager | 0x54A6 | isLocalHumanSide | uint8_t[2] | INFERRED | Per-side local human control flag. |
| CombatManager | 0x54A8 | ownerPlayerId | int32_t[2] | CONFIRMED | Owning player index (0..7, -1 neutral). |
| CombatManager | 0x54BC | stackCount | int32_t[2] | CONFIRMED | Initialized stack count per side. |
| CombatManager | 0x54C4 | army | Army*[2] | CONFIRMED | Pointers to attacker/defender Army structs. |
| CombatManager | 0x132A8 | summonedElementalType | int32_t[2] | CONFIRMED | Summoned elemental creature ID per side. |
| CombatManager | 0x132B0 | sideRetreated | uint8_t[2] | CONFIRMED | Per-side retreat flag. |
| CombatManager | 0x132B2 | sideSurrendered | uint8_t[2] | CONFIRMED | Per-side surrender flag. |
| CombatManager | 0x132B4 | isLocalTurn | int32_t | INFERRED | Non-zero when local player controls current turn. |
| CombatManager | 0x132B8 | activeSide | int32_t | CONFIRMED | Side index of active stack. |
| CombatManager | 0x132BC | activeStackIndex | int32_t | CONFIRMED | Stack index within activeSide. |
| CombatManager | 0x132C0 | currentTurnSide | int32_t | CONFIRMED | Current acting side index. |
| CombatManager | 0x132C8 | activeStack | CombatStack* | CONFIRMED | Pointer to currently active/highlighted CombatStack. |
| CombatManager | 0x132E8 | activeSpellAnimDef | void* | INFERRED | Active spell animation DefGroup pointer. |
| CombatManager | 0x132F4 | siegeLevel | int32_t | CONFIRMED | 0 field, 1 fort, 2 citadel, 3 castle. |
| CombatManager | 0x132FC | combatDlg | void* | CONFIRMED | Main CombatDialog pointer (log bar target via 0x00472E90). |
| CombatManager | 0x13468 | hexNeighbors | int16_t[187][6] | CONFIRMED | 6-direction neighbor hex indices. |
| CombatManager | 0x13D4C | necromancyCount | int32_t | CONFIRMED | Post-battle raised Necromancy count. |
| CombatManager | 0x13D50 | necromancyCreatureId | int32_t | CONFIRMED | Creature type ID raised by Necromancy. |
| CombatManager | 0x13D58 | obstacles | StdVector | CONFIRMED | Obstacle vector (stride 0x18). |
| CombatManager | 0x13D78 | arrowTowers | ArrowTowerInfo[3] | INFERRED | Siege arrow tower descriptors. |
| CombatManager | 0x13DE8 | savedDefenderStats | int32_t[4] | INFERRED | Saved defender primary stats. |
| CombatManager | 0x13F60 | wallSectionHp | int32_t[18] | CONFIRMED | Siege wall section integrity/HP states. |
| CombatManager | 0x13FA8 | wallSectionMaxHp | int32_t[18] | INFERRED | Siege wall section max/damage flags. |
| CombatManager | 0x14000 | stackDirtyFlags | uint8_t[2][20] | INFERRED | Per-stack display dirty flags. |
| CombatStack | 0x34 | creatureType | int32_t | CONFIRMED | Creature type ID. |
| CombatStack | 0x38 | hex | int32_t | CONFIRMED | Primary hex index. |
| CombatStack | 0x3C | animAction | int32_t | CONFIRMED | Current DEF animation group. |
| CombatStack | 0x4C | countCurrent | int32_t | CONFIRMED | Current living count. |
| CombatStack | 0x54 | countPermanent | int32_t | CONFIRMED | Permanent/resurrected count baseline. |
| CombatStack | 0x58 | healthLost | int32_t | CONFIRMED | HP lost on top creature. |
| CombatStack | 0x60 | countInitial | int32_t | CONFIRMED | Initial stack count at battle start. |
| CombatStack | 0x84 | flags | uint32_t | CONFIRMED | Bitflags (bit 22 clone/summon, bit 27 defend). |
| CombatStack | 0xEC | pendingOnHitSpellId | int32_t | INFERRED | Spell ID queued after hit. |
| CombatStack | 0xF8 | stackIndex | int32_t | CONFIRMED | Index within side array. |
| CombatStack | 0x288 | activeSpellHypnotizeTurns | int32_t | CONFIRMED | Remaining Hypnotize duration turns. |
| CombatStack | 0x4A4 | field_4A4 | float | OPEN | CONFLICT: spriteScale vs agingHealthMultiplier. |
| CombatStack | 0x538 | aiBestTargetHex | int32_t | INFERRED | AI cached target hex. |

**尺寸核算提醒：** CombatManager +0x1C4 的 CombatHex[187] 按 stride 0x70 计算应为 187×112 = 20,944 字节（0x51D0）。来源 JSON 的 size_bytes=13090 是把 0x70 当作十进制 70 计算，不能直接用于结构体大小。

CombatStack 与 SDK 名称 BattleStack 的对象基址关系仍需统一；同偏移字段只是映射线索，必须回到具体对象指针和读写指令。
