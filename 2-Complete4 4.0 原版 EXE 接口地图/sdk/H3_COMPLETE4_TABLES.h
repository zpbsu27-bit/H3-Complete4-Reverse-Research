#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0 (Heroes3.exe, PE32/x86)
 * Verified Static Data Table Structs (CONFIRMED Disassembly + .data/.TXT Loader Grounded)
 *
 * Evidence Sources (Heroes3.exe, ImageBase = 0x00400000):
 *   - H3CreatureInfo   (0x74 B): .data @ 0x006703B8, loader 0x0047B290 / 0x0047B480 (CRTRAITS.TXT)
 *   - H3SpellInfo      (0x88 B): .data @ 0x00685450, loader 0x0059E090 / 0x0059E150 (SPTRAITS.TXT)
 *   - H3ArtifactInfo   (0x20 B): .bss  @ 0x006939F8, loader 0x0044CD50 (ARTRAITS.TXT)
 *   - H3ComboArtInfo   (0x18 B): .bss  @ 0x006938D8, loader 0x0044D039..0x0044D0C6
 *   - H3HeroInfo       (0x5C B): .data @ 0x00679DD0, loader 0x004E67A0 (HOTRAITS.TXT)
 *   - H3HeroClassInfo  (0x40 B): .data @ 0x0067D868 (ptr @ 0x0067DCEC), loader 0x004E6920 (HCTRAITS.TXT)
 *   - H3HeroSpecialty  (0x28 B): .data @ 0x00678420, loader 0x004D71A0 (HEROSPEC.TXT)
 *   - H3SecSkillInfo   (0x10 B): .bss  @ 0x00698CF0, loader 0x004E6B10 (SSTRAITS.TXT)
 *
 * Target ABI: Win32 x86 (32-bit pointers). Define H3_USE_PTR32 when compiling on x86_64
 * to verify exact x86 byte offsets via static_assert.
 */

#include <stdint.h>
#include <stddef.h>

#ifdef H3_USE_PTR32
typedef uint32_t h3_cstr_t;
#else
typedef const char* h3_cstr_t;
#endif

#pragma pack(push, 1)

/* =========================================================================
 * 1. H3CreatureInfo (size = 0x74 / 116 bytes, count = 145)
 *    Global pointer: *(H3CreatureInfo**)0x006747B0 -> 0x006703B8
 * ========================================================================= */
typedef struct H3CreatureInfo {
    int32_t   town;            /* +0x00: faction ID (0..8, -1=neutral) */
    int32_t   level;           /* +0x04: tier 0..6 */
    h3_cstr_t sound_name;      /* +0x08: sound prefix e.g. "pike" */
    h3_cstr_t def_name;        /* +0x0C: combat sprite e.g. "cpkman.def" */
    uint32_t  flags;           /* +0x10: creature ability bitmask */
    h3_cstr_t name_singular;   /* +0x14: CRTRAITS col 0 */
    h3_cstr_t name_plural;     /* +0x18: CRTRAITS col 1 */
    h3_cstr_t description;     /* +0x1C: CRTRAITS col 23 */
    int32_t   cost[7];         /* +0x20: Wood, Mercury, Ore, Sulfur, Crystal, Gems, Gold */
    int32_t   fight_value;     /* +0x3C: CRTRAITS col 9 */
    int32_t   ai_value;        /* +0x40: CRTRAITS col 10 */
    int32_t   growth;          /* +0x44: weekly base growth (col 11) */
    int16_t   horde_growth;    /* +0x48: horde building bonus (col 12, WORD write @ 0x0047B668) */
    uint8_t   pad_4A[2];       /* +0x4A: alignment padding */
    int32_t   hit_points;      /* +0x4C: base HP (col 13) */
    int32_t   speed;           /* +0x50: combat speed (col 14) */
    int32_t   attack;          /* +0x54: attack skill (col 15) */
    int32_t   defense;         /* +0x58: defense skill (col 16) */
    int32_t   damage_low;      /* +0x5C: min damage (col 17) */
    int32_t   damage_high;     /* +0x60: max damage (col 18) */
    int32_t   shots;           /* +0x64: ranged ammo (col 19) */
    int32_t   spells;          /* +0x68: cast count (col 20) */
    int32_t   adv_low;         /* +0x6C: wandering stack min (col 21) */
    int32_t   adv_high;        /* +0x70: wandering stack max (col 22) */
} H3CreatureInfo;

