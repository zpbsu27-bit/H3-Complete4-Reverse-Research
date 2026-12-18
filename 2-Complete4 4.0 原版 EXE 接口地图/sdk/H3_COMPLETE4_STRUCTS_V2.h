// H3_COMPLETE4_STRUCTS_V2.h -- Verified Complete 4.0 Core Singletons & Struct Offsets (CONFIRMED-CONFIRMED)
// Binary: Heroes3.exe (Complete 4.0, PE32/x86, ImageBase 0x00400000)
// Evidence: 0x004EDB40 allocations/ctors + 0x004F3690 shutdown chain destructors + live objdump vtable slots.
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

// Base class initialized by 0x0044D530 across multiple managers
struct ManagerBase {
    H3_PTR32 vtable;          // +0x00
    uint8_t pad_04[0x34];   // +0x04..+0x37 (common base header; +0x34 active flag)
};
static_assert(sizeof(ManagerBase) == 0x38, "ManagerBase size mismatch");

// 1. 0x00699500 (size 0x10, ctor 0x004B0900, register 0x004B0910, shutdown 0x004B0990)
//    Executive / ManagerList linked-list container
struct ExecutiveManager {
    H3_PTR32 head;             // +0x00 (singly-linked node head; next = *(H3_PTR32)(node + 4))
    H3_PTR32 tail;             // +0x04
    uint32_t f_08;          // +0x08 (zero-init)
    uint32_t f_0C;          // +0x0C (zero-init)
};
static_assert(sizeof(ExecutiveManager) == 0x10, "ExecutiveManager size mismatch");

// 2. 0x006994E0 (size 0x960, ctor 0x004EC460, vtable 0x0063FE10 [3 slots]) -- inputManager
struct InputEventQueue {
    H3_PTR32 vtable;          // +0x00 -> 0x0063FE10 (slot0=0x004EC4D0, slot1=0x004EC540, slot2=0x004EC560)
    uint8_t pad_04[0x30];   // +0x04..+0x33
    uint32_t active_flag;   // +0x34
    uint8_t ring[0x800];    // +0x38..+0x837 (64 slots x 0x20 bytes)
    uint32_t read_idx;      // +0x838
    uint32_t write_idx;     // +0x83C
    uint8_t pad_840[0x120]; // +0x840..+0x95F
};
static_assert(sizeof(InputEventQueue) == 0x960, "InputEventQueue size mismatch");

// 3. 0x00699260 (size 0x90, ctor 0x0050CB50, dtor 0x0050CBC0, vtable 0x00640028 [4 slots]) -- TRUE mouseManager
struct MouseManager {
    H3_PTR32 vtable;          // +0x00 -> 0x00640028 (slot0=0x0050CBF0, slot3=0x0050CBC0 scalar deleting dtor)
    uint8_t pad_04[0x10];   // +0x04..+0x13
    char name[0x20];        // +0x14..+0x33 ("mouseManager")
    uint32_t active_flag;   // +0x34 (0)
    uint8_t pad_38[0x14];   // +0x38..+0x4B
    int32_t f_4C;           // +0x4C (-1)
    uint8_t pad_50[0x24];   // +0x50..+0x73
    uint32_t f_74;          // +0x74 (0)
    uint8_t cs_78[0x18];    // +0x78..+0x8F (CRITICAL_SECTION)
};
static_assert(sizeof(MouseManager) == 0x90, "MouseManager size mismatch");

