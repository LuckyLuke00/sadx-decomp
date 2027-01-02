#include "decls.h"
#include <stdlib.h>
void DisplayEmeKiran(struct task *tp);
extern struct obj DAT_05a8167c;

// FUNCTION: SADX 0x005ba3f0
void ObjectEmeraldTriangleDisplay(struct NJS_POINT3 *pos)
{
	njPushMatrix(0);
	njTranslateV(0, pos);
	late_DrawPolygon3D((struct NJS_POINT3COL *)&tridai, 3, 0x20, 1);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005ba430
void ObjectEmeraldP(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckEditMode() == 0)
	{
		if ((local_8->ang.x & 0xf) == 0)
		{
			if (Knuckles_KakeraGame_Set_CheckEme(local_8->ang.z, &local_8->pos) == 0)
			{
				DeadOut(tp);
				return;
			}
		}
		else
		{
			Knuckles_KakeraGame_Set_ContPos(local_8->ang.z, &local_8->pos);
			DeadOut(tp);
			return;
		}
	}
	local_8->counter.ptr = &DAT_05a8167c;
	tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
	tp->exec = ObjectEmeraldPRegular;
}

// FUNCTION: SADX 0x005ba4d0
void ObjectEmeraldPRegular(struct task *tp)
{
	struct NJS_POINT3 chkpos;
	struct taskwk *local_10;
	struct taskwk *local_ci;
	struct motionwk *local_8g;

	local_10 = tp->twp;
	local_ci = playertwp[0];
	local_8g = tp->mwp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (CheckEditMode() != 0)
	{
		if ((++local_10->wtimer & 0x10) != 0 && ((local_10->ang.z & 0xff) < 0x10 || (local_10->ang.z & 0xff) > 0x4f || (local_10->ang.x & 0xf) > 1))
		{
			tp->disp = 0;
		}
		else
		{
			ObjectEmeraldDisplay(&local_10->pos, &local_10->ang.y);
			tp->disp = CallObjectEmeraldDisplay;
			if ((local_10->ang.x & 0xf) == 1)
			{
				ObjectEmeraldTriangleDisplay(&local_10->pos);
			}
		}
		return;
	}
	if (GetPlayerNumber() != 3 || local_ci == 0 || Knuckles_KakeraGame_Set_CheckEme(local_10->ang.z, &local_10->pos) == 0)
	{
		DeadOut(tp);
		return;
	}
	if ((local_10->ang.z & 0xf0) == 0x20)
	{
		if (njSqrt((local_10->pos.x - local_ci->pos.x) * (local_10->pos.x - local_ci->pos.x) + (local_10->pos.y - local_ci->pos.y) * (local_10->pos.y - local_ci->pos.y) + (local_10->pos.z - local_ci->pos.z) * (local_10->pos.z - local_ci->pos.z)) < 30.0f && Knuckles_Status(0) == 2)
		{
			Knuckles_KakeraGame_Set_PutEme(local_10->ang.z, &local_10->pos);
			DeadOut(tp);
			return;
		}
	}
	else
	{
		chkpos = local_ci->pos;
		chkpos.y += 5.0f;
		if (njSqrt((local_10->pos.x - chkpos.x) * (local_10->pos.x - chkpos.x) + (local_10->pos.y - chkpos.y) * (local_10->pos.y - chkpos.y) + (local_10->pos.z - chkpos.z) * (local_10->pos.z - chkpos.z)) < 10.0f)
		{
			Knuckles_KakeraGame_Set_PutEme(local_10->ang.z, &local_10->pos);
			DeadOut(tp);
			return;
		}
	}
	if ((local_10->ang.z & 0xf0) != 0x20)
	{
		ObjectEmeraldDisplay(&local_10->pos, &local_10->ang.y);
		tp->disp = CallObjectEmeraldDisplay;
		return;
	}
	tp->disp = 0;
}

struct FUN_005ba7b0_0
{
	struct obj field_0x0;
	struct NJS_MODEL field_0x34;
	struct NJS_MATERIAL field_0x60;
};

