#pragma once
/*
 * Heroes of Might and Magic III Complete 4.0
 * Audited H3HD Hot-Path Boundaries, VTables & Critical Engine Hooks
 *
 * Target: Heroes3.exe (PE32/x86, ImageBase = 0x00400000)
 * NOTE: Compile-time syntax check does NOT prove runtime ABI equivalence.
 *       Functions marked [CONFIRMED_R8] or callback entries require dynamic
 *       verification before production hooking.
 */

#include <cstdint>

namespace h3c4 {
namespace hotpath {

/* Verified Import Address Table (IAT) & Key Globals */
constexpr uint32_t IAT_XDD_DirectDrawCreate           = 0x0063A018u; /* xdd.dll!DirectDrawCreate */
constexpr uint32_t IAT_OLE32_CoInitialize             = 0x0063A448u; /* ole32.dll!CoInitialize (call @ 0x004988D3) */
constexpr uint32_t IAT_SMACK_SmackToBufferRect        = 0x0063A46Cu; /* smackw32.dll!_SmackToBufferRect@8 */
constexpr uint32_t VA_COM_CoInitializeCallsite        = 0x004988D3u;
constexpr uint32_t VA_CoreInit_Call_00525E80          = 0x00408BD8u;
constexpr uint32_t VA_AI_InitHeroMovementCostTable    = 0x00525E80u; /* __thiscall ret 0x04 [LIVE_PASS_R2] re-verified @ ret_site 0x00408BDD */
constexpr uint32_t VA_MapDir_DispatchDirection        = 0x00480380u; /* __thiscall ret 0x10 [LIVE_PASS][REPLACE_VISUAL_SUBPATH] AdvMgr::MoveHeroStep (>7 check @ 0x0048038D; writes hero coords @ 0x4803F7/FA) */
constexpr uint32_t VA_AdvManager_MoveHeroStep         = 0x00480380u; /* alias for VA_MapDir_DispatchDirection [REPLACE_VISUAL_SUBPATH] */
constexpr uint32_t VA_MapState_SetRedrawFlag_0049D9AA = 0x0049D9AAu; /* mov dword [0x006989C0], 1 */
constexpr uint32_t VA_Smacker_UpdateVideoRect         = 0x005979D0u;
constexpr uint32_t VA_Town_InitBuildingMasks_44Loop    = 0x005C08C0u; /* 44 entries, reads 0x006A8BB8 */
constexpr uint32_t VA_CRT_chdir_22Callsites           = 0x006194D0u; /* 22 direct call rel32 sites */
constexpr uint32_t VA_CRT_SEH_FrameHandler_00616F71   = 0x00616F71u; /* MSVC6 __CxxFrameHandler */
constexpr uint32_t VA_H3WindowManager_ModalCbInvoke   = 0x00602696u; /* call dword [ebp+0x0C] inside ShowDialogModal */
constexpr uint32_t DPLAY_TIMEOUT_MS_CONST             = 0x7530u;     /* 30,000 ms (0x7531 not present) */

/* Primary Render Boundaries */
constexpr uint32_t VA_DDraw_ErrorHandler              = 0x006006E0u; /* ret 0x04 [EXE_VERIFIED] 31 error-branch callers; NOT InitDirectDrawAndSurfaces or RestoreSurfaces */
constexpr uint32_t VA_DDraw_RestoreAllSurfaces        = 0x006013A0u; /* [EXE_VERIFIED] restores 5 DDraw surfaces (3 callers in 0x6001D0 on DDERR_SURFACELOST) */
constexpr uint32_t VA_DDraw_FlipOrBlitPrimary         = 0x006001D0u; /* __fastcall ret 0x0C (12 callers: 3 in 0x5FFE70 + 9 in MouseMgr 0x50D08F..0x50D4B6) */
constexpr uint32_t VA_H3WindowManager_UpdateScreen      = 0x00602BD0u; /* __thiscall ret 0x10 */
constexpr uint32_t VA_H3WindowManager_CaptureTransitionSnapshot = 0x00602CC0u; /* __thiscall ret 0x10 [REPLACE_VISUAL_SUBPATH] writes [WinMgr+0x4C], zero DDraw */
constexpr uint32_t VA_H3WindowManager_SaveScreenRect    = VA_H3WindowManager_CaptureTransitionSnapshot; /* compat alias */
constexpr uint32_t VA_H3WindowManager_CrossFadeFromSnapshot = 0x00602DC0u; /* __thiscall ret 0x14 [REPLACE_VISUAL_SUBPATH] paired with 0x602CC0 */
constexpr uint32_t VA_H3WindowManager_PresentRectFlags  = VA_H3WindowManager_CrossFadeFromSnapshot; /* compat alias */
constexpr uint32_t VA_H3WindowManager_FadeScreen        = 0x006032E0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3WindowManager_PresentDDrawRect  = 0x005FFE70u; /* __fastcall ECX=const RECT* ret 0x00 [LIVE_PASS][REPLACE_VISUAL_SUBPATH] skip 0x5FFEB8->0x6001C7 (stack-balanced); preserve persistent WinMgr+0x40 & 0x6AAC70 */
constexpr uint32_t VA_AdvManager_UpdateAdvMapViewport   = 0x0040F270u; /* __thiscall ret 0x08 (2 unused stack args) */
constexpr uint32_t VA_AdvManager_DrawBorder             = 0x0040F2F0u; /* __thiscall ret 0x00 (4-corner border DEF) */
constexpr uint32_t VA_AdvManager_DrawWorld              = 0x0040F3F0u; /* __thiscall ret 0x14 [LIVE_PASS][REPLACE_VISUAL_SUBPATH] dual seams: DW1 0x40F478->0x40F6ED, DW2 0x40F710->0x40F769 (9 passes + border) */
constexpr uint32_t VA_AdvManager_UpdateTileAtPos        = 0x0040F870u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_AdvManager_DrawMinimap            = 0x00412C40u; /* __thiscall ret 0x18 [EXE_VERIFIED] updates minimap [AdvMapDlg+0x4C] (NOT terrain scroll) */
constexpr uint32_t VA_AdvManager_DrawViewport           = VA_AdvManager_DrawMinimap; /* legacy alias */
constexpr uint32_t VA_AdvManager_DrawViewportAtCurrent  = 0x00413790u; /* __thiscall ret 0x14 */
constexpr uint32_t VA_AdvManager_UpdateBottomRightInfo  = 0x00415DE0u; /* __thiscall ret 0x0C [EXE_VERIFIED] bottom-right info box (NOT terrain anim clock; palette anim is 9x 0x47BCD0 in 0x4ED490) */
constexpr uint32_t VA_AdvManager_DrawAdvMapFrame        = 0x00417420u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_AdvManager_DrawActiveHeroOverlay  = 0x0047FC80u; /* __thiscall ret 0x00 [LIVE_PASS][REPLACE_VISUAL_SUBPATH] keeps 0x47FF62..0x47FFD9 frame step + horse/boat audio */
constexpr uint32_t VA_AdvManager_ObjectVisitTransition  = 0x004ACBB0u; /* __thiscall ret 0x04 (screen/audio transition; native RNG call 0x4ACBDC -> 0x50B230; not safe to skip whole) */
constexpr uint32_t VA_AdvManager_DispatchObjectVisit    = 0x004ACCA0u; /* __thiscall ret 0x0C [LIVE_PASS] true map object visit dispatch (ret_site 0x0042FE72) */
constexpr uint32_t VA_AdvDlg_UpdateHeroListScroll       = 0x004032E0u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_AdvDlg_UpdateTownListScroll       = 0x00403420u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_AdvDlg_DrawHeroListSlot           = 0x00403560u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_AdvDlg_UpdateResourceBar          = 0x00403F00u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_CombatStack_Draw                  = 0x0043E140u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_Army_CalcStackMorale              = 0x0044B100u; /* __thiscall ret 0x18 [LIVE_PASS] */
constexpr uint32_t VA_CombatManager_Open                = 0x00462A20u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_CombatManager_HitTestHex          = 0x004647A0u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_CombatManager_DrawBackground      = 0x00493CF0u; /* __thiscall ret [LIVE_PASS] */
constexpr uint32_t VA_CombatManager_PlayMultiStackAnim  = 0x00468990u; /* __thiscall ret 0x08 [CONFIRMED_R8] */
constexpr uint32_t VA_CombatManager_LogDamageAndKills   = 0x00469A90u; /* __thiscall ret 0x14 [CONFIRMED_R8] */
constexpr uint32_t VA_CombatManager_UpdateOrShowUI      = 0x00494440u; /* __thiscall ret 0x18 [LIVE_PASS][REPLACE_VISUAL_SUBPATH] keeps 0x46A4A0 gate, 0x494A62 poll, 0x494ACE..0x494B05 pacing, 0x473290 sync, +0x13D30 dirty */
constexpr uint32_t VA_CombatManager_RedrawDirtyStacks   = 0x00495BF0u; /* __thiscall ret [LIVE_PASS] */
constexpr uint32_t VA_CombatManager_PlaySpellEffect     = 0x00496840u; /* __thiscall ret 0x10 */
constexpr uint32_t VA_TownManager_DrawTownScene         = 0x005D5410u; /* __thiscall ret [LIVE_PASS] */
constexpr uint32_t VA_ResourceBar_ctor                  = 0x00558BA0u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_ResourceBar_Update                = 0x00558F20u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_H3Font_DrawText                   = 0x004B5490u; /* __thiscall ret 0x24 (9 stack args) [LIVE_PASS] */
constexpr uint32_t VA_H3Font_MeasureWrappedTextLines    = 0x004B5820u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_H3Font_MeasureLineWidth           = 0x004B5920u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3Font_MeasureMaxLineWidth        = 0x004B5990u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_MouseManager_SetCursor            = 0x0050CCA0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_MouseManager_HideCursor           = 0x0050D540u; /* __thiscall ret */
constexpr uint32_t VA_MouseManager_ShowCursor           = 0x0050D5B0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3DlgDef_SetFrame                 = 0x004EAFF0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_ForceFeedback_StartEffect         = 0x004B69F0u; /* [EXE_VERIFIED] calls IFC20.dll force-feedback IAT 0x63A074/78/7C; NOT BinkVideo */

/* Event, Dialog & Modal Callback Hook Points */
constexpr uint32_t VA_H3WindowManager_AddDialog         = 0x006023B0u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_H3WindowManager_RemoveDialog      = 0x006024A0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3WindowManager_ShowDialogModal   = 0x00602520u; /* __thiscall ret 0x0C */
constexpr uint32_t VA_H3WindowManager_ShowTooltipDialog = 0x00602A40u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3BaseDlg_ctor                    = 0x005FE9F0u; /* __thiscall ret 0x14 */
constexpr uint32_t VA_H3BaseDlg_dtor                    = 0x005FEA80u; /* __thiscall (shares this+0x44 bg buffer) */
constexpr uint32_t VA_H3BaseDlg_Show                    = 0x005FEAE0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3BaseDlg_Hide                    = 0x005FEC60u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3BaseDlg_AddItem                 = 0x005FECB0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3BaseDlg_RemoveItem              = 0x005FED60u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3BaseDlg_ProcFocusedItem         = 0x005FEDE0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3BaseDlg_DispatchMsg             = 0x005FEE40u; /* __thiscall ret 0x10 */
constexpr uint32_t VA_H3BaseDlg_EnableItemFlags         = 0x005FEED0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3BaseDlg_DisableItemFlags        = 0x005FEF60u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3BaseDlg_GetItemById             = 0x005FEFF0u; /* __thiscall ret 0x04 [LIVE_RET_OBSERVED] item lookup (retSite=0x004FBA9C) */
constexpr uint32_t VA_H3BaseDlg_Redraw                  = 0x005FF020u; /* __thiscall vtable[5] ret 0x0C [LIVE_PASS][REPLACE_VISUAL_SUBPATH] calls 0x4ED490 Input::Poll, 0x597740 Video::DoFrame & 0x602BD0 (retSite=0x005FEBD4); DO NOT SKIP WHOLE */
constexpr uint32_t VA_H3BaseDlg_CaptureBackground       = 0x005FF100u; /* __thiscall [LIVE_PASS][REPLACE_VISUAL_SUBPATH] internal 0x5FF124; shares this+0x44; only null on full GPU UI takeover */
constexpr uint32_t VA_H3BaseDlg_CaptureBgInternal       = 0x005FF124u; /* internal entry inside CaptureBackground */
constexpr uint32_t VA_H3BaseDlg_RestoreBackground       = 0x005FF1C0u; /* __thiscall [LIVE_PASS] reads this+0x44 */
constexpr uint32_t VA_H3BaseDlg_MoveDlg                 = 0x005FF240u; /* __thiscall updates this+0x44 */
constexpr uint32_t VA_H3BaseDlg_GetItemIdAtPoint        = 0x005FF3B0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3BaseDlg_SetFocusItem            = 0x005FF490u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3BaseDlg_SetDisabledRefCount     = 0x005FF5B0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3DlgTextPcx_Draw                 = 0x005BAC50u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_H3DlgItem_Proc                    = 0x005FE4F0u; /* __thiscall ret 0x04 */
constexpr uint32_t VA_H3DlgItem_SendCommand             = 0x005FE7C0u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_WndProc_Main                      = 0x004F7C00u; /* __stdcall ret 0x10 [LIVE_PASS] */
constexpr uint32_t VA_ExecutiveManager_AddManager       = 0x004B0B20u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_ExecutiveManager_RemoveManager    = 0x004B0BF0u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_ExecutiveManager_RunModalManager  = 0x004B0C70u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_InputManager_ClearEventQueue      = 0x004EC570u; /* __thiscall ret [LIVE_PASS] */
constexpr uint32_t VA_InputManager_PopEvent             = 0x004EC590u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_InputManager_GetEventAndTranslate = 0x004EC640u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_InputManager_PushMouseMoveEvent   = 0x004ECC00u; /* __thiscall ret [LIVE_PASS] */
constexpr uint32_t VA_InputManager_Poll                 = 0x004ED490u; /* __thiscall ret 0x00 [LIVE_PASS] */
constexpr uint32_t VA_Video_Tick                        = 0x00597740u; /* called by H3BaseDlg::Redraw (0x005FF020) before refresh */
constexpr uint32_t VA_Pcx16_RebindPixelBuffer           = 0x0044E250u; /* [LIVE_PASS] rebinds WinMgr+0x40 & 0x6AAC70 when keep_buffer=1 */
constexpr uint32_t VA_MouseManager_GetClientCursorPos   = 0x0050D500u; /* __thiscall ret 0x08 [LIVE_PASS] */

/* Modal combat callbacks (__fastcall ecx=H3Msg* -> int ret, invoked @ 0x00602696) */
constexpr uint32_t VA_CB_SelectSacrificeTarget1         = 0x005A2D00u; /* reg@0x0059F32A */
constexpr uint32_t VA_CB_SelectSacrificeTarget2         = 0x005A2E90u; /* reg@0x0059F349 */
constexpr uint32_t VA_CB_SelectTeleportStack            = 0x005A3570u; /* reg@0x0059F15F */
constexpr uint32_t VA_CB_SelectTeleportDestHex          = 0x005A37D0u; /* reg@0x0059F17E */

/* Resource Cache Boundaries */
constexpr uint32_t VA_H3Resource_ctor                   = 0x00558720u; /* __thiscall ret 0x08 */
constexpr uint32_t VA_H3Resource_Deref                  = 0x0055D0F0u; /* vtable[1] (+0x04), ret */
constexpr uint32_t VA_H3LoadedDef_Deref                 = 0x0055D1A0u; /* vtable 0x63D6B0 slot 1, ret [CONFIRMED_R8] */
constexpr uint32_t VA_DEFGroup_GetSize                  = 0x0047BD50u; /* vtable 0x63D6B0 slot 2, returns 0x38 */
constexpr uint32_t VA_DEFFrame_GetBufferEnd             = 0x0047C560u; /* vtable 0x63D6BC slot 2, returns [ecx+0x1C]+0x48 */
constexpr uint32_t VA_H3Pcx16_GetTotalSize              = 0x0044E240u; /* __thiscall ret, returns [ecx+0x1C]+0x38 */
constexpr uint32_t VA_H3ResourceManager_LoadPcx8        = 0x0055A800u; /* __thiscall ecx=name, ret [LIVE_PASS] */
constexpr uint32_t VA_H3ResourceManager_LoadPcx16       = 0x0055AFD0u; /* __thiscall ecx=name, ret (ctor 0x44E050) */
constexpr uint32_t VA_H3ResourceManager_LoadPalette16   = 0x0055B3E0u; /* __thiscall ecx=name, ret (0x21C B H3Palette565) */
constexpr uint32_t VA_H3ResourceManager_LoadFont        = 0x0055BB00u; /* __thiscall ecx=name, ret (0x1260 B H3Font) [LIVE_PASS] */
constexpr uint32_t VA_H3ResourceManager_LoadTextFile    = 0x0055BDD0u; /* __fastcall ecx=name, ret 0x00 [LIVE_PASS] 8th cached loader (retSite=0x005B90FA) */
constexpr uint32_t VA_H3ResourceManager_LoadTextTable   = 0x0055C0A0u; /* __thiscall ecx=name, ret (0x34 B H3TextTable) */
constexpr uint32_t VA_H3ResourceManager_LoadWav         = 0x0055C720u; /* __thiscall ecx=name, ret (type 0x20 H3WavFile) [LIVE_PASS] */
constexpr uint32_t VA_H3ResourceManager_GetSprite       = 0x0055C7B0u; /* __thiscall ecx=defName, ret ("GetSprite") [LIVE_PASS] */
constexpr uint32_t VA_H3ResourceTree_Insert             = 0x0055DBC0u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_H3ResourceTree_Find               = 0x0055E330u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_H3Lod_FindEntry                   = 0x004FAA70u; /* __thiscall ret 0x04 [LIVE_PASS] */
constexpr uint32_t VA_H3Lod_LoadEntry                   = 0x004FAB20u; /* __thiscall ret 0x08 [LIVE_PASS] */
constexpr uint32_t VA_Zlib_UncompressWrapper            = 0x00606BE0u; /* __thiscall ret 0x08 [LIVE_PASS] */

/* Critical Native RNG, Teardown & Net Sync Boundaries (DO NOT REPLACE) */
constexpr uint32_t VA_CRT_rand                          = 0x00617E5Cu; /* 85 direct callsites */
constexpr uint32_t VA_RNG_RandRange                     = 0x0050B230u; /* 225 direct callsites */
constexpr uint32_t VA_RNG_Seed                          = 0x0050C5F0u; /* 12 direct callsites */
constexpr uint32_t VA_RandomRangeSelector_PopRandom     = 0x0050C740u; /* 13 direct callsites */
constexpr uint32_t VA_GlobalResourceVecs_ClearAll       = 0x00434590u; /* sole caller 0x004F36F4 (FatalTerminate) */
constexpr uint32_t VA_NetManager_BroadcastPacket        = 0x00482390u;
constexpr uint32_t VA_NetManager_ProcessNetworkQueue    = 0x004F2CE0u;
constexpr uint32_t VA_NetManager_SendPacketToPlayer     = 0x005545F0u;
constexpr uint32_t VA_GameState_SaveGameToFile          = 0x004BEEA0u; /* __thiscall ret 0x14 */

/* VTables (0x0063A5E4: 9 slots + 2 sentinels 0x63A608/0x63A60C + 15-slot table @ 0x63A610) */
constexpr uint32_t VT_Root44_9SlotsBase                = 0x0063A5E4u;
constexpr uint32_t VT_Root44_15SlotsTable               = 0x0063A610u;
constexpr uint32_t VT_H3LoadedDef                       = 0x0063D6B0u; /* 3 slots */
constexpr uint32_t VT_H3LoadedDefFrame                  = 0x0063D6BCu; /* 3 slots */
constexpr uint32_t VT_H3Resource                        = 0x00640FFCu; /* 3 slots */
constexpr uint32_t VT_ResourceBar                       = 0x00641024u; /* 1 slot */
constexpr uint32_t VT_H3TextFile                        = 0x00642D98u; /* 3 slots [EXE_VERIFIED] ctor 0x005BBBA0 (line-based TXT) */
constexpr uint32_t VT_H3TextTable                       = 0x00642DA4u; /* 3 slots [EXE_VERIFIED] ctor 0x005BBE70 (tab-delimited TXT; NOT H3TextFile) */
constexpr uint32_t VT_H3DlgEdit                         = 0x00642D40u; /* 19 slots, size 0x70 [EXE_VERIFIED] (was mislabeled H3DlgTextPcx) */
constexpr uint32_t VT_H3DlgTextPcx                      = 0x00642DE8u; /* size 0x54 [EXE_VERIFIED] true H3DlgTextPcx (ctor 0x005BC760) */
constexpr uint32_t VT_H3DlgItem                         = 0x00643C90u; /* 13 slots */
constexpr uint32_t VT_H3BaseDlg                         = 0x00643CC4u; /* 9 slots [LIVE_PASS] */
constexpr uint32_t VT_InputManager                      = 0x0063FE10u; /* 3 slots [LIVE_PASS] */
constexpr uint32_t VT_MouseManager                      = 0x00640028u; /* 4 slots [LIVE_PASS] */
constexpr uint32_t VT_SoundManager                      = 0x0063FE54u; /* 3 slots [LIVE_PASS] */
constexpr uint32_t VT_AdvManager                        = 0x0063A678u; /* 3 slots [LIVE_PASS] */
constexpr uint32_t VT_CombatManager                     = 0x0063D3E8u; /* 3 slots [LIVE_PASS] */
constexpr uint32_t VT_TownManager                       = 0x00643720u; /* 3 slots [LIVE_PASS] */
constexpr uint32_t VT_HeroWindowManager                 = 0x00643D4Cu; /* 3 slots [LIVE_PASS] */

/* Audited Safe Visual-Subpath Seams (M22 P0 Counterexamples; DO NOT SKIP WHOLE ENTRYPOINTS) */
constexpr uint32_t VA_MoveHeroStep_SkipVisualBegin      = 0x00480481u; /* inside 0x480380: sw per-frame interp redraw */
constexpr uint32_t VA_MoveHeroStep_SkipVisualEnd        = 0x004805A3u; /* inclusive; resume cleanup @ 0x4805A4 */
constexpr uint32_t VA_MoveHeroStep_ResumeCleanup        = 0x004805A4u;
constexpr uint32_t VA_CombatUI_SkipBgBlitBegin          = 0x00494476u; /* inside 0x494440: bg copy */
constexpr uint32_t VA_CombatUI_SkipBgBlitEnd            = 0x004945C4u;
constexpr uint32_t VA_CombatUI_SkipRasterBegin          = 0x004945D5u; /* 11-row CPU raster (MUST keep 0x494A62 poll) */
constexpr uint32_t VA_CombatUI_KeepInputPollSite        = 0x00494A62u; /* call 0x004ED490 */
constexpr uint32_t VA_CombatUI_SkipRasterEnd            = 0x00494AA3u;
constexpr uint32_t VA_DrawHeroOverlay_SkipVisualBegin   = 0x0047FCADu; /* inside 0x47FC80: MUST start AFTER 0x47FCAC push ebx (paired with 0x47FF68 pop ebx) */
constexpr uint32_t VA_DrawHeroOverlay_SkipVisualEnd     = 0x0047FF61u;
constexpr uint32_t VA_DrawHeroOverlay_ResumeAudioStep   = 0x0047FF62u; /* AdvMgr+0x200 frame step + 0x599E80/0x59A210 */
constexpr uint32_t VA_PresentRect_SkipDDrawBegin        = 0x005FFEB8u; /* inside 0x5FFE70: Unlock/sw-cursor/Blt/Lock -> jmp 0x006001C7 (0x5FFEB2 jle 0x6001C7) */
constexpr uint32_t VA_PresentRect_SkipDDrawEnd          = 0x006001C6u; /* inclusive end before 0x006001C7 epilogue (fixed from legacy 0x00600163) */
constexpr uint32_t VA_PresentRect_SkipDDrawResume       = 0x006001C7u; /* pop esi; mov esp,ebp; pop ebp; ret */
constexpr uint32_t VA_PresentRect_RebindSiteA           = 0x0060018Au; /* 0x44E250 WinMgr+0x40 rebind */
constexpr uint32_t VA_PresentRect_RebindSiteB           = 0x006001ADu; /* 0x44E250 0x6AAC70 rebind */
constexpr uint32_t VA_DrawWorld_Skip8LayerBegin         = 0x0040F478u; /* Seam-DW1 inside 0x40F3F0: jmp 0x40F6ED (skips 8 passes, ESP delta=0) */
constexpr uint32_t VA_DrawWorld_Skip8LayerEnd           = 0x0040F6ECu; /* Seam-DW1 inclusive end before 0x40F6ED */
constexpr uint32_t VA_DrawWorld_KeepHeroStepBegin       = 0x0040F6EDu; /* MUST preserve 0x40F6ED..0x40F70F */
constexpr uint32_t VA_DrawWorld_KeepHeroStepEnd         = 0x0040F70Fu;
constexpr uint32_t VA_DrawWorld_Skip9thPassBegin        = 0x0040F710u; /* Seam-DW2 inside 0x40F3F0: jmp 0x40F769 (skips 9th pass + border, ESP delta=0) */
constexpr uint32_t VA_DrawWorld_Skip9thPassEnd          = 0x0040F768u; /* Seam-DW2 inclusive end before 0x40F769 */
constexpr uint32_t VA_SleepWithPump_YieldSeam           = 0x004F83B1u; /* inside 0x4F82F0 (WaitUntil): busy-spin js -> Sleep(1) yield; PollInput @ 0x004F83A3 */
constexpr uint32_t VA_WaitDuration_Entry                = 0x004F83C0u; /* WaitDuration: inlines busy-wait (does NOT call 0x4F82F0); PollInput @ 0x004F8475 */
constexpr uint32_t VA_IdleTick_YieldSeam                = 0x004F804Cu; /* inside 0x4F7FB0: AI calls inline; NEVER unconditional Sleep(1) */
constexpr uint32_t VA_CRT_pnhHeap                       = 0x006AB800u; /* MSVC6 _pnhHeap OOM callback slot (0x00404BD0 is std::string::_Copy, NOT OOM) */

/* R3 P0 Production Seams (EXE-Verified Bytes & Targets) */
constexpr uint32_t VA_MouseMgr_DrawCursor               = 0x0050CD90u; /* __thiscall ret 0x04; 9x 0x6001D0 calls (0x50D08F..0x50D4B6) */
constexpr uint32_t VA_MouseMgr_SkipDDrawSeam_S2         = 0x0050CDD1u; /* orig: 74 06 -> patch: 90 90 (safe exit via LeaveCriticalSection + SEH @ 0x50D4E7) */
constexpr uint32_t VA_Video_BinkSkipPrimaryBlt_S3       = 0x00597BE4u; /* orig: A1 C0 AC 6A 00 -> patch: EB 69 90 90 90 (jmp 0x597C4F, skips Primary->Blt @ 0x597C1D) */
constexpr uint32_t VA_DDraw_SetDisplayMode_S4           = 0x006003C0u; /* intercept to block fullscreen 16bpp mode switch on Alt+Tab */
constexpr uint32_t VA_InputMgr_PopMsg_EmptyYield        = 0x004EC61Au; /* orig: 89 75 E0 89 75 E8 (6B); empty-queue branch for MsgWaitForMultipleObjects (<=8ms SP / <=4ms MP) */
constexpr uint32_t VA_AdvMgr_ScrollMap                  = 0x0040A160u; /* writes AdvMgr+0xE4/+0xE6 -> 0x412C40 */
constexpr uint32_t VA_AdvMgr_CenterOnTile               = 0x0040A4B0u; /* writes AdvMgr+0xE4/+0xE6 -> 0x412C40 */
constexpr uint32_t VA_AdvMgr_MinimapClick               = 0x004196C0u; /* writes AdvMgr+0xE4/+0xE6 -> 0x412C40 -> 0x40F3F0 */
constexpr uint32_t VA_Palette_Rotate                    = 0x0047BCD0u; /* called 9x inside 0x4ED490 (110ms/200ms water/lava/portal anim) */
constexpr uint32_t VA_Net_PumpAndKeepalive              = 0x005546B0u; /* called by 0x4ED490 every 60ms (+0x3C) */
constexpr uint32_t VA_DirectPlay_ReceivePump            = 0x00552B60u; /* IDirectPlay4::Receive (+0x88) -> g_NetQueue (0x69D630) */
constexpr uint32_t VA_AsyncCursorThread_Proc            = 0x00577740u; /* 41ms async cursor thread calling MouseMgr->0x50D680->0x50CD90 (NOT h3m scanner) */
constexpr uint32_t VA_AsyncCursorThread_Start           = 0x00577790u; /* creates event 0x69FDD0 & thread 0x69FDCC */
constexpr uint32_t VA_AsyncCursorThread_Stop            = 0x00577810u; /* SetEvent + WaitForSingleObject(INFINITE) + CloseHandle; call BEFORE teardown */
constexpr uint32_t VA_Global_MultiplayerFlag            = 0x0069954Cu; /* gbMultiplayer (275 refs; NOT TownManager) */
constexpr uint32_t VA_Global_AsyncCursorQuitFlag        = 0x00699608u; /* BYTE quit flag checked by 0x577740 */
constexpr uint32_t VA_Global_MouseDrawGuard             = 0x0069CA22u; /* BYTE reentry guard checked at 0x50CDC3 */
constexpr uint32_t VA_Global_NetQueue                   = 0x0069D630u; /* global DirectPlay receive queue */
constexpr uint32_t VA_Global_NetSession                 = 0x0069D808u; /* DirectPlay_Session* (IDirectPlay4* at +0x2C) */
constexpr uint32_t VA_Global_AsyncCursorThreadHandle    = 0x0069FDCCu; /* HANDLE for 0x577740 */
constexpr uint32_t VA_Global_AsyncCursorEvent           = 0x0069FDD0u; /* HANDLE wake/stop event for 0x577740 */

/* R4 P0/P1 Production Seams & Small-Window Launch (EXE-Verified Bytes & Targets) */
constexpr uint32_t VA_Global_FullScreenFlag             = 0x006987B8u; /* g_FullScreen; set 0 at CREATE_SUSPENDED for zero-flash windowed launch */
constexpr uint32_t VA_Startup_SkipFullscreenFlagPatch   = 0x0050B370u; /* orig: 23 F1 -> patch: 33 F6 (prevents registry overwrite of g_FullScreen) */
constexpr uint32_t VA_DDraw_Skip16bppDesktopCheck       = 0x006014A9u; /* orig: 0F 94 C0 -> patch: B0 01 90 (bypasses 16bpp desktop check in 0x601460) */
constexpr uint32_t VA_MouseMgr_SetCursor_OffscreenSeam_S2b = 0x0050D932u; /* [R6-1 LIVE_PASS] orig: A1 C4 AC 6A 00 -> patch: E9 CA 00 00 00 (jmp 0x0050DA01 LeaveCriticalSection, ESP delta=0) */
constexpr uint32_t VA_ResLod_OomNullCheckSite           = 0x0055C93Fu; /* orig: 8B 4E 14 83 C4 04 (after call 0x616ED2 @ 0x55C93A; insert NULL guard) */
constexpr uint32_t VA_ResLod_TempBufLeakSite            = 0x0055C9B7u; /* [R6-3] orig: 75 13 5F 5E 33 C0 (6B); free([ebp-0x20]) via 0x0060AB30; OOM stub MUST jmp 0x0055C9BD (NEVER 0x0055C9B9) */
constexpr uint32_t VA_CRT_callnewh                      = 0x00620F3Fu; /* invokes _pnhHeap (0x006AB800); live-verified in R4 */
constexpr uint32_t VA_H3BaseDlg_MoveDlg_ForceNullFastPath = 0x005FF2C7u; /* orig: 75 0F -> patch: 90 90 (forces null fast-path updating only +0x18/+0x1C, ESP delta=0) */
constexpr uint32_t VA_Combat_Draw_SkipSeam_CB1          = 0x0049448Cu; /* [R5-2 LIVE_PASS] orig: A0 C4 D7 69 00; stub clears [esi+0x13D30] if 0x69D7C4||0x69D7D4, calls 0x4ED490, jmps 0x494A74 (replaces bypassed R4 0x4944BE) */
constexpr uint32_t VA_Combat_Draw_ResumeTail_CB1        = 0x00494A74u; /* preserves 0x46A4A0 gate, 0x4ED490 poll, 0x473290 sync, +0x13D30 dirty clear */
constexpr uint32_t VA_Combat_DrawBg_SkipSeam_CB2        = 0x00493D0Eu; /* orig: 8B 96 B0 53 00 00 -> patch: E9 7C 01 00 00 90 (jmp 0x00493E8F, ESP delta=0) */
constexpr uint32_t VA_Combat_DrawBg_ResumeTail_CB2      = 0x00493E8Fu; /* sets [esi+0x53B8]=1; pop esi; ret */
constexpr uint32_t VA_Combat_RedrawDirtyStacks_CB3      = 0x00495BF0u; /* orig: 55 8B EC; default leave unpatched (delegated to CB4) or 55 -> C3 */
constexpr uint32_t VA_CombatStack_Draw_SkipSeam_CB4     = 0x0043E184u; /* orig: 8B 83 00 01 00 00 -> patch: E9 33 08 00 00 90 (jmp 0x0043E9BC, ESP delta=0) */
constexpr uint32_t VA_CombatStack_Draw_ResumeTail_CB4   = 0x0043E9BCu; /* SEH epilogue of CombatStack::Draw (ret 0x0C) */

/* R5 + R6 Sealed Production Seams (Town, Video, Viewport & Resource Fixups) */
constexpr uint32_t VA_MouseMgr_SetCursor_ResumeTail_S2b = 0x0050DA01u; /* push ebx; call [LeaveCriticalSection] epilogue */
constexpr uint32_t VA_Town_DrawScene_SkipSeam_TW1       = 0x005D541Au; /* [R5-1 LIVE_PASS] orig: B9 80 A9 03 00 -> patch: EB 18 90 90 90 (jmp 0x005D5434, skips 960KB rep stosd + 1X bg) */
constexpr uint32_t VA_Town_DrawScene_ResumeTail_TW1     = 0x005D5434u; /* call 0x004ED490 (InputManager::Poll) */
constexpr uint32_t VA_Town_BuildingSprite_Draw_TW2      = 0x005C2FF0u; /* __thiscall ret 0x08; orig: 55 8B EC 56 8B F1; keep [esi+0x04] curFrame advance */
constexpr uint32_t VA_Town_BuildingSprite_SkipVisual_TW2 = 0x005C3001u; /* [EXE_VERIFIED] orig: A1 FC 94 69 00 -> patch: E9 C9 02 00 00 (jmp 0x005C32CF, ESP delta=0; skips 7x 0x47BCF0 + 0x44FDB0) */
constexpr uint32_t VA_Town_BuildingSprite_HitMask_TW2   = 0x005C32CFu; /* drawHitMask check -> 0x0044FDF0 writing buildingId+1 into [TownDlg+0x50] */
constexpr uint32_t VA_Town_HitMask_HoverReadSite        = 0x005C77BAu; /* reads [TownDlg+0x50] 16-bit hit-ID buffer -> ds:0x006AA9E8 */
constexpr uint32_t VA_Town_HitMask_ClickReadSite        = 0x005D34A2u; /* reads [TownDlg+0x50] 16-bit hit-ID buffer -> 0x005D4AC0 */
constexpr uint32_t VA_Global_TownHoverBuildingId        = 0x006AA9E8u; /* current hovered town building ID (0..0x2B) */
constexpr uint32_t VA_ResLod_FailReturnTail             = 0x0055C9BDu; /* pop ebx; mov ecx,[ebp-0x0C]; safe resume target for OOM & leak stubs */
constexpr uint32_t VA_MouseMgr_DrawClamp800x600         = 0x0050CF3Eu; /* hardcoded 0x320/0x258 cursor draw clamp */
constexpr uint32_t VA_MouseMgr_VisibilityBound800x600   = 0x0050D77Bu; /* hardcoded 0x320/0x258 cursor visibility check (widen for AdvMap widescreen) */
constexpr uint32_t VA_WinMgr_MoveDlg_CenterClamp800x600 = 0x005FF26Bu; /* hardcoded 0x320/0x258 dialog centering clamp */

/* NOTE: Non-callable interior labels (DO NOT HOOK OR CALL):
 *   0x004D7369 -> interior jump label inside 0x004D7240
 *   0x004E3D30 -> mid-instruction byte inside 0x004E3D2F (parent 0x004E3CD0)
 *   0x004CC580 -> interior label inside 0x004CBD40
 */

/* ============================================================================
 * R7 Network & DirectPlay 4 Transport Shim Boundary (EXE_VERIFIED)
 * ============================================================================ */
constexpr uint32_t VA_CDPlay_Factory                    = 0x005555B0u; /* Recommended Transport Shim hook: creates 0xF4-byte CDPlay in g_NetSession (0x69D808) */
constexpr uint32_t VA_CDPlay_Vtable                     = 0x00640D04u; /* 40-slot vtable (+0x00..+0x9C); +0x80=Send(0x497560), +0x88=Receive(0x4975B0), +0x8C=FormatErr(0x497C50) */
constexpr uint32_t SIZE_CDPlay                          = 0x000000F4u;
constexpr uint32_t OFF_CDPlay_IDirectPlay4A             = 0x0000002Cu; /* IDirectPlay4A* COM interface pointer */
constexpr uint32_t OFF_CDPlay_LastHR                    = 0x00000040u; /* Last DirectPlay HRESULT; Receive returning false MUST set 0x887700BE on empty queue */
constexpr uint32_t OFF_CDPlay_InboundDeque              = 0x00000068u; /* +0x68..+0x94 std::deque<H3NetPacket*> */
constexpr uint32_t HR_DPERR_NOMESSAGES                  = 0x887700BEu; /* Checked at 0x00552D67 inside ReceivePumpInner (0x00552B60) */
constexpr uint32_t HR_DPERR_INVALIDPLAYER               = 0x88770096u; /* Triggers disconnect/0x3F6 cleanup in NetPacketFilter (0x00552DB0) */

constexpr uint32_t VA_Net_g_NetSession                  = 0x0069D808u; /* CDPlay* */
constexpr uint32_t VA_Net_g_NetQueue                    = 0x0069D630u;
constexpr uint32_t VA_Net_g_LocalDpid                   = 0x0069D608u;
constexpr uint32_t VA_Net_gbIsHost                      = 0x0069D804u;
constexpr uint32_t VA_Net_g_NetReentryLock              = 0x0069958Cu; /* ProcessNetworkQueue (0x4F2CE0) reentry lock */
constexpr uint32_t VA_Net_g_LastKeepaliveTick           = 0x0069D818u; /* 600,000 ms (0x927C0) periodic msgId=0x42F keepalive */

constexpr uint32_t VA_Net_BroadcastPacket               = 0x00482390u; /* forwards to SendPacketToPlayer(edx=0x7F) */
constexpr uint32_t VA_Net_SendPacketToPlayer            = 0x005545F0u; /* __fastcall(pkt, playerIdxOr7F) + (compress, guaranteed) */
constexpr uint32_t VA_Net_Retry5Send                    = 0x005533D0u; /* 6 attempts, 200ms Sleep, 15s (0x3A98) Retry/Cancel dlg 0x4F6530 */
constexpr uint32_t VA_Net_ReceivePumpOuter              = 0x005546B0u; /* Sole caller: 0x004ED62B inside InputMgr::Poll (0x004ED490) */
constexpr uint32_t VA_Net_ReceivePumpInner              = 0x00552B60u; /* Calls CDPlay::vtable+0x88 Receive */
constexpr uint32_t VA_Net_PopPacket                     = 0x00554400u; /* Dequeues from CDPlay+0x68 via 0x00553040 */
constexpr uint32_t VA_Net_ProcessQueue                  = 0x004F2CE0u; /* AdvMap/global network queue consumer */
constexpr uint32_t VA_Net_SendSaveGame                  = 0x004CB270u; /* orig.dat / data\diff.dat sender; 30s (0x7530) ACK timeout @ 0x004CB599 */
constexpr uint32_t VA_Net_ChatOnPacket                  = 0x00554A20u; /* Inbound msgId=0x3EC chat hook (calls 0x00553840 & chat.wav) */

constexpr uint32_t VA_NewScenarioDlg_Vtable             = 0x00641CD0u; /* LAN/Hotseat lobby & scenario select dialog */
constexpr uint32_t VA_NewScenarioDlg_Proc               = 0x00587D00u; /* Main lobby dialog proc (polls 0x554400 -> 0x5887A0) */
constexpr uint32_t VA_ChatEdit_VtableA                  = 0x00640E94u; /* H3ChatEdit / CombatChatEdit */
constexpr uint32_t VA_ChatEdit_VtableB                  = 0x00640ECCu;

#pragma pack(push, 1)
struct H3NetPacketHeader {
    int32_t  senderPlayerIdx; /* +0x00: ds:0x00699554 (-1 for system/keepalive) */
    uint32_t senderDpid;      /* +0x04: ds:0x0069D608 */
    uint32_t msgId;           /* +0x08: 0x3E8..0x436 */
    uint32_t totalSize;       /* +0x0C: total bytes incl. 20B header (>= 0x14) */
    uint32_t subTypeOrArg1;   /* +0x10: payload follows at +0x14 */
};
#pragma pack(pop)
static_assert(sizeof(H3NetPacketHeader) == 0x14, "H3NetPacketHeader size mismatch");

// ============================================================================
// R9-R12 Extended Seams: Non-Primary UI, Font/Media/Campaign, Combat FX, Map/AI/M23
// (All VAs and patch bytes independently verified against Heroes3.exe Complete 4.0)
// ============================================================================
namespace r9_r12 {

// --- R9: Non-Primary UI & Sub-Dialogs (VTables & Entrypoints) ---
constexpr uint32_t VA_Vtable_ScenarioSelectDlg   = 0x00641CACu;
constexpr uint32_t VA_Vtable_SystemOptionsDlg    = 0x00642468u;
constexpr uint32_t VA_Vtable_HeroDlg             = 0x0063EAE8u;
constexpr uint32_t VA_HeroDlg_Open               = 0x004E1A70u;
constexpr uint32_t VA_Vtable_HeroSwapDlg         = 0x00642428u;
constexpr uint32_t VA_Vtable_TownHallDlg         = 0x00643818u;
constexpr uint32_t VA_Vtable_MageGuildDlg        = 0x006437DCu;
constexpr uint32_t VA_Vtable_TavernDlg           = 0x00643980u;
constexpr uint32_t VA_Vtable_MarketResDlg        = 0x006439F8u;
constexpr uint32_t VA_Vtable_RecruitDlg          = 0x00640C7Cu;
constexpr uint32_t VA_Vtable_ShipyardDlg         = 0x00643908u;
constexpr uint32_t VA_Vtable_KingdomOverviewDlg  = 0x00640320u;
constexpr uint32_t VA_Vtable_QuestLogDlg         = 0x00640648u;
constexpr uint32_t VA_Vtable_ViewWorldDlg        = 0x00643C54u;
constexpr uint32_t VA_ViewWorld_Render           = 0x005FC4C0u;
constexpr uint32_t VA_AdvMap_SidebarInit         = 0x004032E0u; // __thiscall ret 0x0C
constexpr uint32_t VA_AdvMap_SidebarUpdate       = 0x00403940u; // __thiscall ret 0x04
constexpr uint32_t VA_AdvMap_DrawMinimapFull     = 0x00415DE0u; // __thiscall ret 0x0C (144x144 sw buffer)

// --- R10: Font, Audio/Video HD Replacement, Spellbook & Campaign ---
constexpr uint32_t VA_Vtable_H3Font              = 0x0063E5F4u;
constexpr uint32_t VA_H3Font_DrawChar            = 0x004B51A0u; // __thiscall ret 0x14
constexpr uint32_t VA_H3Font_GetMemSize          = 0x004B5250u; // __thiscall ret
constexpr uint32_t VA_H3Font_DrawText            = 0x004B5490u; // __thiscall ret 0x24 (57 callers)
constexpr uint32_t VA_H3Font_GetLinesCount       = 0x004B5820u; // __thiscall ret 0x08 (11 callers)
constexpr uint32_t VA_SoundMgr_OpenBgmStream     = 0x0059A6B0u;
constexpr uint32_t VA_SoundMgr_SetStreamVolume   = 0x0059B080u;
constexpr uint32_t VA_Bink_OpenWrapper           = 0x0044D5A0u;
constexpr uint32_t VA_Smack_OpenWrapper          = 0x00598790u;
constexpr uint32_t VA_Vtable_SpellbookDlg        = 0x00641DCCu;
constexpr uint32_t VA_SpellbookDlg_Ctor          = 0x0059BDF0u;
constexpr uint32_t VA_Global_SpellbookDlg        = 0x006A34ECu;
constexpr uint32_t VA_Vtable_CampaignSelectDlg   = 0x0063BC2Cu;
constexpr uint32_t VA_CampaignSelectDlg_Ctor     = 0x004590C0u;
constexpr uint32_t VA_Vtable_CampaignBriefingDlg = 0x0063BCA4u;
constexpr uint32_t VA_CampaignBriefingDlg_Ctor   = 0x0045DEE0u;
constexpr uint32_t VA_Vtable_CampaignMapSubCtrl  = 0x00645810u;

// --- R11: Combat FX & Siege 5 Visual-Skip Seams (delta ESP = 0, EXE-verified) ---
constexpr uint32_t VA_Combat_IsQuickOrHidden     = 0x0046A4A0u;
constexpr uint32_t VA_Combat_Projectile_Fn       = 0x0043F2C0u;
constexpr uint32_t VA_Combat_Projectile_SkipVA   = 0x0043F2F0u; // 0F 85 8D 05 00 00 -> E9 8E 05 00 00 90
constexpr uint32_t VA_Combat_Projectile_TargetVA = 0x0043F883u;
constexpr uint32_t VA_Combat_Catapult_Fn         = 0x00467A00u;
constexpr uint32_t VA_Combat_Catapult_SkipVA     = 0x00467A9Fu; // 8B 45 14 8B 75 08 -> E9 FA 02 00 00 90
constexpr uint32_t VA_Combat_Catapult_TargetVA   = 0x00467D9Eu;
constexpr uint32_t VA_Combat_ArrowTower_Fn       = 0x00468220u;
constexpr uint32_t VA_Combat_ArrowTower_SkipVA   = 0x004682BFu; // 8B 75 14 8B 45 0C -> E9 DA 03 00 00 90
constexpr uint32_t VA_Combat_ArrowTower_TargetVA = 0x0046869Eu;
constexpr uint32_t VA_Combat_SpellFX1_Fn         = 0x00496840u;
constexpr uint32_t VA_Combat_SpellFX1_SkipVA     = 0x0049684Du; // 0F 85 AD 01 00 00 -> E9 AE 01 00 00 90
constexpr uint32_t VA_Combat_SpellFX1_TargetVA   = 0x00496A00u;
constexpr uint32_t VA_Combat_SpellFX2_Fn         = 0x00496A10u;
constexpr uint32_t VA_Combat_SpellFX2_SkipVA     = 0x00496A21u; // 0F 85 1E 02 00 00 -> E9 1F 02 00 00 90
constexpr uint32_t VA_Combat_SpellFX2_TargetVA   = 0x00496C45u;
constexpr uint32_t VA_Table_SpellAnimTable       = 0x00641E08u; // 83 entries, stride 12B
constexpr uint32_t VA_Combat_TacticsPhase        = 0x00475ED0u;
constexpr uint32_t VA_Combat_BottomBarDispatch   = 0x00472A50u;
constexpr uint32_t VA_Combat_LogBarCtor          = 0x00472900u;
constexpr uint32_t VA_Global_CombatLogBar        = 0x00695000u;
constexpr uint32_t VA_Combat_QuickOrPostBattle   = 0x00477470u;
constexpr uint32_t VA_Hero_LevelUpDlg            = 0x004F8880u;

// --- R12: LOD, .h3m, RMG, Save/Load, AI Read-Only & M23 PE Identity ---
constexpr uint32_t VA_LOD_MountDefaultArchives   = 0x00559110u;
constexpr uint32_t VA_LOD_LookupResource         = 0x0055A250u;
constexpr uint32_t VA_H3M_LoadMap                = 0x004FC000u;
constexpr uint32_t VA_RMG_LoadTemplates          = 0x00537FF0u;
constexpr uint32_t VA_RMG_GenerateMap            = 0x00549CB0u;
constexpr uint32_t VA_SaveGame_Write             = 0x004BE3F0u; // H3SVG @ 0x00677D38, zlib 1.1.3
constexpr uint32_t VA_SaveGame_Read              = 0x004BC0E0u; // version 0x2A
constexpr uint32_t VA_AI_AdvMapPathEval          = 0x004B1530u; // read-only
constexpr uint32_t VA_AI_CombatTurnDecision      = 0x00424120u; // read-only
constexpr uint32_t VA_AI_CombatSpellEval         = 0x00436300u; // read-only
constexpr uint32_t PE_Complete4_FileSize         = 2732032u;
constexpr uint32_t PE_Complete4_TimeDateStamp    = 0x39B83835u;
constexpr uint32_t PE_Complete4_EntryPointRVA    = 0x0021A2B4u;
constexpr uint32_t PE_Complete4_SizeOfImage      = 0x002B6000u;
constexpr uint32_t PE_Complete4_CheckSum         = 0x002A540Cu;

} // namespace r9_r12

} /* namespace hotpath */
} /* namespace h3c4 */
