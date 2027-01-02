// Header functions whose one kept copy sits in game code: LIBRARY annotations for the library calls that reach them.

// LIBRARY: SADX 0x00405f80
// ?GetSubject@?$Singleton@VSOCAudioSystem@@@Base@Magic@@QAEPAVSOCAudioSystem@@XZ

// LIBRARY: SADX 0x00406000
// ?GetSubject@?$Singleton@VSOCInput@@@Base@Magic@@QAEPAVSOCInput@@XZ

// std::string::basic_string(const char *): six constructors share the printed name, so this one uses the decorated name.
// LIBRARY: SADX 0x00402f90
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z

// LIBRARY: SADX 0x00402fd0
// ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// LIBRARY: SADX 0x00403030
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD@Z

// LIBRARY: SADX 0x004030e0
// ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEX_NI@Z

// LIBRARY: SADX 0x00403140
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: SADX 0x004032e0
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// LIBRARY: SADX 0x004033d0
// ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXII@Z

// DIFF: code: our link keeps the copy of an unoptimized file, and the original keeps one of an optimized file.
// TEMPLATE: SADX 0x00426a00
// ??R?$Matrix4@M@MATH@Magic@@QAEAAMHH@Z

// SYNTHETIC: SADX 0x00435420
// SOCFile::~SOCFile

// LIBRARY: SADX 0x005888f0
// ?c_str@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QBEPB_WXZ

// LIBRARY: SADX 0x005889f0
// ?size@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QBEIXZ

// LIBRARY: SADX 0x004bab50
// ??0?$_Vector_const_iterator@V?$_Vector_val@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@@std@@QAE@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@1@PBU_Container_base0@1@@Z

// LIBRARY: SADX 0x005fb840
// ?clear@?$list@ULBOnData@@V?$allocator@ULBOnData@@@std@@@std@@QAEXXZ

// LIBRARY: SADX 0x00588a10
// ??A?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAEAAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@1@I@Z

// LIBRARY: SADX 0x004081c0
// std::locale::facet::_Incref

// LIBRARY: SADX 0x004081f0
// std::locale::facet::_Decref

// LIBRARY: SADX 0x00408240
// std::locale::~locale

// LIBRARY: SADX 0x0040afa0
// IsEqualGUID

// LIBRARY: SADX 0x0040b010
// ==

// LIBRARY: SADX 0x0092b960
// ??1IniFile@Base@Magic@@QAE@XZ

// LIBRARY: SADX 0x0058a420
// ??$AngleUniform@M@Math@MATH@Magic@@SAMM@Z

// The std copies at the end of advertise.c's code, in the game's order.
// LIBRARY: SADX 0x00588800
// ??0?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@PB_W@Z

// LIBRARY: SADX 0x00588890
// ??1?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE@XZ

// LIBRARY: SADX 0x005889a0
// ??1?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAE@XZ

// LIBRARY: SADX 0x00588b10
// ?assign@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEAAV12@$$QAV12@@Z

// LIBRARY: SADX 0x00588c90
// ?assign@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEAAV12@ABV12@II@Z

// LIBRARY: SADX 0x00588e00
// ?_Tidy@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEX_NI@Z

// LIBRARY: SADX 0x00588ea0
// ?_Assign_rv@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAEX$$QAV12@@Z

// LIBRARY: SADX 0x00588f80
// ?_Reserve@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@IAEXI@Z

// LIBRARY: SADX 0x00589020
// ?_Tidy@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@IAEXXZ

// LIBRARY: SADX 0x005890d0
// ?_Insert_n@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@IAEXV?$_Vector_const_iterator@V?$_Vector_val@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@@2@IABV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@2@@Z

// LIBRARY: SADX 0x00589930
// ??1?$_Vector_val@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAE@XZ

// LIBRARY: SADX 0x00589940
// ?assign@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEAAV12@PB_WI@Z

// LIBRARY: SADX 0x00589a70
// ?erase@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEAAV12@II@Z

// LIBRARY: SADX 0x00589c10
// ?_Grow@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAE_NI_N@Z

// LIBRARY: SADX 0x00589d10
// ?push_back@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAEX$$QAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@2@@Z

// LIBRARY: SADX 0x00589df0
// ?reserve@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAEXI@Z

// LIBRARY: SADX 0x00589fc0
// ?clear@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAEXXZ

