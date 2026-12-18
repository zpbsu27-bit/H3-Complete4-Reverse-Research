# 随机地图与策略AI

[返回函数目录](../函数接口.md)

| 地址 | 名称 | 确认状态 | 调用约定 / 退栈 | 参数 / 返回 | 功能与限制 |
|---|---|---|---|---|---|
| 0x00525E80 | AI_RunTurn_candidate | 历史确认（未逐项复核） | ECX token/object / ret 4；动态退栈 0x4 | one stack slot (player ID candidate) / not established | R65 observed RET4, caller return 0x408BDD; atlas RET4. Prior ledger zero invalid. Full semantic token ownership remains candidate. |
| 0x00427330 | AI::EvalHeroArmyFightValue | 历史推断 | __fastcall / ret 0x0000000C | (Hero* hero, int ctx, const Army* enemyArmy) / int | Copies hero army (+0x91, 14 dwords) and enemy army, applies AI handicap/hero multiplier (+0x47A) and victory-condition hero bonus (g_GameMgr+0x1F89C==5). |
| 0x004286E0 | sub_004286E0 | 历史推断 | __thiscall / ret |  / void | Disasm body ~38 bytes (ret). Callers: 0. Reads: +0x30. Writes: +0x30, +0x34, +0x38. Calls: 0x0060AB30. |
| 0x0042BA30 | sub_0042BA30 | 历史确认（未逐项复核） | __thiscall / ret 0x4 | (int a1) / int | Disasm body ~34 bytes (ret 0x4). Callers: 4. |
| 0x0042C5B0 | AI::TransferArmySlots | 语义候选 | __thiscall / ret |  / void | Transfers creature stacks between two armies ([this+0x00] and [this+0x04]) using Army::CountStacks(0x44ACC0) and Army::ClearSlot(0x44AB60). |
| 0x0042D690 | AI::MergeDuplicateStacksInArmy | 语义候选 | __thiscall / ret 0x18 | (Army* army, ...) / void | Merges identical creature type stacks across the 7 slots of army and clears merged slots via 0x44AB60. |
| 0x00433AA0 | AI::ScoreArtifactForPlayer | 历史推断 | __fastcall / ret | (const int* artPair, int playerIdx) / int | Iterates all heroes of playerIdx in g_GameMgr(0x6994E8)+0x20AD0 and evaluates artifact pair utility. |
| 0x00433B40 | AI::EquipBestBackpackArtifacts | 历史推断 | __thiscall / ret |  / void | Evaluates hero(ecx) equipped score(0x433BB0), iterates backpack backwards from Hero::GetLastBackpackSlot(0x4DBD90), attempts swap/equip via 0x433E20/0x4E2D50. |
| 0x00435830 | sub_00435830 | 历史推断 | __cdecl / ret |  / int | Disasm body ~30 bytes (ret). Callers: 7. Calls: 0x00435850. |
| 0x00437800 | CombatAI::EvalRangedAttackWithModifier | 语义候选 | __thiscall / ret 0x10 | (CombatStack* stack, ...) / int | Clones CombatStack on stack via 0x437A00, applies stat delta, checks CombatStack::CanShoot(0x4428F0), and scores ranged attack. |
| 0x00533590 | RMG_SharedOuter_ScalarDeletingDtor | 静态角色确认 | ECX object / ret 4 | delete flag on stack / object pointer | Shared deleting destructor: calls 0x5338D0, frees object via 0x60AB30 iff flag bit0 set, returns object address. Used by multiple vtables including Type A Outer 0x640AE4 and Type B Child 0x640B04. |
| 0x005338D0 | RMG_ScratchBase_Cleanup | 静态角色确认 | ECX object / ret | none / not established | Writes base vptr 0x640A74, decrements [[this+4]+8]. This is destructor cleanup, not construction; no final owner proof. |
| 0x005339C0 | RMG_TypeBOuter_ScalarDeletingDtor | 静态角色确认 | ECX object / ret 4 | delete flag on stack / object pointer | Type B Outer vtable 0x640AF4 slot0. Calls 0x5339F0, optionally frees receiver if flag bit0, returns receiver address. |
| 0x005339F0 | RMG_TypeBOuter_Cleanup | 静态角色确认 | ECX object / ret | none / not established | Restores vptr 0x640AF4, if this+0x20 nonnull calls child slot0(1), then base vptr 0x640A74 and decrements shared reference count. |
| 0x00533A50 | RMG_TypeBOuter_PlaceOrReleaseChild | 静态角色确认 | ECX outer / ret | none / bool AL | 0x640AF4 slot2. Calls 0x54B490 with ECX=[outer+0x1C], stack arg outer. Success clears +0x20; failure deletes nonnull child via slot0(1) then clears +0x20. Transfer destination/final owner remains OPEN. |
| 0x0054B490 | RMG_SelectArtifact_candidate | 静态角色确认 | ECX context / ret 4 (observed failure) | outer pointer / bool AL | Reads child at outer+0x20; artifact table [0x660B68], 144 records stride 0x20, checks flags and context+0x1024; calls RNG 0x617E5C. Preserve native selection; full transfer destination OPEN. |
| 0x0054B8C0 | RMG_TypeA_PlacementAttempt | 静态角色确认 | ECX context / ret 8 (historical) | two stack slots (historical) / bool AL | Success branch 0x54BAEE calls 0x54B300; frees local vectors at 0x54BB01/0x54BB0D and local grid at 0x54BB1F, returns AL=1. Does not establish final outer or scratch owner. |
| 0x005132B0 | RMG::CountTownMaskBits | 语义候选 | __fastcall / ret | (uint32_t townMask) / int | Returns popcount of bits 0..8 in townMask. |
| 0x005132D0 | RMG::PickRandomTownFromMask | 历史推断 | __fastcall / ret | (uint32_t townMask, bool pickFirst) / int | Counts set bits in 9-bit townMask, optionally rolls index via RNG::RandRange(0x50B230), returns selected town faction ID (0..8). |
| 0x005355C0 | RMG_Point3::ctor | 历史推断 | __thiscall / ret 0xC | (int x, int y, int z) / void* | Stores x, y, z into [+0x00, +0x04, +0x08]. |
| 0x00536070 | VObj_640C3C::ctor_536070 | 历史确认（未逐项复核） | __thiscall / ret 0x18 | (int a1, int a2, int a3, int a4, int a5, int a6) / void | Constructor/initializer setting vtable 0x00640C3C. VCalls: vcall:+0x4. |
| 0x005361A0 | VObj_6409E8::ctor_5361A0 | 历史推断 | __thiscall / ret |  / void | Constructor/initializer setting vtable 0x006409E8. |
| 0x005378E0 | RMG_Map::GetTileXYZ | 语义候选 | __thiscall / ret 0xC | (int x, int y, int z) / void* | Computes tilesPtr[+0x08] + ((z * height[+0x10] + y) * width[+0x0C] + x) * 0x30 (48 bytes per RMG tile). |