// 4. 0x00699280 (size 0x60, ctor 0x00602170, vtable 0x00643D4C [3 slots]) -- HeroWindowManager
struct HeroWindowManager {
    H3_PTR32 vtable;          // +0x00 -> 0x00643D4C (slot0=0x006021B0, slot1=0x006022D0, slot2=0x00602320)
    uint8_t pad_04[0x30];   // +0x04..+0x33
    uint32_t active_flag;   // +0x34 (0)
    int32_t f_38;           // +0x38 (-1)
    int32_t f_3C;           // +0x3C (-1)
    H3_PTR32 screen_bitmap16;  // +0x40 (Bitmap16*, allocated 0x38 bytes in 0x006021B0, 800x600)
    uint8_t pad_44[0x08];   // +0x44..+0x4B
    H3_PTR32 f_4C;             // +0x4C (deleted in 0x006022D0)
    H3_PTR32 head_window;      // +0x50 (bottom-most Z; verified via 0x006023B0 / 0x006024A0)
    H3_PTR32 tail_window;      // +0x54 (top-most Z; next = [dlg+0x08], prev = [dlg+0x0C])
    H3_PTR32 active_window;    // +0x58 (currently active dialog)
    H3_PTR32 prev_active_window; // +0x5C (previously active dialog)
};
static_assert(sizeof(HeroWindowManager) == 0x60, "HeroWindowManager size mismatch");
static_assert(offsetof(HeroWindowManager, head_window)        == 0x50, "HeroWindowManager::head_window");
static_assert(offsetof(HeroWindowManager, tail_window)        == 0x54, "HeroWindowManager::tail_window");
static_assert(offsetof(HeroWindowManager, active_window)      == 0x58, "HeroWindowManager::active_window");
static_assert(offsetof(HeroWindowManager, prev_active_window) == 0x5C, "HeroWindowManager::prev_active_window");

// 5. 0x006993C4 (size 0xD8, ctor 0x00599760, vtable 0x0063FE54 [3 slots]) -- SoundManager
struct SoundManager {
    H3_PTR32 vtable;          // +0x00 -> 0x0063FE54 (slot0=0x005997D0 InitAudio, slot1=0x00599A90 Shutdown, slot2=0x004EC560)
    uint8_t pad_04[0x30];   // +0x04..+0x33
    uint32_t active_flag;   // +0x34 (0)
    uint8_t pad_38[0x04];   // +0x38..+0x3B
    uint32_t dig_driver;    // +0x3C (Miles HDIGDRIVER)
    uint32_t f_40[16];      // +0x40..+0x7F (zero-init)
    uint8_t pad_80[0x04];   // +0x80..+0x83
    uint32_t f_84;          // +0x84 (0)
    uint32_t f_88;          // +0x88 (0)
    uint8_t stream_enabled; // +0x8C (checked by SoundManager::ServiceAudio 0x0059A7D0)
    uint8_t pad_8D[0x03];   // +0x8D..+0x8F
    uint8_t cs_90[0x18];    // +0x90..+0xA7 (CRITICAL_SECTION: audio serve lock)
    uint8_t cs_A8[0x18];    // +0xA8..+0xBF (CRITICAL_SECTION)
    uint8_t cs_C0[0x18];    // +0xC0..+0xD7 (CRITICAL_SECTION)
};
static_assert(sizeof(SoundManager) == 0xD8, "SoundManager size mismatch");

// 6. 0x006993CC (size 0x8D4, ctor 0x004E9070, dtor 0x004E9090, vtable 0x0063EB8C [3 slots]) -- HiScoreManager
//    CORRECTED from legacy "MouseManager" mislabel; slot0 (0x004E90A0) reads 0x898 bytes from .\DATA\HiScore.dat
struct HiScoreManager {
    H3_PTR32 vtable;          // +0x00 -> 0x0063EB8C (slot0=0x004E90A0, slot1=0x005BC690, slot2=0x004EC560)
    uint8_t pad_04[0x34];   // +0x04..+0x37
    uint8_t hiscore_dat[0x898]; // +0x38..+0x8CF (HiScore.dat payload, read by 0x004E90A0)
    uint32_t active_flag;   // +0x8D0 (init 1)
};
static_assert(sizeof(HiScoreManager) == 0x8D4, "HiScoreManager size mismatch");

