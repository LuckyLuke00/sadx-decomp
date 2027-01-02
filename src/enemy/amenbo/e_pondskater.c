#include "decls.h"
#include <stdlib.h>
extern "C" double fabs(double param_1);
void FUN_008d69e0(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d63e0(struct taskwk *param_1, struct enemywk *param_2);
extern struct NJS_TEXLIST texlist_e_amenbo;
void FUN_008d62e0(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d6360(struct taskwk *param_1, struct enemywk *param_2);
void PondTurn(struct taskwk *twp, struct enemywk *ewp);
void FUN_008d63e0(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d6480(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d6640(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d68e0(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d69e0(struct taskwk *param_1, struct enemywk *param_2);
extern struct NJS_ACTION action_walk_ene_s_amb_root[1];
extern struct NJS_ACTION action_run_ene_s_amb_root[1];
extern "C" double atan2(double v, double u);

// FUNCTION: SADX 0x008d5bd0
void EnemyPondSkater(struct task *tp)
{
	float *local_20;
	struct Angle3 ang;
	struct taskwk *local_c;
	struct enemywk *local_8gk;

	local_c = tp->twp;
	CCL_Init(tp, pond_info, 1, 3);
	local_8gk = EnemyInitialize(tp, local_c);
	local_c->mode = 0;
	local_c->smode = 0;
	local_c->btimer = (unsigned char)((float)(rand() / 32768.0) * 4.0f) + 2;
	local_c->wtimer = (unsigned short)((float)(rand() / 32768.0) * 150.0f);
	local_8gk->view_range = 40000.0f;
	local_8gk->hear_range = 900.0f;
	local_20 = &local_c->pos.x;
	local_c->pos.y = GetShadowPosOnWalter(*local_20, local_20[1], local_20[2], &ang);
	local_c->scl.x = 1.0f;
	local_c->scl.y = 1.0f;
	local_c->scl.z = 0.0f;
	local_8gk->colli_center.x = 0.0f;
	local_8gk->colli_center.y = 10.0f;
	local_8gk->colli_center.z = 0.0f;
	local_8gk->colli_top = 10.0f;
	local_8gk->colli_radius = 15.0f;
	local_8gk->colli_bottom = -10.0f;
	local_8gk->bound_floor = 1.0f;
	local_8gk->bound_friction = 1.0f;
	local_8gk->bound_ceiling = 1.0f;
	local_8gk->bound_side = 1.0f;
	local_8gk->actp = action_walk_ene_s_amb_root;
	local_8gk->nframe = 0.0f;
	tp->mwp = (struct motionwk *)local_8gk;
	EnemyPreserveHomePosition(local_c, local_8gk);
	tp->dest = (void (*)( task *))FUN_005c34a0;
	tp->exec = PondRegular;
	tp->disp = PondDisplayer;
	local_8gk->flag |= 0x2000;
}

// FUNCTION: SADX 0x008d5e00
void PondDisplayer(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->mwp;
	if (local_8g == 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_cg->pos, 20.0f) == 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_amenbo);
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, local_cg->ang.y + 0x4000);
	FUN_0067d2d0(0, local_cg->scl.x, local_cg->scl.y, local_cg->scl.x);
	FUN_004a88c0((struct NJS_ACTION *)*(int *)((char *)local_8g + 0x1f4), (*(float *)((char *)local_8g + 0x1e0)));
	njPopMatrix(1);
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x008d5f10
void PondRegular(struct task *tp)
{
	short local_18;
	struct taskwk *local_14;
	struct enemywk *local_10;
	struct taskwk *local_ci;
	struct colliwk *local_8g;

	local_14 = tp->twp;
	local_ci = playertwp[0];
	local_10 = (struct enemywk *)tp->mwp;
	local_8g = local_14->cwp;
	local_18 = local_ci->flag;
	if (CheckEditMode() != 0)
	{
		FUN_008d6040((struct NJS_POINT3 *)local_14);
		return;
	}
	if (CheckRangeOutWithR(tp, 490000.0f) != 0)
	{
		return;
	}
	switch (local_14->mode)
	{
	case 0:
		FUN_008d6150(local_14, local_10);
		break;
	case 2:
		FUN_008d6d10(local_14, local_10);
		break;
	case 1:
		FUN_008d6dc0(local_14, local_10);
		break;
	case 3:
		FUN_008d6e50(local_14, local_10);
		break;
	case 4:
		FUN_008d60b0(local_14, (int)local_10);
		FUN_005cf4f0(tp, local_14, local_10);
		return;
	}
	EnemyPreservePreviousPosition(local_14, local_10);
	EntryColliList(local_14);
}

// FUNCTION: SADX 0x008d6040
void FUN_008d6040(struct NJS_POINT3 *param_1)
{
	___njSetTexture(&texlist_e_amenbo);
	njPushMatrix(0);
	njTranslateV(0, (struct NJS_POINT3 *)((char *)param_1 + 0x20));
	if (*(long *)((char *)param_1 + 0x18) + 0x4000 != 0)
	{
		njRotateY(0, (unsigned short)(*(long *)((char *)param_1 + 0x18) + 0x4000));
	}
	___dsDrawObject(&object_ene_s_amb_root_s_amb_root[0]);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008d60b0
void FUN_008d60b0(struct taskwk *param_1, int param_2)
{
	CreateFlash2(param_1->pos.x, param_1->pos.y + 5.0, param_1->pos.z, 1.4f);
	CreateExpParts(param_1, &pond_model[0], &texlist_e_amenbo);
	CreateExpSpring(param_1, 8);
	CreateAnimal(1, param_1->pos.x, param_1->pos.y + 15.0, param_1->pos.z);
}

// FUNCTION: SADX 0x008d6150
void FUN_008d6150(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8;
	local_8 = param_1->cwp;
	param_2->actp = &action_walk_ene_s_amb_root[0];
	param_2->view_angle = 0x38e3;
	FUN_008d6480(param_1, param_2);
	PondTurn(param_1, param_2);
	FUN_008d6640(param_1, param_2);
	FUN_008d68e0(param_1, param_2);
	PondRectifyPosition(param_1, param_2);
	FUN_008d69e0(param_1, param_2);
	PondDraw(param_1, param_2);
	FUN_008d63e0(param_1, param_2);
}

// FUNCTION: SADX 0x008d6200
void PondTurn(struct taskwk *twp, struct enemywk *ewp)
{
	if ((twp->flag & 0x1200) != 0)
	{
		EnemyTurnToHome(twp, ewp);
		return;
	}
	switch (twp->mode)
	{
		case 0:
			FUN_008d62e0(twp, ewp);
			twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle, ewp->angy_spd);
			break;
		case 2:
			if ((twp->flag & 0x800) != 0)
				FUN_008d62e0(twp, ewp);
			else
				FUN_008d6360(twp, ewp);
			twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle, ewp->angy_spd);
			break;
	}
}

// FUNCTION: SADX 0x008d62e0
void FUN_008d62e0(struct taskwk *param_1, struct enemywk *param_2)
{
	switch (param_1->mode)
	{
		case 0:
			if (param_1->wtimer == 0x46)
			{
				param_2->aim_angle = param_1->ang.y + 0x2aaa;
			}
			param_2->angy_spd = 0x60;
			break;
		case 2:
			if (param_1->wtimer == 0xf)
			{
				param_2->aim_angle = param_1->ang.y + 0x2aaa;
			}
			param_2->angy_spd = 0x200;
			break;
	}
}

// FUNCTION: SADX 0x008d6360
void FUN_008d6360(struct taskwk *param_1, struct enemywk *param_2)
{
	switch (param_1->mode)
	{
	case 0:
		if (param_1->wtimer == 0x46)
			param_2->aim_angle = param_1->ang.y - 0x2aaa;
		param_2->angy_spd = 0x60;
		break;
	case 2:
		if (param_1->wtimer == 0xf)
			param_2->aim_angle = param_1->ang.y - 0x2aaa;
		param_2->angy_spd = 0x200;
		break;
	}
}

// FUNCTION: SADX 0x008d63e0
void FUN_008d63e0(struct taskwk *param_1, struct enemywk *param_2)
{
	short local_14;
	struct colliwk *local_10;
	struct taskwk *local_ci;
	struct colliwk *local_8g;

	local_ci = playertwp[0];
	local_14 = local_ci->flag;
	local_10 = param_1->cwp;
	local_8g = param_1->cwp->hit_cwp;
	if (EnemyCheckDamage(param_1, param_2) != 0)
	{
		param_1->mode = 3;
		param_1->counter.b[1] = 0;
		param_1->counter.b[2] = 1;
		param_1->wtimer = 0;
		param_1->scl.z = 0.35f;
		if (local_8g->id == 0)
		{
			SetVelocityP(0, 0.0f, 2.0f, 0.0f);
		}
	}
}

// FUNCTION: SADX 0x008d6480
void FUN_008d6480(struct taskwk *param_1, struct enemywk *param_2)
{
	long local_20;
	float local_1c;
	long local_18;
	struct taskwk *local_14;
	signed char local_dg;
	long local_ci;
	long local_8g;

	param_1->flag &= ~0x400;
	for (local_dg = 0; local_dg < 2; local_dg++)
	{
		local_14 = playertwp[local_dg];
		if (local_14 != 0)
		{
			local_1c = (local_14->pos.x - param_1->pos.x) * (local_14->pos.x - param_1->pos.x) + (local_14->pos.y - param_1->pos.y) * (local_14->pos.y - param_1->pos.y) + (local_14->pos.z - param_1->pos.z) * (local_14->pos.z - param_1->pos.z);
			if (local_1c < param_2->view_range)
			{
				local_20 = param_1->ang.y;
				local_ci = (int)(atan2((local_14->pos.x - param_1->pos.x), (local_14->pos.z - param_1->pos.z)) * 65536.0 / 6.283184) - 0x4000;
				local_18 = SubAngle(local_ci, local_20);
				local_8g = DiffAngle(local_ci, local_20);
				if (local_8g < param_2->view_angle)
				{
					param_1->flag |= 0x400;
				}
				else if (local_1c < param_2->hear_range)
				{
					param_1->flag |= 0x400;
				}
				if (local_18 < 0)
				{
					param_1->flag |= 0x800;
				}
				else
				{
					param_1->flag &= ~0x800;
				}
			}
		}
	}
}

// FUNCTION: SADX 0x008d6640
void FUN_008d6640(struct taskwk *param_1, struct enemywk *param_2)
{
	float local_8;

	local_8 = param_2->nframe;
	switch (param_1->mode)
	{
	case 0:
		if (local_8 > 7.0f && local_8 < 14.0f)
		{
			param_2->acc.x = njCos(param_1->ang.y) * 0.3f;
			param_2->acc.z = njSin(param_1->ang.y) * -0.3f;
		}
		if (param_1->wtimer++ > 0x96)
		{
			param_1->wtimer = 0;
			param_1->flag |= 0x100;
			if ((param_1->flag & 0x400) != 0)
			{
				param_1->mode = 2;
			}
			else if (param_1->counter.b[0]++ > param_1->btimer)
			{
				param_1->btimer = (unsigned char)((float)(rand() / 32768.0) * 4.0f) + 2;
				param_1->mode = 1;
				param_1->counter.b[0] = 0;
			}
			param_2->nframe = 0.0f;
		}
		break;
	case 2:
		if (local_8 > 7.0f && local_8 < 14.0f)
		{
			param_2->acc.x = njCos(param_1->ang.y) * 0.35f;
			param_2->acc.z = njSin(param_1->ang.y) * -0.35f;
		}
		if (param_1->wtimer++ > 0x23)
		{
			param_1->wtimer = 0;
			param_1->flag |= 0x100;
			if ((param_1->flag & 0x400) != 0)
			{
				param_1->mode = 2;
			}
			else if (param_1->counter.b[0]++ > param_1->btimer)
			{
				param_1->btimer = (unsigned char)((float)(rand() / 32768.0) * 4.0f) + 2;
				param_1->mode = 1;
				param_1->counter.b[0] = 0;
			}
			else
			{
				param_1->mode = 0;
			}
			param_2->nframe = 0.0f;
		}
	}
}

// FUNCTION: SADX 0x008d68e0
void FUN_008d68e0(struct taskwk *param_1, struct enemywk *param_2)
{
	float local_14;
	float local_10;
	float local_8g;
	float local_cj;
	param_2->acc.x = -param_2->velo.x * 0.03999999910593033 + param_2->acc.x;
	local_8g = param_2->velo.x;
	local_10 = fabs(local_8g);
	if (local_10 < 0.009999999776482582)
	{
		param_2->velo.x = 0.0;
	}
	param_2->acc.z = -param_2->velo.z * 0.03999999910593033 + param_2->acc.z;
	local_cj = param_2->velo.z;
	local_14 = fabs(local_cj);
	if (local_14 < 0.009999999776482582)
	{
		param_2->velo.z = 0.0;
	}
	param_2->velo.x = param_2->velo.x + param_2->acc.x;
	param_2->velo.z = param_2->velo.z + param_2->acc.z;
	param_1->pos.x = param_1->pos.x + param_2->velo.x;
	param_1->pos.z = param_1->pos.z + param_2->velo.z;
	param_2->acc.x = 0.0;
	param_2->acc.z = 0.0;
}

// FUNCTION: SADX 0x008d69e0
void FUN_008d69e0(struct taskwk *param_1, struct enemywk *param_2)
{
	struct NJS_ACTION *local_cg;
	float local_8g;

	local_cg = param_2->actp;
	local_8g = local_cg->motion->nbFrame;
	switch (param_1->mode)
	{
	case 0:
		if ((param_1->flag & 0x100) != 0)
		{
			param_2->nframe = 0.0f;
			param_1->flag &= ~0x100;
		}
		param_2->nframe += 0.7f;
		if (param_2->nframe > local_8g)
		{
			param_2->nframe = local_8g - 0.1f;
		}
		break;
	case 2:
		if ((param_1->flag & 0x100) != 0)
		{
			param_2->nframe = 0.0f;
			param_1->flag &= ~0x100;
		}
		param_2->nframe += 1.2f;
		if (param_2->nframe > local_8g)
		{
			param_2->nframe = local_8g - 0.1f;
		}
		break;
	case 1:
		param_2->nframe += 0.8f;
		if (param_2->nframe > local_8g)
		{
			param_2->nframe = 0.0f;
			if ((param_2->flag & 0x400) != 0)
			{
				param_1->mode = 2;
				break;
			}
			param_1->mode = 0;
		}
	}
}

// FUNCTION: SADX 0x008d6b70
void PondDraw(struct taskwk *twp, struct enemywk *ewp)
{
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&twp->pos, 20.0f) == 0)
	{
		return;
	}
	FUN_00609b40((int)twp);
	___njSetTexture(&texlist_e_amenbo);
	___dsSetPalette(6);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, twp->ang.y + 0x4000);
	FUN_0067d2d0(0, twp->scl.x, twp->scl.y, twp->scl.x);
	FUN_004a88c0(ewp->actp, (ewp->nframe));
	njPopMatrix(1);
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x008d6c70
void PondRectifyPosition(struct taskwk *twp, struct enemywk *ewp)
{
	EnemyCheckGroundCollision(twp, ewp);
	if ((ewp->flag & 0x4000) == 0)
	{
		EnemyBackToPreviousPosition(twp, ewp);
		ewp->velo.x = ewp->velo.x * -1.0;
		ewp->velo.z = ewp->velo.z * -1.0;
		twp->ang.x = 0;
		twp->ang.z = 0;
		twp->flag = twp->flag | 0x1000;
	}
	else
	{
		twp->flag = twp->flag & ~0x1000;
	}
}

// FUNCTION: SADX 0x008d6d10
void FUN_008d6d10(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8;
	local_8 = param_1->cwp;
	param_2->view_angle = 0x8000;
	param_2->actp = &action_run_ene_s_amb_root[0];
	FUN_008d6480(param_1, param_2);
	PondTurn(param_1, param_2);
	FUN_008d6640(param_1, param_2);
	FUN_008d68e0(param_1, param_2);
	PondRectifyPosition(param_1, param_2);
	FUN_008d69e0(param_1, param_2);
	PondDraw(param_1, param_2);
	FUN_008d63e0(param_1, param_2);
}

// FUNCTION: SADX 0x008d6dc0
void FUN_008d6dc0(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8g;
	float local_cg;
	local_8g = param_1->cwp;
	local_cg = EnemyDist2FromAim(param_1, param_2);
	param_2->actp = (struct NJS_ACTION *)&action_mihari_ene_s_amb_root;
	param_2->view_angle = 0x8000;
	FUN_008d6480(param_1, param_2);
	PondRectifyPosition(param_1, param_2);
	FUN_008d69e0(param_1, param_2);
	PondDraw(param_1, param_2);
	FUN_008d63e0(param_1, param_2);
}

// FUNCTION: SADX 0x008d6e50
void FUN_008d6e50(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8;

	local_8 = param_1->cwp;
	PondRectifyPosition(param_1, param_2);
	FUN_008d69e0(param_1, param_2);
	PondDraw(param_1, param_2);
	if (param_1->wtimer++ > 0xf)
	{
		param_1->mode = 4;
	}
}
