#include "decls.h"
extern unsigned char (*z80_op_dd_cb[256])(void);
unsigned char FUN_0090ccb0(int param_1);
extern struct Z80_Reg *rpp;

// FUNCTION: SADX 0x0091a8e0
void FUN_0091a8e0()
{
	int var1;
	int var2;

	var1 = FUN_0090ccb0((unsigned short)((short)rpp->PC.W.l + 1));
	var2 = var1 & 0xff;
	z80_op_dd_cb[var2]();
	rpp->PC.W.l = (short)rpp->PC.W.l + 2;
}

// STUB: SADX 0x0091a910
void FUN_0091a910()
{
}

// FUNCTION: SADX 0x0091a940
void FUN_0091a940()
{
	rpp->PC.W.l = (short)rpp->PC.W.l + 1;
}