/* =========================================================================
 * 2. H3SpellInfo (size = 0x88 / 136 bytes, count = 81 = 70 spells + 11 abilities)
 *    Global pointer: *(H3SpellInfo**)0x00687F58 -> 0x00685450
 * ========================================================================= */
typedef struct H3SpellInfo {
    int32_t   type;            /* +0x00: -1=hostile, 0=neutral/adv, 1=friendly */
    h3_cstr_t sound_name;      /* +0x04: e.g. "SummBoat.wav", "MagicBlt.wav" */
    int32_t   anim_index;      /* +0x08: combat spell animation ID (-1 if none) */
    uint32_t  flags;           /* +0x0C: spell behavior bitflags */
    h3_cstr_t name;            /* +0x10: SPTRAITS col 0 */
    h3_cstr_t short_name;      /* +0x14: SPTRAITS col 1 */
    int32_t   level;           /* +0x18: spell level 1..5 (col 2) */
    uint32_t  school_bits;     /* +0x1C: 0x1=Air, 0x2=Fire, 0x4=Water, 0x8=Earth */
    int32_t   mana_cost[4];    /* +0x20: mana cost [None, Basic, Adv, Expert] */
    int32_t   sp_effect;       /* +0x30: spell power multiplier (col 11) */
    int32_t   base_value[4];   /* +0x34: base effect [None, Basic, Adv, Expert] */
    int32_t   town_chance[9];  /* +0x44: mage guild appearance chance per faction */
    int32_t   ai_value[4];     /* +0x68: AI valuation [None, Basic, Adv, Expert] */
    h3_cstr_t description[4];  /* +0x78: descriptions [None, Basic, Adv, Expert] */
} H3SpellInfo;

/* =========================================================================
 * 3. H3ArtifactInfo (size = 0x20 / 32 bytes, count = 144)
 *    Global pointer: *(H3ArtifactInfo**)0x00660B68 -> 0x006939F8 (BSS)
 * ========================================================================= */
typedef struct H3ArtifactInfo {
    h3_cstr_t name;            /* +0x00: ARTRAITS col 0 */
    int32_t   cost;            /* +0x04: gold value (combo = sum of parts) */
    int32_t   position;        /* +0x08: equipment slot ID */
    uint32_t  rank;            /* +0x0C: 0x01=Special,0x02=Treasure,0x04=Minor,0x08=Major,0x10=Relic */
    h3_cstr_t description;     /* +0x10: ARTRAITS col 22 */
    int32_t   combo_id;        /* +0x14: combo index (0..11) if this is a combo artifact, else -1 */
    int32_t   part_of_combo;   /* +0x18: combo index (0..11) if component of a combo, else -1 */
    uint8_t   disabled;        /* +0x1C: 1 if disabled/special */
    uint8_t   new_spell;       /* +0x1D: 1 if grants spell(s) */
    uint8_t   pad_1E[2];       /* +0x1E: tail padding */
} H3ArtifactInfo;

/* =========================================================================
 * 4. H3ComboArtInfo (size = 0x18 / 24 bytes, count = 12)
 *    Global pointer: *(H3ComboArtInfo**)0x00660B6C -> 0x006938D8 (BSS)
 * ========================================================================= */
typedef struct H3ComboArtInfo {
    int32_t   artifact_id;     /* +0x00: resulting combo artifact ID */
    uint32_t  parts_bitset[5]; /* +0x04: 160-bit mask of component artifact IDs (0..143) */
} H3ComboArtInfo;

/* =========================================================================
 * 5. H3HeroInfo (size = 0x5C / 92 bytes, count = 156)
 *    Global pointer: *(H3HeroInfo**)0x0067DCE8 -> 0x00679DD0
 * ========================================================================= */
