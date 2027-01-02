#include "decls.h"
#include "___now/___draw.h"
extern struct NJS_TEXLIST texlist_eff_jp[5];
extern struct NJS_SPRITE spr_eff_jp;

// GLOBAL: SADX 0x0263d728
static struct CCL_INFO object_c_info[4];

void RefreshJumpPanel();
extern struct obj DAT_05a8c05c;
extern struct obj DAT_05a8c248;
void FUN_005b3ee0(struct task *param_1);
extern struct task *jumppanel_tp_list[10];

// FUNCTION: SADX 0x005b35b0
void InitJumpPanel(void)
{
	int local_8;

	for (local_8 = 0; local_8 < 10; local_8++)
	{
		jumppanel_tp_list[local_8] = 0;
	}
}

// FUNCTION: SADX 0x005b35e0
long CheckCollisionedForJumpPanel(struct taskwk *ptwp)
{
	struct colliwk *local_8g;
	struct taskwk *local_cg;

	local_8g = ptwp->cwp->hit_cwp;
	if (local_8g == 0)
		return 0;
	if (ptwp->counter.b[0] != 0)
		return 0;
	local_cg = local_8g->mytask->twp;
	if (local_cg->id != 8)
		return 0;
	return 1;
}

// FUNCTION: SADX 0x005b3640
long CanIMakePanelJump(struct taskwk *ptwp)
{
	struct colliwk *local_8g;
	struct taskwk *local_cg;

	if (CheckCollisionedForJumpPanel(ptwp) == 0)
	{
		if (ptwp->counter.b[0] == 0)
		{
			RefreshJumpPanel();
		}
		return 0;
	}
	local_8g = ptwp->cwp->hit_cwp;
	local_cg = local_8g->mytask->twp;
	if (local_cg->wtimer == 0)
	{
		RefreshJumpPanel();
		return -1;
	}
	if (ptwp->cwp->hit_num != 1)
	{
		RefreshJumpPanel();
		return 0;
	}
	if (local_cg->timer.l >= 30.0f)
	{
		RefreshJumpPanel();
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x005b36e0
void RefreshJumpPanel(void)
{
	int local_8;

	for (local_8 = 0; local_8 < 10; local_8++)
	{
		if (jumppanel_tp_list[local_8] == 0)
		{
			continue;
		}
		jumppanel_tp_list[local_8]->twp->mode = 0;
	}
}

// FUNCTION: SADX 0x005b3730
void StartPlayerPanelJump(struct taskwk *ptwp)
{
	short local_10;
	struct taskwk *local_ci;
	struct colliwk *local_8g;

	RefreshJumpPanel();
	local_8g = ptwp->cwp->hit_cwp;
	local_ci = local_8g->mytask->twp;
	local_10 = local_ci->wtimer;
	local_ci->mode = 1;
	if (local_10 == 9)
	{
		local_10 = 0;
	}
	else if (jumppanel_tp_list[local_10 + 1] == 0)
	{
		local_10 = 0;
	}
	else
	{
		local_10 += 1;
	}
	jumppanel_tp_list[local_10]->twp->mode = 2;
}

// FUNCTION: SADX 0x005b37c0
long ExecutePlayerPanelJump(struct taskwk *ptwp, struct motionwk2 *pmwp, struct playerwk *ppwp)
{
	struct task *local_5cs;
	struct NJS_POINT3 local_58i;
	struct NJS_POINT3 local_4cg;
	struct NJS_POINT3 local_40m;
	long local_34l;
	short local_30j;
	float local_2cg;
	long local_28;
	struct taskwk *local_24;
	float local_20;
	long local_1c;
	struct NJS_POINT3 local_18;
	short local_8g;

	local_30j = 0;
	for (local_24 = 0; local_30j < 0xa; local_30j++)
	{
		if (jumppanel_tp_list[local_30j] == 0)
		{
			return 0;
		}
		if (jumppanel_tp_list[local_30j]->twp->mode == 2)
		{
			local_8g = local_30j;
			local_24 = jumppanel_tp_list[local_30j]->twp;
			break;
		}
	}
	if (local_24 == 0)
	{
		return 0;
	}
	local_40m.z = 0.0f;
	local_40m.x = local_40m.z;
	local_40m.y = ppwp->p.center_height + 3.8f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_24->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_24->ang.z);
	}
	if (local_24->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_24->ang.x);
	}
	if (local_24->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_24->ang.y);
	}
	njCalcVector(0, &local_40m, &local_18);
	njPopMatrix(1);
	local_18.x = local_24->pos.x - ptwp->cwp->info->center.x + local_18.x;
	local_18.y = local_24->pos.y - ptwp->cwp->info->center.y + local_18.y;
	local_18.z = local_24->pos.z - ptwp->cwp->info->center.z + local_18.z;
	local_2cg = njScalor(&local_18);
	local_20 = njScalor(&pmwp->spd);
	___njUnitVector(&local_18);
	local_1c = local_24->ang.x;
	local_28 = local_24->ang.z;
	if (local_2cg <= local_20)
	{
		local_58i.z = 0.0f;
		local_58i.x = local_58i.z;
		local_58i.y = 3.3f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_24->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_24->ang.z);
		}
		if (local_24->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_24->ang.x);
		}
		njCalcVector(0, &local_58i, &local_4cg);
		njPopMatrix(1);
		ptwp->pos.x = local_24->pos.x + local_4cg.x;
		ptwp->pos.y = local_24->pos.y + local_4cg.y;
		ptwp->pos.z = local_24->pos.z + local_4cg.z;
		ptwp->ang.x = local_1c;
		ptwp->ang.y = -local_24->ang.y;
		ptwp->ang.z = local_28;
		PClearSpeed(pmwp, ppwp);
		ptwp->flag |= 2;
		RefreshJumpPanel();
		local_2cg = 0.0f;
		local_5cs = CreateElementalTask(2, 6, EffectJumpPannel);
		if (local_5cs != 0)
		{
			local_5cs->twp->pos = ptwp->pos;
			local_5cs->twp->ang = local_24->ang;
		}
	}
	else
	{
		if (local_20 < 9.0f)
		{
			local_20 = 9.0f;
		}
		else if (local_20 < 15.0f)
		{
			local_20 += 0.5f;
		}
		local_18.x *= local_20;
		local_18.y *= local_20;
		local_18.z *= local_20;
		pmwp->spd = local_18;
		ptwp->pos.x += local_18.x;
		ptwp->pos.y += local_18.y;
		ptwp->pos.z += local_18.z;
		local_28 = -((int)(atan2((double)local_18.x, (double)local_18.y) * 65536.0 / 6.283184));
		local_1c = (long)(asin((double)local_18.z) * 65536.0 / 6.283184);
		local_34l = (long)(atan2((double)local_18.x, (double)-local_18.z) * 65536.0 / 6.283184);
		ptwp->ang.x = AdjustAngle(ptwp->ang.x, local_1c, 0x1000);
		ptwp->ang.y = AdjustAngle(ptwp->ang.y, local_34l, 0x1000);
		ptwp->ang.z = AdjustAngle(ptwp->ang.z, local_28, 0x1000);
		PConvertVector_G2P(ptwp, &local_18);
		ppwp->spd = local_18;
	}
	return (long)(local_2cg / 9.0f);
}

