#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0 (Heroes3.exe, PE32/x86)
 * Verified Render, Asset, Font, Sprite, MapTile & Widget Binary Layouts (L5/L6)
 *
 * All struct sizes, named offsets, and pixel-mask globals are verified from
 * Heroes3.exe disassembly and live runtime memory reads.
 */

#include <cstdint>
#include <cstddef>

#ifdef H3_USE_PTR32
#define H3_RA_PTR32 uint32_t
#else
#define H3_RA_PTR32 void*
#endif

namespace H3C4 {
#pragma pack(push, 1)

/* 1. H3Resource (0x1C bytes, vtable = 0x00640FFC, ctor = 0x00558720 [LIVE_PASS ret 0x08]) */
struct H3Resource {
    H3_RA_PTR32 vtable;        /* +0x00 */
    char        name[12];      /* +0x04..+0x0F: 12-char resource key */
    uint8_t     name_nul;      /* +0x10: forced 0 by ctor */
    uint8_t     pad_11[3];     /* +0x11..+0x13 */
    uint32_t    type;          /* +0x14: 0x50=Font, 0x20=Wav, 0x02=Text, etc. */
    int32_t     ref_count;     /* +0x18: -1 if unnamed; Deref destroys when decremented to 0 */
};
static_assert(sizeof(H3Resource) == 0x1C, "H3Resource size mismatch");

/* 2. H3Palette565 (0x21C bytes, vtable = 0x00640368, ctor = 0x00522650/0x00522770) */
struct H3Palette565 {
    H3Resource  base;          /* +0x00..+0x1B */
    uint16_t    colors[256];   /* +0x1C..+0x21B: 16bpp RGB565/555 (indices 224..255 = player color) */
};
static_assert(sizeof(H3Palette565) == 0x21C, "H3Palette565 size mismatch");
static_assert(offsetof(H3Palette565, colors) == 0x1C, "H3Palette565::colors offset");

/* 3. H3Pcx16 (0x38 bytes, vtable = 0x0063B9C8, ctor = 0x0044DF70 [LIVE_PASS ret 0x08]) */
struct H3Pcx16 {
    H3Resource  base;          /* +0x00..+0x1B */
    uint32_t    total_size;    /* +0x1C */
    uint32_t    data_size;     /* +0x20 */
    int32_t     width;         /* +0x24 */
    int32_t     height;        /* +0x28 */
    int32_t     scanline_size; /* +0x2C: byte pitch (width * 2) */
    H3_RA_PTR32 buffer;        /* +0x30: uint16_t* pixel data */
    uint8_t     keep_buffer;   /* +0x34 */
    uint8_t     pad_35[3];     /* +0x35..+0x37 */
};
static_assert(sizeof(H3Pcx16) == 0x38, "H3Pcx16 size mismatch");
static_assert(offsetof(H3Pcx16, buffer) == 0x30, "H3Pcx16::buffer offset");

/* 4. H3FontCharMetrics (0x0C bytes per glyph, 256 glyphs at H3Font + 0x3C) */
struct H3FontCharMetrics {
    int32_t left_margin;       /* +0x00 */
    int32_t width;             /* +0x04 */
    int32_t right_margin;      /* +0x08 */
};
static_assert(sizeof(H3FontCharMetrics) == 0x0C, "H3FontCharMetrics size mismatch");

/* 5. H3Font (0x1260 bytes, vtable = 0x0063E5F4, ctor = 0x004B5070 [LIVE_PASS ret 0x10]) */
struct H3Font {
    H3Resource        base;              /* +0x0000..+0x001B */
    uint8_t           hdr_1C[5];         /* +0x001C..+0x0020: raw .fnt header prefix */
    uint8_t           line_height;       /* +0x0021: glyph row height in pixels */
    int8_t            line_spacing;      /* +0x0022: vertical spacing adjustment */
    uint8_t           hdr_23[0x19];      /* +0x0023..+0x003B: remaining .fnt header */
    H3FontCharMetrics metrics[256];      /* +0x003C..+0x0C3B: 256 x 12B glyph metrics */
    uint32_t          glyph_offsets[256];/* +0x0C3C..+0x103B: byte offset into glyph_data */
    H3Palette565      palette565;        /* +0x103C..+0x1257: colors @ +0x1058, shadow @ +0x1098 (idx 32) */
    H3_RA_PTR32       glyph_data;        /* +0x1258: 0x00=trans, 0xFF=fg(colorIdx), other=shadow(idx 32) */
    uint32_t          glyph_data_size;   /* +0x125C */
};
static_assert(sizeof(H3Font) == 0x1260, "H3Font size mismatch");
static_assert(offsetof(H3Font, line_height)   == 0x0021, "H3Font::line_height");
static_assert(offsetof(H3Font, metrics)       == 0x003C, "H3Font::metrics");
static_assert(offsetof(H3Font, glyph_offsets) == 0x0C3C, "H3Font::glyph_offsets");
static_assert(offsetof(H3Font, palette565)    == 0x103C, "H3Font::palette565");
static_assert(offsetof(H3Font, glyph_data)    == 0x1258, "H3Font::glyph_data");

/* 6. CSpriteFrame / H3LoadedDefFrame (0x48 bytes, vtable = 0x0063D6BC, ctor = 0x0047C2B0/0x0047C360) */
struct CSpriteFrame {
    H3Resource  base;               /* +0x00..+0x1B */
    uint32_t    raw_data_size;      /* +0x1C */
    uint32_t    frame_size;         /* +0x20 */
    uint32_t    compression_type;   /* +0x24: 0, 1, 2, or 3 (dispatched by 0x0047C570 [LIVE_PASS]) */
    int32_t     full_width;         /* +0x28 */
    int32_t     full_height;        /* +0x2C */
    int32_t     width;              /* +0x30 */
    int32_t     height;             /* +0x34 */
    int32_t     margin_left;        /* +0x38 */
    int32_t     margin_top;         /* +0x3C */
    int32_t     width_stride;       /* +0x40 */
    H3_RA_PTR32 raw_data;           /* +0x44: RLE/raw pixel byte buffer */
};
static_assert(sizeof(CSpriteFrame) == 0x48, "CSpriteFrame size mismatch");
static_assert(offsetof(CSpriteFrame, compression_type) == 0x24, "CSpriteFrame::compression_type");
static_assert(offsetof(CSpriteFrame, raw_data)         == 0x44, "CSpriteFrame::raw_data");

/* 7. H3LoadedDefGroup (0x0C bytes, ctor = 0x0047B840) */
struct H3LoadedDefGroup {
    uint32_t    count;              /* +0x00: active frame count */
    uint32_t    capacity;           /* +0x04: allocated slot capacity */
    H3_RA_PTR32 frames;             /* +0x08: CSpriteFrame** */
};
static_assert(sizeof(H3LoadedDefGroup) == 0x0C, "H3LoadedDefGroup size mismatch");

/* 8. H3LoadedDef (0x38 bytes, vtable = 0x0063D6B0, ctor = 0x0047B920 [LIVE_PASS ret 0x10]) */
struct H3LoadedDef {
    H3Resource  base;               /* +0x00..+0x1B */
    H3_RA_PTR32 groups;             /* +0x1C: H3LoadedDefGroup** */
    H3_RA_PTR32 palette565;         /* +0x20: H3Palette565* */
    H3_RA_PTR32 palette888;         /* +0x24: H3Palette888* */
    uint32_t    groups_count;       /* +0x28 */
    H3_RA_PTR32 active_groups;      /* +0x2C: uint32_t* (0/1 per group) */
    int32_t     width;              /* +0x30 */
    int32_t     height;             /* +0x34 */
};
static_assert(sizeof(H3LoadedDef) == 0x38, "H3LoadedDef size mismatch");
static_assert(offsetof(H3LoadedDef, groups)       == 0x1C, "H3LoadedDef::groups");
static_assert(offsetof(H3LoadedDef, groups_count) == 0x28, "H3LoadedDef::groups_count");

/* 9. H3DlgItem (0x30 bytes, vtable = 0x00643C90, ctor = 0x005FE340 [LIVE_PASS ret 0x18]) */
struct H3DlgItem {
    H3_RA_PTR32 vtable;             /* +0x00 */
    H3_RA_PTR32 parent_dlg;         /* +0x04: H3BaseDlg* */
    H3_RA_PTR32 prev_item;          /* +0x08: toward first_item (lower Z; walked in 0x5FEDE0 & 0x5FEFF0) */
    H3_RA_PTR32 next_item;          /* +0x0C: toward last_item (higher Z; walked in 0x5FF020 Redraw; opposite to H3BaseDlg!) */
    int16_t     id;                 /* +0x10 */
    int16_t     z_order;            /* +0x12: init -1 */
    uint16_t    flags;              /* +0x14 */
    uint16_t    state;              /* +0x16: init 0x0006; 0x04=visible, 0x08=enabled, 0x4000=flush */
    int16_t     x;                  /* +0x18 */
    int16_t     y;                  /* +0x1A */
    int16_t     width;              /* +0x1C */
    int16_t     height;             /* +0x1E */
    H3_RA_PTR32 hint_text;          /* +0x20: char* */
    H3_RA_PTR32 right_hint_text;    /* +0x24: char* */
    uint8_t     owns_hints;         /* +0x28 */
    uint8_t     pad_29[3];          /* +0x29..+0x2B */
    int32_t     disabled_refcount;  /* +0x2C: >0 skips Proc (0x005FE4F0 [LIVE_PASS ret 0x04]) */
};
static_assert(sizeof(H3DlgItem) == 0x30, "H3DlgItem size mismatch");
static_assert(offsetof(H3DlgItem, prev_item)         == 0x08, "H3DlgItem::prev_item");
static_assert(offsetof(H3DlgItem, next_item)         == 0x0C, "H3DlgItem::next_item");
static_assert(offsetof(H3DlgItem, x)                 == 0x18, "H3DlgItem::x");
static_assert(offsetof(H3DlgItem, disabled_refcount) == 0x2C, "H3DlgItem::disabled_refcount");

/* 9b. H3DlgDef (0x48 bytes, vtable = 0x0063EC48, ctor = 0x004EA720 ret 0x2C) */
struct H3DlgDef {
    H3DlgItem   base;               /* +0x00..+0x2F */
    H3_RA_PTR32 def_ptr;            /* +0x30: H3LoadedDef* (loaded via 0x0055C7B0) */
    int32_t     frame;              /* +0x34 */
    int32_t     group;              /* +0x38 */
    uint8_t     mirror;             /* +0x3C */
    uint8_t     pad_3D[3];          /* +0x3D..+0x3F */
    uint32_t    state_40;           /* +0x40: init 2 */
    uint16_t    close_flag;         /* +0x44 */
    uint16_t    pad_46;             /* +0x46 */
};
static_assert(sizeof(H3DlgDef) == 0x48, "H3DlgDef size mismatch");
static_assert(offsetof(H3DlgDef, def_ptr) == 0x30, "H3DlgDef::def_ptr");

/* 10. H3MapItem (0x26 bytes, tile array at H3Map + 0xD0, stride 0x26) */
struct H3MapItem {
    uint32_t    setup;              /* +0x00: object-specific bitfield setup */
    uint8_t     terrain_type;       /* +0x04: 0..9 -> AdvManager+0x60[terrain_type] */
    uint8_t     terrain_sprite;     /* +0x05 */
    uint8_t     river_type;         /* +0x06: 0=none, 1..4 -> AdvManager+0x88[river_type] */
    uint8_t     river_sprite;       /* +0x07 */
    uint8_t     road_type;          /* +0x08: 0=none, 1..3 -> AdvManager+0x9C[road_type] */
    uint8_t     road_sprite;        /* +0x09 */
    uint16_t    pad_0A;             /* +0x0A..+0x0B */
    uint16_t    mirror_flags;       /* +0x0C: b0-1 terrain H/V, b2-3 river H/V, b4-5 road H/V */
    uint8_t     draw_vec_alloc;     /* +0x0E */
    uint8_t     pad_0F[3];          /* +0x0F..+0x11 */
    H3_RA_PTR32 draw_vec_first;     /* +0x12: object draw entries begin */
    H3_RA_PTR32 draw_vec_last;      /* +0x16: object draw entries end */
    H3_RA_PTR32 draw_vec_end;       /* +0x1A: object draw entries cap */
    uint16_t    object_type;        /* +0x1E: 0..215 (dispatched by 0x004A84F0 [LIVE_PASS]) */
    uint16_t    access_flags;       /* +0x20 */
    uint16_t    object_subtype;     /* +0x22 */
    uint16_t    draw_num;           /* +0x24 */
};
static_assert(sizeof(H3MapItem) == 0x26, "H3MapItem size mismatch");
static_assert(offsetof(H3MapItem, mirror_flags)   == 0x0C, "H3MapItem::mirror_flags");
static_assert(offsetof(H3MapItem, object_type)    == 0x1E, "H3MapItem::object_type");
static_assert(offsetof(H3MapItem, object_subtype) == 0x22, "H3MapItem::object_subtype");

#pragma pack(pop)

/* Live-Verified Global Pixel Format, Shadow, Palette & Hook Constants (Complete 4.0) */
namespace render_globals {
/* LIVE VERIFIED channel order: Pcx16 masks = (G, B, R); Palette masks = (G, R, B) */
constexpr uint32_t ADDR_PcxMaskG           = 0x00694D60u; /* uint32_t: live 0x07E0 */
constexpr uint32_t ADDR_PcxMaskB           = 0x00694D64u; /* uint32_t: live 0x001F */
constexpr uint32_t ADDR_PcxMaskR           = 0x00694D68u; /* uint32_t: live 0xF800 */
constexpr uint32_t ADDR_PalMaskG           = 0x0069CC60u; /* uint32_t: live 0x07E0 */
constexpr uint32_t ADDR_PalMaskR           = 0x0069CC64u; /* uint32_t: live 0xF800 */
constexpr uint32_t ADDR_PalMaskB           = 0x0069CC68u; /* uint32_t: live 0x001F */
constexpr uint32_t ADDR_ShadowMask50       = 0x006968A4u; /* uint16_t: live 0x7BEF (50% darken) */
constexpr uint32_t ADDR_ShadowMask25       = 0x006968AAu; /* uint16_t: live 0x39E7 (75% darken / 25% bright) */
constexpr uint32_t ADDR_PlayerColors565Ptr = 0x006AACA8u; /* H3Palette565* (stride 64B/player) */
constexpr uint32_t ADDR_PlayerColors888Ptr = 0x006AACACu; /* H3Palette888* (stride 96B/player) */
constexpr uint32_t ADDR_LodArrayBase       = 0x0069D874u; /* H3Lod[8], stride 0x190 */
constexpr uint32_t ADDR_HoveredDlgItemPtr  = 0x006AAC68u; /* H3DlgItem* */

/* Live-verified render, UI, map & state-invalidation hook addresses */
constexpr uint32_t VA_AdvMgr_VisitSwitch   = 0x004A84F0u; /* __thiscall ret 0x10 [LIVE_PASS] */
constexpr uint32_t VA_AdvMgr_GetShroudMask = 0x0040FB30u; /* __thiscall ret 0x14 [LIVE_PASS] */
constexpr uint32_t VA_GameState_NewDay     = 0x004C7FE0u; /* __thiscall ret 0x00 [LIVE_PASS] (+0x1F63E/40/42) */
constexpr uint32_t VA_GameState_NewWeek    = 0x004C8780u;
constexpr uint32_t VA_GameState_NewMonth   = 0x004C8F40u;
constexpr uint32_t VA_GameState_LoadFile   = 0x004BC750u;
constexpr uint32_t VA_Town_BuildBuilding   = 0x005BF210u; /* ORs Town+0x150/+0x158 with 0x6A8BB8 */
constexpr uint32_t VA_TownMgr_DrawBldgs    = 0x005C66D0u; /* __thiscall ret 0x00 [LIVE_PASS] */
constexpr uint32_t VA_TownDlg_UpdateAnim   = 0x005C2FF0u; /* __thiscall ret 0x08 [LIVE_PASS, this=H3TownDlg*] */
constexpr uint32_t VA_Pal565_ApplyPlayer   = 0x005FFE20u; /* __fastcall ret 0x00 [LIVE_PASS] (colors[224..255]) */
constexpr uint32_t VA_Pal565_RotateRange   = 0x00522950u; /* __thiscall ret 0x0C [LIVE_PASS] */
constexpr uint32_t VA_DefFrame_DrawDisp    = 0x0047C570u; /* __thiscall ret 0x34 [LIVE_PASS] */
constexpr uint32_t VA_DlgDefButton_ctor    = 0x00455EF0u; /* __thiscall ret 0x2C [LIVE_PASS] */
constexpr uint32_t VA_DlgDef_ctor          = 0x004EA720u; /* __thiscall ret 0x2C */
constexpr uint32_t VA_App_IdleTick         = 0x004F7FB0u; /* Win32 pump + minimized sleep + video tick */
constexpr uint32_t VA_App_SleepWithPumpA   = 0x004F82F0u; /* frame-pacing wait loop */
constexpr uint32_t VA_App_SleepWithPumpB   = 0x004F83C0u; /* frame-pacing wait loop */
constexpr uint32_t ADDR_IdleTickGuardByte  = 0x006995B8u; /* uint8_t reentrancy guard */
constexpr uint32_t ADDR_TownBuildMaskTbl44 = 0x0066CD98u; /* uint64_t[44] building masks */
constexpr uint32_t ADDR_FactionBuildMask9  = 0x006976F0u; /* uint64_t[9] faction allowed buildings */
} /* namespace render_globals */

} /* namespace H3C4 */
