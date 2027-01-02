#include "decls.h"
#include <stdlib.h>
void FUN_008bbd00(struct task *param_1, struct taskwk *param_2, struct forcewk *param_3);
void FUN_008bbea0(struct taskwk *param_1, struct forcewk *param_2);
extern int loop_count;
extern struct NJS_TEXLIST DAT_05a79098;
extern int DAT_05a8b514;
extern int DAT_05a8b7c0;
extern int DAT_05a8b8cc;

// FUNCTION: SADX 0x008bb9b0
void ObjectCmnKusa(struct task *tp)
{
	void (*local_18)( task *);
	void *local_14;
	struct anywk *local_10;
	struct taskwk *local_ci;
	unsigned long local_8g;

	local_ci = tp->twp;
	local_10 = tp->awp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	switch (local_ci->mode)
	{
	case 0:
		local_ci->value.l = (long)&DAT_05a79098;
		tp->disp = DrawCmnKusa;
		if (CheckBroken(tp) != 0)
		{
			local_ci->counter.l = (unsigned long)&DAT_05a8b7c0;
			tp->exec = NomalObject;
			break;
		}
		else
		{
			local_ci->mode = 1;
			local_ci->counter.l = (unsigned long)&DAT_05a8b514;
			CCL_Init(tp, CLI_CmnKusa, 1, 4);
		}
	case 1:
		local_8g = ChkCollisionSpeed(local_ci, local_10);
		if (local_8g != 0 && (local_14 = (void *)*(int *)((char *)local_10->work.ul[3] + 0x20)) != 0 && (((local_8g & 4) != 0 && (*(signed char *)((char *)local_14 + 0xe) & 2) != 0) || ((local_8g & 0x20) != 0 && Amy_Status(0) == 5)))
		{
			tp->ocp->ssCondition |= 0x20;
			if (ulGlobalMode == 0xa && IsMissionStatus(tp->ocp) != 0)
			{
				CheckMissionClear_GetObj(tp);
			}
			local_ci->mode = 2;
			SetBroken(tp);
			local_ci->counter.l = (unsigned long)&DAT_05a8b7c0;
			dsPlay_oneshot(0x21, 0, 0, 0);
			FUN_008bbfc0((struct task *)local_ci);
			CreateChildrenTask(CTS_CmnKusaParts, tp);
			LoopTaskC(tp);
			break;
		}
		EntryColliList(local_ci);
		break;
	case 2:
		LoopTaskC(tp);
	}
	local_18 = tp->disp;
	local_18(tp);
}

// FUNCTION: SADX 0x008bbba0
void NomalObject(struct task *tp)
{
	void (*local_8)(struct task *);
	local_8 = tp->disp;
	local_8(tp);
	CheckRangeOut(tp);
}

// FUNCTION: SADX 0x008bbbd0
void CmnKusaParts(struct task *tp)
{
	void (*local_10)( task *);
	struct forcewk *local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_ci = tp->fwp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	switch (local_8g->mode)
	{
	case 0:
		local_8g->mode = 1;
		local_8g->counter.l = (unsigned long)&DAT_05a8b8cc;
		local_8g->value.l = (long)&DAT_05a79098;
		tp->disp = DrawCmnKusaParts;
		FUN_008bbd00(tp, local_8g, local_ci);
		break;
	case 1:
		FUN_008bbea0(local_8g, local_ci);
		if ((short)local_8g->wtimer-- < 0)
		{
			local_8g->mode = 2;
			local_8g->timer.f = 0.0f;
		}
		break;
	case 2:
		if ((local_8g->timer.f -= 0.05f) < -1.0f)
		{
			FreeTask(tp);
			return;
		}
		FUN_008bbea0(local_8g, local_ci);
		DrawCmnKusaParts(tp);
	}
	local_10 = tp->disp;
	local_10(tp);
}