// FUNCTION: SADX 0x005b3c80
long CheckWhichJumpPanelKicked()
{
	int local_cg;
	int local_8g;

	local_cg = 0;
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		if (jumppanel_tp_list[local_8g] == 0)
		{
			continue;
		}
		if (jumppanel_tp_list[local_8g]->twp->mode == 1)
		{
			local_cg = local_8g;
		}
	}
	return local_cg;
}

// FUNCTION: SADX 0x005b3ce0
void ObjectJumpPanel(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->id = 8;
	if (FUN_004c39c0(tp) == 0)
	{
		ObjectJumpPanelSetNumber(tp);
		if (local_8->wtimer == 0)
		{
			CCL_Init(tp, &object_c_info[3], 1, 4);
			SET_COLLI_RANGE(local_8->cwp, 10.3f);
		}
		else
		{
			CCL_Init(tp, &object_c_info[0], 2, 4);
			SET_COLLI_RANGE(local_8->cwp, 10.3f);
		}
		jumppanel_tp_list[local_8->wtimer] = tp;
	}
	tp->dest = ObjectJumpPanelExit;
	tp->disp = ObjectJumpPanelDisplay;
	tp->exec = ObjectJumpPanelRegular;
}

// FUNCTION: SADX 0x005b3db0
void ObjectJumpPanelSetNumber(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (local_8->scl.x >= 10.0f || local_8->scl.x < 0.0f)
	{
		local_8->scl.x = 0.0f;
	}
	local_8->wtimer = (int)njRoundOff(local_8->scl.x);
}