// LIBRARY: SADX 0x0058a010
// ?_Grow_to@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@IBEII@Z

// LIBRARY: SADX 0x0058a090
// ?_Copy@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@QAEXII@Z

// LIBRARY: SADX 0x0058a330
// ?erase@?$vector@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@@std@@@2@0@Z

// LIBRARY: SADX 0x0058a4b0
// ??$_Cons_val@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@std@@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@2@ABV32@@std@@YAXAAV?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@0@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@ABV20@@Z

// LIBRARY: SADX 0x0058a4d0
// ??$_Cons_val@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@std@@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@2@V32@@std@@YAXAAV?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@0@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@$$QAV20@@Z

// LIBRARY: SADX 0x0058a560
// ??$_Allocate@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@std@@YAPAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@IPAV10@@Z

// LIBRARY: SADX 0x0058a5d0
// ??$_Allocate@_W@std@@YAPA_WIPA_W@Z

// LIBRARY: SADX 0x0058a710
// ??$_Uninit_fill_n@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@IV12@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@V12@@std@@YAXPAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@IPBV10@AAV?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// LIBRARY: SADX 0x0058a7d0
// ??$_Construct@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@ABV12@@std@@YAXPAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@ABV10@@Z

// LIBRARY: SADX 0x0058a870
// ??$_Uninit_move@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@PAV12@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@2@V12@@std@@YAPAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@PAV10@00AAV?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// The vector members of FUN_004b6590_0 * that src/unplaced/FUN_004b1a40.cpp instantiates.
// TEMPLATE: SADX 0x004b6590
// std::vector<FUN_004b6590_0 *,std::allocator<FUN_004b6590_0 *> >::clear

// TEMPLATE: SADX 0x004b6720
// ?erase@?$vector@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@QAE?AV?$_Vector_iterator@V?$_Vector_val@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x004b6860
// std::vector<FUN_004b6590_0 *,std::allocator<FUN_004b6590_0 *> >::_Grow_to

// TEMPLATE: SADX 0x004204d0
// ?push_back@?$vector@UFUN_004208c0_0@@V?$allocator@UFUN_004208c0_0@@@std@@@std@@QAEXABUFUN_004208c0_0@@@Z

// TEMPLATE: SADX 0x0041de30
// std::vector<FUN_00420960_0,std::allocator<FUN_00420960_0> >::_Reserve

// More std copies that sit in game code, found by their bytes.
// LIBRARY: SADX 0x00403060
// ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z

// LIBRARY: SADX 0x00403230
// ?_Grow@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE_NI_N@Z

// LIBRARY: SADX 0x00403540
// ?allocate@?$allocator@D@std@@QAEPADI@Z

// LIBRARY: SADX 0x00406180
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@$$QAV12@@Z

// SYNTHETIC: SADX 0x00401010
// std::bad_alloc::`scalar deleting destructor'

// TEMPLATE: SADX 0x004035a0
// ??0bad_alloc@std@@QAE@ABV01@@Z

// TEMPLATE: SADX 0x00406200
// ??1?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@QAE@XZ

// TEMPLATE: SADX 0x00406230
// ?erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x00406300
// ?_Lbound@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@IAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@@Z

// TEMPLATE: SADX 0x00406400
// ?erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@2@@Z

// TEMPLATE: SADX 0x004066a0
// ?_Erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x00406700
// ?_Lrotate@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x00406760
// ?_Rrotate@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x004067c0
// ?_Max@?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x004067e0
// ??E?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x00406b30
// ?_Insert@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@IAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@@2@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@2@1@Z

// TEMPLATE: SADX 0x00406d70
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAXU?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAX@std@@@2@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x00407090
// ?_Reserve@?$vector@UFileInfo_t@FileTree_t@Base@Magic@@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@@std@@IAEXI@Z

// TEMPLATE: SADX 0x00407100
// ?reserve@?$vector@UFileInfo_t@FileTree_t@Base@Magic@@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x004071f0
// ?allocate@?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@QAEPAUFileInfo_t@FileTree_t@Base@Magic@@I@Z

// LIBRARY: SADX 0x004073c0
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: SADX 0x004074e0
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// TEMPLATE: SADX 0x00407610
// ??0FileInfo_t@FileTree_t@Base@Magic@@QAE@ABU0123@@Z

