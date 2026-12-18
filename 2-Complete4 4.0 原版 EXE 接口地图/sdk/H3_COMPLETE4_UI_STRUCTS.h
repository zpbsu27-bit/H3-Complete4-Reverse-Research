#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0 (Heroes3.exe, PE32/x86)
 * Verified UI Dialog / Widget Structs & Vtable Offsets (CONFIRMED Disassembly)
 *
 * Evidence Sources (Heroes3.exe, ImageBase = 0x00400000):
 *   - HeroWindowManager: 0x00699280, ctor 0x00602170, vtable 0x00643D4C (3 slots)
 *   - H3BaseDlg:         ctor 0x005FE9F0, vtable 0x00643CC4 (9 slots)
 *   - H3AdvMapDlg:       0xA0 B, ctor 0x00401510, vtable 0x0063A5E4 (9 slots)
 *   - H3TownDlg:         0xB4 B, ctor 0x005C34D0, vtable 0x0064372C (9 slots), Proc 0x005DCF80
 *   - H3DlgItem base:    ctor 0x005FE340 (14-slot / 0x38 B vtable across derived controls)
 *   - H3DlgPanel:        0x30 B, ctor 0x0044FF10, vtable 0x0063BA24 (14 slots)
 *   - H3DlgPcx:          0x34 B, ctor 0x004502D0, vtable 0x0063BA94 (14 slots)
 *   - H3DlgDefButton:    0x68 B, ctor 0x00455EF0, vtable 0x0063BB54 (14 slots)
 *
 * Target ABI: Win32 x86 (32-bit pointers). Define H3_USE_PTR32 when compiling on x86_64
 * to verify exact x86 byte offsets via static_assert.
 */

#include <stdint.h>
#include <stddef.h>

#ifdef H3_USE_PTR32
typedef uint32_t h3_ptr_t;
#else
typedef void* h3_ptr_t;
#endif

#pragma pack(push, 1)

/* Simple MSVC6 std::vector<T> header (16 bytes: allocator/dummy + first/last/end) */
typedef struct H3MsvcVectorPtr {
    h3_ptr_t allocator;   /* +0x00 */
    h3_ptr_t first;       /* +0x04 */
    h3_ptr_t last;        /* +0x08 */
    h3_ptr_t end;         /* +0x0C */
} H3MsvcVectorPtr;

/* H3Msg passed to DialogProc (0x005DCF80) & ProcessEvent */
typedef struct H3Msg {
    uint32_t type;        /* +0x00: 0x04=hover, 0x200=mouse button / command */
    uint32_t subtype;     /* +0x04: 0x0C=LBUTTON, 0x0E=RBUTTON */
    int32_t  item_id;     /* +0x08: target widget ID (e.g. TownDlg 0x11..0x68, 0x3E9..0x3F7) */
    int32_t  flags;       /* +0x0C: modifiers / secondary arg */
} H3Msg;

/* =========================================================================
 * 1. H3HeroWindowManager (size = 0x60 / 96 bytes)
 *    Global singleton: *(H3HeroWindowManager**)0x00699280
 *    Ctor: 0x00602170 | Vtable: 0x00643D4C (3 slots)
 * ========================================================================= */
typedef struct H3HeroWindowManager {
    h3_ptr_t vtable;          /* +0x00: 0x00643D4C */
    uint8_t  base_04[0x08];   /* +0x04..+0x0B: H3Manager base */
    uint32_t priority;        /* +0x0C: initialized to 0x20 @ 0x00602287 */
    uint32_t flags_10;        /* +0x10 */
    char     name[0x20];      /* +0x14..+0x33: manager name string */
    uint32_t active_flag;     /* +0x34: set to 1 @ 0x0060228E */
    int32_t  field_38;        /* +0x38: init -1 */
    int32_t  field_3C;        /* +0x3C: init -1 */
    h3_ptr_t draw_buffer;     /* +0x40: Bitmap16* 800x600 */
    uint32_t field_44;        /* +0x44 */
    uint8_t  flag_48;         /* +0x48 */
    uint8_t  pad_49[3];       /* +0x49 */
    uint32_t field_4C;        /* +0x4C */
    h3_ptr_t head_window;        /* +0x50: bottom-most Z-order dialog (0x006023B0/0x006024A0) */
    h3_ptr_t tail_window;        /* +0x54: top-most Z-order dialog */
    h3_ptr_t active_window;      /* +0x58: current active/focused dialog */
    h3_ptr_t prev_active_window; /* +0x5C: previous active dialog restored on RemoveDlg */
} H3HeroWindowManager;

