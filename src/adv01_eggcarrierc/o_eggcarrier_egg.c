#include "decls.h"
extern struct NJS_TEXLIST **___ADV01C_TEXLISTS;
extern struct obj **___ADV01C_OBJECTS;

// FUNCTION: SADX 0x0069e980
void EggDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct task *var2 = GetPlayerTaskPointer(0);
	if (var2->exec != 0 && loop_count == 0)
	{
		___njSetTexture(*(struct NJS_TEXLIST **)((char *)___ADV01C_TEXLISTS + 0xc));
		njPushMatrix(0);
		njTranslateV(0, &var1->pos);
		if (var1->ang.y)
		{
			njRotateY(0, (Uint16)var1->ang.y);
		}
		ds_DrawObjectClip(*(struct obj **)((char *)___ADV01C_OBJECTS + 0x58), 1.0f);
		njPopMatrix(1);
	}
}