// 7. 0x006994E8 (size 0x4E7D0, ctor 0x004CDF20, dtor 0x004CE5B0) -- GameState (Complete 4.0)
struct GameState {
    uint8_t pad_00[0x94];               // +0x00000..+0x00093
    uint8_t obj_94[0x10];               // +0x00094..+0x000A3 (dtor 0x004CF0B0)
    uint8_t map_hero_info[0x9C * 0x334];// +0x000A4..+0x1F453 (156 x 0x334 = 0x1F3B0, dtor 0x004CE520)
    uint8_t pad_1F454[0x04];            // +0x1F454..+0x1F457
    uint8_t obj_1F458[0x228];           // +0x1F458..+0x1F67F (dtor 0x0045F110)
    uint8_t obj_1F680[0x1EC];           // +0x1F680..+0x1F86B (dtor 0x0046A650)
    uint8_t obj_1F86C[0x304];           // +0x1F86C..+0x1FB6F (dtor 0x0045AD00)
    uint8_t obj_1FB70[0x0F60];          // +0x1FB70..+0x20ACF (dtor 0x004FD1E0)
    uint8_t players[8 * 0x168];         // +0x20AD0..+0x2160F (Player[8], stride 0x168 = 0x0B40, dtor 0x004CE570)
    uint8_t obj_21610[0x10];            // +0x21610..+0x2161F (dtor 0x004CF3D0)
    uint8_t heroes[156 * 0x492];        // +0x21620..+0x4DF17 (Hero[156], stride 0x492 = 0x2C8F8, dtor 0x0045FC90)
    uint8_t pad_4DF18[0x460];           // +0x4DF18..+0x4E377 (remaining bytes before obj_4E378)
    uint8_t pad_4E378[0x448];           // +0x4E378..+0x4E7BF (vectors & 8x0x10 arrays; see MANAGERS_AUDIO_L4_SPEC.md)
    H3_PTR32 vec_4E7C0[3];                 // +0x4E7C0..+0x4E7CB (vector triplet)
    uint32_t pad_4E7CC;                 // +0x4E7CC..+0x4E7CF
};
static_assert(sizeof(GameState) == 0x4E7D0, "GameState size mismatch");

// 8. 0x00699268 (size 0x3B8, ctor 0x00406DF0, dtor 0x004F39F0, vtable 0x0063A678 [3 slots]) -- AdvManager
struct AdvManager {
    H3_PTR32 vtable;          // +0x00 -> 0x0063A678 (slot0=0x00406FD0, slot1=0x004077E0, slot2=0x004087B0)
    uint8_t pad_04[0x30];   // +0x04..+0x33
    uint32_t active_flag;   // +0x34 (checked by App_IsAnyCoreManagerActive 0x004F4310)
    uint8_t pad_38[0x0C];   // +0x38..+0x43
    H3_PTR32 advmap_dlg;       // +0x44 (0xA0-byte AdvMapDlg created in 0x00406FD0)
    H3_PTR32 map_overlay_buf;  // +0x48 (2 * (levels+1) * w * h bytes allocated in 0x00406FD0)
    uint8_t pad_4C[0x84];   // +0x4C..+0xCF
    uint8_t vec_alloc;      // +0xD0
    uint8_t pad_D1[0x03];
    H3_PTR32 vec_first;        // +0xD4
    H3_PTR32 vec_last;         // +0xD8
    H3_PTR32 vec_end;          // +0xDC
    uint8_t pad_E0[0x2C8];  // +0xE0..+0x3A7
    uint8_t refvec_alloc;   // +0x3A8
    uint8_t pad_3A9[0x03];
    H3_PTR32 refvec_first;     // +0x3AC (refcounted byte[ptr-1] buffer)
    H3_PTR32 refvec_last;      // +0x3B0
    H3_PTR32 refvec_end;       // +0x3B4
};
static_assert(sizeof(AdvManager) == 0x3B8, "AdvManager size mismatch");