/* =========================================================================
 * 2. H3BaseDlg (base size = 0x4C / 76 bytes, vtable = 0x00643CC4, 9 slots)
 *    Ctor: 0x005FE9F0(x, y, width, height, hasShadow)
 * ========================================================================= */
typedef struct H3BaseDlg {
    h3_ptr_t        vtable;        /* +0x00: 0x00643CC4 (9 slots) */
    int32_t         z_order;       /* +0x04: Z-order index (0x006023DD) */
    h3_ptr_t        next_dlg;      /* +0x08: toward tail_window / higher Z-order (0x0060245F) */
    h3_ptr_t        prev_dlg;      /* +0x0C: toward head_window / lower Z-order (0x0060241B) */
    uint32_t        flags;         /* +0x10: 0x01=desktop/bottom, 0x02=saveBg, 0x10=hasShadow(+8px) */
    uint32_t        status;        /* +0x14: bit0=shown */
    int32_t         x;             /* +0x18: screen X */
    int32_t         y;             /* +0x1C: screen Y */
    int32_t         width;         /* +0x20: 800 (0x320) for full-screen dialogs */
    int32_t         height;        /* +0x24: 600 (0x258) for full-screen dialogs */
    h3_ptr_t        first_item;    /* +0x28: lowest Z-order H3DlgItem* (drawn first in 0x005FF020) */
    h3_ptr_t        last_item;     /* +0x2C: highest Z-order H3DlgItem* (hit-tested first in 0x005FEDE0) */
    H3MsvcVectorPtr items;         /* +0x30..+0x3F: MSVC6 std::vector<H3DlgItem*> (+0x34 first/+0x38 last/+0x3C end) */
    int32_t         focus_item_id; /* +0x40: focused widget ID */
    h3_ptr_t        bg_pcx16;      /* +0x44: H3Pcx16* background snapshot (0x005FF100/0x005FF1C0) */
    uint32_t        field_48;      /* +0x48 */
} H3BaseDlg;

/* =========================================================================
 * 3. H3AdvMapDlg (size = 0xA0 / 160 bytes, vtable = 0x0063A5E4, 9 slots)
 *    Ctor: 0x00401510 | reserves 39 (0x27) items
 * ========================================================================= */
typedef struct H3AdvMapDlg {
    H3BaseDlg base;               /* +0x00..+0x4B */
    h3_ptr_t  minimap_item;       /* +0x4C: widget id=1, (630, 26, 144x144) */
    h3_ptr_t  map_view_item;      /* +0x50: widget id=0, (8, 8, 592x544) */
    uint32_t  field_54;           /* +0x54: init 0 */
    uint8_t   pad_58[0x0C];       /* +0x58..+0x63 */
    uint32_t  field_64;           /* +0x64: init 0 */
    uint32_t  field_68;           /* +0x68: init 0 */
    uint8_t   flag_6C;            /* +0x6C: init 0 */
    uint8_t   pad_6D[0x2F];       /* +0x6D..+0x9B */
    uint32_t  field_9C;           /* +0x9C: init 0 */
} H3AdvMapDlg;

/* =========================================================================
 * 4. H3TownDlg (size = 0xB4 / 180 bytes, vtable = 0x0064372C, 9 slots)
 *    Ctor: 0x005C34D0 | reserves 96 (0x60) items | Proc: 0x005DCF80
 * ========================================================================= */
typedef struct H3TownDlg {
    H3BaseDlg base;               /* +0x00..+0x4B */
    int32_t   town_scroll_idx;    /* +0x4C: clamped [0, num_towns - 3] */
    h3_ptr_t  bg_buffer_16;       /* +0x50: uint16_t* (800*600*2 bytes) */
    uint8_t   pad_54[0x0C];       /* +0x54..+0x5F */
    uint8_t   anim_flag_60;       /* +0x60: gates update of widget_84 */
    uint8_t   pad_61[3];          /* +0x61..+0x63 */
    h3_ptr_t  garrison_widget;    /* +0x64: refreshed on build dialog close */
    h3_ptr_t  res_widgets[7];     /* +0x68..+0x83: 7 animated/resource widgets (0x4EB060) */
    h3_ptr_t  extra_anim_widget;  /* +0x84: updated when anim_flag_60 != 0 */
    uint8_t   tail_88[0x2C];      /* +0x88..+0xB3 */
} H3TownDlg;

#pragma pack(pop)

