#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0
 * Save/Load & Zlib GZip Stream Structures (CONFIRMED)
 *
 * Target: Heroes3.exe (PE32/x86, ImageBase = 0x00400000, FileVersion 4.0.0.0)
 * zlib Version String: "1.1.3" @ 0x006783E0
 *
 * Strict desensitization: no local paths, no dates/timestamps.
 */

#include <cstdint>
#include <cstddef>

#if defined(H3_USE_PTR32)
  #define H3_STRM_PTR32(T) uint32_t
#else
  #define H3_STRM_PTR32(T) T*
#endif

namespace h3_c4 {

/* ============================================================================
 * 1. Verified Constants & Format Strings (CONFIRMED)
 * ============================================================================ */
static constexpr uint32_t H3_SAVE_MAGIC_STR_VA       = 0x00677D38; /* "H3SVG" */
static constexpr uint32_t H3_SAVE_MAX_FORMAT_VERSION = 0x2A;       /* 42 (checked at 0x004BC876) */
static constexpr uint32_t H3_ZLIB_VERSION_STR_VA     = 0x006783E0; /* "1.1.3" */

static constexpr uint32_t H3_STR_EXT_GM_FMT          = 0x006603F0; /* ".GM%d" */
static constexpr uint32_t H3_STR_EXT_CGM             = 0x006603F8; /* ".CGM" */
static constexpr uint32_t H3_STR_DIR_GAMES           = 0x0063E65C; /* ".\\GAMES\\" */
static constexpr uint32_t H3_STR_DIR_DATA            = 0x00677D88; /* ".\\DATA\\" */
static constexpr uint32_t H3_STR_FMT_GM_NAME         = 0x00677D90; /* "%s.GM%d" */
static constexpr uint32_t H3_STR_FMT_EXT_NAME        = 0x00677D98; /* "%s.%s" */
static constexpr uint32_t H3_STR_EXT_TGM             = 0x00677DA0; /* "TGM" */
static constexpr uint32_t H3_STR_EXT_CGM_NO_DOT      = 0x00677DA4; /* "CGM" */
static constexpr uint32_t H3_STR_MODE_RB             = 0x00677D6C; /* "rb" */
static constexpr uint32_t H3_STR_MODE_WB0_PLUS       = 0x00677D78; /* "wb0+" (uncompressed) */
static constexpr uint32_t H3_STR_MODE_WB6_PLUS       = 0x00677D80; /* "wb6+" (zlib level 6) */

/* ============================================================================
 * 2. Vtable & Function Addresses (CONFIRMED)
 * ============================================================================ */
static constexpr uint32_t H3_VTABLE_STREAM_BASE      = 0x0063DAC0; /* base stream / I/O class */
static constexpr uint32_t H3_VTABLE_GZIP_STREAM      = 0x0063E74C; /* 3 slots: dtor, read, write */
static constexpr uint32_t H3_VTABLE_STREAM_EXCEPTION = 0x0063E744; /* 5 slots, inherits std::exception (0x00645D30) */

static constexpr uint32_t H3_FN_GZIP_STREAM_CTOR     = 0x004D6C50; /* __thiscall (this, const char* path, const char* mode) */
static constexpr uint32_t H3_FN_GZIP_STREAM_SCALAR_DTOR = 0x004D6CD0; /* vtable[0] */
static constexpr uint32_t H3_FN_GZIP_STREAM_DTOR     = 0x004D6D60; /* __thiscall (this) */
static constexpr uint32_t H3_FN_GZIP_STREAM_READ     = 0x004D6D80; /* vtable[1] __thiscall (this, void* buf, uint32_t len) */
static constexpr uint32_t H3_FN_GZIP_STREAM_WRITE    = 0x004D6DA0; /* vtable[2] __thiscall (this, const void* buf, uint32_t len) */

/* Embedded zlib 1.1.3 gz* wrappers (__fastcall / stack tail) */
static constexpr uint32_t H3_FN_ZLIB_GZOPEN          = 0x00606220; /* __fastcall (path, mode) -> gz_stream* (thunk to 0x00606230) */
static constexpr uint32_t H3_FN_ZLIB_GZREAD          = 0x006066F0; /* __fastcall (gz_stream*, void* buf, uint32_t len) */
static constexpr uint32_t H3_FN_ZLIB_GZWRITE         = 0x00606930; /* __fastcall (gz_stream*, const void* buf, uint32_t len) */
static constexpr uint32_t H3_FN_ZLIB_GZCLOSE         = 0x00606AC0; /* __fastcall (gz_stream*) */

/* GameState Save/Load entrypoints */
static constexpr uint32_t H3_FN_GAMESTATE_WRITE_SAVE = 0x004BE3F0; /* __thiscall (GameState*, H3GZipStream*) */
static constexpr uint32_t H3_FN_GAMESTATE_SAVE_GAME  = 0x004BEEA0; /* __thiscall (GameState*, name, append_ext, skip_adv, compress, use_data_dir) */

/* ============================================================================
 * 3. Structures
 * ============================================================================ */

#pragma pack(push, 1)

/*
 * Internal zlib 1.1.3 gz_stream state (partial verified offsets from
 * gzopen/gzread/gzwrite/gzclose @ 0x00606230..0x00606B02).
 */
struct H3ZlibGzStream {
    H3_STRM_PTR32(void)     next_in;     /* +0x00 */
    uint32_t                avail_in;    /* +0x04 */
    uint32_t                total_in;    /* +0x08 */
    H3_STRM_PTR32(uint8_t)  next_out;    /* +0x0C */
    uint32_t                avail_out;   /* +0x10 */
    uint8_t                 _pad14[0x24];
    int32_t                 z_err;       /* +0x38 (1 = Z_STREAM_END, -1 = error, -3 = Z_DATA_ERROR) */
    uint32_t                _pad3C;
    H3_STRM_PTR32(void)     file;        /* +0x40 (CRT FILE*) */
    uint32_t                _pad44;
    H3_STRM_PTR32(uint8_t)  inbuf;       /* +0x48 (0x4000 bytes for write) */
    uint32_t                crc;         /* +0x4C */
    uint8_t                 _pad50[0x08];
    uint32_t                transparent; /* +0x58 */
    uint8_t                 mode;        /* +0x5C ('r' = 0x72, 'w' = 0x77) */
    uint8_t                 _pad5D[0x07];
};
static_assert(sizeof(H3ZlibGzStream) == 0x64, "H3ZlibGzStream size matches malloc(0x64) in 0x00606265");
static_assert(offsetof(H3ZlibGzStream, z_err) == 0x38, "z_err offset");
static_assert(offsetof(H3ZlibGzStream, file) == 0x40, "file offset");
static_assert(offsetof(H3ZlibGzStream, mode) == 0x5C, "mode offset");

/*
 * H3GZipStream (vtable 0x0063E74C, sizeof = 0x08)
 * Allocated on stack in SaveGame (0x004BF0BE) or heap in Load header reader (0x004BC804).
 */
struct H3GZipStream {
    H3_STRM_PTR32(void)           vtable;    /* +0x00 -> 0x0063E74C */
    H3_STRM_PTR32(H3ZlibGzStream) gz_handle; /* +0x04 -> returned by 0x00606220 */
};
static_assert(sizeof(H3GZipStream) == 0x08, "H3GZipStream size");

/*
 * Save file leading header read at 0x004BC850..0x004BC87C:
 *   vtable->Read(header, 8);      // "H3SVG\0.."
 *   vtable->Read(&version, 4);    // <= 0x2A (42)
 */
struct H3SaveFilePrefix {
    char     magic[8]; /* +0x00: "H3SVG" zero-padded */
    uint32_t version;  /* +0x08: max 0x2A (42) */
};
static_assert(sizeof(H3SaveFilePrefix) == 0x0C, "H3SaveFilePrefix size");

#pragma pack(pop)

/* ============================================================================
 * 4. Function Pointer Typedefs (32-bit x86 target ABI reference)
 * ============================================================================ */
#if defined(_MSC_VER) && !defined(_WIN64)
  typedef uint8_t (__thiscall* PFN_GameState_SaveGame)(
      void* game_state, const char* name, uint8_t append_ext,
      uint8_t skip_adv_check, uint8_t compress, uint8_t use_data_dir);
  typedef H3GZipStream* (__thiscall* PFN_H3GZipStream_Ctor)(
      H3GZipStream* self, const char* path, const char* mode);
  typedef void (__thiscall* PFN_H3GZipStream_Dtor)(H3GZipStream* self);
  typedef uint32_t (__thiscall* PFN_H3GZipStream_Read)(
      H3GZipStream* self, void* buf, uint32_t len);
  typedef uint32_t (__thiscall* PFN_H3GZipStream_Write)(
      H3GZipStream* self, const void* buf, uint32_t len);
#endif

} /* namespace h3_c4 */