// FUNCTION: SADX 0x005ba7b0
void ObjectEmeraldDisplay(struct NJS_POINT3 *pos, long *angy)
{
	struct NJS_POINT3 local_34l;
	long local_24;
	float local_20;
	float local_1c;
	struct task *local_18;
	float local_14;
	struct FUN_005ba7b0_0 *local_10;
	int local_ci;
	float local_8g;

	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrixEx();
	njTranslateV(0, pos);
	if (ChkPause() == 0)
	{
		*angy += 0x100;
	}
	if (*angy != 0)
	{
		njRotateY(0, *(unsigned short *)angy);
	}
	FUN_0067d2d0(0, 2.0f, 2.0f, 2.0f);
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	late_DrawObjectClip(&DAT_05a8167c, 1, 2.0f);
	LoadConstantAttr();
	SetMaterial(0.2f, 1.0f, 1.0f, 1.0f);
	local_14 = (njSin(*angy << 2) + 1.0f) * 0.2f;
	local_8g = local_14 * 0.3f + 1.0f;
	local_10 = (struct FUN_005ba7b0_0 *)late_alloca(sizeof(struct FUN_005ba7b0_0));
	if (local_10 != 0)
	{
		local_10->field_0x0 = DAT_05a8167c;
		local_10->field_0x34 = *DAT_05a8167c.model;
		local_10->field_0x0.model = &local_10->field_0x34;
		local_10->field_0x60 = *DAT_05a8167c.model->mats;
		local_10->field_0x34.mats = &local_10->field_0x60;
		local_10->field_0x60.attrflags = 0x85f1a400;
		local_10->field_0x60.diffuse.argb.a = (signed char)(local_14 * 25.5f);
		local_ci = 4;
		while (--local_ci >= 0)
		{
			FUN_0067d2d0(0, local_8g, local_8g, local_8g);
			late_DrawObject(&local_10->field_0x0, 4);
		}
	}
	else
	{
		DAT_05a8167c.model->mats->attrflags = 0x85f1a400;
		DAT_05a8167c.model->mats->diffuse.argb.a = (signed char)(local_14 * 25.5f);
		for (local_ci = 4; local_ci > 0; local_ci--)
		{
			FUN_0067d2d0(0, local_8g, local_8g, local_8g);
			___dsDrawObject(&DAT_05a8167c);
		}
		DAT_05a8167c.model->mats->attrflags = 0x95f1a400;
		DAT_05a8167c.model->mats->diffuse.argb.a = 0xcc;
	}
	ResetMaterial();
	njPopMatrixEx();
	if (ChkPause() == 0 && (float)(rand() / 32768.0) < 0.1f)
	{
		local_18 = CreateElementalTask(2, 6, DisplayEmeKiran);
		if (local_18 != 0)
		{
			local_24 = (long)((float)(rand() / 32768.0) * 65536.0);
			local_34l.x = njCos(local_24) * 5.0f;
			local_34l.y = (float)(rand() / 32768.0) * 5.0f + 1.0f;
			local_34l.z = njSin(local_24) * 5.0f;
			local_20 = camera_twp->pos.x - pos->x;
			local_1c = camera_twp->pos.z - pos->z;
			if (local_20 * local_34l.x + local_1c * local_34l.z < 0.0f)
			{
				local_34l.x *= -1.0f;
				local_34l.z *= -1.0f;
			}
			local_18->twp->pos = *pos;
			local_18->twp->pos.x += local_34l.x;
			local_18->twp->pos.y += local_34l.y;
			local_18->twp->pos.z += local_34l.z;
			local_18->twp->scl.x = (float)(rand() / 32768.0) * 0.5f + 0.5f;
		}
	}
}

// FUNCTION: SADX 0x005bac00
void DisplayEmeKiran(struct task *tp)
{
	struct taskwk *local_8g;
	int local_cg;

	local_8g = tp->twp;
	tp->disp = DisplayEmeKiran;
	if (ChkPause() == 0)
	{
		local_8g->counter.f += 1.0666667222976685;
	}
	if (local_8g->counter.f >= 4.0)
	{
		FreeTask(tp);
		return;
	}
	if (loop_count == 0)
	{
		SetMaterial(0.5f, 1.0f, 1.0f, 1.0f);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 10);
		SetRegularTexture();
		njPushMatrix(0);
		njTranslateV(0, &local_8g->pos);
		FUN_0067d2d0(0, local_8g->scl.x, local_8g->scl.x, local_8g->scl.x);
		local_cg = (unsigned int)local_8g->counter.f;
		late_DrawSprite3D(&sprite_eme_kiran, local_cg, 0x32, 4);
		njPopMatrix(1);
		ResetMaterial();
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
	if (ChkPause() == 0)
	{
		CheckRangeOut(tp);
	}
}

// FUNCTION: SADX 0x005bad70
void CallObjectEmeraldDisplay(struct task *tp)
{
	ObjectEmeraldDisplay(&tp->twp->pos, &tp->twp->ang.y);
}