typedef struct H3HeroInfo {
    int32_t   is_female;           /* +0x00: 0=male, 1=female */
    int32_t   race;                /* +0x04: race ID */
    int32_t   hero_class;          /* +0x08: class ID (0..17) */
    int32_t   sec_skill_1;         /* +0x0C: starting secondary skill 1 ID */
    int32_t   sec_skill_1_level;   /* +0x10: starting level (1..3) */
    int32_t   sec_skill_2;         /* +0x14: starting secondary skill 2 ID (-1=none) */
    int32_t   sec_skill_2_level;   /* +0x18: starting level */
    int32_t   has_spellbook;       /* +0x1C: 0/1 */
    int32_t   starting_spell;      /* +0x20: spell ID or -1 */
    int32_t   army_type[3];        /* +0x24: 3 starting creature type IDs */
    h3_cstr_t portrait_small;      /* +0x30: e.g. "HPS000Kn.PCX" */
    h3_cstr_t portrait_large;      /* +0x34: e.g. "HPL000Kn.PCX" */
    uint8_t   roe_available;       /* +0x38: RoE availability flag */
    uint8_t   ab_sod_available;    /* +0x39: AB/SoD availability flag */
    uint8_t   pad_3A[2];           /* +0x3A: alignment padding */
    int32_t   campaign_hero;       /* +0x3C: campaign-only flag */
    h3_cstr_t name;                /* +0x40: HOTRAITS col 0 */
    int32_t   army_min_0;          /* +0x44: stack 0 min */
    int32_t   army_max_0;          /* +0x48: stack 0 max */
    int32_t   army_min_1;          /* +0x4C: stack 1 min */
    int32_t   army_max_1;          /* +0x50: stack 1 max */
    int32_t   army_min_2;          /* +0x54: stack 2 min */
    int32_t   army_max_2;          /* +0x58: stack 2 max */
} H3HeroInfo;

/* =========================================================================
 * 6. H3HeroClassInfo (size = 0x40 / 64 bytes, count = 18)
 *    Global pointer: *(H3HeroClassInfo**)0x0067DCEC -> 0x0067D868 .. 0x0067DCE8 (non-overlapping)
 * ========================================================================= */
typedef struct H3HeroClassInfo {
    h3_cstr_t name;                    /* +0x00: HCTRAITS col 0 */
    float     aggression;              /* +0x04: AI aggression float */
    uint8_t   primary_start[4];        /* +0x08: starting [Atk, Def, SP, Knw] */
    uint8_t   primary_chance_2_9[4];   /* +0x0C: level 2..9 growth weights */
    uint8_t   primary_chance_10p[4];   /* +0x10: level 10+ growth weights */
    uint8_t   sec_skill_chance[28];    /* +0x14: 28 secondary skill weights */
    uint8_t   town_chance[9];          /* +0x30: 9 faction tavern appearance weights */
    uint8_t   pad_39[7];               /* +0x39: tail padding to 0x40 */
} H3HeroClassInfo;

/* =========================================================================
 * 7. H3HeroSpecialty (size = 0x28 / 40 bytes, count = 156)
 *    Global pointer: *(H3HeroSpecialty**)0x00679C80 -> 0x00678420
 * ========================================================================= */
typedef struct H3HeroSpecialty {
    int32_t   type;            /* +0x00: specialty category (0..7) */
    int32_t   bonus_id;        /* +0x04: skill/creature/resource/spell ID */
    int32_t   bonus_att;       /* +0x08: creature attack bonus */
    int32_t   bonus_def;       /* +0x0C: creature defense bonus */
    int32_t   bonus_dmg;       /* +0x10: creature damage bonus */
    int32_t   upgrade_from;    /* +0x14: upgrade source creature ID */
    int32_t   upgrade_to;      /* +0x18: upgrade target creature ID */
    h3_cstr_t short_name;      /* +0x1C: HEROSPEC col 0 */
    h3_cstr_t full_name;       /* +0x20: HEROSPEC col 1 */
    h3_cstr_t description;     /* +0x24: HEROSPEC col 2 */
} H3HeroSpecialty;

/* =========================================================================
 * 8. H3SecSkillInfo (size = 0x10 / 16 bytes, count = 28)
 *    Global pointer: *(H3SecSkillInfo**)0x0067DCF0 -> 0x00698CF0 (BSS)
 * ========================================================================= */
typedef struct H3SecSkillInfo {
    h3_cstr_t name;            /* +0x00: SSTRAITS col 0 */
    h3_cstr_t desc_basic;      /* +0x04: SSTRAITS col 1 */
    h3_cstr_t desc_advanced;   /* +0x08: SSTRAITS col 2 */
    h3_cstr_t desc_expert;     /* +0x0C: SSTRAITS col 3 */
} H3SecSkillInfo;

#pragma pack(pop)

