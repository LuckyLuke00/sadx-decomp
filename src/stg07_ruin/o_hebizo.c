#include "decls.h"
extern int loop_count;
extern struct NJS_MODEL model_lwobj_snake02_snake02[1];

// FUNCTION: SADX 0x00856d80
void dispNormal(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (loop_count == 0)
	{
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)(short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		SetObjectTexture();
		ds_DrawModelClip(&model_lwobj_snake02_snake02[0], 1.0f);
		njPopMatrix(1);
	}
}
