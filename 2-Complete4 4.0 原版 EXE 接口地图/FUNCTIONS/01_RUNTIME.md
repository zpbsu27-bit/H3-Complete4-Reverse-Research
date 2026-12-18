# 基础运行时、内存与生命周期

[返回函数目录](../函数接口.md)

| 地址 | 名称 | 确认状态 | 调用约定 / 退栈 | 参数 / 返回 | 功能与限制 |
|---|---|---|---|---|---|
| 0x0044D530 | BaseManager::ctor | 历史推断 | __thiscall / ret | (void) / BaseManager* | Initializes abstract BaseManager (vtable 0x0063B9BC with 3 pure virtuals): sets prev/next (+0x04/+0x08)=0, type/priority (+0x0C/+0x10)=-1, name (+0x14)='Unknown', state (+0x34)=0. |
| 0x00460D10 | InitBitset10_Bit0_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<0) into global 0x00694E68. |
| 0x00460D70 | InitBitset10_Bit1_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<1) into global 0x00694E98. |
| 0x00460DD0 | InitBitset10_Bit2_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<2) into global 0x00694E94. |
| 0x00460E40 | InitBitset10_Bit3_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<3) into global 0x00694E6C. |
| 0x00460EA0 | InitBitset10_Bit4_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<4) into global 0x00694E88. |
| 0x00460F00 | InitBitset10_Bit5_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<5) into global 0x00694E84. |
| 0x00460F60 | InitBitset10_Bit6_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<6) into global 0x00694E8C. |
| 0x00460FC0 | InitBitset10_Bit7_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<7) into global 0x00694E5C. |
| 0x00461020 | InitBitset10_Bit8_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<8) into global 0x00694E90. |
| 0x00461080 | InitBitset10_Bit9_TownHall | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<9) into global 0x00694E64. |
| 0x00462240 | InitBitset10_Bit0_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<0) into global 0x00694EBC. |
| 0x004622A0 | InitBitset10_Bit1_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<1) into global 0x00694F48. |
| 0x00462300 | InitBitset10_Bit2_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<2) into global 0x00694F40. |
| 0x00462370 | InitBitset10_Bit3_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<3) into global 0x00694EC0. |
| 0x004623D0 | InitBitset10_Bit4_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<4) into global 0x00694F00. |
| 0x00462430 | InitBitset10_Bit5_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<5) into global 0x00694EE8. |
| 0x00462490 | InitBitset10_Bit6_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<6) into global 0x00694F28. |
| 0x004624F0 | InitBitset10_Bit7_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<7) into global 0x00694EA0. |
| 0x00462550 | InitBitset10_Bit8_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<8) into global 0x00694F2C. |
| 0x004625B0 | InitBitset10_Bit9_Combat | 历史推断 | __cdecl / ret | (void) / void | Static initializer constructing 10-bit bitset mask (1<<9) into global 0x00694EB8. |
| 0x0046B240 | CRT_Init_BitsetMask_Bit0 | 历史推断 | __cdecl / ret |  / void | Disasm body ~89 bytes (ret). Calls: 0x00404410. |
| 0x0046B2A0 | CRT_Init_BitsetMask_Bit1 | 历史推断 | __cdecl / ret |  / void | Disasm body ~96 bytes (ret). Calls: 0x00404410. |
| 0x0046B300 | CRT_Init_BitsetMask_Bit2 | 历史推断 | __cdecl / ret |  / void | Disasm body ~97 bytes (ret). Calls: 0x00404410. |
| 0x0046B370 | CRT_Init_BitsetMask_Bit3 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B3D0 | CRT_Init_BitsetMask_Bit4 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B430 | CRT_Init_BitsetMask_Bit5 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B490 | CRT_Init_BitsetMask_Bit6 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B4F0 | CRT_Init_BitsetMask_Bit7 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B550 | CRT_Init_BitsetMask_Bit8 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046B5B0 | CRT_Init_BitsetMask_Bit9 | 历史推断 | __cdecl / ret |  / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00470030 | CRT::InitBitset10_Bit3_00694FB8 | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 3 并写入全局位掩码 0x00694FB8。 |
| 0x00470090 | CRT::InitBitset10_Bit4_00694FC4 | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 4 并写入全局位掩码 0x00694FC4。 |
| 0x004700F0 | CRT::InitBitset10_Bit5_00694FC0 | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 5 并写入全局位掩码 0x00694FC0。 |
| 0x00470150 | CRT::InitBitset10_Bit6_00694FC8 | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 6 并写入全局位掩码 0x00694FC8。 |
| 0x004701B0 | CRT::InitBitset10_Bit7_00694FAC | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 7 并写入全局位掩码 0x00694FAC。 |
| 0x00470210 | CRT::InitBitset10_Bit8_00694FCC | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 8 并写入全局位掩码 0x00694FCC。 |
| 0x00470270 | CRT::InitBitset10_Bit9_00694FB0 | 历史推断 | __cdecl / ret |  / void | CombatResultDlg 编译单元静态初始化器：构造 std::bitset<10>(1) << 9 并写入全局位掩码 0x00694FB0。 |
| 0x00471C40 | CRT::InitBitset10_Bit0_00694FE0 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 0 并写入全局位掩码 0x00694FE0。 |
| 0x00471CA0 | CRT::InitBitset10_Bit1_00694FFC | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 1 并写入全局位掩码 0x00694FFC。 |
| 0x00471D00 | CRT::InitBitset10_Bit2_00694FF8 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 2 并写入全局位掩码 0x00694FF8。 |
| 0x00471D70 | CRT::InitBitset10_Bit3_00694FE4 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 3 并写入全局位掩码 0x00694FE4。 |
| 0x00471DD0 | CRT::InitBitset10_Bit4_00694FEC | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 4 并写入全局位掩码 0x00694FEC。 |
| 0x00471E30 | CRT::InitBitset10_Bit5_00694FE8 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 5 并写入全局位掩码 0x00694FE8。 |
| 0x00471E90 | CRT::InitBitset10_Bit6_00694FF0 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 6 并写入全局位掩码 0x00694FF0。 |
| 0x00471EF0 | CRT::InitBitset10_Bit7_00694FD8 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 7 并写入全局位掩码 0x00694FD8。 |
| 0x00471F50 | CRT::InitBitset10_Bit8_00694FF4 | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 8 并写入全局位掩码 0x00694FF4。 |
| 0x00471FB0 | CRT::InitBitset10_Bit9_00694FDC | 历史推断 | __cdecl / ret |  / void | CombatWindow 编译单元静态初始化器：构造 std::bitset<10>(1) << 9 并写入全局位掩码 0x00694FDC。 |
| 0x00473830 | CRT::InitBitset10_Bit0_0069500C | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 0 并写入全局位掩码 0x0069500C。 |
| 0x00473890 | CRT::InitBitset10_Bit1_0069502C | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 1 并写入全局位掩码 0x0069502C。 |
| 0x004738F0 | CRT::InitBitset10_Bit2_00695028 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 2 并写入全局位掩码 0x00695028。 |
| 0x00473960 | CRT::InitBitset10_Bit3_00695010 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 3 并写入全局位掩码 0x00695010。 |
| 0x004739C0 | CRT::InitBitset10_Bit4_0069501C | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 4 并写入全局位掩码 0x0069501C。 |
| 0x00473A20 | CRT::InitBitset10_Bit5_00695018 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 5 并写入全局位掩码 0x00695018。 |
| 0x00473A80 | CRT::InitBitset10_Bit6_00695020 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 6 并写入全局位掩码 0x00695020。 |
| 0x00473AE0 | CRT::InitBitset10_Bit7_00695004 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 7 并写入全局位掩码 0x00695004。 |
| 0x00473B40 | CRT::InitBitset10_Bit8_00695024 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 8 并写入全局位掩码 0x00695024。 |
| 0x00473BA0 | CRT::InitBitset10_Bit9_00695008 | 历史推断 | __cdecl / ret |  / void | CombatManager 编译单元静态初始化器：构造 std::bitset<10>(1) << 9 并写入全局位掩码 0x00695008。 |
| 0x005A9950 | CRT::InitStaticBitset10_Bit0_006A3CE4 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 0, value 0x001) with bounds helper 0x00404410 and storing it into global 0x006A3CE4. |
| 0x005A99B0 | CRT::InitStaticBitset10_Bit1_006A3D00 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 1, value 0x002) with bounds helper 0x00404410 and storing it into global 0x006A3D00. |
| 0x005A9A10 | CRT::InitStaticBitset10_Bit2_006A3CFC | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 2, value 0x004) with bounds helper 0x00404410 and storing it into global 0x006A3CFC. |
| 0x005A9A80 | CRT::InitStaticBitset10_Bit3_006A3CE8 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 3, value 0x008) with bounds helper 0x00404410 and storing it into global 0x006A3CE8. |
| 0x005A9AE0 | CRT::InitStaticBitset10_Bit4_006A3CF0 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 4, value 0x010) with bounds helper 0x00404410 and storing it into global 0x006A3CF0. |
| 0x005A9B40 | CRT::InitStaticBitset10_Bit5_006A3CEC | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 5, value 0x020) with bounds helper 0x00404410 and storing it into global 0x006A3CEC. |
| 0x005A9BA0 | CRT::InitStaticBitset10_Bit6_006A3CF4 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 6, value 0x040) with bounds helper 0x00404410 and storing it into global 0x006A3CF4. |
| 0x005A9C00 | CRT::InitStaticBitset10_Bit7_006A3CDC | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 7, value 0x080) with bounds helper 0x00404410 and storing it into global 0x006A3CDC. |
| 0x005A9C60 | CRT::InitStaticBitset10_Bit8_006A3CF8 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 8, value 0x100) with bounds helper 0x00404410 and storing it into global 0x006A3CF8. |
| 0x005A9CC0 | CRT::InitStaticBitset10_Bit9_006A3CE0 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 9, value 0x200) with bounds helper 0x00404410 and storing it into global 0x006A3CE0. |
| 0x005AA6B0 | CRT::InitStaticBitset10_Bit0_006A3D10 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 0, value 0x001) with bounds helper 0x00404410 and storing it into global 0x006A3D10. |
| 0x005AA710 | CRT::InitStaticBitset10_Bit1_006A3D2C | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 1, value 0x002) with bounds helper 0x00404410 and storing it into global 0x006A3D2C. |
| 0x005AA770 | CRT::InitStaticBitset10_Bit2_006A3D28 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 2, value 0x004) with bounds helper 0x00404410 and storing it into global 0x006A3D28. |
| 0x005AA7E0 | CRT::InitStaticBitset10_Bit3_006A3D14 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 3, value 0x008) with bounds helper 0x00404410 and storing it into global 0x006A3D14. |
| 0x005AA840 | CRT::InitStaticBitset10_Bit4_006A3D1C | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 4, value 0x010) with bounds helper 0x00404410 and storing it into global 0x006A3D1C. |
| 0x005AA8A0 | CRT::InitStaticBitset10_Bit5_006A3D18 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 5, value 0x020) with bounds helper 0x00404410 and storing it into global 0x006A3D18. |
| 0x005AA900 | CRT::InitStaticBitset10_Bit6_006A3D20 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 6, value 0x040) with bounds helper 0x00404410 and storing it into global 0x006A3D20. |
| 0x005AA960 | CRT::InitStaticBitset10_Bit7_006A3D04 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 7, value 0x080) with bounds helper 0x00404410 and storing it into global 0x006A3D04. |
| 0x005AA9C0 | CRT::InitStaticBitset10_Bit8_006A3D24 | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 8, value 0x100) with bounds helper 0x00404410 and storing it into global 0x006A3D24. |
| 0x005AAA20 | CRT::InitStaticBitset10_Bit9_006A3D0C | 历史推断 | __cdecl / ret | (void) / void | Static CRT initializer constructing a 10-bit std::bitset<10> constant (bit 9, value 0x200) with bounds helper 0x00404410 and storing it into global 0x006A3D0C. |
| 0x004238B0 | InitBitsetFlag_0x00692570 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~89 bytes (ret). Calls: 0x00404410. |
| 0x00423910 | InitBitsetFlag_0x0069258C | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~96 bytes (ret). Calls: 0x00404410. |
| 0x00423970 | InitBitsetFlag_0x00692588 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~97 bytes (ret). Calls: 0x00404410. |
| 0x004239E0 | InitBitsetFlag_0x00692574 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423A40 | InitBitsetFlag_0x0069257C | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423AA0 | InitBitsetFlag_0x00692578 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423B00 | InitBitsetFlag_0x00692580 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423B60 | InitBitsetFlag_0x00692568 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423BC0 | InitBitsetFlag_0x00692584 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x00423C20 | InitBitsetFlag_0x0069256C | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043CE80 | InitGlobalBitset_Bit0 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~89 bytes (ret). Calls: 0x00404410. |
| 0x0043CEE0 | InitGlobalBitset_Bit1 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~96 bytes (ret). Calls: 0x00404410. |
| 0x0043CF40 | InitGlobalBitset_Bit2 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~97 bytes (ret). Calls: 0x00404410. |
| 0x0043CFB0 | InitGlobalBitset_Bit3 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D010 | InitGlobalBitset_Bit4 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D070 | InitGlobalBitset_Bit5 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D0D0 | InitGlobalBitset_Bit6 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D130 | InitGlobalBitset_Bit7 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D190 | InitGlobalBitset_Bit8 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0043D1F0 | InitGlobalBitset_Bit9 | 历史推断 | __cdecl / ret | (void) / void | Disasm body ~95 bytes (ret). Calls: 0x00404410. |
| 0x0046DFE0 | _dynamic_initializer_for_g_CombatOptBit0 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F88 = (1 << 0)。 |
| 0x0046E040 | _dynamic_initializer_for_g_CombatOptBit1 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FA8 = (1 << 1)。 |
| 0x0046E0A0 | _dynamic_initializer_for_g_CombatOptBit2 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FA4 = (1 << 2)。 |
| 0x0046E110 | _dynamic_initializer_for_g_CombatOptBit3 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F8C = (1 << 3)。 |
| 0x0046E170 | _dynamic_initializer_for_g_CombatOptBit4 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F98 = (1 << 4)。 |
| 0x0046E1D0 | _dynamic_initializer_for_g_CombatOptBit5 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F94 = (1 << 5)。 |
| 0x0046E230 | _dynamic_initializer_for_g_CombatOptBit6 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F9C = (1 << 6)。 |
| 0x0046E290 | _dynamic_initializer_for_g_CombatOptBit7 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F80 = (1 << 7)。 |
| 0x0046E2F0 | _dynamic_initializer_for_g_CombatOptBit8 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FA0 = (1 << 8)。 |
| 0x0046E350 | _dynamic_initializer_for_g_CombatOptBit9 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694F84 = (1 << 9)。 |
| 0x0046FF00 | _dynamic_initializer_for_g_CombatResultBit0 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FB4 = (1 << 0)。 |
| 0x0046FF60 | _dynamic_initializer_for_g_CombatResultBit1 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FD4 = (1 << 1)。 |
| 0x0046FFC0 | _dynamic_initializer_for_g_CombatResultBit2 | 历史推断 | __cdecl / ret |  / void | 静态初始化 std::bitset<10> 全局位掩码 0x00694FD0 = (1 << 2)。 |
| 0x00555910 | CRT::operator_delete_fastcall | 历史推断 | __fastcall / ret | (void* ptr) / void | Fastcall trampoline forwarding ecx to CRT::operator_delete(0x60AB30). |
| 0x0060AB30 | CRT::operator_delete | 历史确认（未逐项复核） | __cdecl / ret | (void* ptr) / void | Forwards ptr to CRT::free(0x6195E0). Top fan-in function in binary (1,115 callers). |
| 0x00616DF8 | CRT::btowc | 历史推断 | __cdecl / ret | (int c) / uint16_t | Converts single byte to wchar_t via mbrtowc(0x616C82), returning 0xFFFF(WEOF) on -1 or error (21 callers). |
| 0x00616ED2 | CRT::operator_new | 静态角色确认 | __cdecl / ret | size_t size / void* or NULL | Calls 0x61A417(size,1), returns its EAX; no local exception or NULL conversion. |
| 0x0061741E | CRT::sprintf | 历史推断 | __cdecl / ret | (char* dst, const char* fmt, ...) / int | Sets up in-memory FILE struct (flag 0x42, max cnt 0x7FFFFFFF), calls _output(0x61D5D9), null-terminates dst (237 callers). |
| 0x0061749D | std_exception::ctor | 历史推断 | __thiscall / ret 0x4 | (const char* const& whatPtr) / void* | Sets vtable=0x00645D30, duplicates *whatPtr via strlen(0x61A700)+new(0x616ED2)+strcpy(0x61DDF0), sets ownsFlag(+0x08)=1 (58 callers). |
| 0x00617547 | CRT::_CxxThrowException | 历史推断 | __stdcall / ret 0x8 | (void* pExceptionObj, const void* pThrowInfo) / void | Builds MSVC C++ exception record from 0x645D50 and calls RaiseException(0x63A1D8) (121 callers). |
| 0x00617590 | CRT::memmove | 历史推断 | __cdecl / ret | (void* dst, const void* src, size_t count) / void* | Overlap-safe memory copy with 4-byte alignment and rep movsd + tail jump table 0x6176D8 (72 callers). |
| 0x00617943 | CRT::atexit | 历史推断 | __cdecl / ret | (void (*func)) / int | Registers process exit callback via _onexit(0x6178C5) backed by global table 0x6ACE5C/0x6ACE58 (238 callers). |
| 0x006179D4 | CRT::_ftol | 历史推断 | __cdecl / ret | (double st0) / int64_t | MSVC6 x87 float-to-int64 truncation helper (fstcw/or ah,0xC/fldcw/fistp) (241 callers). |
| 0x00617AA0 | CRT::_chkstk | 历史推断 | __cdecl / ret | (size_t bytesInEax) / void | Probes stack guard pages in 0x1000 increments and adjusts esp (22 callers). |
| 0x00617B94 | CRT::sqrt | 静态角色确认 | __cdecl (candidate) / shared return paths | double x (stack) / double (x87) | Reads double argument; FSQRT at 0x617BBC; checks x87 control word and tail jumps to shared math paths 0x61E6FE/0x61E70B. Do not treat original 9B boundary as complete body. |
| 0x00617C3A | CRT::_eh_vector_constructor_iterator | 历史推断 | __stdcall / ret 0x14 | (void* ptr, size_t size, int count, void (*ctor)(void*), void (*dtor)(void*)) / void | Loops count times invoking __thiscall ctor on array elements with stride size under SEH unwind guard (29 callers). |
| 0x00617CBC | CRT::_eh_vector_destructor_iterator | 历史推断 | __stdcall / ret 0x10 | (void* ptr, size_t size, int count, void (*dtor)(void*)) / void | Iterates array backwards calling __thiscall dtor on each element under SEH unwind guard (51 callers). |
| 0x00617E5C | CRT::rand | 历史推断 | __cdecl / ret |  / int | Calls _getptd(0x61D303), advances TLS LCG seed at [ptd+0x14] via seed = seed*0x343FD + 0x269EC3, returns (seed>>16)&0x7FFF (59 callers). |
| 0x00617F09 | CRT::atoi | 历史推断 | __cdecl / ret | (const char* s) / int | Thin wrapper forwarding s to CRT::atol(0x617E7E) (18 callers). |
| 0x0061898E | CRT::fclose | 历史推断 | __cdecl / ret | (FILE* stream) / int | Locks FILE stream(0x61B65C), calls _fclose_lk(0x6189BF), unlocks stream(0x61B6AE) (24 callers). |
| 0x00618A10 | CRT::strncpy | 历史推断 | __cdecl / ret | (char* dst, const char* src, size_t n) / char* | Bounded C-string copy with 4-byte aligned fast path and zero padding (39 callers). |
| 0x006191F0 | CRT::_stricmp | 静态角色确认 | __cdecl / ret | const char* s1,const char* s2 / int comparison | Case-insensitive ASCII fast path and locale-dependent path via 0x6AB7C8; used by resource find/insert/release. Do not replace with case-sensitive key or hash-only equality. |
| 0x006195E0 | CRT::free | 历史推断 | __cdecl / ret | (void* ptr) / void | Acquires CRT heap lock(9) via 0x61B291, frees from small-block heap (0x620FD4/0x620FFF) or Win32 HeapFree(g_crtheap 0x6ABD00, 0, ptr) via 0x63A200 (31 callers). |
| 0x0061A417 | CRT::_nh_malloc | 静态角色确认 | __cdecl / ret | size_t size, int nhFlag / void* or NULL | Rejects sizes >0xFFFFFFE0, calls 0x61A443; on NULL with nhFlag invokes 0x620F3F(size), retries if nonzero, otherwise returns NULL. |
| 0x0061A700 | CRT::strlen | 历史推断 | __cdecl / ret | (const char* s) / size_t | 4-byte aligned SWAR strlen using 0x7EFEFEFF / 0x81010100 null-byte detection (29 callers). |
| 0x0061A77C | CRT::__EH_prolog | 历史推断 | __cdecl / ret |  / void | MSVC6 C++ SEH frame prologue helper pushing fs:[0] handler from eax (145 callers). |
| 0x0061B291 | CRT::_lock | 历史推断 | __cdecl / ret | (int locknum) / void | Lazy-allocates and initializes CRITICAL_SECTION in g_LockTable[locknum](0x68FAA0) and enters it (24 callers). |
| 0x0061B2F2 | CRT::_unlock | 历史推断 | __cdecl / ret | (int locknum) / void | Calls LeaveCriticalSection(g_LockTable[locknum]) via 0x68FAA0 and IAT 0x63A188 (25 callers). |
| 0x0061B6AE | CRT::_unlock_file | 历史推断 | __cdecl / ret | (FILE* stream) / void | If stream is in _iob array (0x68FD78..0x68FFD8) calls CRT::_unlock((idx)+0x1C)(0x61B2F2); else LeaveCriticalSection(stream+0x20) via 0x63A188 (17 callers). |
| 0x0061DDF0 | CRT::strcpy | 静态角色确认 | __cdecl / ret (shared) | char* dst, const char* src / char* | Loads dst from stack; JMP 0x61DE61 shared null-terminated copy loop, returns original dst at 0x61DEBC/0x61DEC5/0x61DED2/0x61DEDA. |
| 0x00620F3F | CRT::_callnewh | 静态角色确认 | __cdecl / ret | size_t size / int 0/1 | Reads handler pointer 0x6AB800; NULL returns 0, otherwise calls handler(size), normalizes return to 0/1. Runtime handler identity/throw behavior OPEN. |
| 0x00404410 | Bitset_InvalidPosition_Throw_00404410 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x004044D3. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x0041B410 | Bitset_InvalidPosition_Throw_0041B410 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x0041B4D3. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x004346D0 | Bitset_InvalidPosition_Throw_004346D0 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x00434793. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x00434AD0 | Bitset_InvalidPosition_Throw_00434AD0 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x00434B93. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x0048DA70 | Bitset_InvalidPosition_Throw_0048DA70 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x0048DB33. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x004D1C80 | Bitset_InvalidPosition_Throw_004D1C80 | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Literal 0x0065F450 = invalid bitset<N> position; constructs exception and calls _CxxThrowException 0x00617547 at 0x004D1D43. RaiseException IAT 0x0063A1D8, exception template 0xE06D7363, noncontinuable flag 1. Not string initialization or gameplay. |
| 0x0060AB3B | std::_Xlen | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Constructs exception with literal string too long; _CxxThrowException at 0x0060AB8F; noncontinuable C++ exception. |
| 0x0060AC23 | std::_Xran | 静态角色确认 | __cdecl (candidate; no normal return) / NORETURN |  / noreturn | Constructs exception with literal invalid string position; _CxxThrowException at 0x0060AC77; noncontinuable C++ exception. |
| 0x0047A6B0 | DynamicInit_Bitset_00696170 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696170。 |
| 0x0047A710 | DynamicInit_Bitset_0069618C | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x0069618C。 |
| 0x0047A770 | DynamicInit_Bitset_00696188 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696188。 |
| 0x0047A7E0 | DynamicInit_Bitset_00696174 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696174。 |
| 0x0047A840 | DynamicInit_Bitset_0069617C | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x0069617C。 |
| 0x0047A8A0 | DynamicInit_Bitset_00696178 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696178。 |
| 0x0047A900 | DynamicInit_Bitset_00696180 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696180。 |
| 0x0047A960 | DynamicInit_Bitset_00696168 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696168。 |
| 0x0047A9C0 | DynamicInit_Bitset_00696184 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x00696184。 |
| 0x0047AA20 | DynamicInit_Bitset_0069616C | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（生物宝屋/表模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x0069616C。 |
| 0x0047F400 | DynamicInit_Bitset_006968C0 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968C0。 |
| 0x0047F460 | DynamicInit_Bitset_006968DC | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968DC。 |
| 0x0047F4C0 | DynamicInit_Bitset_006968D8 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968D8。 |
| 0x0047F530 | DynamicInit_Bitset_006968C4 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968C4。 |
| 0x0047F590 | DynamicInit_Bitset_006968CC | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968CC。 |
| 0x0047F5F0 | DynamicInit_Bitset_006968C8 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968C8。 |
| 0x0047F650 | DynamicInit_Bitset_006968D0 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968D0。 |
| 0x0047F6B0 | DynamicInit_Bitset_006968B8 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968B8。 |
| 0x0047F710 | DynamicInit_Bitset_006968D4 | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968D4。 |
| 0x0047F770 | DynamicInit_Bitset_006968BC | 历史推断 | __cdecl / ret (caller cleans) |  / void | 静态全局对象动态初始化器（冒险地图渲染模块）：构造 std::bitset<10> 单比特掩码并写入全局位集 0x006968BC。 |
| 0x00604AC0 | Zlib::deflate | 语义候选 | __fastcall / ret | (void* zstream, int flush) / int | Zlib 1.1.3 deflate main compression entry checking stream state(+0x1C) and flush mode(0..4). |
| 0x00604DA0 | Zlib::flush_pending | 语义候选 | __fastcall / ret | (void* zstream) / void | Copies pending compressed bytes from deflate state(+0x1C) to zstream->next_out(+0x0C) and updates avail_out(+0x10)/total_out(+0x14). |
| 0x00604E10 | Zlib::deflateEnd | 语义候选 | __fastcall / ret | (void* zstream) / int | Frees deflate state buffers (+0x08, +0x3C, +0x38, +0x30) via zfree callback [esi+0x24]. |
| 0x00605AF0 | Zlib::crc32 | 语义候选 | __fastcall / ret 0x4 | (uint32_t crc, const uint8_t* buf, uint32_t len) / uint32_t | 8-byte unrolled IEEE CRC32 using lookup table at 0x00644500. |
| 0x00605C70 | Zlib::inflateEnd | 语义候选 | __fastcall / ret | (void* zstream) / int | Frees inflate state(+0x1C) via zfree callback [esi+0x24] after calling inflate_blocks_free(0x6096E0). |
| 0x00605CB0 | Zlib::inflateInit2_ | 语义候选 | __fastcall / ret 0x8 | (void* zstream, int windowBits, const char* version, int streamSize) / int | Validates Zlib version '1.1.3'(0x6783E0) and sizeof(z_stream)==0x38, binds default zalloc(0x606C70)/zfree(0x606C90). |
| 0x00605DF0 | Zlib::inflate | 语义候选 | __fastcall / ret | (void* zstream, int flush) / int | Zlib 1.1.3 inflate state machine dispatching via jump table 0x6061E4 (states 0..13). |
| 0x00611CB8 | sub_00611CB8 | 历史推断 | __cdecl / ret |  / int | Disasm body ~8 bytes (ret). Callers: 0. Calls: 0x006123BD. |
| 0x00611FA6 | sub_00611FA6 | 历史推断 | __thiscall / ret |  / void | Disasm body ~35 bytes (ret). Callers: 8. Writes: +0x4. Calls: 0x00611FC9. |
| 0x00611FED | sub_00611FED | 历史推断 | __thiscall / ret |  / void | Disasm body ~39 bytes (ret). Callers: 9. Reads: +0x6. Writes: +0x6, +0x4. Calls: 0x00612014. |
| 0x0061204A | sub_0061204A | 历史推断 | __thiscall / ret 0xC | (int a1, int a2, int a3) / int | Disasm body ~220 bytes (ret 0xc). Callers: 8. Reads: +0x4, +0x8, +0xC. Writes: +0x8, +0x4, +0xC. Calls: 0x0061229C, 0x0060AC23, 0x006123BD, 0x00612334. |
| 0x00612334 | sub_00612334 | 历史推断 | __fastcall / ret 0x8 | (void* ecx_arg, int edx_arg, int a1, int a2) / bool | Disasm body ~135 bytes (ret 0x8). Callers: 8. Reads: +0xC, +0x4. Writes: +0x8. Calls: 0x006123BD, 0x0060AB3B, 0x006125BC. |
| 0x00614C49 | VObj_645700::ctor_614C49 | 历史推断 | __thiscall / ret |  / void | Constructor/initializer setting vtable 0x00645700. |
| 0x006172B6 | sub_006172B6 | 历史推断 | __cdecl / ret |  / int | CRT_Zlib_Core routine (44 insns, ret). IAT: KeRNeL32.dll!InterlockedIncrement. |
| 0x006174DA | VObj_645D30::ctor_6174DA | 历史推断 | __thiscall / ret 0x4 | (int a1) / int | Constructor/initializer setting vtable 0x00645D30. |
| 0x00617524 | VObj_645D30::dtor_617524 | 历史推断 | __thiscall / ret |  / int | Destructor/teardown setting vtable 0x00645D30 and releasing owned buffers. Str: 'Unknown exception'. |
| 0x00618010 | sub_00618010 | 历史推断 | __cdecl / ret |  / int | Disasm body ~165 bytes (ret). Callers: 10. |
| 0x006180B5 | sub_006180B5 | 历史推断 | __cdecl / ret |  / int | Disasm body ~6 bytes (ret). Callers: 12. |
| 0x006186A8 | sub_006186A8 | 历史推断 | __cdecl / ret | (int a1, int a2, int a3) / int | Disasm body ~44 bytes (ret). Callers: 12. Calls: 0x0061B65C, 0x006186D4, 0x0061B6AE. |
| 0x00618B5F | sub_00618B5F | 历史推断 | __cdecl / ret |  / int | CRT_Zlib_Core routine (44 insns, ret). IAT: KeRNeL32.dll!InterlockedIncrement. |
| 0x006190C1 | sub_006190C1 | 历史推断 | __cdecl / ret |  / int | Disasm body ~19 bytes (ret). Callers: 12. Calls: 0x00619090. |
| 0x006194D0 | sub_006194D0 | 历史推断 | __cdecl / ret | (int a1) / int | CRT_Zlib_Core routine (45 insns, ret). IAT: KeRNeL32.dll!SetCurrentDirectoryA, KeRNeL32.dll!GetCurrentDirectoryA, KeRNeL32.dll!SetEnvironmentVariableA. |
| 0x00619844 | sub_00619844 | 历史推断 | __cdecl / ret |  / int | Disasm body ~23 bytes (ret). Callers: 10. Calls: 0x0061963F. |
| 0x00619A9D | sub_00619A9D | 历史推断 | __cdecl / ret |  / int | Disasm body ~93 bytes (ret). Callers: 9. Calls: 0x00621D35, 0x00619AFA, 0x00621D94, 0x006198CE. |
| 0x0061A405 | sub_0061A405 | 历史推断 | __thiscall / ret |  / int | Disasm body ~18 bytes (ret). Callers: 16. Calls: 0x0061A417. |
| 0x0061A7A0 | sub_0061A7A0 | 历史推断 | __cdecl / ret | (int a1, int a2, int a3) / void | Disasm body ~351 bytes (ret). Callers: 15. Reads: +0x0, +0x1. Writes: +0x1, +0x5F. |
| 0x0061B52B | sub_0061B52B | 历史推断 | __thiscall / ret | (int a1, int a2) / int | Disasm body ~305 bytes (ret). Callers: 11. Reads: +0x1. Calls: 0x0061A491, 0x00623D91, 0x0061A3BC, 0x006188E1. |
| 0x0061B65C | sub_0061B65C | 历史推断 | __cdecl / ret |  / int | CRT_Zlib_Core routine (17 insns, ret). IAT: KeRNeL32.dll!EnterCriticalSection. |
| 0x00453CF0 | GlobalId::GetOrAssign | 历史推断 | __thiscall / ret |  / uint32_t | Lock-guarded (0x0060B598/0x0060B634) lazy ID assigner incrementing global ds:0x006AB1C0 if [ecx]==0. |
| 0x00453D30 | RefCounted::Release | 历史推断 | __thiscall / ret |  / void* | Thread-safe refcount decrement guarded by 0x0060B598/0x0060B634; decrements [+0x04] if 0 < rc < 0xFFFFFFFF and returns this when zeroed else nullptr. |
| 0x00453D70 | RefCountedPtr::ReleaseAndDelete | 历史推断 | __thiscall / ret |  / void | Loads ptr=[ecx]; if non-null calls RefCounted::Release(0x453D30), and if returned non-null calls scalar deleting destructor vtable[+0x00](1). |
| 0x00453D90 | RefCounted::AcquireMember | 历史推断 | __thiscall / ret 0x4 | (void** outPtr) / void** | Reads member ptr [+0x20], writes *outPtr, and lock-guarded increments refCount at [ptr+0x04]. |
| 0x0048D7D0 | RefCounted::AddRef | 历史推断 | __thiscall / ret |  / void | Acquires std::_Lockit(0x60B598), increments [this+0x04] if < 0xFFFFFFFF, releases std::_Lockit(0x60B634). |
| 0x00404200 | std_vector_u32::InsertFill | 历史推断 | __thiscall / ret 0xC | (uint32_t* it, size_t count, const uint32_t& val) / void | MSVC6 std::vector<uint32_t>::insert(it, count, val) allocating via operator new(0x616ED2). |
| 0x00422F50 | std_vector_ptr::InsertSingle | 历史推断 | __thiscall / ret 0x8 | (void** it, void* const& val) / void | MSVC6 std::vector<void*>::insert single element with capacity growth via operator new(0x616ED2) and copy helper 0x404DC0. |
| 0x00434600 | std_vector_12b::Size | 历史推断 | __thiscall / ret |  / size_t | Returns ([this+0x08] - [this+0x04]) / 12 using magic multiplier 0x2AAAAAAB. |
| 0x00434680 | std_vector_12b::EraseRange | 历史推断 | __thiscall / ret 0x8 | (void* first, void* last) / void* | Shifts 12-byte elements left from [last, end) into first and updates [this+0x08]. |
| 0x004347A0 | std_vector_12b::Modify | 历史推断 | __thiscall / ret 0x0000000C | (...) / void | 812-byte vector helper dividing (end(+0x0C) - begin(+0x08)) by 12 via imul 0x2AAAAAAB; sar 1. |
| 0x00434BA0 | std_uninitialized_copy_12b | 语义候选 | __stdcall / ret 0xC | (const void* first, const void* last, void* dst) / void* | Copies 12-byte structs from [first, last) to dst. |
| 0x00454390 | std_ios_StreamInit::ctor | 历史推断 | __thiscall / ret 0x4 | (void* sbuf) / void* | Initializes stream state using globals 0x6455F0/0x6455F4 and global locale 0x6ABA9C under std::_Lockit. |
| 0x0045B140 | std_rbtree_694DF0::dtor | 历史推断 | __thiscall / ret |  / void | Erases all nodes via 0x45C070, frees head node via 0x60AB30, decrements static nil refcount 0x694DF0 under std::_Lockit. |
| 0x0045C070 | std_rbtree_694DF0::EraseRange | 历史推断 | __thiscall / ret 0xC | (void* outIt, void* first, void* last) / void* | Erases RB-tree node range using 0x45C8B0 under std::_Lockit(0x60B598). |
| 0x0045C1A0 | Bitset156::FillMask | 历史推断 | __thiscall / ret 0x4 | (uint32_t wordVal) / void | Fills 5 dwords [+0x00..+0x10] with wordVal and masks top word by 0x0FFFFFFF. |
| 0x0046A650 | StdVector_DestroyBuffer | 历史推断 | __thiscall / ret |  / void | Calls operator delete(0x60AB30) on [this+0x04] and zeroes [this+0x04..+0x0C] (MSVC6 std::vector buffer teardown). |
| 0x0048D940 | std_uninitialized_fill_n_u32 | 历史推断 | __stdcall / ret 0xC | (uint32_t* dst, size_t count, const uint32_t* valPtr) / void | Copies *valPtr into dst[0..count-1] (null-guarded per element). |
| 0x0048DC10 | std_uninitialized_copy_8b | 历史推断 | __stdcall / ret 0xC | (const uint64_t* first, const uint64_t* last, uint64_t* dst) / uint64_t* | Copies 8-byte elements from [first, last) to dst. |
| 0x0048DC50 | std_uninitialized_fill_n_8b | 语义候选 | __stdcall / ret 0xC | (uint64_t* dst, size_t count, const uint64_t* valPtr) / void | Fills count 8-byte elements at dst with *valPtr. |
| 0x004B7330 | std_rbtree_696D8C::IterNext | 语义候选 | __thiscall / ret |  / void | Advances RB-tree iterator in-order using sentinel 0x696D8C under std::_Lockit(0x60B598/0x60B634). |
| 0x004C3090 | std_logic_error::ctor | 语义候选 | __thiscall / ret 0x4 | (const H3String& msg) / void* | Calls std_exception::ctor(0x61749D) with empty string(0x691210) and copies H3String msg into +0x0C. |
| 0x005093C0 | std_copy_u32 | 历史推断 | __fastcall / ret 0x4 | (const uint32_t* first, const uint32_t* last, uint32_t* dst) / uint32_t* | Copies 32-bit dwords from [first, last) to dst. |
| 0x0050AC00 | std_vector_u32::operator_assign | 历史推断 | __thiscall / ret 0x4 | (const std_vector_u32& src) / std_vector_u32* | MSVC6 std::vector<uint32_t>::operator= copy assignment. |
| 0x0051AD90 | std_istreambuf_iterator::Equal | 历史推断 | __thiscall / ret 0x4 | (const void* other) / bool | Peeks cached streambuf byte (+0x04/+0x05) or calls streambuf->vtable[+0x10] (sgetc) on both iterators and compares EOF state. |
| 0x0054C3F0 | std_vector_12b::InsertSingle | 历史推断 | __thiscall / ret 0x8 | (void* it, const void* val) / void | MSVC6 std::vector<T12>::insert single element (12-byte stride, magic 0x2AAAAAAB). |
| 0x0054CBA0 | std_vector_8b::InsertSingle | 历史推断 | __thiscall / ret 0x8 | (uint64_t* it, const uint64_t& val) / void | MSVC6 std::vector<uint64_t>::insert single element (8-byte stride). |
| 0x0054CDB0 | std_vector_u32::EraseRange | 历史推断 | __thiscall / ret 0x8 | (uint32_t* first, uint32_t* last) / uint32_t* | Shifts 4-byte elements left and updates [this+0x08]. |
| 0x0054D120 | std_vector_u32::InsertFill_R52 | 历史推断 | __thiscall / ret 0xC | (uint32_t* it, size_t count, const uint32_t& val) / void | MSVC6 std::vector<uint32_t>::insert(it, count, val) allocating via operator new(0x616ED2) (155 callers). |
| 0x0054D330 | std_vector_u64::InsertFill | 历史推断 | __thiscall / ret 0xC | (uint64_t* it, size_t count, const uint64_t& val) / void | MSVC6 std::vector<uint64_t>::insert(it, count, val) (8-byte element stride, allocates via 0x616ED2). |
| 0x00574CE0 | std_uninitialized_copy_u32 | 历史推断 | __stdcall / ret 0xC | (const uint32_t* first, const uint32_t* last, uint32_t* dst) / uint32_t* | Copies 32-bit dwords from [first, last) to dst (null-guarded), returning end pointer (104 callers). |
| 0x0060ACC0 | std_ios_base::clear | 历史推断 | __thiscall / ret 0x8 | (int state, bool reraise) / void | Sets stream state [this+0x04]=state&7 and throws ios::badbit/failbit/eofbit via _CxxThrowException(0x617547) when masked by +0x08 (23 callers). |
| 0x0060B598 | std_Lockit::ctor | 历史推断 | __thiscall / ret |  / std_Lockit* | Lazy-initializes global STL CRITICAL_SECTION at 0x6AB198 (state 0x6AB1B0 via InterlockedExchange 0x63A1D0 / InitializeCriticalSection 0x63A0DC) and enters it (199 callers). |
| 0x0060B634 | std_Lockit::dtor | 历史推断 | __thiscall / ret |  / void | Calls LeaveCriticalSection(0x6AB198) via IAT 0x63A188 if 0x6AB1B0==2 (199 callers). |
| 0x0060B66A | std_locale::_Getfacet | 历史推断 | __thiscall / ret 0x8 | (size_t id, bool useGlobal) / void* | Locks std::_Lockit(0x60B598), looks up facet id in this->_Ptr or global locale 0x6AB1BC (36 callers). |
| 0x0060B6C0 | std_locale::_Iscloc | 历史推断 | __thiscall / ret |  / bool | Locks std::_Lockit(0x60B598), compares this->_Ptr against classic locale 0x6AB1B8 / global 0x6AB1BC, unlocks(0x60B634) (36 callers). |
| 0x0060BEBF | std_StringQuad::ctor | 历史推断 | __thiscall / ret 0x4 | (const uint8_t* alloc) / void* | SEH constructor initializing 4 consecutive H3String members (+0x00, +0x10, +0x20, +0x30) via H3String::Tidy(0x4040F0, 0). |
| 0x0060BF78 | std_StringQuad::dtor | 历史推断 | __thiscall / ret |  / void | SEH destructor restoring setlocale(0x61AB8C) if +0x28>0 and freeing H3String members at +0x30, +0x20, +0x10, +0x00 via 0x4040F0(1). |
| 0x006123BD | std_wstring::Tidy | 历史推断 | __thiscall / ret 0x4 | (bool built) / void | Decrements wide-string COW refcount at [ptr-1], frees [ptr-2] via operator delete(0x60AB30) if 0/0xFF, zeroes [+0x04..+0x0C] (18 callers). |
| 0x006134B4 | std_istreambuf_iterator_w::Equal | 历史推断 | __thiscall / ret 0x4 | (const void* other) / bool | Wide-char istreambuf_iterator::equal calling _Peek(0x611FED) and comparing EOF states (17 callers). |
| 0x00404DC0 | CopyDwordIfNonNull | 历史推断 | __fastcall / ret | (uint32_t* dst, const uint32_t* src) / void | 9-byte helper: if (ecx != nullptr) *ecx = *edx; ret. |
| 0x00404DF0 | NoOp_Ret0_Stub | 历史推断 | __cdecl / ret |  / void | 1-byte trivial ret instruction (empty virtual or template destroy stub). |
| 0x004CEF80 | PairU32::Init | 历史推断 | __thiscall / ret 0x8 | (uint32_t* outPair, uint32_t second) / uint32_t* | Stores ecx into outPair[0] and second into outPair[1]. |
| 0x005B8CC0 | CopyQwordIfNonNull | 历史推断 | __fastcall / ret | (uint64_t* dst, const uint64_t* src) / void | If dst(ecx)!=NULL copies 8 bytes from src(edx) to dst(ecx). |
| 0x0047B840 | FixedPtrArray::ctor | 历史推断 | __thiscall / ret 0x4 (callee 0x4) | (int capacity) / FixedPtrArray* | 固定容量指针数组构造函数：设置 count (+0x00)=0、capacity (+0x04)=capacity，并分配指针缓冲区 (+0x08)。 |
| 0x0047B890 | FixedPtrArray::dtor | 历史推断 | __thiscall / ret (callee 0x0) |  / void | 固定容量指针数组析构函数：释放内部指针数组缓冲区 (+0x08)。 |
| 0x0047B8A0 | FixedPtrArray::PushBack | 历史推断 | __thiscall / ret 0x4 (callee 0x4) | (void* item) / int | 向固定容量指针数组追加元素：若 count < capacity 则写入 data[count++] 并返回索引，否则返回 -1。 |
| 0x0043CB10 | ReleaseComOrResourcePtr | 历史推断 | __thiscall / ret | (void) / void | Disasm body ~12 bytes (ret). Uses ECX (thiscall candidate). Offsets: +0x4. |
| 0x00447A80 | IsSpellUsefulOnStack | 历史推断 | __fastcall / ret | (int spellId, CombatStack* target) / bool | Disasm body ~1065 bytes (ret). Uses ECX (thiscall candidate). Offsets: +0x84, +0x34, +0xF4, +0x2B0. Calls: 0x004D91F0, 0x004428F0, 0x00469600, 0x005A3C80. |
| 0x00447EB0 | IsGenieSpellUsefulOnStack | 历史推断 | __fastcall / ret | (int spellId, CombatStack* target) / bool | Disasm body ~29 bytes (ret). Uses ECX (thiscall candidate). |
| 0x004492D0 | StaticInit_Bitset10_Bit0 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1A4) computing std::bitset<10>(1) << 0 into global 0x00693868. |
| 0x00449330 | StaticInit_Bitset10_Bit1 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1A8) computing (std::bitset<10>(1) & 0x1FF) << 1 into global 0x0069388C. |
| 0x00449390 | StaticInit_Bitset10_Bit2 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1AC) computing (std::bitset<10>(1) & 0xFF) << 2 into global 0x00693888. |
| 0x00449400 | StaticInit_Bitset10_Bit3 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1B0) computing (std::bitset<10>(1) & 0x7F) << 3 into global 0x0069386C. |
| 0x00449460 | StaticInit_Bitset10_Bit4 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1B4) computing (std::bitset<10>(1) & 0x3F) << 4 into global 0x00693874. |
| 0x004494C0 | StaticInit_Bitset10_Bit5 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1B8) computing (std::bitset<10>(1) & 0x1F) << 5 into global 0x00693870. |
| 0x00449520 | StaticInit_Bitset10_Bit6 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1BC) computing (std::bitset<10>(1) & 0x0F) << 6 into global 0x0069387C. |
| 0x00449580 | StaticInit_Bitset10_Bit7 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1C0) computing (std::bitset<10>(1) & 0x07) << 7 into global 0x00693860. |
| 0x004495E0 | StaticInit_Bitset10_Bit8 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1C4) computing (std::bitset<10>(1) & 0x03) << 8 into global 0x00693880. |
| 0x00449640 | StaticInit_Bitset10_Bit9 | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1C8) computing (std::bitset<10>(1) & 0x01) << 9 into global 0x00693864. |
| 0x0044A460 | GetMoraleAffectedFactionsBitset | 历史推断 | __cdecl / ret | (void) / unsigned int* | Lazy-initializes static bitset at 0x00693884 (bits 0,1,2,6,7 set, registering atexit 0x0044A4C0) and returns its pointer. |
| 0x0044A4D0 | Spell_GetCreatureResistanceFactor | 历史确认（未逐项复核） | __fastcall / ret 0x8 |  / float | pre-Orb-of-Vulnerability hard immunities (17-way switch 0x0044A8E8), Orb of Vulnerability (0x5D) bypass, mind/fire immunities, 9-way creature switch (0x0044A964: Dwarves 0.8f/0.6f, Dragons Lv3/4/All, Elementals), additive hero resistance via 0x004E46E0. |
| 0x0044ADE0 | GetCreatureCountTierText | 历史推断 | __fastcall / ret；动态退栈 0x0 | (int count, int formIndex) / const char* | Maps creature stack count against thresholds (<5, <10, <20, <50, <100, <250, <500, <1000, >=1000) and returns localized quantity tier string from 0x006A5BB8 + tier*12 + formIndex*4 (Few..Legion). |
| 0x0044B4B0 | Spell_ApplyCreatureVulnerability | 历史确认（未逐项复核） | __fastcall / ret 0x4 |  / int | jump table 0x0044B58C/0x0044B5B0 for Golem reductions (0x20:50%, 0x21:25%, 0x74:15%, 0x75:5%) and Elemental 2x spell vulnerabilities (Air/Storm, Earth/Magma, Fire/Energy, Water/Ice). |
| 0x0044C720 | MakeArtifactSlotBitset | 历史推断 | __cdecl / ret | (Bitset19* out, int count, ...) / Bitset19* | Variadic helper prologue setting up SEH frame and argument pointer for constructing a 19-bit artifact-slot bitset (falls through into loop body at 0x0044C74F). |
| 0x0044C74F | MakeArtifactSlotBitset_Body | 历史推断 | __cdecl / ret | (internal continuation of 0x0044C720) / Bitset19* | Loop body and epilogue of MakeArtifactSlotBitset (0x0044C720): sets count variadic slot indices (<0x13, throwing 'invalid bitset<N> position' otherwise) and writes 32-bit bitset to out. |
| 0x0044C7E7 | MakeArtifactSlotBitset_Catch | 历史推断 | __cdecl / noreturn | (SEH catch handler) / void | SEH catch handler block inside MakeArtifactSlotBitset (0x0044C720) that rethrows the active C++ exception via _CxxThrowException(0, 0) (0x00617547). |
| 0x0044C830 | MakeComboArtifactBitset | 历史推断 | __cdecl / ret | (Bitset144* out, int count, ...) / Bitset144* | Variadic helper prologue setting up SEH frame and zeroing 5 dwords (160 bits) for constructing a 144-bit combo-artifact component bitset (falls through into 0x0044C86C). |
| 0x0044C86C | MakeComboArtifactBitset_Body | 历史推断 | __cdecl / ret | (internal continuation of 0x0044C830) / Bitset144* | Loop body and epilogue of MakeComboArtifactBitset (0x0044C830): sets count variadic artifact IDs (<0x90, throwing 'invalid bitset<N> position' otherwise) and copies 5 dwords to out. |
| 0x0044C907 | MakeComboArtifactBitset_Catch | 历史推断 | __cdecl / noreturn | (SEH catch handler) / void | SEH catch handler block inside MakeComboArtifactBitset (0x0044C830) that rethrows the active C++ exception via _CxxThrowException(0, 0) (0x00617547). |
| 0x0044C960 | StaticInit_ComboArtifactDefs | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1D0) populating the 12 combination artifact definitions (IDs 0x81..0x8C, stride 0x18) at 0x006938D8..0x006939F7 via MakeComboArtifactBitset. |
| 0x0044CC00 | StaticInit_ArtifactSlotBitsets | 历史推断 | __cdecl / ret | (void) / void | CRT static initializer (0x0065E1D4) populating the 15 artifact slot-category bitsets at 0x00693898..0x006938D0 via MakeArtifactSlotBitset. |
| 0x0044CD50 | LoadArtifactTables | 历史推断 | __cdecl / ret | (void) / bool | Parses artraits.txt into g_ArtifactTraits (0x006939F8, stride 0x20, allocating slot-mask metadata at 0x00694C94) and artslots.txt into g_ArtifactSlotRules (0x00694BFC); marks disabled/combo flags using tables 0x0063B98C..0x0063B9BC and returns true on success. |
| 0x00467460 | Global::Combat_IsHexInsideCastleWall | 历史推断 | __fastcall / ret | (int hex) / bool | Disasm body ~34 bytes (ret). Uses ECX (thiscall candidate). Leaf routine. |
| 0x00467490 | Global::Combat_IsHexOutsideMoat | 历史推断 | __fastcall / ret | (int hex) / bool | Disasm body ~34 bytes (ret). Uses ECX (thiscall candidate). Leaf routine. |
| 0x00469670 | Combat_HexDistance | 历史确认（未逐项复核） | __fastcall / ret；动态退栈 0x0 |  / int32 | 17-column hex grid distance via axial deltas dx1/dx2 (same sign -> max(／dx1／,／dx2／), opposite sign -> ／dx1／+／dx2／). |
| 0x00469880 | Global::Combat_CalcShootAngleAndOffset | 历史推断 | __fastcall / ret 0x24 | (int creatureId, int shooterX, int shooterY, int facing, int targetX, int targetY, SpriteDef* projDef, int* outStartX, int* outStartY, int* outAnimGroup, int* outProjFrame) / void | Disasm body ~398 bytes (ret 0x24). Uses ECX (thiscall candidate). Offsets: +0x4, +0x6, +0x28, +0x2C. Calls: 0x00617F52, 0x00617DC4. |
| 0x0047AB30 | LoadCreatureBanksTxt | 历史推断 | __cdecl / ret (caller cleans) |  / bool | 加载并解析 crbanks.txt (0x006703A8)：经 0x0055C0A0 读取文本表，填充全局 11 项 CreatureBankSetup 配置数组 (0x0069503C..0x0069616C, 步长 0x190)。 |
| 0x0047B290 | LoadCreatureTraitsTxt | 历史推断 | __cdecl / ret (caller cleans) |  / bool | 加载并解析 crtraits.txt (0x00675514)：遍历 150 个生物条目并逐行调用 ParseCreatureTraitRow (0x0047B480) 填充属性表。 |
| 0x0047B480 | ParseCreatureTraitRow | 历史推断 | __fastcall / ret (callee 0x0) | (int creatureId, char** cols) / void | 解析单行生物属性文本：写入全局生物属性表 CreatureInfo (0x006703B8, 步长 0x74) 以及单数名/复数名/描述字符串数组 (0x006963E8/0x00696644/0x00696190)。 |
| 0x0047C460 | Init16BitShadowBlendMasks | 历史推断 | __fastcall / ret 0x4 (callee 0x4) | (uint32_t redMask, uint32_t greenMask, uint32_t blueMask) / void | 根据 16 位像素格式 (RGB555/RGB565) 预计算阴影半透明混合掩码，写入全局变量 0x006968A4 与 0x006968AA 供软件光栅化器使用。 |
| 0x004E67A0 | InitHeroTraitsTable | 历史确认（未逐项复核） | __cdecl / ret |  / bool | Loads 'hotraits.txt' (0x0067F154) into 156 (0x9C) entries at 0x00679E10 (stride 0x5C) and name pool 0x00698EB0. |
| 0x004E6920 | InitHeroClassTraitsTable | 历史确认（未逐项复核） | __cdecl / ret |  / bool | Loads 'hctraits.txt' (0x0067F164) into 18 (0x12) entries at 0x0067D86C and name pool 0x00699120. |
| 0x004E6B10 | InitSecondarySkillsTable | 历史确认（未逐项复核） | __cdecl / ret |  / bool | Loads 'sstraits.txt' (0x0067F174) into 28 (0x1C) entries at 0x00698CF0 (stride 0x10), name pool 0x00698B28, desc pool 0x00698B9C (0x54 ptrs). |
| 0x00526D20 | AI_TrackBuildCost | 历史确认（未逐项复核） | __fastcall / ret 0x4 |  / void | Forwards to 0x0042A470 on 0x00692950 + owner * 0x98. |
| 0x004B0A10 | H3Executive::RunManager | 历史推断 | __thiscall / ret 0x4 | (H3Manager* mgr) / int | Snapshots active manager stack, pushes mgr(0x4B0B20) + g_MouseMgr(0x699260) + g_WindowMgr(0x699280), runs executive loop; fatal-exits via 0x4F3690 on error. |
| 0x004B0B20 | H3Executive::AddManager | 语义候选 | __thiscall / ret 0x8；动态退栈 0x8 | (H3Manager* mgr, int zOrder) / int | Calls mgr->vtable[+0x00](zOrder) (Open) and inserts mgr into executive doubly-linked manager list [+0x00..+0x04]. |
| 0x004B0BF0 | H3Executive::RemoveManager | 语义候选 | __thiscall / ret 0x4；动态退栈 0x4 | (H3Manager* mgr) / void | Calls mgr->vtable[+0x04] (Stop) and unlinks mgr from executive doubly-linked manager list [+0x00..+0x04]. |
| 0x004040F0 | H3String::Tidy | 历史推断 | __thiscall / ret 0x4 | (bool freeMem) / void | Decrements refcount byte at [ptr-1] if 0 < rc < 0xFF, frees via operator delete (0x0060AB30) when zeroed, and clears ptr(+0x04), len(+0x08), cap(+0x0C). |
| 0x00404150 | H3String::AssignOrGrow | 历史推断 | __thiscall / ret 0x8 | (uint32_t pos, uint32_t newSize) / bool | H3String COW buffer helper checking newSize <= 0xFFFFFFFD (throws 0x0060AB3B) and refcount byte [ptr-1]. |
| 0x00404860 | H3String::AssignSubstr | 历史推断 | __thiscall / ret 0xC | (const H3String& src, uint32_t pos, uint32_t count) / H3String* | Bounds-checks pos against src.len (+0x08) throwing via 0x0060AC23, clamps count, handles self-assignment, and reads global sentinel 0x0063A60C. |
| 0x00404A70 | H3String::Eos | 历史确认（未逐项复核） | __thiscall / ret 0x4 | (uint32_t newLen) / void | Stores len (+0x08) = newLen and writes NUL terminator at ptr (+0x04)[newLen] = 0. |
| 0x00404A90 | H3String::Grow | 历史推断 | __thiscall / ret 0x8 | (uint32_t newSize, bool trim) / bool | Validates newSize <= 0xFFFFFFFD (throws via 0x0060AB3B), checks refcount byte [ptr-1] (0/0xFF), decrements rc and clears fields if newSize==0. |
| 0x00404BD0 | H3String::AllocBuffer | 待补研 | __thiscall / ret 4 | uint32_t newSize / void (caller convention; EAX not contractual) | Capacity normally newSize／31 (fallback exact size for overflow guard/catch); allocates capacity+2 bytes via 0x616ED2. Catch-all at 0x404C29 retries exact size+2 only on exception. Copies min(old length,capacity) to allocation+1; old data[-1] in 1..254 decremented, 0 or 255 frees data-1 via 0x60AB30. Writes this+4=data, +8=length, +0xC=capacity, data[-1]=0, data[length]=0. Allocator may return NULL; no complete NULL check before copy/write. Runtime new-handler behavior and OOM consequences OPEN. |
| 0x00404CE0 | H3String::DetachAndCopy | 历史推断 | __thiscall / ret |  / void | Decrements refcount byte [ptr-1] (0/0xFF sentinel), clears ptr(+0x04), and computes string length for buffer reallocation. |
| 0x0041B250 | H3String::AppendSubstr | 历史推断 | __thiscall / ret 0xC | (const H3String& src, size_t pos, size_t count) / H3String* | Bounds-checks via _Xran(0x60AC23)/_Xlen(0x60AB3B), detaches COW buffer, and appends substring. |
| 0x0041B340 | H3String::AppendBuffer | 历史推断 | __thiscall / ret 0x8 | (const char* buf, size_t len) / H3String* | Checks max_size(0x63A60C), throws _Xlen(0x60AB3B) on overflow, detaches COW buffer and appends raw bytes, calling Eos(0x404A70). |
| 0x0041BDB0 | H3String::DetachAtPos | 历史推断 | __thiscall / ret 0x00000008 | (uint32_t pos) / void | Bounds-checks pos <= len (+0x08) throwing via 0x0060AC23, then checks refcount byte [ptr-1]. |
| 0x004B5F40 | H3String::ReserveForAppend | 历史推断 | __thiscall / ret 0x00000008 | (uint32_t extraLen) / bool | Checks ds:0x0063A60C - len(+0x08) > extraLen (throws 0x0060AB3B) and checks [ptr-1] refcount for append growth. |
| 0x004B7EC0 | H3String::ConcatCStr | 历史推断 | __cdecl / ret | (H3String* out, const H3String& lhs, const char* rhs) / H3String* | Copies lhs via H3String::AssignSubstr(0x404860), grows buffer via H3String::Grow(0x404A90), appends C-string rhs. |
| 0x004B9230 | H3StringWrapper_Off4::dtor | 历史推断 | __thiscall / ret |  / void | Decrements COW refcount of H3String at [ecx+0x08], frees via operator delete(0x60AB30) if 0/0xFF, and zeroes [+0x08..+0x10]. |
| 0x004FCA60 | H3String::dtor | 历史推断 | __thiscall / ret |  / void | Decrements COW refcount at [ptr-1], frees via operator delete(0x60AB30) if 0/0xFF, zeroes [+0x04..+0x0C]. |
| 0x0050C600 | H3String::FormatPrintf | 历史推断 | __cdecl / ret | (H3String* out, const char* fmt, ...) / H3String* | Formats varargs via vsprintf(0x618B0E) into global scratch buffer 0x6996CC and constructs H3String in out (120 callers). |
| 0x005157D0 | H3String::ctor_EmptyWithAlloc | 历史推断 | __thiscall / ret 0x4 | (const uint8_t* alloc) / H3String* | Copies allocator byte *alloc to [this+0x00] and zeroes [+0x04..+0x0C]. |
| 0x0061985B | CRT_dosmaperr | 静态角色确认 | cdecl / ret | Win32 error code / void (candidate) | Stores doserrno, maps 45 pairs at [0x68F7B0,0x68F918) stride8; fallback error ranges 0x13..0x24 =>13, 0xBC..0xCA=>8, otherwise22. |
| 0x006198CE | CRT_errno | 静态角色确认 | cdecl / ret | none / int* | Calls 0x61D303 then returns TLS+8. |
| 0x006198D7 | CRT_doserrno | 静态角色确认 | cdecl / ret | none / uint32_t* | Calls 0x61D303 then returns TLS+0xC. |
| 0x0061A3BC | CRT_amsg_exit | 静态角色确认 | cdecl / ret (syntactic; default exit path) | int runtime_error / void (nominal) | Prints runtime error then CALL [0x68F934](255). PE data initializes pointer to 0x618E2B, which calls 0x618E3C(status,1,0); default path reaches TerminateProcess IAT 0x63A1B0 or ExitProcess IAT 0x63A1C0 at 0x618ED9. No other literal .text refs to slot; runtime alias/override not excluded. Static default target resolved; no runtime termination test. |
| 0x0061D303 | CRT_getptd | 静态角色确认 | cdecl / ret | none / thread data pointer | Uses TLS index 0x6900C0; lazily allocates 0x74 bytes; sets TLS; on failure calls 0x61A3BC(0x10); preserves Win32 last error. Thread termination ownership remains OPEN. |
| 0x0061DEE0 | CRT_UnhandledExceptionFilter | 静态角色确认 | stdcall / ret 4 | EXCEPTION_POINTERS* / filter result | Matches 0xE06D7363 with 3 parameters and magic 0x19930520, jumps 0x61D40A; otherwise validates/calls prior filter 0x6AB7F4 or returns 0. |
| 0x0061DF26 | CRT_InstallExceptionFilter | 静态角色确认 | cdecl / ret | none / not established | Sets filter 0x61DEE0 via IAT 0x63A124, saves prior filter to 0x6AB7F4. Pointer table 0x65F1FC. |
| 0x0061DF37 | CRT_RestoreExceptionFilter | 静态角色确认 | cdecl / ret | none / not established | Restores prior filter 0x6AB7F4 via IAT 0x63A124; pointer table 0x65F214. |
| 0x00434590 | FUN_00434590 | 静态角色确认 | __thiscall / ret |  / void | M22: shutdown cleanup of a 144-entry descriptor list [0x00692E20,0x00693720), stride 0x10; called from FUN_004F3690 at 0x004F36F4; for each non-null entry calls vtable slot0 with deleting flag 1, then clears the vector. Exact descriptor class, dynamic aliases and full runtime owner graph remain open. |
| 0x004CC580 | INTERIOR_LABEL_of_0x004CBD40 | 不可调用内部标签 | N/A / N/A | N/A / N/A | Interior jump target 0x4CC564 in 0x4CBD40; uses parent EBP frame. |
| 0x004D7369 | INTERIOR_LABEL_of_0x004D7240 | 不可调用内部标签 | N/A / N/A | N/A / N/A | Interior branch target 0x4D7357 in 0x4D7240. |
| 0x004E3D30 | MID_INSN_LABEL_of_0x004E3CD0 | 不可调用内部标签 | N/A / N/A | N/A / N/A | Mid-instruction byte at 0x4E3D2F fstp inside 0x4E3CD0. |
| 0x0047A670 | PtrVector::ReadFirstElement | 历史推断 | __thiscall / ret 0x4 (callee 0x4) | (uint32_t* outValue) / void | 指针容器辅助读取函数：解引用 [this+0x4] 指向的首个 32 位元素并写入 *outValue。 |
| 0x0060ADEA | VObj_645650::ctor_60ADEA | 历史推断 | __thiscall / ret |  / int | Constructor/initializer setting vtable 0x00645650. |
| 0x0060AE5C | sub_0060AE5C | 历史推断 | __thiscall / ret |  / int | Disasm body ~78 bytes (ret). Callers: 8. Reads: +0x24. Writes: +0x24. Calls: 0x0060B598, 0x0060B634. |
| 0x00423130 | std_vector_u32::InsertFill | 历史推断 | __thiscall / ret 0xc | (uint32_t* pos, size_t count, const uint32_t* val) / void | Disasm body ~519 bytes (ret 0xc). Uses ECX (thiscall candidate). Offsets: +0x8, +0x4, +0xC. Calls: 0x00616ED2, 0x0060AB30. |
| 0x00448D30 | std::vector_int::erase | 历史推断 | __thiscall / ret 0x4 | (int* pos) / void | Shifts 32-bit elements left by 4 bytes from pos+1 to end [this+0x8] and decrements end pointer by 4. |
| 0x00448D70 | std::vector_int::clear | 历史推断 | __thiscall / ret | (void) / void | Resets vector end pointer [this+0x8] to begin pointer [this+0x4], clearing all 32-bit elements without deallocating storage. |
| 0x00448DB0 | std::deque_int::erase_range | 历史推断 | __thiscall / ret 0x24 | (DequeIter* outIter, DequeIter first, DequeIter last) / DequeIter* | Erases [first, last) from a 4096-byte-chunked std::deque<int>, shifting whichever end has fewer elements, freeing empty chunks via pop_front/pop_back block helpers, and writing resulting iterator to outIter. |
| 0x004490B0 | std::deque_int::FreeFrontChunk | 历史推断 | __thiscall / ret | (void) / void | Frees front 0x1000-byte chunk of std::deque<int> via operator delete (0x0060AB30) and advances front map pointer [this+0x10]; resets iterators and frees map if size [this+0x2C]==0. |
| 0x00449130 | std::deque_int::FreeBackChunk | 历史推断 | __thiscall / ret | (void) / void | Frees back 0x1000-byte chunk of std::deque<int> via operator delete (0x0060AB30) and retreats back map pointer [this+0x20]; frees remaining chunk and map if size [this+0x2C]==0. |
| 0x004491C0 | std::deque_int_iterator::operator_add_assign | 历史推断 | __thiscall / ret 0x4 | (int offset) / void | Advances a std::deque<int>::iterator by signed element offset across 1024-int (0x1000-byte) map chunks, updating cur/first/last/node fields. |
| 0x00449230 | std::deque_int_iterator::operator_inc | 历史推断 | __thiscall / ret | (void) / DequeIter* | Increments std::deque<int>::iterator by 4 bytes, stepping to the next 0x1000-byte chunk via node+4 when reaching chunk end [this+0x4]. |
| 0x00449270 | std::deque_int_iterator::operator_dec | 历史推断 | __thiscall / ret | (void) / DequeIter* | Decrements std::deque<int>::iterator by 4 bytes, stepping to the end of the previous 0x1000-byte chunk via node-4 when at chunk start [this+0x0]. |
| 0x0044C610 | std::bitset_9_ref::operator_assign | 历史推断 | __thiscall / ret 0x4 | (bool val) / Bitset9Ref* | Sets or clears bit [this+0x4] in bitset<9> pointed to by [this+0x0], bounds-checking index < 9 (throws via 0x00434AD0). |
| 0x0044C680 | std::bitset_9::set | 历史推断 | __thiscall / ret 0x8 | (unsigned int pos, bool val) / Bitset9* | Sets or clears bit pos in a 9-bit std::bitset<9> with bounds check pos < 9. |
| 0x0044C6E0 | std::bitset_9::ctor | 历史推断 | __thiscall / ret 0x4 | (unsigned long val) / void | Initializes a 9-bit std::bitset<9> from val masked with 0x1FF. |
| 0x0044D380 | std::bitset_19::set | 历史推断 | __thiscall / ret 0x8 | (unsigned int pos, bool val) / Bitset19* | Sets or clears bit pos in a 19-bit std::bitset<19>; calls std::bitset_19::_Xran (0x0044D400) if pos >= 0x13. |
| 0x0044D3E0 | std::bitset_19::ctor | 历史推断 | __thiscall / ret 0x4 | (unsigned long val) / void | Initializes a 19-bit std::bitset<19> from val masked with 0x7FFFF. |
| 0x0044D400 | std::bitset_19::_Xran | 历史推断 | __thiscall / noreturn | (void) / void | Constructs std::out_of_range('invalid bitset<N> position') and throws via _CxxThrowException (0x00617547). |
| 0x0044D4D0 | std::bitset_144::test | 历史推断 | __thiscall / ret 0x4 | (unsigned int pos) / bool | Tests bit pos in a 144-bit std::bitset<144> (5 dwords); throws via 0x004346D0 if pos >= 0x90. |
| 0x004601F0 | StdVector8::Assign | 历史推断 | __thiscall / ret 0x4 | (const StdVector8* src) / StdVector8* | Assignment operator for MSVC6 std::vector of 8-byte elements; copies in-place when capacity suffices or frees/reallocates via 0x60AB30 and 0x616ED2. |
| 0x00460700 | StdString::CopyConstruct | 历史推断 | __thiscall / ret 0x4 | (const StdString* src) / StdString* | MSVC6 copy-on-write std::basic_string<char> copy constructor; shares buffer and increments refcount at [ptr-1] when < 0xFE, otherwise allocates and copies. |
| 0x0046A680 | StdTree_Int_Ctor | 历史推断 | __thiscall / ret 0x8 | (const void* comp, const void* alloc) / void* | Disasm body ~188 bytes (ret 0x8). Offsets: +0x4, +0x8, +0x10, +0x1. Calls: 0x00616ED2, 0x0060B598, 0x0060B634. |
| 0x0046A740 | StdTree_Int_EraseRange | 历史推断 | __thiscall / ret 0xc | (void* outIter, void* first, void* last) / void* | Disasm body ~287 bytes (ret 0xc). Offsets: +0x4, +0xC, +0x8. Calls: 0x0060B598, 0x0060B634, 0x0046AD80, 0x0060AB30. |
| 0x0046A870 | StdTree_Int_EraseNode | 历史推断 | __thiscall / ret 0x8 | (void* outIter, void* node) / void* | Disasm body ~1293 bytes (ret 0x8). Offsets: +0x4, +0x8, +0x10, +0xC. Calls: 0x0060B598, 0x0060B634, 0x0046AE00, 0x0060AB30. |
| 0x0046AD80 | StdTree_Int_EraseSubtree | 历史推断 | __thiscall / ret 0x4 | (void* node) / void | Disasm body ~124 bytes (ret 0x4). Offsets: +0x8. Calls: 0x0060B598, 0x0046AD80, 0x0060AB30, 0x0060B634. |
| 0x0046AE00 | StdTree_Int_IterInc | 历史推断 | __thiscall / ret |  / void | Disasm body ~163 bytes (ret). Offsets: +0x8, +0x4. Calls: 0x0060B598, 0x0060B634. |
| 0x0046AEB0 | StdVector_Obstacle24_InsertFill | 历史推断 | __thiscall / ret 0xc | (void* pos, uint32_t count, const void* val) / void | Disasm body ~738 bytes (ret 0xc). Uses ECX (thiscall candidate). Offsets: +0x8, +0x4, +0xC. Calls: 0x00616ED2, 0x0060AB30. |
| 0x0046B1A0 | StdVector_Obstacle24_CopyRange | 历史推断 | __thiscall / ret 0xc | (void* first, void* last, void* dst) / void* | Disasm body ~57 bytes (ret 0xc). |
| 0x0046B1E0 | StdVector_Obstacle24_FillN | 历史推断 | __thiscall / ret 0xc | (void* dst, uint32_t count, const void* val) / void | Disasm body ~47 bytes (ret 0xc). |
| 0x00473350 | std::string::substr | 历史推断 | __thiscall / ret 0xC | (std::string* outStr, size_t pos, size_t count) / std::string* | MSVC6 STL std::string::substr 实现：提取指定位置与长度的子串并写入输出字符串对象。 |
| 0x004734F0 | std::string::find | 历史推断 | __thiscall / ret 0xC | (const char* needle, size_t pos, size_t needleLen) / size_t | MSVC6 STL std::string::find 实现：在字符串中自 pos 起查找定长子串，未找到返回 npos（0xFFFFFFFF）。 |
| 0x00473580 | std::string::_Freeze | 历史推断 | __thiscall / ret |  / void | MSVC6 STL std::string::_Freeze 实现：对写时复制（COW）引用计数字符串执行分离冻结。 |
| 0x00473600 | std::vector_ptr::insert_n | 历史推断 | __thiscall / ret 0xC | (void** pos, size_t count, void* const* val) / void | MSVC6 STL std::vector<void*>::insert 实现：在指定迭代器位置插入 count 个指针元素，必要时执行缓冲区扩容迁移。 |
| 0x0043EA00 | StackPtrVector::EraseValue | 历史推断 | __fastcall / ret | (StackPtrVector* vec, CombatStack* item) / void | Disasm body ~0 bytes (none). Leaf routine. |
| 0x0041B110 | thunk_FUN_005fea80 | 历史推断 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x005FEA80). Head: jmp    0x5fea80; nop; nop. |
| 0x00472890 | thunk_FUN_005baae0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x005BAAE0). Head: jmp    0x5baae0; nop; nop. |
| 0x004D6D00 | ~exception | 语义候选 | __thiscall / jmp_thunk | (1 params) / void | Recovered atlas entry (5B, thunk=True -> 0x00617524). Head: jmp    0x617524; nop; nop. |
| 0x004DA710 | thunk_FUN_004da510 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x004DA510). Head: jmp    0x4da510; nop; nop. |
| 0x004F0B10 | thunk_FUN_0044ff50 | 语义候选 | unknown / ret 2147483647 | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x0044FF50). Head: jmp    0x44ff50; nop; nop. |
| 0x004F1190 | thunk_FUN_004f0fc0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x004F0FC0). Head: jmp    0x4f0fc0; nop; nop. |
| 0x004F82E0 | timeGetTime | 历史确认（未逐项复核） | __stdcall / jmp_thunk | (0 params) / DWORD | Recovered atlas entry (6B, thunk=True -> 0x00000006). Head: jmp    DWORD PTR ds:0x63a354; nop; nop. |
| 0x0050C1B0 | thunk_FUN_0050be10 | 历史推断 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x0050BE10). Head: jmp    0x50be10; nop; nop. |
| 0x00557340 | thunk_FUN_0044e100 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x0044E100). Head: jmp    0x44e100; nop; nop. |
| 0x005654B0 | thunk_FUN_004ea7b0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x004EA7B0). Head: jmp    0x4ea7b0; nop; nop. |
| 0x00575A60 | thunk_FUN_005fe430 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x005FE430). Head: jmp    0x5fe430; nop; nop. |
| 0x00576530 | thunk_FUN_0048fe90 | 历史推断 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x0048FE90). Head: jmp    0x48fe90; nop; nop. |
| 0x0057CA80 | thunk_FUN_00596180 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x00596180). Head: jmp    0x596180; nop; nop. |
| 0x0057D160 | thunk_FUN_005578d0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x005578D0). Head: jmp    0x5578d0; nop; nop. |
| 0x00589230 | thunk_FUN_00554ab0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x00554AB0). Head: jmp    0x554ab0; nop; nop. |
| 0x006014E0 | thunk_FUN_006014f0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x006014F0). Head: jmp    0x6014f0; nop; nop. |
| 0x00601890 | thunk_FUN_006018a0 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x006018A0). Head: jmp    0x6018a0; nop; nop. |
| 0x006034F0 | GetFileVersionInfoA | 语义候选 | __stdcall / ret 16 | (4 params) / BOOL | Recovered atlas entry (6B, thunk=True -> 0x00000001). Head: jmp    DWORD PTR ds:0x63a33c; jmp    DWORD PTR ds:0x63a344; jmp    DWORD PTR ds:0x63a340. |
| 0x006034F6 | GetFileVersionInfoSizeA | 语义候选 | __stdcall / ret 8 | (2 params) / DWORD | Recovered atlas entry (6B, thunk=True -> 0x00000003). Head: jmp    DWORD PTR ds:0x63a344; jmp    DWORD PTR ds:0x63a340; jmp    DWORD PTR ds:0x63a018. |
| 0x006034FC | VerQueryValueA | 语义候选 | __stdcall / ret 16 | (4 params) / BOOL | Recovered atlas entry (6B, thunk=True -> 0x00000002). Head: jmp    DWORD PTR ds:0x63a340; jmp    DWORD PTR ds:0x63a018; jmp    DWORD PTR ds:0x63a360. |
| 0x00603502 | DirectDrawCreate | 历史确认（未逐项复核） | unknown / ret 2147483647 | (0 params) / undefined | Recovered atlas entry (6B, thunk=True -> 0x00000032). Head: jmp    DWORD PTR ds:0x63a018; jmp    DWORD PTR ds:0x63a360; jmp    DWORD PTR ds:0x63a364. |
| 0x00603508 | closesocket | 语义候选 | __stdcall / ret 4 | (1 params) / int | Recovered atlas entry (6B, thunk=True -> 0x00000033). Head: jmp    DWORD PTR ds:0x63a360; jmp    DWORD PTR ds:0x63a364; jmp    DWORD PTR ds:0x63a37c. |
| 0x0060350E | inet_ntoa | 语义候选 | __stdcall / ret 4 | (1 params) / char * | Recovered atlas entry (6B, thunk=True -> 0x00000034). Head: jmp    DWORD PTR ds:0x63a364; jmp    DWORD PTR ds:0x63a37c; jmp    DWORD PTR ds:0x63a368. |
| 0x00603514 | gethostbyname | 语义候选 | __stdcall / ret 4 | (1 params) / hostent * | Recovered atlas entry (6B, thunk=True -> 0x0000003A). Head: jmp    DWORD PTR ds:0x63a37c; jmp    DWORD PTR ds:0x63a368; jmp    DWORD PTR ds:0x63a36c. |
| 0x0060351A | gethostname | 语义候选 | __stdcall / ret 8 | (2 params) / int | Recovered atlas entry (6B, thunk=True -> 0x00000035). Head: jmp    DWORD PTR ds:0x63a368; jmp    DWORD PTR ds:0x63a36c; jmp    DWORD PTR ds:0x63a370. |
| 0x00603520 | ioctlsocket | 语义候选 | __stdcall / ret 12 | (3 params) / int | Recovered atlas entry (6B, thunk=True -> 0x00000036). Head: jmp    DWORD PTR ds:0x63a36c; jmp    DWORD PTR ds:0x63a370; jmp    DWORD PTR ds:0x63a374. |
| 0x00603526 | bind | 语义候选 | __stdcall / ret 12 | (3 params) / int | Recovered atlas entry (6B, thunk=True -> 0x00000037). Head: jmp    DWORD PTR ds:0x63a370; jmp    DWORD PTR ds:0x63a374; jmp    DWORD PTR ds:0x63a380. |
| 0x0060352C | htonl | 语义候选 | __stdcall / ret 4 | (1 params) / u_long | Recovered atlas entry (6B, thunk=True -> 0x00000038). Head: jmp    DWORD PTR ds:0x63a374; jmp    DWORD PTR ds:0x63a380; jmp    DWORD PTR ds:0x63a384. |
| 0x00603532 | htons | 语义候选 | __stdcall / ret 4 | (1 params) / u_short | Recovered atlas entry (6B, thunk=True -> 0x0000003B). Head: jmp    DWORD PTR ds:0x63a380; jmp    DWORD PTR ds:0x63a384; jmp    DWORD PTR ds:0x63a378. |
| 0x00603538 | socket | 语义候选 | __stdcall / ret 12 | (3 params) / SOCKET | Recovered atlas entry (6B, thunk=True -> 0x0000003C). Head: jmp    DWORD PTR ds:0x63a384; jmp    DWORD PTR ds:0x63a378; jmp    DWORD PTR ds:0x63a03c. |
| 0x0060353E | WSAStartup | 语义候选 | __stdcall / ret 8 | (2 params) / int | Recovered atlas entry (6B, thunk=True -> 0x00000039). Head: jmp    DWORD PTR ds:0x63a378; jmp    DWORD PTR ds:0x63a03c; jmp    DWORD PTR ds:0x63a040. |
| 0x0060FF7B | thunk_FUN_0060ff80 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x0060FF80). Head: jmp    0x60ff80; push   esi; mov    esi,ecx. |
| 0x00614CE1 | thunk_FUN_00614ce6 | 语义候选 | unknown / jmp_thunk | (0 params) / undefined | Recovered atlas entry (5B, thunk=True -> 0x00614CE6). Head: jmp    0x614ce6; push   esi; mov    esi,ecx. |
| 0x004F3690 | App::FatalTerminate | 历史推断 | __fastcall / ret | (const char* message) / void | Sets termination flags (0x69958D, 0x6989FC, 0x699608), stops g_SoundMgr(0x6993C4), restores display(0x6019A0), shows MessageBoxA('Unexpected Program Termination'), tears down singletons. |
| 0x004F7FB0 | Win32::PumpMessages | 历史推断 | __cdecl / ret |  / void | Sets g_InMessagePump(0x6995B8)=1, drains PeekMessageA(0x63A334)/TranslateMessage(0x63A25C)/DispatchMessageA(0x63A258), handles IsIconic(0x63A2A8) pause loop on g_hWnd(0x699600).；OBSERVE_ONLY / conditional yield; no unconditional sleep; AI/video/network callers. |
| 0x004E6500 | msvc6::vector_u32::insert_one | 历史确认（未逐项复核） | __thiscall / ret 0x4 |  / void | MSVC6 std::vector<uint32_t> single-element insert ([+0x04]=first, [+0x08]=last, [+0x0C]=end). |
| 0x005A9450 | msvc6::rbtree_int::insert | 历史推断 | __thiscall / ret 0x8 | (std::pair<iterator, bool>* outResult, const int* key) / std::pair<iterator, bool>* | MSVC6 STL red-black tree unique/multi insertion wrapper (used by 0x0059FE30). Traverses tree using sentinel 0x00694F50 under _Lockit (0x0060B598/0x0060B634), checks duplicate via iterator decrement (0x005A9870) when multi-key flag [+0x8]==0, and delegates node insertion to 0x005A9570. |
| 0x005A9570 | msvc6::rbtree_int::_Insert | 历史推断 | __thiscall / ret 0x10 | (iterator* outIter, void* hintNode, void* parentNode, const int* key) / iterator* | Allocates a 0x14-byte RB-tree node via operator new (0x00616ED2), links left/right/parent pointers and updates head/min/max and node count ([+0xC]), then rebalances colors and performs left/right rotations around sentinel 0x00694F50. |
| 0x005A9870 | msvc6::rbtree_int::iterator::_Dec | 历史推断 | __thiscall / ret | (void) / void | Decrements an MSVC6 STL RB-tree iterator to its in-order predecessor using sentinel 0x00694F50 under _Lockit (0x0060B598/0x0060B634), handling end header wraparound, left-subtree rightmost descent, and parent ascent. |
| 0x00423110 | std_vector_u32::Size | 历史确认（未逐项复核） | __thiscall / ret | (void) / size_t | Returns ([this+0x8] - [this+0x4]) >> 2, or 0 if [this+0x4] is null. |
