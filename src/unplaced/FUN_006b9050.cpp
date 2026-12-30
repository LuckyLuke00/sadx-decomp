#include "decls.h"
extern struct NJS_ACTION **___ADV02_ACTIONS;
extern struct NJS_TEXLIST **___ADV02_TEXLISTS;

// FUNCTION: SADX 0x006b9050
void FUN_006b9050(struct task *tp)
{
	struct task *var2 = (struct task *)tp;
	struct taskwk *var1;
	var1 = var2->twp;
	___njSetTexture((struct NJS_TEXLIST *)___ADV02_TEXLISTS[21]);
	njPushMatrix(0);
	njTranslateV(0, (struct NJS_POINT3 *)((char *)var1 + 0x20));
	if (var1->ang.y != 0)
	{
		njRotateY(0, (unsigned short)var1->ang.y);
	}
	FUN_004a88c0((NJS_ACTION *)(int)___ADV02_ACTIONS[33], var1->counter.f);
	njPopMatrix(1);
}
