#include "decls.h"
extern struct Z80_Reg *rpp;

// FUNCTION: SADX 0x00918140
void FUN_00918140()
{
	rpp->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x00918150
void FUN_00918150()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.h = (char)var1->IX.B.l;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x00918170
void FUN_00918170()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.h = (char)var1->AF.B.h;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x00918190
void FUN_00918190()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.l = (char)var1->BC.B.h;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x009181b0
void FUN_009181b0()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.l = (char)var1->BC.B.l;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x009181d0
void FUN_009181d0()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.l = (char)var1->DE.B.h;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x009181f0
void FUN_009181f0()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.l = (char)var1->DE.B.l;
	var1->Z80_OneCycle = 9;
}

// FUNCTION: SADX 0x00918210
void FUN_00918210()
{
	struct Z80_Reg *var1 = rpp;
	var1->IX.B.l = (char)var1->IX.B.h;
	var1->Z80_OneCycle = 9;
}