// FUNCTION: SADX 0x008bbd00
void FUN_008bbd00(struct task *param_1, struct taskwk *param_2, struct forcewk *param_3)
{
	struct anywk *local_1c;
	int local_18;
	float local_14[3];

	local_1c = param_1->ptp->awp;
	for (local_18 = 0; local_18 < 3; local_18++)
	{
		if ((local_14[local_18] = (float)((float)(rand() / 32768.0))) < 0.05f)
		{
			local_14[local_18] = 0.05f;
		}
	}
	param_3->pos_spd.x = local_14[0] * 5.0f - 2.5f + local_1c->work.f[0];
	param_3->pos_spd.y = local_1c->work.f[1];
	param_3->pos_spd.z = local_14[2] * 5.0f - 2.5f + local_1c->work.f[2];
	param_2->ang.x = (long)(local_14[0] * 360.0 * 65536.0 / 360.0);
	param_2->ang.y = (long)(local_14[1] * 360.0 * 65536.0 / 360.0);
	param_2->ang.z = (long)(local_14[2] * 360.0 * 65536.0 / 360.0);
	param_3->ang_spd.x = param_2->ang.x >> 6;
	param_3->ang_spd.y = param_2->ang.y >> 6;
	param_3->ang_spd.z = param_2->ang.z >> 6;
	param_2->wtimer = (unsigned short)((float)(rand() / 32768.0) * 30.0f + 30.0f);
}

// FUNCTION: SADX 0x008bbea0
void FUN_008bbea0(struct taskwk *param_1, struct forcewk *param_2)
{
	float *local_8g;
	float *local_cj;
	float local_10m;
	float local_14;

	local_cj = &param_2->pos_spd.x;
	local_8g = &param_2->pos_spd.z;
	if (*local_cj < 0.0)
	{
		local_10m = -(*local_cj);
	}
	else
	{
		local_10m = *local_cj;
	}
	if (local_10m > 0.15000000596046448)
	{
		*local_cj = *local_cj * 0.699999988079071;
	}
	param_1->pos.x = param_1->pos.x + *local_cj;
	param_1->pos.y = param_1->pos.y - -0.05999999865889549;
	if (*local_8g < 0.0)
	{
		local_14 = -(*local_8g);
	}
	else
	{
		local_14 = *local_8g;
	}
	if (local_14 > 0.15000000596046448)
	{
		*local_8g = *local_8g * 0.699999988079071;
	}
	param_1->pos.z = param_1->pos.z + *local_8g;
	param_1->ang.x = param_1->ang.x + param_2->ang_spd.x;
	param_1->ang.y = param_1->ang.y + param_2->ang_spd.y;
	param_1->ang.z = param_1->ang.z + param_2->ang_spd.z;
}

// FUNCTION: SADX 0x008bbfc0
void FUN_008bbfc0(struct task *param_1)
{
	long local_8;
	local_8 = ChkItemInPercent(CmnKusaRanItemTbl);
	if (local_8 == 0)
	{
		return;
	}
	MakePopUpItem((struct taskwk *)param_1, local_8);
}

// FUNCTION: SADX 0x008bbff0
void DrawCmnKusa(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_8->pos, 10.0f) == 0)
	{
		return;
	}
	___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.z != 0)
		njRotateZ(0, (unsigned short)local_8->ang.z);
	if (local_8->ang.x != 0)
		njRotateX(0, (Uint16)local_8->ang.x);
	if (local_8->ang.y != 0)
		njRotateY(0, (Uint16)local_8->ang.y);
	late_DrawObjectMesh((struct obj *)local_8->counter.ptr, 0);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008bc0d0
void DrawCmnKusaParts(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_8->pos, 10.0f) == 0)
	{
		return;
	}
	___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.z != 0)
		njRotateZ(0, (unsigned short)local_8->ang.z);
	if (local_8->ang.x != 0)
		njRotateX(0, (Uint16)local_8->ang.x);
	if (local_8->ang.y != 0)
		njRotateY(0, (Uint16)local_8->ang.y);
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	SetMaterial(local_8->timer.f, 0.0f, 0.0f, 0.0f);
	late_DrawModelMesh((struct NJS_MODEL *)(*(int **)((char *)local_8->counter.ptr + 4)), 0);
	ResetMaterial();
	LoadConstantAttr();
	njPopMatrix(1);
}
