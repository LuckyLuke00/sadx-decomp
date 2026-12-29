#include "decls.h"
static void Tornado2Displayer(struct task *tp);
extern struct NJS_TEXLIST **___ADV02_TEXLISTS;
extern struct obj **___ADV02_OBJECTS;

// FUNCTION: SADX 0x006b0a20
void Tornado2Displayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	___njSetTexture(___ADV02_TEXLISTS[3]);
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	___dsDrawObject(*(struct obj **)((char *)___ADV02_OBJECTS + 0x20));
	njPopMatrix(1);
}

// FUNCTION: SADX 0x006b0a90
void ObjectMysticRuinTornado2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if ((char)ssActNumber == 2)
	{
		if (var1->mode == 0)
		{
			tp->disp = Tornado2Displayer;
			var1->mode = 1;
		}
		Tornado2Displayer(tp);
	}
}
