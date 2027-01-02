#include "decls.h"
#include <math.h>

// FUNCTION: SADX 0x00551690
float GetShadowPos(float x, float y, float z, struct Angle3 *ang)
{
	struct forcewk *local_90h;
	struct NJS_POINT3 local_8cl;
	struct NJS_POINT3 local_80;
	struct obj *local_74;
	float local_70;
	struct _OBJ_LANDCOLL *local_6c;
	long local_68;
	struct zxsdwstr sdw;
	unsigned short local_ci;
	long local_8g;

	local_8g = 0;
	local_68 = 0;
	sdw.pos.x = x;
	sdw.pos.y = y;
	sdw.pos.z = z;
	local_6c = LandCollList;
	ListGroundForCollision(x, y, z, 10.0f);
	local_70 = -1000000.0f;
	for (local_ci = 0; local_ci < numLandCollList; local_ci++)
	{
		local_74 = local_6c[local_ci].pObject;
		if (local_6c[local_ci].pTask != 0)
		{
			local_80.x = local_74->pos[0] - x;
			local_80.y = 0.0f;
			local_80.z = local_74->pos[2] - z;
			local_8cl.x = njScalor(&local_80);
			local_8cl.z = local_74->scl[0];
			if (local_8cl.z < local_74->scl[1])
			{
				local_8cl.z = local_74->scl[1];
			}
			if (local_8cl.z < local_74->scl[2])
			{
				local_8cl.z = local_74->scl[2];
			}
			local_8cl.y = local_8cl.z * local_74->model->r;
			if (local_8cl.x > local_8cl.y)
			{
				continue;
			}
		}
		if ((local_6c[local_ci].slAttribute & 0x400002) != 0)
		{
			continue;
		}
		else if (CL_ColPolCheckZxShadow(&sdw, local_6c[local_ci].pObject, local_6c[local_ci].slAttribute) != 0)
		{
			if (local_6c[local_ci].pTask != 0)
			{
				local_90h = local_6c[local_ci].pTask->fwp;
				if (local_90h != 0)
				{
					sdw.upper.onpos += local_90h->pos_spd.y;
					sdw.lower.onpos += local_90h->pos_spd.y;
				}
			}
			if (sdw.lower.findflag == 1 && y >= sdw.lower.onpos && sdw.lower.onpos > local_70)
			{
				local_70 = sdw.lower.onpos;
				local_8g = sdw.lower.angx;
				local_68 = sdw.lower.angz;
			}
		}
	}
	ang->x = local_8g;
	ang->z = local_68;
	return local_70;
}

// FUNCTION: SADX 0x005518e0
float GetShadowPosOnWalter(float x, float y, float z, struct Angle3 *ang)
{
	struct obj *local_64j;
	float local_60j;
	float local_5c;
	struct _OBJ_LANDCOLL *local_58p;
	float local_54i;
	long local_50k;
	float local_4cq;
	struct zxnsdwstr sdw;
	unsigned short local_1cg;
	long local_18o;
	struct NJS_POINT3 v;

	local_18o = 0;
	local_50k = 0;
	sdw.pos.x = x;
	sdw.pos.y = y;
	sdw.pos.z = z;
	local_58p = LandCollList;
	ListGroundForCollision(x, y, z, 5.0f);
	local_5c = -1000000.0f;
	for (local_1cg = 0; local_1cg < numLandCollList; local_1cg++)
	{
		local_64j = local_58p[local_1cg].pObject;
		if (local_58p[local_1cg].pTask != 0)
		{
			v.x = local_64j->pos[0] - x;
			v.y = 0.0f;
			v.z = local_64j->pos[2] - z;
			local_60j = njScalor(&v);
			local_4cq = local_64j->scl[0];
			if (local_4cq < local_64j->scl[1])
			{
				local_4cq = local_64j->scl[1];
			}
			if (local_4cq < local_64j->scl[2])
			{
				local_4cq = local_64j->scl[2];
			}
			local_54i = local_4cq * local_64j->model->r;
			if (local_60j > local_54i)
			{
				continue;
			}
		}
		if (CL_ColPolCheckZxNShadow(&sdw, local_58p[local_1cg].pObject, local_58p[local_1cg].slAttribute) != 0)
		{
			local_60j = fabs(y - local_5c);
			local_54i = fabs(y - sdw.zxnear.onpos);
			if (local_60j > local_54i)
			{
				local_5c = sdw.zxnear.onpos;
				if (local_58p[local_1cg].pTask != 0 && local_58p[local_1cg].pTask->fwp != 0)
				{
					local_5c += local_58p[local_1cg].pTask->fwp->pos_spd.y;
				}
				local_18o = sdw.zxnear.angx;
				local_50k = sdw.zxnear.angz;
			}
		}
	}
	ang->x = local_18o;
	ang->z = local_50k;
	return local_5c;
}