// TEMPLATE: SADX 0x00407680
// ??$_Uninit_move@PAUFileInfo_t@FileTree_t@Base@Magic@@PAU1234@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@U1234@@std@@YAPAUFileInfo_t@FileTree_t@Base@Magic@@PAU1234@00AAV?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// TEMPLATE: SADX 0x00407770
// ??$_Dest_val@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@UFileInfo_t@FileTree_t@Base@Magic@@@std@@YAXAAV?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@0@PAUFileInfo_t@FileTree_t@Base@Magic@@@Z

// LIBRARY: SADX 0x004077a0
// ?find@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDII@Z

// TEMPLATE: SADX 0x00409190
// ?erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x00409250
// ?_Lbound@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@IAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@@Z

// TEMPLATE: SADX 0x00409370
// ?erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@2@@Z

// TEMPLATE: SADX 0x00409620
// ??E?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@std@@QAEAAV01@XZ

// LIBRARY: SADX 0x00409670
// ?_Erase@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x004096f0
// ?_Lrotate@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x00409750
// ?_Rrotate@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x004097b0
// ?_Max@?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0040a420
// ?_Insert@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@IAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@@2@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@2@1@Z

// TEMPLATE: SADX 0x0040a880
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0040ac20
// ??$_Buynode@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@?$_Tree_val@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@std@@QAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@$0A@@std@@@1@$$QAU?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@1@@Z

// SYNTHETIC: SADX 0x0040ad40
// Magic::INPUT::Input::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040b020
// Magic::INPUT::Controller::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040bce0
// Magic::RenderCore::InputLayout::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040d940
// Magic::RenderCore::Texture::`vector deleting destructor'

// SYNTHETIC: SADX 0x0040f020
// ConfigManager::`scalar deleting destructor'

// TEMPLATE: SADX 0x0041a8d0
// ?allocate@?$allocator@UFUN_004208c0_0@@@std@@QAEPAUFUN_004208c0_0@@I@Z

// TEMPLATE: SADX 0x0041a930
// ?allocate@?$allocator@UFUN_00420960_0@@@std@@QAEPAUFUN_00420960_0@@I@Z

// TEMPLATE: SADX 0x0041ca20
// ??$_Uninit_move@PAUFUN_004208c0_0@@PAU1@V?$allocator@UFUN_004208c0_0@@@std@@U1@@std@@YAPAUFUN_004208c0_0@@PAU1@00AAV?$allocator@UFUN_004208c0_0@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// TEMPLATE: SADX 0x0041ca60
// ??$_Uninit_move@PAUFUN_00420960_0@@PAU1@V?$allocator@UFUN_00420960_0@@@std@@U1@@std@@YAPAUFUN_00420960_0@@PAU1@00AAV?$allocator@UFUN_00420960_0@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// TEMPLATE: SADX 0x0041caa0
// ?_Tidy@?$vector@UFUN_004208c0_0@@V?$allocator@UFUN_004208c0_0@@@std@@@std@@IAEXXZ

// TEMPLATE: SADX 0x0041d2d0
// ?reserve@?$vector@UFUN_004208c0_0@@V?$allocator@UFUN_004208c0_0@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x0041d3e0
// ?reserve@?$vector@UFUN_00420960_0@@V?$allocator@UFUN_00420960_0@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x0041ddb0
// ?_Reserve@?$vector@UFUN_004208c0_0@@V?$allocator@UFUN_004208c0_0@@@std@@@std@@IAEXI@Z

// SYNTHETIC: SADX 0x004248c0
// SOCController::`scalar deleting destructor'

// TEMPLATE: SADX 0x004b65e0
// ?push_back@?$vector@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@QAEXABQAUFUN_004b6590_0@@@Z

// TEMPLATE: SADX 0x004b66c0
// ?_Tidy@?$vector@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@IAEXXZ

// TEMPLATE: SADX 0x004b67d0
// ?_Reserve@?$vector@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@IAEXI@Z

// TEMPLATE: SADX 0x004b68e0
// ?reserve@?$vector@PAUFUN_004b6590_0@@V?$allocator@PAUFUN_004b6590_0@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x004b6a60
// ??$_Cons_val@V?$allocator@PAUFUN_004b6590_0@@@std@@PAUFUN_004b6590_0@@ABQAU3@@std@@YAXAAV?$allocator@PAUFUN_004b6590_0@@@0@PAPAUFUN_004b6590_0@@ABQAU2@@Z

