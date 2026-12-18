// H3_COMPLETE4_ENTITIES.h -- Verified Complete 4.0 Core Entity Structs (CONFIRMED)
// Binary: Heroes3.exe (Complete 4.0, PE32/x86, ImageBase 0x00400000)
// Evidence: raw//verified_entities.asm + raw//verified_entities_deep.asm + COMBAT_ENGINE_SPEC.md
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

// 1. Army (size 0x38 = 56 bytes) -- Verified from 0x0044AA00 (2 x 0x1C byte stream writes)
struct Army {
    int32_t type[7];            // +0x00..+0x1B (creature IDs, -1 = empty)
    int32_t count[7];           // +0x1C..+0x37 (creature counts)
};
static_assert(sizeof(Army) == 0x38, "Army size mismatch");

// 2. Player (size 0x168 = 360 bytes; GameState + 0x20AD0, 8 players)
//    Verified from 0x004CE570, 0x004BADA0, 0x004BAA10, 0x004BA4D0, 0x004E3620, 0x005BE33E
struct Player {
    int8_t owner_id;            // +0x00
    int8_t num_heroes;          // +0x01 (0x004BAA56)
    uint8_t pad_02[0x02];       // +0x02..+0x03
    int32_t selected_hero_id;   // +0x04 (0x004BAA4B, -1 = none)
    int32_t hero_ids[8];        // +0x08..+0x27 (0x004BAA60)
    uint8_t pad_28[0x0C];       // +0x28..+0x33
    int32_t ai_personality;     // +0x34 (0x004E4B9A -> GameState+0x20B04)
    uint8_t pad_38[0x06];       // +0x38..+0x3D
    int8_t num_towns;           // +0x3E (0x004BAA1D, 0x005C353D)
    int8_t selected_town_id;    // +0x3F (0x005BE33E, -1 = none)
    int8_t town_ids[48];        // +0x40..+0x6F (0x004BAA27)
    uint8_t pad_70[0x20];       // +0x70..+0x8F
    H3_PTR32 vec_90[3];            // +0x90..+0x9B (vector triplet freed in 0x004CE570)
    int32_t resources[7];       // +0x9C..+0xB7 (Wood..Gold; 0x004E3625 -> GameState+0x20B6C, 0x004BA4D6)
    int32_t f_B8;               // +0xB8 (0x004BA51E)
    int32_t f_BC;               // +0xBC (0x004BA543)
    int32_t f_C0;               // +0xC0 (0x004BA56A)
    uint8_t pad_C4[0x08];       // +0xC4..+0xCB
    char name[21];              // +0xCC..+0xE0 (0x004BADB0, 0x00406C62)
    uint8_t pad_E1;             // +0xE1
    uint8_t is_human;           // +0xE2 (0x004BADA0, 0x004CE9CF)
    uint8_t pad_E3[0x85];       // +0xE3..+0x167
};
static_assert(sizeof(Player) == 0x168, "Player size mismatch");

// 3. Town (size 0x168 = 360 bytes; GameState::towns vector at GameState + 0x21610, first = +0x21614)
//    Verified from 0x005BE040..0x005BE407, 0x005C11A2, 0x005C3518, 0x005C7286
struct Town {
    int8_t id;                  // +0x00 (0x005BE363, 0x005C3518)
    int8_t owner;               // +0x01 (0x005BE37D, 0x005BE3C5)
    uint8_t pad_02[0x02];       // +0x02..+0x03
    int8_t faction;             // +0x04 (0x005C11A2)
    uint8_t x;                  // +0x05 (0x005BE3F6)
    uint8_t y;                  // +0x06 (0x005BE402)
    uint8_t z;                  // +0x07
    uint8_t pad_08[0x04];       // +0x08..+0x0B
    int32_t garrison_hero_id;   // +0x0C (0x005BE398, -1 = none)
    int32_t visiting_hero_id;   // +0x10 (0x005BE3C9, 0x005C7286, -1 = none)
    uint8_t pad_14[0xC0];       // +0x14..+0xD3
    uint32_t spell_mask[3];     // +0xD4..+0xDF (bitmask checked in 0x005BE118..0x005BE13A)
    uint8_t pad_E0[0x78];       // +0xE0..+0x157
    uint32_t built_mask[2];     // +0x158..+0x15F (64-bit built structures mask, 0x005BE0CD)
    uint8_t pad_160[0x08];      // +0x160..+0x167
};
static_assert(sizeof(Town) == 0x168, "Town size mismatch");

