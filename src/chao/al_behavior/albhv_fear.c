#include "decls.h"
#include "../../___now/___draw.h"
#include <stdlib.h>

// FUNCTION: SADX 0x00468f30
void AL_SetRunawayAimPos(struct task *tp)
{
	struct taskwk *var1;
	struct MOVE_WORK *var2;
	enum eLANDMARK_ATTR var3;
	struct NJS_POINT3 local_28;
	struct NJS_POINT3 local_14;

	var1 = tp->twp;
	var2 = (struct MOVE_WORK *)tp->mwp;
	var3 = (enum eLANDMARK_ATTR)AL_GetCurrLandAttr(&var1->pos);
	if (var3)
	{
		local_28.x = var1->pos.x - playertwp[0]->pos.x;
		local_28.y = 0.0f;
		local_28.z = var1->pos.z - playertwp[0]->pos.z;
		___njUnitVector(&local_28);
		local_14.x = var1->pos.x + local_28.x * 10.0f;
		local_14.y = var1->pos.y;
		local_14.z = var1->pos.z + local_28.z * 10.0f;
		if (var3 != AL_GetCurrLandAttr(&local_14))
		{
			if ((float)(rand() / 32768.0) < 0.5f)
			{
				local_14.x = var1->pos.x + local_28.z * 10.0f;
				local_14.y = var1->pos.y;
				local_14.z = var1->pos.z - local_28.x * 10.0f;
			}
			else
			{
				local_14.x = var1->pos.x - local_28.z * 10.0f;
				local_14.y = var1->pos.y;
				local_14.z = var1->pos.z + local_28.x * 10.0f;
			}
			if (var3 != AL_GetCurrLandAttr(&local_14))
			{
				AL_GetRandomAttrPos(var3, &local_14);
			}
		}
	}
	else
	{
		AL_GetRandomAttrPos(LMA_GROUND1, &local_14);
	}
	var2->AimPos = local_14;
}
