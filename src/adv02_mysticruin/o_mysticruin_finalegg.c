#include "decls.h"
extern struct NJS_ACTION **___ADV02_ACTIONS;
extern struct NJS_TEXLIST **___ADV02_TEXLISTS;
extern struct ___stcClip gClipMap;
extern short ssActNumber;
extern unsigned char seqVars[512];
void FUN_007d21b0(...);

// FUNCTION: SADX 0x006b27c0
void FinalEggDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	FUN_004a0520(-1.0f, -100000.0f);
	___njFogDisable();
	___njSetTexture((struct NJS_TEXLIST *)((int)___ADV02_TEXLISTS[1]));
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	ds_ActionClip((struct NJS_ACTION *)((int)___ADV02_ACTIONS[0]), var1->scl.x, 1.0f);
	ds_ActionClip((struct NJS_ACTION *)((int)___ADV02_ACTIONS[30]), var1->scl.y, 1.0f);
	njPopMatrix(1);
	___njFogEnable();
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
}

// FUNCTION: SADX 0x006b2900
void ObjectMysticRuinFinalEgg(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if ((unsigned char)ssActNumber == 2)
	{
		int var2 = GetPlayerNumber();
		int var3;
		switch (var2)
		{
		case 0:
			var3 = seqVars[157];
			break;
		case 3:
			var3 = seqVars[280];
			break;
		case 5:
			var3 = seqVars[336];
			break;
		case 6:
			var3 = seqVars[406];
			break;
		default:
			return;
		}
		if (var3 != 0)
		{
			switch (var1->mode)
			{
			case 0:
				tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
				tp->disp = FinalEggDisplayer;
				var1->mode = 1;
				break;
			case 1:
				var1->scl.x += 0.2f;
				if (var1->scl.x >= 59.0f)
				{
					var1->scl.x = 0.0f;
					FinalEggDisplayer(tp);
					return;
				}
				break;
			}
			FinalEggDisplayer(tp);
		}
	}
}