// TEMPLATE: SADX 0x004b6aa0
// ??$_Cons_val@V?$allocator@PAUFUN_004b6590_0@@@std@@PAUFUN_004b6590_0@@AAPAU3@@std@@YAXAAV?$allocator@PAUFUN_004b6590_0@@@0@PAPAUFUN_004b6590_0@@AAPAU2@@Z

// TEMPLATE: SADX 0x004b6ae0
// ??$_Allocate@PAUFUN_004b6590_0@@@std@@YAPAPAUFUN_004b6590_0@@IPAPAU1@@Z

// LIBRARY: SADX 0x0058a940
// ??$_Dest_val@V?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@std@@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@2@@std@@YAXAAV?$allocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@@0@PAV?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@0@@Z

// LIBRARY: SADX 0x0058a9b0
// ??0?$list@ULBOnData@@V?$allocator@ULBOnData@@@std@@@std@@QAE@XZ

// LIBRARY: SADX 0x0058aa10
// ??$_Allocate@U_Node@?$_List_nod@ULBOnData@@V?$allocator@ULBOnData@@@std@@@std@@@std@@YAPAU_Node@?$_List_nod@ULBOnData@@V?$allocator@ULBOnData@@@std@@@0@IPAU120@@Z

// LIBRARY: SADX 0x0058aa80
// ??1?$_List_val@ULBOnData@@V?$allocator@ULBOnData@@@std@@@std@@QAE@XZ

// LIBRARY: SADX 0x00582ad0
// floorf

// LIBRARY: SADX 0x005f5a30
// swprintf

// LIBRARY: SADX 0x005fb8d0
// ?_Insert@?$list@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@std@@QAEXV?$_List_const_iterator@V?$_List_val@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@std@@@2@ABUDAT_05edd970_1@@@Z

// LIBRARY: SADX 0x005fb960
// ?_Buynode@?$_List_val@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@std@@QAEPAU_Node@?$_List_nod@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@2@PAU342@0ABUDAT_05edd970_1@@@Z

// LIBRARY: SADX 0x005fba20
// ??$_Cons_val@V?$allocator@UDAT_05edd970_1@@@std@@UDAT_05edd970_1@@ABU3@@std@@YAXAAV?$allocator@UDAT_05edd970_1@@@0@PAUDAT_05edd970_1@@ABU2@@Z

// LIBRARY: SADX 0x005fba70
// ??$_Allocate@U_Node@?$_List_nod@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@std@@@std@@YAPAU_Node@?$_List_nod@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@0@IPAU120@@Z

// LIBRARY: SADX 0x005fbae0
// ??0?$list@UDAT_05edd970_1@@V?$allocator@UDAT_05edd970_1@@@std@@@std@@QAE@XZ

// LIBRARY: SADX 0x0041a400
// ?GetSubject@?$Singleton@VSOCTimer@@@Base@Magic@@QAEPAVSOCTimer@@XZ

// TEMPLATE: SADX 0x0040c290
// ?clear@?$TrieShaderParam@PAV?$ShaderParam@_N@RenderCore@Magic@@@RenderCore@Magic@@QAEXXZ

// TEMPLATE: SADX 0x0040c340
// ??0?$list@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@QAE@XZ

// TEMPLATE: SADX 0x0040c3a0
// ??1?$list@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@QAE@XZ

// TEMPLATE: SADX 0x0040c3e0
// ?erase@?$list@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@QAE?AV?$_List_iterator@V?$_List_val@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@@2@V?$_List_const_iterator@V?$_List_val@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x0040c470
// ?_Buynode@?$_List_val@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@QAEPAU_Node@?$_List_nod@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@2@PAU342@0ABQAVResource@RenderCore@Magic@@@Z

// TEMPLATE: SADX 0x0040c4d0
// ??$remove@V?$_List_iterator@V?$_List_val@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@@std@@PAVResource@RenderCore@Magic@@@std@@YA?AV?$_List_iterator@V?$_List_val@PAVResource@RenderCore@Magic@@V?$allocator@PAVResource@RenderCore@Magic@@@std@@@std@@@0@V10@0ABQAVResource@RenderCore@Magic@@@Z

// std::operator+(std::string&&, const char *)
// LIBRARY: SADX 0x00407370
// ??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@$$QAV10@PBD@Z

// std::operator+(std::string&&, std::string&&)
// LIBRARY: SADX 0x00433bb0
// ??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@$$QAV10@0@Z