// FUNCTION: SADX 0x005b3e10
void ObjectJumpPanelRegular(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (FUN_004c39c0(tp) == 0)
	{
		FUN_005b3ee0(tp);
		if (local_8->mode != 1)
		{
			EntryColliList(local_8);
		}
		ObjectSetupInput(local_8, 0);
	}
	else
	{
		ObjectJumpPanelSetNumber(tp);
		njPrintC(0x110010, "-> ROTATION X");
		njPrintC(0x110011, "-> ROTATION Y");
		njPrintC(0x110012, "-> ROTATION Z");
		njPrintC(0x110013, "-> PANEL NUMBER");
	}
	ObjectJumpPanelDisplay(tp);
}

// FUNCTION: SADX 0x005b3ee0
void FUN_005b3ee0(struct task *param_1)
{
	struct taskwk *local_cg;
	struct colliwk *local_8g;

	local_cg = param_1->twp;
	if (local_cg->cwp == 0)
	{
		return;
	}
	local_8g = param_1->twp->cwp->hit_cwp;
	if (local_8g != 0 && local_8g->id == 0 && local_8g->mytask->twp->counter.b[0] == 0 && local_cg->wtimer != 0 && local_cg->wtimer != 1)
	{
		if (local_cg->timer.l++ >= 0xe10)
		{
			local_cg->timer.l = 0xe10;
		}
		return;
	}
	local_cg->timer.l = 0;
}

// FUNCTION: SADX 0x005b3f80
void ObjectJumpPanelDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (playertwp[0] == 0 || camera_twp == 0)
	{
		return;
	}
	if (njSqrt((camera_twp->pos.x - local_8->pos.x) * (camera_twp->pos.x - local_8->pos.x) + (camera_twp->pos.y - local_8->pos.y) * (camera_twp->pos.y - local_8->pos.y) + (camera_twp->pos.z - local_8->pos.z) * (camera_twp->pos.z - local_8->pos.z)) >= 500.0f)
	{
		return;
	}
	if (local_8->wtimer == 0 && CheckEditMode() == 0)
	{
		return;
	}
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	if (local_8->wtimer == 0)
	{
		SetRegularTexture();
		late_DrawObjectClipMesh(&DAT_05a8c05c, 0, 1.0f);
	}
	else
	{
		___njSetTexture(&texlist_yellow_numbers[local_8->wtimer]);
		ds_DrawObjectClip(&DAT_05a8c248, 1.0f);
		SetRegularTexture();
		late_DrawObjectClipMesh(&DAT_05a8c05c, 0, 1.0f);
	}
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
}

// FUNCTION: SADX 0x005b4170
void ObjectJumpPanelExit(struct task *tp)
{
	short local_8;

	local_8 = tp->twp->wtimer;
	if (jumppanel_tp_list[local_8] == tp)
	{
		jumppanel_tp_list[local_8] = 0;
	}
}

// FUNCTION: SADX 0x005b41b0
void EffectJumpPannel(struct task *tp)
{
	tp->exec = EffJPExec;
	tp->disp = EffJPDisp;
	EffJPDisp(tp);
}

// FUNCTION: SADX 0x005b41e0
void EffJPDisp(struct task *tp)
{
	struct taskwk *local_8g;
	int local_cg;

	local_8g = tp->twp;
	local_cg = *(unsigned char *)((char *)local_8g + 3) >> 1;
	if (loop_count != 0)
	{
		return;
	}
	spr_eff_jp.tlist = &texlist_eff_jp[local_cg];
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	njPushMatrix(0);
	njTranslateV(0, &local_8g->pos);
	if (*(int *)((char *)local_8g + 0x1c) != 0)
	{
		njRotateZ(0, *(unsigned short *)((char *)local_8g + 0x1c));
	}
	if (*(int *)((char *)local_8g + 0x14) != 0)
	{
		njRotateX(0, *(unsigned short *)((char *)local_8g + 0x14));
	}
	if (*(int *)((char *)local_8g + 0x18) != 0)
	{
		njRotateY(0, *(unsigned short *)((char *)local_8g + 0x18));
	}
	if (1 != 0)
	{
		njRotateX(0, 0x4000);
	}
	late_DrawSprite3D(&spr_eff_jp, local_cg, 0x20, 4);
	njPopMatrix(1);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x005b42f0
void EffJPExec(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (++local_8->btimer >= 9)
	{
		FreeTask(tp);
		return;
	}
	EffJPDisp(tp);
}