// FUNCTION: SADX 0x00551cf0
void StaticShadow(struct taskwk *twp, float ypos)
{
	float local_8;

	if (loop_count != 0)
	{
		return;
	}
	local_8 = 1.0f / (1.0f + fabs(twp->pos.y - ypos) * 0.03f);
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, twp->pos.x, ypos + 0.2f, twp->pos.z);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	FUN_0067d2d0(0, local_8, local_8, local_8 * 0.8f);
	late_DrawShadowModel(object_shadow[0].model, local_8);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00551e00
float Shadow(struct taskwk *twp, float scl)
{
	float local_18;
	struct Angle3 ang;

	local_18 = GetShadowPos(twp->pos.x, twp->pos.y + 4.0f, twp->pos.z, &ang);
	if (loop_count == 0)
	{
		scl /= 1.0f + fabs(twp->pos.y - local_18) * 0.03f;
		SetRegularTexture();
		njPushMatrix(0);
		FUN_0067d830(0, twp->pos.x, local_18 + 0.3f, twp->pos.z);
		if (ang.z != 0)
		{
			njRotateZ(0, (unsigned short)ang.z);
		}
		if (ang.x != 0)
		{
			njRotateX(0, (unsigned short)ang.x);
		}
		if (-twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-twp->ang.y);
		}
		FUN_0067d2d0(0, scl, scl, scl * 0.8f);
		late_DrawShadowObject(object_shadow, scl);
		njPopMatrix(1);
	}
	return local_18;
}