// LIBRARY: SADX 0x00433860
// ?insert@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@IABV12@II@Z

// SYNTHETIC: SADX 0x00403980
// IModule::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040b900
// Magic::RenderCore::Material::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040b930
// Magic::RenderCore::ShaderParamData::ShaderParamData

// SYNTHETIC: SADX 0x0040b9b0
// Magic::RenderCore::ShaderParamData::~ShaderParamData

// TEMPLATE: SADX 0x0040bb40
// ??1?$ShaderParamPool@_N@RenderCore@Magic@@QAE@XZ

// TEMPLATE: SADX 0x0040bb90
// ??0?$TrieShaderParam@PAV?$ShaderParam@_N@RenderCore@Magic@@@RenderCore@Magic@@QAE@XZ

// TEMPLATE: SADX 0x0040bc10
// ?Destroy@?$TrieShaderParam@PAV?$ShaderParam@_N@RenderCore@Magic@@@RenderCore@Magic@@AAEXPAUNode@123@@Z

// SYNTHETIC: SADX 0x0040bc50
// Magic::RenderCore::VertexBuffer::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040c080
// Magic::RenderCore::PixelShader::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040c110
// Magic::RenderCore::VertexShader::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040c1e0
// Magic::RenderCore::Resource::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040c260
// Magic::RenderCore::ShaderStage::`scalar deleting destructor'

// SYNTHETIC: SADX 0x0040c300
// Magic::RenderCore::ResourceProfiler::`scalar deleting destructor'

// SYNTHETIC: SADX 0x004191b0
// Magic::RenderCore::IndexBuffer::`scalar deleting destructor'

// SYNTHETIC: SADX 0x00404590
// BossChaos0Models::`scalar deleting destructor'

// SYNTHETIC: SADX 0x00406ea0
// Magic::Base::FileTree_t::`scalar deleting destructor'

// TEMPLATE: SADX 0x00407240
// ??$FUN_00407240@UDir_t@FileTree_t@Base@Magic@@@Base@Magic@@YAXAAV?$vector@PAUDir_t@FileTree_t@Base@Magic@@V?$allocator@PAUDir_t@FileTree_t@Base@Magic@@@std@@@std@@@Z

// LIBRARY: SADX 0x004072a0
// ??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z

// LIBRARY: SADX 0x00409a70
// ??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@$$QAV10@ABV10@@Z

// LIBRARY: SADX 0x00406fb0
// ?push_back@?$vector@UFileInfo_t@FileTree_t@Base@Magic@@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@@std@@QAEXABUFileInfo_t@FileTree_t@Base@Magic@@@Z

// LIBRARY: SADX 0x0040ae40
// ?_Reserve@?$vector@PAUDir_t@FileTree_t@Base@Magic@@V?$allocator@PAUDir_t@FileTree_t@Base@Magic@@@std@@@std@@IAEXI@Z

// LIBRARY: SADX 0x004075d0
// ??$_Destroy_range@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@@std@@YAXPAUFileInfo_t@FileTree_t@Base@Magic@@0AAV?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z

// LIBRARY: SADX 0x00408c90
// ??A?$map@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@@std@@QAEAAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@ABV21@@Z

// LIBRARY: SADX 0x00406f60
// ??0?$vector@UFileInfo_t@FileTree_t@Base@Magic@@V?$allocator@UFileInfo_t@FileTree_t@Base@Magic@@@std@@@std@@QAE@XZ

// LIBRARY: SADX 0x00403130
// ?_Myptr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ

// TEMPLATE: SADX 0x0041a490
// ?_Min@?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0041a4b0
// ?_Max@?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0041a4d0
// ?_Min@?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0041a4f0
// ?_Max@?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0041a510
// ??E?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0041a560
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0041a5c0
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0041a880
// ??E?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0041a9f0
// ?_Lrotate@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041aa50
// ?_Rrotate@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041aab0
// ?_Lrotate@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041ab10
// ?_Rrotate@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041bd40
// ?_Insert@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@IAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@1@Z

// TEMPLATE: SADX 0x0041bf70
// ?_Insert@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@IAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@1@Z

// TEMPLATE: SADX 0x0041c860
// ?_Linsert@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAE?AU?$pair@V?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@std@@_N@2@PAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@_N@Z

// TEMPLATE: SADX 0x0041c940
// ?_Linsert@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAE?AU?$pair@V?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@std@@_N@2@PAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@_N@Z

