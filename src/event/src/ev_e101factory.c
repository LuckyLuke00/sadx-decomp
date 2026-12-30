#include "decls.h"

// GLOBAL: SADX 0x060cca28
static struct task *gP;

// FUNCTION: SADX 0x007d9540
void CE101Factory_Draw(struct task *tp)
{
	njPushMatrix(0);
	FUN_0067d830(0, 0.0, 500.0, 0.0);
	draw_e101factory();
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007d9580
void E101Factory_Create()
{
	if (gP == 0)
	{
		gP = CreateElementalTask(0, 5, CE101Factory_Draw);
	}
}

// FUNCTION: SADX 0x007d95a0
void E101Factory_Delete()
{
	if (gP)
	{
		FreeTask(gP);
		gP = 0;
	}
}
