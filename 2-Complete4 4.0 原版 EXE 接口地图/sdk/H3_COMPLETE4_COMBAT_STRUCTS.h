// H3_COMPLETE4_COMBAT_STRUCTS.h -- Verified Complete 4.0 Combat Structs (CONFIRMED)
// Binary: Heroes3.exe (Complete 4.0, PE32/x86, ImageBase 0x00400000)
// Evidence: COMBAT_ENGINE_SPEC.md (raw//combat.asm) + MANAGERS_AUDIO_L4_SPEC.md (0x004F3940)
// NOTE: Only explicitly named fields are statically verified; pad bytes preserve exact object size.
#pragma once

#ifndef H3_PTR32
#ifdef H3_USE_PTR32
#define H3_PTR32 uint32_t
#else
#define H3_PTR32 void*
#endif
#endif

#include <stdint.h>
#include <stddef.h>

namespace H3C4 {
#pragma pack(push, 1)

// 1. BattleHex (size 0x70 = 112 bytes; CombatManager + 0x1C4, 187 hexes = 0x51D0 bytes)
struct BattleHex {
    uint8_t data[0x70];         // +0x00..+0x6F (stride 0x70 verified via CombatManager hex array)
};
static_assert(sizeof(BattleHex) == 0x70, "BattleHex size mismatch");

// 2. BattleStack (size 0x548 = 1352 bytes; CombatManager + 0x54CC, 2x21 = 42 stacks = 0xDDD0 bytes)
//    All named fields verified from raw//combat.asm (0x00441610..0x00477470)
struct BattleStack {
    uint8_t acted_flag;         // +0x000 (0x00441A87)
    uint8_t pad_001;            // +0x001
    uint8_t anim_action_id;     // +0x002 (11..19, 0x00441AE8..0x00441B6C)
    uint8_t pad_003[0x31];      // +0x003..+0x033
    int32_t creature_id;        // +0x034 (-1 = empty, 0x00441663, 0x00443340, 0x00464294)
    int32_t hex_pos;            // +0x038 (0..186, 0x0044164B, 0x00442613)
    uint8_t pad_03C[0x08];      // +0x03C..+0x043
    int32_t orientation;        // +0x044 (0x00442610)
    uint8_t pad_048[0x04];      // +0x048..+0x04B
    int32_t count_current;      // +0x04C (0x004419DF, 0x004642A4, 0x00477500)
    uint8_t pad_050[0x04];      // +0x050..+0x053
    int32_t count_temp_deduct;  // +0x054 (0x00477506)
    int32_t hp_lost;            // +0x058 (0x004419DC)
    int32_t army_slot;          // +0x05C (0..6, 0x00464281)
    uint8_t pad_060[0x10];      // +0x060..+0x06F
    int32_t luck_triggered;     // +0x070 (0x004417EF, 0x00441840, 0x00443383)
    uint8_t pad_074[0x04];      // +0x074..+0x077
    int32_t spell_bonus_arg;    // +0x078 (0x004424E6, 0x0044376D)
    uint8_t pad_07C[0x08];      // +0x07C..+0x083
    uint32_t flags;             // +0x084 (bit0=wide, bit3=breath, bit6/21/22/23=no-writeback, bit19=ranged)
    uint8_t pad_088[0x38];      // +0x088..+0x0BF
    int32_t max_hp;             // +0x0C0 (0x004419D6)
    uint8_t pad_0C4[0x04];      // +0x0C4..+0x0C7
    int32_t base_attack;        // +0x0C8 (0x0044241D)
    int32_t base_defense;       // +0x0CC (0x004425B2)
    uint8_t pad_0D0[0x18];      // +0x0D0..+0x0E7
    uint8_t hit_this_action;    // +0x0E8 (0x00441A2E)
    uint8_t pad_0E9[0x07];      // +0x0E9..+0x0EF
    uint8_t target_locked;      // +0x0F0 (0x00441714)
    uint8_t pad_0F1[0x03];      // +0x0F1..+0x0F3
    int32_t side;               // +0x0F4 (0 or 1, 0x0044178F, 0x004424AC)
    int32_t index;              // +0x0F8 (0..20, 0x00441795)
    uint8_t pad_0FC[0x68];      // +0x0FC..+0x163
    H3_PTR32 def_anim;             // +0x164 (0x00441ACE)
    uint8_t pad_168[0xD4];      // +0x168..+0x23B
    int32_t hero_spec_flag;     // +0x23C (0x00443760)
    uint8_t pad_240[0x04];      // +0x240..+0x243
    int32_t spell_atk_melee_on; // +0x244 (0x0044243A)
    int32_t spell_atk_range_on; // +0x248 (0x00442428)
    uint8_t pad_24C[0x28];      // +0x24C..+0x273
    int32_t slayer_active;      // +0x274 (0x0044244F)
    int32_t frenzy_active;      // +0x278 (0x00442501, 0x0044259D)
    uint8_t pad_27C[0x08];      // +0x27C..+0x283
    int32_t attack_dir_state;   // +0x284 (0x0044163F)
    int32_t hypnotize_active;   // +0x288 (0x004424A6, 0x004436F0)
    uint8_t pad_28C[0x1D8];     // +0x28C..+0x463
    int32_t spell_atk_melee_v;  // +0x464 (0x0044243A)
    int32_t spell_atk_range_v;  // +0x468 (0x00442428)
    uint8_t pad_46C[0x20];      // +0x46C..+0x48B
    int32_t slayer_level;       // +0x48C (0/2/3, 0x00442479)
    int32_t attack_penalty;     // +0x490 (0x004419FD)
    uint8_t pad_494[0x04];      // +0x494..+0x497
    float frenzy_coeff;         // +0x498 (0x00442525)
    float status_float_49C;     // +0x49C (0x00441C8F)
    uint8_t pad_4A0[0x20];      // +0x4A0..+0x4BF
    uint8_t special_death_flag; // +0x4C0 (0x00441C85)
    uint8_t pad_4C1[0x2B];      // +0x4C1..+0x4EB
    int32_t luck_value;         // +0x4EC (cap 3, 0x0044180A)
    uint8_t pad_4F0[0x58];      // +0x4F0..+0x547
};
static_assert(sizeof(BattleStack) == 0x548, "BattleStack size mismatch");
#pragma pack(pop)

} // namespace H3C4
