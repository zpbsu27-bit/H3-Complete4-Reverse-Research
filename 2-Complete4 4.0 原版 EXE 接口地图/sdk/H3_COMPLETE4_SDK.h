#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0
 * Umbrella Developer SDK Header (CONFIRMED-CONFIRMED)
 *
 * Target: Heroes3.exe (PE32/x86, 2,732,032 bytes, ImageBase = 0x00400000)
 * FileVersion: 4.0.0.0, Linker: 6.0
 * 
 *
 * Usage:
 *   - For 32-bit in-process plugins/hooks: include directly (pointers are native T*).
 *   - For 64-bit host/static layout checking: compile with -DH3_USE_PTR32.
 *
 * Strict desensitization: no local paths, no dates/timestamps.
 */

#include "H3_COMPLETE4_STRUCTS_V2.h"
#include "H3_COMPLETE4_ENTITIES.h"
#include "H3_COMPLETE4_COMBAT_STRUCTS.h"
#include "H3_COMPLETE4_TABLES.h"
#include "H3_COMPLETE4_UI_STRUCTS.h"
#include "H3_COMPLETE4_STREAM_STRUCTS.h"
#include "H3_COMPLETE4_RENDER_ASSETS.h"
#include "H3_COMPLETE4_H3HD_HOTPATHS.h"