// 9. 0x006993D0 (size 0x140EC, ctor 0x00462760, dtor 0x004F3940) -- CombatManager
struct CombatManager {
    uint8_t pad_00[0x34];           // +0x00000..+0x00033
    uint32_t active_flag;           // +0x00034 (checked by 0x004F4310)
    uint8_t pad_38[0x04];           // +0x00038..+0x0003B
    int32_t action;                 // +0x0003C
    uint8_t pad_40[0x184];          // +0x00040..+0x001C3
    uint8_t hexes[187 * 0x70];      // +0x001C4..+0x05393 (BattleHex[187], stride 0x70 = 0x51D0)
    uint8_t pad_5394[0x10];         // +0x05394..+0x053A3
    int32_t siege_state;            // +0x053A4 (3 when siege town present)
    uint8_t moat_flag0;             // +0x053A8 (-3 def penalty flag)
    uint8_t moat_flag1;             // +0x053A9
    uint8_t pad_53AA[0x1E];         // +0x053AA..+0x053C7
    H3_PTR32 town;                     // +0x053C8 (Town* siege target)
    H3_PTR32 heroes[2];                // +0x053CC..+0x053D3 (Hero*[2])
    uint8_t pad_53D4[0x88];         // +0x053D4..+0x0545B
    uint8_t arr_545C[2 * 0x10];     // +0x0545C..+0x0547B (dtor 0x004628B0)
    uint8_t pad_547C[0x2C];         // +0x0547C..+0x054A7
    int32_t owners[2];              // +0x054A8..+0x054AF
    uint8_t pad_54B0[0x14];         // +0x054B0..+0x054C3
    H3_PTR32 armies[2];                // +0x054C4..+0x054CB (Army*[2])
    uint8_t stacks[2 * 21 * 0x548]; // +0x054CC..+0x1329B (BattleStack[2][21], stride 0x548 = 0xDDD0, dtor 0x0043D400)
    uint8_t pad_1329C[0x24];        // +0x1329C..+0x132BF
    int32_t active_side;            // +0x132C0 (0 or 1)
    uint8_t pad_132C4[0x30];        // +0x132C4..+0x132F3
    int32_t town_def_level;         // +0x132F4 (0/1/2/3)
    int32_t battle_over;            // +0x132F8 (set 1)
    H3_PTR32 combat_dlg;               // +0x132FC (CombatDlg*)
    uint8_t pad_13300[0xA48];       // +0x13300..+0x13D47
    int32_t winner;                 // +0x13D48..+0x13D4B
    uint8_t pad_13D4C[0x10];        // +0x13D4C..+0x13D5B
    H3_PTR32 vec_13D5C[3];             // +0x13D5C..+0x13D67 (vector triplet)
    uint32_t pad_13D68;             // +0x13D68..+0x13D6B
    int32_t turn;                   // +0x13D6C..+0x13D6F
    uint8_t pad_13D70[0x08];        // +0x13D70..+0x13D77
    uint8_t arr_13D78[3 * 0x24];    // +0x13D78..+0x13DE3 (dtor 0x00462930)
    uint8_t pad_13DE4[0x308];       // +0x13DE4..+0x140EB
};
static_assert(sizeof(CombatManager) == 0x140EC, "CombatManager size mismatch");

// 10. 0x006994FC (size 0x1D8, ctor 0x005C3310, vtable 0x00643720 [3 slots]) -- TownManager
struct TownManager {
    H3_PTR32 vtable;          // +0x00 -> 0x00643720 (slot0=0x005C63C0, slot1=0x005C71B0, slot2=0x005D3240)
    uint8_t pad_04[0x30];   // +0x04..+0x33
    uint32_t active_flag;   // +0x34 (checked by 0x004F4310)
    H3_PTR32 current_town;     // +0x38 (Town*; building mask at +0x158/+0x15C, faction byte at +0x04)
    uint32_t f_3C;          // +0x3C
    uint32_t arr_40[7];     // +0x40..+0x5B (7 dwords zero-init)
    uint8_t pad_5C[0xB8];   // +0x5C..+0x113
    uint32_t f_114;         // +0x114 (0)
    H3_PTR32 town_dlg;         // +0x118 (0xB4-byte TownDlg created in 0x005C63C0)
    uint8_t pad_11C[0x20];  // +0x11C..+0x13B
    H3_PTR32 f_13C;            // +0x13C (0)
    uint32_t f_140;         // +0x140 (0)
    uint8_t pad_144[0x6C];  // +0x144..+0x1AF
    H3_PTR32 f_1B0;            // +0x1B0 (0)
    uint32_t f_1B4;         // +0x1B4 (0)
    int32_t f_1B8;          // +0x1B8 (-1)
    uint32_t f_1BC;         // +0x1BC (0)
    uint32_t f_1C0;         // +0x1C0 (0)
    uint8_t pad_1C4[0x14];  // +0x1C4..+0x1D7
};
static_assert(sizeof(TownManager) == 0x1D8, "TownManager size mismatch");