/* =========================================================================
 * Key UI Addresses & Vtables (Complete 4.0)
 * ========================================================================= */
#define H3_ADDR_WINDOW_MANAGER        0x00699280u
#define H3_VT_HERO_WINDOW_MANAGER     0x00643D4Cu  /* 3 slots */
#define H3_VT_BASE_DLG                0x00643CC4u  /* 9 slots */
#define H3_VT_ADV_MAP_DLG             0x0063A5E4u  /* 9 slots */
#define H3_VT_TOWN_DLG                0x0064372Cu  /* 9 slots */
#define H3_VT_DLG_PANEL               0x0063BA24u  /* 14 slots */
#define H3_VT_DLG_PCX                 0x0063BA94u  /* 14 slots */
#define H3_VT_DLG_DEF_BUTTON          0x0063BB54u  /* 14 slots */

#define H3_FN_BASE_DLG_CTOR           0x005FE9F0u
#define H3_FN_ADV_MAP_DLG_CTOR        0x00401510u
#define H3_FN_TOWN_DLG_CTOR           0x005C34D0u
#define H3_FN_TOWN_DLG_PROC           0x005DCF80u
#define H3_FN_DLG_ITEM_CTOR           0x005FE340u
#define H3_FN_DLG_PANEL_CTOR          0x0044FF10u
#define H3_FN_DLG_PCX_CTOR            0x004502D0u
#define H3_FN_DLG_DEF_BUTTON_CTOR     0x00455EF0u
#define H3_FN_WINMGR_CHECK_HOVER      0x00602360u

#if defined(__cplusplus) && (defined(_M_IX86) || defined(__i386__) || defined(H3_USE_PTR32))
static_assert(sizeof(H3HeroWindowManager) == 0x60, "H3HeroWindowManager size mismatch");
static_assert(offsetof(H3HeroWindowManager, draw_buffer) == 0x40, "H3HeroWindowManager::draw_buffer");
static_assert(offsetof(H3HeroWindowManager, head_window)        == 0x50, "H3HeroWindowManager::head_window");
static_assert(offsetof(H3HeroWindowManager, tail_window)        == 0x54, "H3HeroWindowManager::tail_window");
static_assert(offsetof(H3HeroWindowManager, active_window)      == 0x58, "H3HeroWindowManager::active_window");
static_assert(offsetof(H3HeroWindowManager, prev_active_window) == 0x5C, "H3HeroWindowManager::prev_active_window");

static_assert(sizeof(H3BaseDlg)   == 0x4C, "H3BaseDlg size mismatch");
static_assert(offsetof(H3BaseDlg, z_order)    == 0x04, "H3BaseDlg::z_order");
static_assert(offsetof(H3BaseDlg, next_dlg)   == 0x08, "H3BaseDlg::next_dlg");
static_assert(offsetof(H3BaseDlg, prev_dlg)   == 0x0C, "H3BaseDlg::prev_dlg");
static_assert(offsetof(H3BaseDlg, width)      == 0x20, "H3BaseDlg::width");
static_assert(offsetof(H3BaseDlg, height)     == 0x24, "H3BaseDlg::height");
static_assert(offsetof(H3BaseDlg, first_item) == 0x28, "H3BaseDlg::first_item");
static_assert(offsetof(H3BaseDlg, last_item)  == 0x2C, "H3BaseDlg::last_item");
static_assert(offsetof(H3BaseDlg, items)      == 0x30, "H3BaseDlg::items");
static_assert(offsetof(H3BaseDlg, bg_pcx16)   == 0x44, "H3BaseDlg::bg_pcx16");

static_assert(sizeof(H3AdvMapDlg) == 0xA0, "H3AdvMapDlg size mismatch");
static_assert(offsetof(H3AdvMapDlg, minimap_item)  == 0x4C, "H3AdvMapDlg::minimap_item");
static_assert(offsetof(H3AdvMapDlg, map_view_item) == 0x50, "H3AdvMapDlg::map_view_item");

static_assert(sizeof(H3TownDlg)   == 0xB4, "H3TownDlg size mismatch");
static_assert(offsetof(H3TownDlg, town_scroll_idx) == 0x4C, "H3TownDlg::town_scroll_idx");
static_assert(offsetof(H3TownDlg, bg_buffer_16)    == 0x50, "H3TownDlg::bg_buffer_16");
static_assert(offsetof(H3TownDlg, res_widgets)     == 0x68, "H3TownDlg::res_widgets");
#endif