// TEMPLATE: SADX 0x0041cc70
// ?_Insert@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@PAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041cdd0
// ?_Insert@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@PAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041cf30
// ??$_Buynode@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@1@$$QAU?$pair@$$CBHU_D3DLIGHT9@@@1@@Z

// TEMPLATE: SADX 0x0041d130
// ??$_Buynode@U?$pair@$$CBH_N@std@@@?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@1@$$QAU?$pair@$$CBH_N@1@@Z

// TEMPLATE: SADX 0x0041d1a0
// ??A?$map@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@@std@@QAEAAU_D3DLIGHT9@@ABH@Z

// TEMPLATE: SADX 0x0041dd30
// ??A?$map@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@@std@@QAEAA_NABH@Z

// TEMPLATE: SADX 0x00434cc0
// ?Length@?$Vector@$02M@MATH@Magic@@QBEMXZ

// DIFF: code: the original keeps its two temporaries in slots of their own, this source reuses the slot of the parameter.
// TEMPLATE: SADX 0x00434db0
// ??$Normalize@M@MATH@Magic@@YA?AV?$Vector3@M@01@ABV201@@Z

// TEMPLATE: SADX 0x0041ab70
// ?Length@?$Vector@$03M@MATH@Magic@@QBEMXZ

// TEMPLATE: SADX 0x0041bcd0
// ?Normalize@?$Vector@$03M@MATH@Magic@@QAEMXZ

// TEMPLATE: SADX 0x0041a990
// ?allocate@?$allocator@H@std@@QAEPAHI@Z

// TEMPLATE: SADX 0x0041c300
// ?reserve@?$vector@HV?$allocator@H@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x0041c380
// ?erase@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@@Z

// TEMPLATE: SADX 0x0041c5d0
// ?erase@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@@Z

// TEMPLATE: SADX 0x0041c820
// ?_Erase@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0041cad0
// ?_Reserve@?$vector@HV?$allocator@H@std@@@std@@IAEXI@Z

// TEMPLATE: SADX 0x0041cb30
// ?erase@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x0041cbd0
// ?clear@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAEXXZ

// TEMPLATE: SADX 0x0041cc20
// ?clear@?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAEXXZ

// TEMPLATE: SADX 0x0041cfb0
// ??$_Buynode@U?$pair@HPAVInputLayout@RenderCore@Magic@@@std@@@?$_Tree_val@V?$_Tmap_traits@HPAVInputLayout@RenderCore@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAVInputLayout@RenderCore@Magic@@@std@@@5@$0A@@std@@@std@@QAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAVInputLayout@RenderCore@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAVInputLayout@RenderCore@Magic@@@std@@@5@$0A@@std@@@1@$$QAU?$pair@HPAVInputLayout@RenderCore@Magic@@@1@@Z

// TEMPLATE: SADX 0x0041d020
// ?push_back@?$vector@HV?$allocator@H@std@@@std@@QAEX$$QAH@Z

// TEMPLATE: SADX 0x0041d090
// ?erase@?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x0041d250
// ??A?$map@HPAVInputLayout@RenderCore@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAVInputLayout@RenderCore@Magic@@@std@@@5@@std@@QAEAAPAVInputLayout@RenderCore@Magic@@$$QAH@Z

// TEMPLATE: SADX 0x0041deb0
// ??1?$_Tree@V?$_Tmap_traits@HU_D3DLIGHT9@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHU_D3DLIGHT9@@@std@@@3@$0A@@std@@@std@@QAE@XZ

// TEMPLATE: SADX 0x0041df10
// ??1?$_Tree@V?$_Tmap_traits@H_NU?$less@H@std@@V?$allocator@U?$pair@$$CBH_N@std@@@2@$0A@@std@@@std@@QAE@XZ

// TEMPLATE: SADX 0x0040ae90
// ?reserve@?$vector@PAVcFontTex@Font@Magic@@V?$allocator@PAVcFontTex@Font@Magic@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x0040af10
// ?allocate@?$allocator@PAVcFontTex@Font@Magic@@@std@@QAEPAPAVcFontTex@Font@Magic@@I@Z

// TEMPLATE: SADX 0x0040b180
// ?_Lrotate@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0040b350
// ?clear@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAEXXZ

// TEMPLATE: SADX 0x0040b3a0
// ?_Erase@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0040b3e0
// ?_Max@?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@SAPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@PAU342@@Z