// 11. 0x00699284 (size 0x70, ctor 0x004B1370, dtor 0x004B13E0) -- Pathfinder (CONFIRMED CONFIRMED)
//     Shared adventure-map (0x0042E0B0) and combat-hex (0x0041F580 -> 0x004B3400) pathfinder.
struct Pathfinder {
    uint8_t pad_00[0x18];   // +0x00..+0x17
    int32_t f_18;           // +0x18 (-1)
    int32_t f_1C;           // +0x1C (-1)
    uint8_t pad_20[0x04];   // +0x20..+0x23
    H3_PTR32 ptr_24;           // +0x24 (freed in 0x004B13E0)
    uint8_t pad_28[0x10];   // +0x28..+0x37
    uint8_t vec1_alloc;     // +0x38
    uint8_t pad_39[0x03];
    H3_PTR32 vec1_first;       // +0x3C
    H3_PTR32 vec1_last;        // +0x40
    H3_PTR32 vec1_end;         // +0x44
    uint8_t vec2_alloc;     // +0x48
    uint8_t pad_49[0x03];
    H3_PTR32 vec2_first;       // +0x4C (combat path node DWORD vector used by 0x0041F580)
    H3_PTR32 vec2_last;        // +0x50
    H3_PTR32 vec2_end;         // +0x54
    uint8_t vec3_alloc;     // +0x58
    uint8_t pad_59[0x03];
    H3_PTR32 vec3_first;       // +0x5C
    H3_PTR32 vec3_last;        // +0x60
    H3_PTR32 vec3_end;         // +0x64
    H3_PTR32 ptr_68;           // +0x68 (freed in 0x004B13E0)
    uint32_t f_6C;          // +0x6C
};
static_assert(sizeof(Pathfinder) == 0x70, "Pathfinder size mismatch");
using Manager_699284 = Pathfinder; // legacy alias

// 12. 0x0069928C (size 0x01, ctor 0x00524360) -- AI Turn Controller Token
struct AITurnControllerToken {
    uint8_t token;          // +0x00 (passed as ECX to 0x00525E80)
};
static_assert(sizeof(AITurnControllerToken) == 0x01, "AITurnControllerToken size mismatch");
#pragma pack(pop)

// Global Pointer Table (Complete 4.0; x86 in-process only -- disabled under -DH3_USE_PTR32 host checks)
#if !defined(H3_USE_PTR32) && (defined(_M_IX86) || defined(__i386__))
inline ExecutiveManager*&       P_ExecutiveManager = *reinterpret_cast<ExecutiveManager**>(0x00699500);
inline InputEventQueue*&        P_InputEventQueue  = *reinterpret_cast<InputEventQueue**>(0x006994E0);
inline MouseManager*&           P_MouseManager     = *reinterpret_cast<MouseManager**>(0x00699260);
inline HeroWindowManager*&      P_HeroWindowMgr    = *reinterpret_cast<HeroWindowManager**>(0x00699280);
inline SoundManager*&           P_SoundManager     = *reinterpret_cast<SoundManager**>(0x006993C4);
inline HiScoreManager*&         P_HiScoreManager   = *reinterpret_cast<HiScoreManager**>(0x006993CC);
inline GameState*&              P_GameState        = *reinterpret_cast<GameState**>(0x006994E8);
inline AdvManager*&             P_AdvManager       = *reinterpret_cast<AdvManager**>(0x00699268);
inline CombatManager*&          P_CombatManager    = *reinterpret_cast<CombatManager**>(0x006993D0);
inline TownManager*&            P_TownManager      = *reinterpret_cast<TownManager**>(0x006994FC);
inline Pathfinder*&             P_Pathfinder       = *reinterpret_cast<Pathfinder**>(0x00699284);
inline AITurnControllerToken*&  P_AITurnToken      = *reinterpret_cast<AITurnControllerToken**>(0x0069928C);
#endif

} // namespace H3C4