/* =========================================================================
 * Global Table Pointer Addresses (Complete 4.0)
 * ========================================================================= */
#define H3_ADDR_P_CREATURE_INFO   0x006747B0u
#define H3_ADDR_P_SPELL_INFO      0x00687F58u
#define H3_ADDR_P_ARTIFACT_INFO   0x00660B68u
#define H3_ADDR_P_COMBO_ART_INFO  0x00660B6Cu
#define H3_ADDR_P_HERO_INFO       0x0067DCE8u
#define H3_ADDR_P_HERO_CLASS_INFO 0x0067DCECu
#define H3_ADDR_HERO_CLASS_TABLE  0x0067D868u
#define H3_ADDR_P_HERO_SPECIALTY  0x00679C80u
#define H3_ADDR_P_SEC_SKILL_INFO  0x0067DCF0u
#define H3_ADDR_P_GENERAL_TEXT    0x006A5D5Cu

#if defined(__cplusplus) && (defined(_M_IX86) || defined(__i386__) || defined(H3_USE_PTR32))
static_assert(sizeof(H3CreatureInfo)  == 0x74, "H3CreatureInfo size mismatch");
static_assert(offsetof(H3CreatureInfo, name_singular) == 0x14, "H3CreatureInfo::name_singular");
static_assert(offsetof(H3CreatureInfo, cost)          == 0x20, "H3CreatureInfo::cost");
static_assert(offsetof(H3CreatureInfo, horde_growth)  == 0x48, "H3CreatureInfo::horde_growth");
static_assert(offsetof(H3CreatureInfo, hit_points)    == 0x4C, "H3CreatureInfo::hit_points");
static_assert(offsetof(H3CreatureInfo, adv_high)      == 0x70, "H3CreatureInfo::adv_high");

static_assert(sizeof(H3SpellInfo)     == 0x88, "H3SpellInfo size mismatch");
static_assert(offsetof(H3SpellInfo, name)         == 0x10, "H3SpellInfo::name");
static_assert(offsetof(H3SpellInfo, school_bits)  == 0x1C, "H3SpellInfo::school_bits");
static_assert(offsetof(H3SpellInfo, sp_effect)    == 0x30, "H3SpellInfo::sp_effect");
static_assert(offsetof(H3SpellInfo, town_chance)  == 0x44, "H3SpellInfo::town_chance");
static_assert(offsetof(H3SpellInfo, description)  == 0x78, "H3SpellInfo::description");

static_assert(sizeof(H3ArtifactInfo)  == 0x20, "H3ArtifactInfo size mismatch");
static_assert(offsetof(H3ArtifactInfo, description)   == 0x10, "H3ArtifactInfo::description");
static_assert(offsetof(H3ArtifactInfo, combo_id)      == 0x14, "H3ArtifactInfo::combo_id");
static_assert(offsetof(H3ArtifactInfo, part_of_combo) == 0x18, "H3ArtifactInfo::part_of_combo");
static_assert(offsetof(H3ArtifactInfo, disabled)      == 0x1C, "H3ArtifactInfo::disabled");

static_assert(sizeof(H3ComboArtInfo)  == 0x18, "H3ComboArtInfo size mismatch");
static_assert(sizeof(H3HeroInfo)      == 0x5C, "H3HeroInfo size mismatch");
static_assert(offsetof(H3HeroInfo, name)       == 0x40, "H3HeroInfo::name");
static_assert(offsetof(H3HeroInfo, army_max_2) == 0x58, "H3HeroInfo::army_max_2");

static_assert(sizeof(H3HeroClassInfo) == 0x40, "H3HeroClassInfo size mismatch");
static_assert(offsetof(H3HeroClassInfo, sec_skill_chance) == 0x14, "H3HeroClassInfo::sec_skill_chance");
static_assert(offsetof(H3HeroClassInfo, town_chance)      == 0x30, "H3HeroClassInfo::town_chance");

static_assert(sizeof(H3HeroSpecialty) == 0x28, "H3HeroSpecialty size mismatch");
static_assert(offsetof(H3HeroSpecialty, short_name)  == 0x1C, "H3HeroSpecialty::short_name");
static_assert(offsetof(H3HeroSpecialty, description) == 0x24, "H3HeroSpecialty::description");

static_assert(sizeof(H3SecSkillInfo)  == 0x10, "H3SecSkillInfo size mismatch");
#endif