// TEMPLATE: SADX 0x0040bd90
// ?push_back@?$vector@UInputElementDesc_t@RenderCore@Magic@@V?$allocator@UInputElementDesc_t@RenderCore@Magic@@@std@@@std@@QAEXABUInputElementDesc_t@RenderCore@Magic@@@Z

// TEMPLATE: SADX 0x0040be40
// ?_Reserve@?$vector@UInputElementDesc_t@RenderCore@Magic@@V?$allocator@UInputElementDesc_t@RenderCore@Magic@@@std@@@std@@IAEXI@Z

// TEMPLATE: SADX 0x0040beb0
// ?reserve@?$vector@UInputElementDesc_t@RenderCore@Magic@@V?$allocator@UInputElementDesc_t@RenderCore@Magic@@@std@@@std@@QAEXI@Z

// TEMPLATE: SADX 0x00403900
// ?compare@?$char_traits@D@std@@SAHPBD0I@Z

// TEMPLATE: SADX 0x00403bb0
// ?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z

// TEMPLATE: SADX 0x0040b400
// ?_Insert@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@IAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@_NPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@1@Z

// TEMPLATE: SADX 0x0040b800
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@U_Iterator_base0@2@@std@@QAEAAV01@XZ

// TEMPLATE: SADX 0x0040c030
// ??$_Uninit_move@PAUInputElementDesc_t@RenderCore@Magic@@PAU123@V?$allocator@UInputElementDesc_t@RenderCore@Magic@@@std@@U123@@std@@YAPAUInputElementDesc_t@RenderCore@Magic@@PAU123@00AAV?$allocator@UInputElementDesc_t@RenderCore@Magic@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z

// TEMPLATE: SADX 0x0040d510
// ??$_Buynode@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAEPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@1@$$QAU?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@1@@Z

// TEMPLATE: SADX 0x0040d710
// ??1?$map@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@@std@@QAE@XZ

// TEMPLATE: SADX 0x0040e5d0
// ?push_back@?$vector@PAVcFontTex@Font@Magic@@V?$allocator@PAVcFontTex@Font@Magic@@@std@@@std@@QAEXABQAVcFontTex@Font@Magic@@@Z

// TEMPLATE: SADX 0x0040e7b0
// ?_Linsert@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAE?AU?$pair@V?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@std@@_N@2@PAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@_N@Z

// TEMPLATE: SADX 0x0040bf90
// ?allocate@?$allocator@UInputElementDesc_t@RenderCore@Magic@@@std@@QAEPAUInputElementDesc_t@RenderCore@Magic@@I@Z

// TEMPLATE: SADX 0x0040bff0
// ??$_Move@PAUInputElementDesc_t@RenderCore@Magic@@PAU123@@std@@YAPAUInputElementDesc_t@RenderCore@Magic@@PAU123@00@Z

// TEMPLATE: SADX 0x0040cae0
// ?erase@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@@Z

// TEMPLATE: SADX 0x0040cd40
// ?_Rrotate@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@IAEXPAU_Node@?$_Tree_nod@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@2@@Z

// TEMPLATE: SADX 0x0040cda0
// ?erase@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@V?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@0@Z

// TEMPLATE: SADX 0x0040e560
// ?find@?$_Tree@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@2@ABH@Z

// TEMPLATE: SADX 0x0040e640
// ??E?$_Tree_const_iterator@V?$_Tree_val@V?$_Tmap_traits@HPAU_FTFontTexUVInfo@Font@Magic@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHPAU_FTFontTexUVInfo@Font@Magic@@@std@@@5@$0A@@std@@@std@@@std@@QAEAAV01@XZ

// SYNTHETIC: SADX 0x0094b800
// `GetMap'::`2'::`dynamic atexit destructor for 's_Map''

// SYNTHETIC: SADX 0x0094ba40
// `ConfigManager::FUN_0040efd0'::`2'::`dynamic atexit destructor for 'DAT_0629c208''

// SYNTHETIC: SADX 0x0094bab0
// `STEAM::SteamManager::FUN_00418940'::`2'::`dynamic atexit destructor for 'DAT_0629bb40''

// SYNTHETIC: SADX 0x0094ba80
// `UNKNOWN_GET_INSTANCE_INLINE'::`2'::`dynamic atexit destructor for 'DAT_0629bed8''