// FUNCTION: SADX 0x00551f70
void DrawShadow(struct Angle3 *ang, struct NJS_POINT3 *pos, float scl)
{
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateEx(pos);
	if (ang->z != 0)
	{
		njRotateZ(0, (unsigned short)ang->z);
	}
	if (ang->x != 0)
	{
		njRotateX(0, (unsigned short)ang->x);
	}
	FUN_0067d2d0(0, scl, scl, scl);
	FUN_0067d2d0(0, scl, scl, scl * 0.8f);
	late_DrawShadowObject(object_shadow, scl * scl);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005521b0
void DrawCharacterShadow(struct taskwk *twp, struct shadowwk *swp)
{
	float local_8;

	if (loop_count == 0 && twp->pos.y - 20000.0f < swp->y_bottom)
	{
		local_8 = swp->scl / (1.0f + (float)fabs((float)(twp->pos.y - swp->y_bottom + 1.0)) * 0.03f);
		SetRegularTexture();
		njPushMatrix(0);
		FUN_0067d830(0, twp->pos.x, swp->y_bottom + 0.3f, twp->pos.z);
		if (swp->angz != 0)
		{
			njRotateZ(0, (unsigned short)swp->angz);
		}
		if (swp->angx != 0)
		{
			njRotateX(0, (unsigned short)swp->angx);
		}
		if (-twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-twp->ang.y);
		}
		FUN_0067d2d0(0, local_8, local_8, local_8 * 0.8f);
		late_DrawShadowObject(object_shadow, local_8);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x00552310
void CharacterShadow(struct taskwk *twp, struct shadowwk *swp)
{
	struct forcewk *local_98i;
	struct NJS_POINT3 local_94n;
	struct NJS_POINT3 local_88;
	struct Angle3 local_7cu;
	struct NJS_POINT3 local_70;
	struct obj *local_64;
	struct _OBJ_LANDCOLL *local_60;
	struct zxsdwstr sdw;
	unsigned short local_8g;

	if ((swp->Attr_top & 0x400002) != 0)
	{
		if ((swp->_Attr_top & 0x400002) == 0)
		{
			PSetSplashEffect(twp);
		}
		local_70.x = twp->pos.x;
		local_70.y = swp->y_top;
		local_70.z = twp->pos.z;
		local_7cu.x = swp->angx;
		local_7cu.y = twp->ang.y;
		local_7cu.z = swp->angz;
		PSetRippleEffect(twp->counter.b[0], &local_70, &local_7cu.x);
	}
	swp->_Attr_top = swp->Attr_top;
	swp->_Attr_bottom = swp->Attr_bottom;
	swp->Attr_top = 0;
	swp->Attr_bottom = 0;
	sdw.pos = twp->pos;
	sdw.pos.y += 1.0f;
	local_60 = LandCollList;
	ListGroundForCollision(twp->pos.x, twp->pos.y, twp->pos.z, 200.0f);
	swp->y_top = 1000000.0f;
	swp->y_bottom = -1000000.0f;
	for (local_8g = 0; local_8g < numLandCollList; local_8g++)
	{
		local_64 = local_60[local_8g].pObject;
		if ((local_60[local_8g].slAttribute & 0x400002) != 0)
		{
			if (GetZxShadowOnFDPolygon(&sdw, local_60[local_8g].pObject) != 0 && sdw.upper.findflag == 1 && sdw.pos.y < sdw.upper.onpos && sdw.upper.onpos < swp->y_top)
			{
				swp->y_top = sdw.upper.onpos;
				swp->Attr_top = local_60[local_8g].slAttribute;
			}
		}
		else if (local_60[local_8g].pTask != 0)
		{
			local_88.x = local_64->pos[0] - twp->pos.x;
			local_88.y = 0.0f;
			local_88.z = local_64->pos[2] - twp->pos.z;
			local_94n.x = njScalor(&local_88);
			local_94n.z = local_64->scl[0];
			if (local_94n.z < local_64->scl[1])
			{
				local_94n.z = local_64->scl[1];
			}
			if (local_94n.z < local_64->scl[2])
			{
				local_94n.z = local_64->scl[2];
			}
			local_94n.y = local_94n.z * local_64->model->r;
			if (local_94n.x > local_94n.y)
			{
				continue;
			}
		}
		if (CL_ColPolCheckZxShadow(&sdw, local_60[local_8g].pObject, local_60[local_8g].slAttribute) != 0)
		{
			if (local_60[local_8g].pTask != 0)
			{
				local_98i = local_60[local_8g].pTask->fwp;
				if (local_98i != 0)
				{
					sdw.upper.onpos += local_98i->pos_spd.y;
					sdw.lower.onpos += local_98i->pos_spd.y;
				}
			}
			if (sdw.upper.findflag == 1 && sdw.pos.y < sdw.upper.onpos && sdw.upper.onpos < swp->y_top)
			{
				swp->y_top = sdw.upper.onpos;
				swp->Attr_top = local_60[local_8g].slAttribute;
			}
			if (sdw.lower.findflag == 1 && sdw.pos.y >= sdw.lower.onpos && sdw.lower.onpos > swp->y_bottom)
			{
				swp->y_bottom = sdw.lower.onpos;
				swp->Attr_bottom = local_60[local_8g].slAttribute;
				swp->angx = sdw.lower.angx;
				swp->angz = sdw.lower.angz;
			}
		}
	}
	DrawCharacterShadow(twp, swp);
}

// FUNCTION: SADX 0x005526f0
long GetShadowPosXYZ(struct xyyzzxsdwstr *answer)
{
	struct xyyzzxsdwstr *local_10ch;
	struct obj *local_108h;
	int local_104g;
	float local_100g;
	struct xyyzzxsdwstr carry;
	struct _OBJ_LANDCOLL *local_28g;
	float local_24g;
	float local_20g;
	unsigned short local_1cp;
	int local_18o;
	struct NJS_POINT3 v;

	local_104g = 0;
	local_10ch = answer;
	carry.pos = answer->pos;
	for (local_18o = 0; local_18o < 6; local_18o++)
	{
		answer->hit[local_18o].findflag = 0;
	}
	answer->hit[0].onpos = -1000000.0f;
	answer->hit[1].onpos = 1000000.0f;
	answer->hit[2].onpos = -1000000.0f;
	answer->hit[3].onpos = 1000000.0f;
	answer->hit[4].onpos = -1000000.0f;
	answer->hit[5].onpos = 1000000.0f;
	local_28g = LandCollList;
	ListGroundForCollision(local_10ch->pos.x, local_10ch->pos.y, local_10ch->pos.z, 1.0f);
	for (local_1cp = 0; local_1cp < numLandCollList; local_1cp++)
	{
		local_108h = local_28g[local_1cp].pObject;
		if (local_28g[local_1cp].pTask != 0)
		{
			v.x = local_108h->pos[0] - local_10ch->pos.x;
			v.y = local_108h->pos[1] - local_10ch->pos.y;
			v.z = local_108h->pos[2] - local_10ch->pos.z;
			local_100g = njScalor(&v);
			local_20g = local_108h->scl[0];
			if (local_20g < local_108h->scl[1])
			{
				local_20g = local_108h->scl[1];
			}
			if (local_20g < local_108h->scl[2])
			{
				local_20g = local_108h->scl[2];
			}
			local_24g = local_20g * local_108h->model->r;
			if (local_100g > local_24g)
			{
				continue;
			}
		}
		if ((local_28g[local_1cp].slAttribute & 0x400002) != 0)
		{
			continue;
		}
		if (CL_ColPolCheckXyYzZxShadow(&carry, local_28g[local_1cp].pObject, local_28g[local_1cp].slAttribute) != 0)
		{
			local_104g = 1;
			if (carry.hit[0].findflag != 0)
			{
				local_100g = fabs(local_10ch->pos.x - answer->hit[0].onpos);
				local_24g = fabs(local_10ch->pos.x - carry.hit[0].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[0] = carry.hit[0];
				}
			}
			if (carry.hit[1].findflag != 0)
			{
				local_100g = fabs(answer->hit[1].onpos - local_10ch->pos.x);
				local_24g = fabs(carry.hit[1].onpos - local_10ch->pos.x);
				if (local_100g > local_24g)
				{
					answer->hit[1] = carry.hit[1];
				}
			}
			if (carry.hit[2].findflag != 0)
			{
				local_100g = fabs(local_10ch->pos.y - answer->hit[2].onpos);
				local_24g = fabs(local_10ch->pos.y - carry.hit[2].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[2] = carry.hit[2];
				}
			}
			if (carry.hit[3].findflag != 0)
			{
				local_100g = fabs(answer->hit[3].onpos - local_10ch->pos.y);
				local_24g = fabs(carry.hit[3].onpos - local_10ch->pos.y);
				if (local_100g > local_24g)
				{
					answer->hit[3] = carry.hit[3];
				}
			}
			if (carry.hit[4].findflag != 0)
			{
				local_100g = fabs(local_10ch->pos.z - answer->hit[4].onpos);
				local_24g = fabs(local_10ch->pos.z - carry.hit[4].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[4] = carry.hit[4];
				}
			}
			if (carry.hit[5].findflag != 0)
			{
				local_100g = fabs(answer->hit[5].onpos - local_10ch->pos.z);
				local_24g = fabs(carry.hit[5].onpos - local_10ch->pos.z);
				if (local_100g > local_24g)
				{
					answer->hit[5] = carry.hit[5];
				}
			}
		}
	}
	return local_104g;
}

// FUNCTION: SADX 0x00552d50
long GetShadowPosXYZonWater(struct xyyzzxsdwstr *answer)
{
	struct xyyzzxsdwstr *local_110j;
	int local_10ch;
	struct obj *local_108h;
	int local_104g;
	float local_100g;
	struct xyyzzxsdwstr carry;
	struct _OBJ_LANDCOLL *local_28g;
	float local_24g;
	float local_20g;
	unsigned short local_1cp;
	int local_18o;
	struct NJS_POINT3 v;

	local_104g = 0;
	local_110j = answer;
	local_10ch = 0;
	carry.pos = answer->pos;
	for (local_18o = 0; local_18o < 6; local_18o++)
	{
		answer->hit[local_18o].findflag = 0;
	}
	answer->hit[0].onpos = -1000000.0f;
	answer->hit[1].onpos = 1000000.0f;
	answer->hit[2].onpos = -1000000.0f;
	answer->hit[3].onpos = 1000000.0f;
	answer->hit[4].onpos = -1000000.0f;
	answer->hit[5].onpos = 1000000.0f;
	local_28g = LandCollList;
	ListGroundForCollision(local_110j->pos.x, local_110j->pos.y, local_110j->pos.z, 1.0f);
	for (local_1cp = 0; local_1cp < numLandCollList; local_1cp++)
	{
		local_108h = local_28g[local_1cp].pObject;
		if (local_28g[local_1cp].pTask != 0)
		{
			v.x = local_108h->pos[0] - local_110j->pos.x;
			v.y = local_108h->pos[1] - local_110j->pos.y;
			v.z = local_108h->pos[2] - local_110j->pos.z;
			local_100g = njScalor(&v);
			local_20g = local_108h->scl[0];
			if (local_20g < local_108h->scl[1])
			{
				local_20g = local_108h->scl[1];
			}
			if (local_20g < local_108h->scl[2])
			{
				local_20g = local_108h->scl[2];
			}
			local_24g = local_20g * local_108h->model->r;
			if (local_100g > local_24g)
			{
				continue;
			}
		}
		if (CL_ColPolCheckXyYzZxShadow(&carry, local_28g[local_1cp].pObject, local_28g[local_1cp].slAttribute) != 0)
		{
			local_104g = 1;
			if (carry.hit[0].findflag != 0)
			{
				local_100g = fabs(local_110j->pos.x - answer->hit[0].onpos);
				local_24g = fabs(local_110j->pos.x - carry.hit[0].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[0] = carry.hit[0];
				}
			}
			if (carry.hit[1].findflag != 0)
			{
				local_100g = fabs(answer->hit[1].onpos - local_110j->pos.x);
				local_24g = fabs(carry.hit[1].onpos - local_110j->pos.x);
				if (local_100g > local_24g)
				{
					answer->hit[1] = carry.hit[1];
				}
			}
			if (carry.hit[2].findflag != 0)
			{
				local_100g = fabs(local_110j->pos.y - answer->hit[2].onpos);
				local_24g = fabs(local_110j->pos.y - carry.hit[2].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[2] = carry.hit[2];
					if ((local_28g[local_1cp].slAttribute & 0x400002) != 0)
					{
						local_10ch = 1;
					}
				}
			}
			if (carry.hit[3].findflag != 0)
			{
				local_100g = fabs(answer->hit[3].onpos - local_110j->pos.y);
				local_24g = fabs(carry.hit[3].onpos - local_110j->pos.y);
				if (local_100g > local_24g)
				{
					answer->hit[3] = carry.hit[3];
				}
			}
			if (carry.hit[4].findflag != 0)
			{
				local_100g = fabs(local_110j->pos.z - answer->hit[4].onpos);
				local_24g = fabs(local_110j->pos.z - carry.hit[4].onpos);
				if (local_100g > local_24g)
				{
					answer->hit[4] = carry.hit[4];
				}
			}
			if (carry.hit[5].findflag != 0)
			{
				local_100g = fabs(answer->hit[5].onpos - local_110j->pos.z);
				local_24g = fabs(carry.hit[5].onpos - local_110j->pos.z);
				if (local_100g > local_24g)
				{
					answer->hit[5] = carry.hit[5];
				}
			}
		}
	}
	return local_10ch;
}
