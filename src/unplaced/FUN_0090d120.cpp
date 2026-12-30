#include "decls.h"
extern struct Z80_Reg *rpp;

// FUNCTION: SADX 0x0090d120
void FUN_0090d120()
{
	struct Z80_Reg *var1 = rpp;
	var1->DE.B.l = (char)var1->HL.B.h;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d140
void FUN_0090d140()
{
	struct Z80_Reg *var1 = rpp;
	var1->DE.B.l = (char)var1->HL.B.l;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d160
void FUN_0090d160()
{
	struct Z80_Reg *var1;
	unsigned char uVar1;

	uVar1 = FUN_0090ccb0(rpp->HL.W.l);
	var1 = rpp;
	var1->DE.B.l = uVar1;
	var1->Z80_OneCycle = 7;
}

// FUNCTION: SADX 0x0090d190
void FUN_0090d190()
{
	struct Z80_Reg *var1 = rpp;
	var1->DE.B.l = (char)var1->AF.B.h;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d1b0
void FUN_0090d1b0()
{
	struct Z80_Reg *pcVar1;

	pcVar1 = rpp;
	pcVar1->HL.B.h = (char)pcVar1->BC.B.h;
	pcVar1->Z80_OneCycle = 4;
	return;
}

// FUNCTION: SADX 0x0090d1d0
void FUN_0090d1d0()
{
	struct Z80_Reg *var1 = rpp;
	var1->HL.B.h = (char)var1->BC.B.l;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d1f0
void FUN_0090d1f0()
{
	struct Z80_Reg *var1 = rpp;
	var1->HL.B.h = (char)var1->DE.B.h;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d210
void FUN_0090d210()
{
	struct Z80_Reg *var1 = rpp;
	var1->HL.B.h = (char)var1->DE.B.l;
	var1->Z80_OneCycle = 4;
}

// FUNCTION: SADX 0x0090d230
void FUN_0090d230()
{
	rpp->Z80_OneCycle = 4;
}