// 4. ArtifactSlot (size 0x08 = 8 bytes)
struct ArtifactSlot {
    int32_t id;                 // +0x00 (-1 = empty)
    int32_t subtype;            // +0x04 (spell scroll ID / metadata)
};
static_assert(sizeof(ArtifactSlot) == 0x08, "ArtifactSlot size mismatch");

// 5. Hero (size 0x492 = 1170 bytes; GameState + 0x21620, 156 heroes)
//    Verified from 0x0045FC90, 0x004D8B40, 0x004D91F0, 0x004D95D0, 0x004E4BB2, 0x004E5CE0, 0x004E5FF0
struct Hero {
    int16_t x;                  // +0x000 (0x004D8B53, 0x004E5CE6)
    int16_t y;                  // +0x002 (0x004D8B65, 0x004E5D05)
    int16_t z;                  // +0x004 (0x004D8B78, 0x004E5CFE)
    uint8_t pad_006[0x12];      // +0x006..+0x017
    int16_t spell_points;       // +0x018 (COMBAT_ENGINE_SPEC.md)
    int32_t id;                 // +0x01A (0x004D8B84, 0x004E5FF6; indexes 0x00679C80 stride 0x28)
    int32_t proto_id;           // +0x01E (0x004D8B41)
    int8_t owner;               // +0x022 (0x004D8B7E, 0x004E4B58, 0x004E3640)
    char name[13];              // +0x023..+0x02F (0x004D8BD3 strncpy 13B, null at +0x02F)
    int32_t hero_class;         // +0x030 (0x004D8B9C)
    uint8_t portrait_id;        // +0x034 (0x004D8BEE)
    uint8_t pad_035[0x0F];      // +0x035..+0x043
    uint8_t patrol_x;           // +0x044 (0x004D8BB7, 0xFF = none)
    uint8_t patrol_y;           // +0x045 (0x004D8BBA, 0xFF = none)
    int8_t patrol_radius;       // +0x046 (0x004D8BA5, <0 = disabled)
    uint8_t pad_047[0x0E];      // +0x047..+0x054
    int16_t level;              // +0x055 (0x004E608D)
    uint8_t pad_057[0x3A];      // +0x057..+0x090
    Army army;                  // +0x091..+0x0C8 (0x38 B, 0x004E4BB2)
    uint8_t sec_skill[28];      // +0x0C9..+0x0E4 (0x1C B, 0x004D8C18; +0xD0 = Wisdom)
    uint8_t sec_skill_order[28];// +0x0E5..+0x100 (0x1C B, 0x004D8C27)
    int32_t num_sec_skills;     // +0x101 (0x004D8C34)
    uint32_t flags;             // +0x105 (0x004E5D21, 0x004E36CB)
    uint8_t pad_109[0x24];      // +0x109..+0x12C
    ArtifactSlot body_art[19];  // +0x12D..+0x1C4 (0x13 x 8 B = 0x98; slot 17 @ +0x1B5 = Spellbook)
    uint8_t pad_1C5[0x219];     // +0x1C5..+0x3DD
    H3_PTR32 bio_ptr;              // +0x3DE (refcounted H3String buffer, byte[ptr-1], freed in 0x0045FC90)
    uint32_t bio_len;           // +0x3E2
    uint32_t bio_cap;           // +0x3E6
    uint8_t spells_learned[70]; // +0x3EA..+0x42F (0x46 B, copied to +0x430 in 0x004D95DB)
    uint8_t spells_avail[70];   // +0x430..+0x475 (0x46 B, scroll spells ORed in 0x004D961D)
    int8_t primary_skills[4];   // +0x476..+0x479 (Atk, Def, Power, Know; 0x004D8BFD..0x004D8C0F)
    uint8_t pad_47A[0x18];      // +0x47A..+0x491
};
static_assert(sizeof(Hero) == 0x492, "Hero size mismatch");

#pragma pack(pop)

} // namespace H3C4
