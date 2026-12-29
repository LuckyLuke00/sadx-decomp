#include "decls.h"
void FUN_006cc5e0();
void FUN_004a0520(float, float);
extern struct ___stcClip gClipSky;

// FUNCTION: SADX 0x006cc9a0
void Bg_Bossegm3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	switch (var1->mode)
	{
	case 0:
		FUN_006cc5e0();
		___njSetBackColor(0xff000000, 0xff000000, 0xff000000);
		var1->mode = 1;
		break;
	case 1:
		break;
	case 2:
		var1->mode = 0;
		break;
	default:
		Free(tp);
		break;
	}
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
}

// STUB: SADX 0x006cca10
void Rd_Bossegm3(struct task *tp)
{
}
