#include "decls.h"
void WireClothWindDisplayer(struct task *tp);
extern int ClipLevel;
extern int loop_count;
extern struct obj object_wvobj_ha_red_ha_red[1];

// FUNCTION: SADX 0x0080bb70
void WireClothWindDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (ClipLevel < 2)
	{
		if (loop_count == 0)
		{
			if (var1->value.f > -50.0f)
			{
				SetObjectTexture();
				njPushMatrix(0);
				FUN_0067d830(0, var1->pos.x, var1->pos.y + var1->value.f, var1->pos.z);
				if (var1->ang.y)
				{
					njRotateY(0, (Uint16)var1->ang.y);
				}
				FUN_0067d2d0(0, var1->scl.x, 1.0f, var1->scl.x);
				late_DrawObjectClip(object_wvobj_ha_red_ha_red, 0, var1->scl.x > 1.0f ? var1->scl.x : 1.0f);
				njPopMatrix(1);
			}
		}
	}
}
