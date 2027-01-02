#include "decls.h"
#include <math.h>
#include <stdlib.h>
#include "../../unplaced/FUN_00500c70.h"
void SaruEditMode(struct task *tp);
struct enemywk;
void SaruBombAExecutor(struct task *tp);
void SaruBombADisplayer(struct task *tp);
void SaruTraceCircle(struct taskwk *twp, struct enemywk *ewp);
void SaruRoundSmoke(struct taskwk *twp, struct enemywk *ewp);
long SaruCheckInterrupt(struct taskwk *twp, struct enemywk *ewp);
void SaruDecideAimPos(struct taskwk *twp, struct enemywk *ewp);
extern struct NJS_TEXLIST texlist_expoly;
void SphericalExplosionUV(long v0);
void SphericalExplosionPos(float rate);
void SphericalExplosionAlpha(float a);
void SphericalExplosionDraw();
void FUN_005c9d00(struct taskwk *param_1, struct enemywk *param_2);
void FUN_005c9060(struct taskwk *param_1, struct enemywk *param_2);

// FUNCTION: SADX 0x005c5b40
void EnemySaru(struct task *tp)
{
	struct taskwk *local_cg;
	struct enemywk *local_8g;

	local_cg = tp->twp;
	CCL_Init(tp, saru_info, 1, 3);
	local_8g = EnemyInitialize(tp, local_cg);
	EnemyPreserveHomePosition(local_cg, local_8g);
	local_8g->flag |= 3;
	local_8g->flag &= ~0x200;
	local_cg->btimer = (unsigned char)((float)(rand() / 32768.0) * 20.0f);
	local_cg->wtimer = 0;
	local_8g->height = 0.0f;
	local_8g->angy_spd = 0xe0;
	local_8g->aim_angle = local_cg->ang.y;
	local_8g->nframe = 3.0f;
	local_8g->lframe = 0.0f;
	local_8g->actp = action_saru_robo_wait_chn2;
	local_8g->linkactp = local_8g->actp;
	local_8g->shadow_scl = 1.6f;
	local_8g->shadow_scl_ratio = 1.0f;
	local_8g->weight = 0.1f;
	local_8g->force.z = 0.0f;
	local_8g->buyoscale = 0.0f;
	if (local_cg->scl.z <= 1.0f)
	{
		local_cg->scl.z = 1.0f;
	}
	if (local_cg->scl.x >= 0.0f)
	{
		local_cg->flag &= ~0x2000;
	}
	else
	{
		local_cg->flag |= 0x2000;
	}
	if (local_cg->scl.y >= 0.0f)
	{
		local_cg->smode = 0;
		if (local_cg->scl.y >= 1000.0f)
		{
			local_cg->smode = 2;
		}
	}
	else
	{
		local_cg->smode = 1;
	}
	local_cg->scl.x = 1.0f;
	local_cg->scl.y = 1.0f;
	local_8g->aim_num = (unsigned char)(local_cg->ang.z & 0xff);
	local_cg->ang.z = (local_cg->ang.z & 0xff00) >> 8;
	SaruTraceCircle(local_cg, local_8g);
	tp->dest = (void (*)( task *))FUN_005c34a0;
	tp->exec = SaruExecutor;
	tp->disp = SaruDisplayer;
	local_cg->flag |= 0x100;
	local_cg->flag &= ~0xe00;
	Knuckles_KakeraGame_Set_CheckEme(local_8g->aim_num, &local_cg->pos);
}

// FUNCTION: SADX 0x005c5dd0
void SaruTraceCircle(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 tmp_pos;
	tmp_pos.x = twp->scl.z;
	tmp_pos.y = twp->pos.y;
	tmp_pos.z = 0.0f;
	njPushMatrix(&_nj_unit_matrix_);
	if (twp->ang.x != 0)
	{
		njRotateY(0, (Uint16)twp->ang.x);
	}
	njCalcPoint(0, &tmp_pos, &twp->pos);
	njPopMatrix(1);
	twp->pos.x = twp->pos.x + ewp->home.x;
	twp->pos.z = twp->pos.z + ewp->home.z;
}

// FUNCTION: SADX 0x005c5e70
void SaruDisplayer(struct task *tp)
{
	struct NJS_MOTION_LINK motionlink;
	struct NJS_ACTION_LINK actionlink;
	struct taskwk *local_14s;
	struct motionwk *local_10l;
	float local_ci;
	float local_8g;

	local_14s = tp->twp;
	local_10l = tp->mwp;
	local_ci = local_14s->scl.x * 1.2f;
	local_8g = local_14s->scl.y * 1.2f;
	if (local_10l == 0)
	{
		return;
	}
	if (dsCheckViewV(&local_14s->pos, 20.0f) == 0)
	{
		return;
	}
	___njSetTexture(&texlist_e_saru);
	ResetMaterial();
	njPushMatrix(0);
	njTranslateV(0, &local_14s->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, local_14s->ang.x + local_14s->ang.y);
	FUN_0067d2d0(0, local_ci, local_8g, local_ci);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
	if ((*(unsigned short *)((char *)local_10l + 0x4e) & 0x200) != 0)
	{
		actionlink.motionlink = &motionlink;
		actionlink.object = (struct obj *)*(int *)*(int *)((char *)local_10l + 0x1f4);
		motionlink.motion[0] = (struct NJS_MOTION *)*(int *)((char *)*(int *)((char *)local_10l + 0x1f4) + 4);
		motionlink.motion[1] = (struct NJS_MOTION *)*(int *)((char *)*(int *)((char *)local_10l + 0x1f8) + 4);
		motionlink.frame[0] = *(float *)((char *)local_10l + 0x1e0);
		motionlink.frame[1] = *(float *)((char *)local_10l + 0x1e8);
		___dsActionLink(&actionlink, (*(float *)((char *)local_10l + 0x1ec)));
	}
	else
	{
		FUN_004a88c0((struct NJS_ACTION *)*(int *)((char *)local_10l + 0x1f4), (*(float *)((char *)local_10l + 0x1e0)));
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005c6020
void SaruExecutor(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;
	local_cg = tp->twp;
	local_8g = tp->mwp;
	if (CheckEditMode())
	{
		SaruEditMode(tp);
		return;
	}
	if (CheckRangeOutWithR(tp, 490000.0f))
	{
		return;
	}
	switch (local_cg->mode)
	{
	case 0:
		SaruWait(local_cg, (struct enemywk *)local_8g);
		break;
	case 1:
		SaruJump(local_cg, (struct enemywk *)local_8g);
		break;
	case 2:
		SaruPori(local_cg, (struct enemywk *)local_8g);
		break;
	case 3:
		SaruTurnL(local_cg, (struct enemywk *)local_8g);
		break;
	case 4:
		FUN_005c7a80(local_cg, (struct enemywk *)local_8g);
		break;
	case 5:
		SaruTurnR(local_cg, (struct enemywk *)local_8g);
		break;
	case 6:
		FUN_005c7ff0(local_cg, (struct enemywk *)local_8g);
		break;
	case 7:
		SaruTurnP(local_cg, (struct enemywk *)local_8g);
		break;
	case 0xa:
		SaruGrad(local_cg, (struct enemywk *)local_8g);
		break;
	case 9:
		SaruThrow(tp, (struct enemywk *)local_8g);
		break;
	case 0xc:
		Knuckles_KakeraGame_Set_PutEme((int)(*(short *)((char *)local_8g + 0x4c)), &local_cg->pos);
		FUN_005c6930(local_cg, (int)(struct enemywk *)local_8g);
		FUN_005cf4f0(tp, local_cg, local_8g);
		return;
	}
	FUN_005c62a0(local_cg, (struct enemywk *)local_8g);
	if (EnemyCheckDamage(local_cg, (struct enemywk *)local_8g))
	{
		local_cg->mode = 0xc;
		*(char *)((char *)local_cg + 9) = 0;
		*(char *)((char *)local_cg + 0xa) = 1;
	}
	EnemyPreservePreviousPosition(local_cg, (struct enemywk *)local_8g);
	Knuckles_KakeraGame_Set_CheckEme((int)(*(short *)((char *)local_8g + 0x4c)), &local_cg->pos);
	local_cg->wtimer++;
	if (local_cg->timer.l++ > 0x258)
	{
		local_cg->flag &= ~0x400;
	}
	if ((local_cg->flag & 0x100) != 0)
	{
		EntryColliList(local_cg);
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005c62a0
void FUN_005c62a0(struct taskwk *param_1, struct enemywk *param_2)
{
	short local_1c;
	short local_18;
	struct colliwk *local_14;
	struct taskwk *local_10;
	struct taskwk *local_ci;
	struct colliwk *local_8g;

	local_ci = playertwp[0];
	local_1c = local_ci->flag;
	local_18 = param_1->cwp->hit_num;
	local_14 = param_1->cwp;
	local_8g = param_1->cwp->hit_cwp;
	if ((local_14->flag & 1) != 0)
	{
		local_10 = local_8g->mytask->twp;
		if (EnemyCheckDamage(param_1, param_2) != 0)
		{
			param_1->mode = 0xc;
			param_1->counter.b[1] = 0;
			param_1->counter.b[2] = 1;
		}
	}
}

// FUNCTION: SADX 0x005c6330
void SaruEditMode(struct task *tp)
{
	struct motionwk *local_44;
	struct taskwk *local_40;
	struct NJS_POINT3 local_3cl;
	struct NJS_POINT3 local_30g;
	struct NJS_POINT3 local_24g;
	int local_18;
	struct NJS_POINT3 local_14;

	local_40 = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		if (local_40->btimer > 0x19)
		{
			njPrintC(0x80008, "< SARU >");
		}
		else
		{
			njPrintC(0x80008, "<      >");
			njPrintC(0x60009, "sclY >= 1000.0 DE BOMB NAGEMASEN");
		}
		if (local_40->btimer++ > 0x32)
		{
			local_40->btimer = 0;
		}
		njPrintC(0x110010, "-> POSITION    ");
		njPrintC(0x110011, "->             ");
		njPrintC(0x110012, "-> 00STRONG FFWEAK&EME");
		njPrintC(0x110013, "-> [+ NOCOLLI][- COLLI]");
		njPrintC(0x110014, "-> [+ BOMB][- TOGE]");
		njPrintC(0x110015, "-> RADIUS      ");
		local_24g.x = local_40->scl.z;
		local_24g.y = 0.0f;
		local_24g.z = 0.0f;
		for (local_18 = 0; local_18 < 0x20; local_18++)
		{
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			njTranslateV(0, &local_40->pos);
			UNKNOWN_ROTATE_Y_MACRO(0, local_18 << 0xb);
			njCalcPoint(0, &local_24g, &local_30g);
			njPopMatrix(1);
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			njTranslateV(0, &local_40->pos);
			UNKNOWN_ROTATE_Y_MACRO(0, local_18 + 1 << 0xb);
			njCalcPoint(0, &local_24g, &local_3cl);
			njPopMatrix(1);
			DrawLineV(&local_30g, &local_3cl);
		}
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		njTranslateV(0, &local_40->pos);
		if (local_40->ang.x != 0)
		{
			njRotateY(0, (unsigned short)local_40->ang.x);
		}
		njCalcPoint(0, &local_24g, &local_14);
		njPopMatrix(1);
		___njSetTexture(&texlist_e_saru);
		njPushMatrix(0);
		njTranslateV(0, &local_14);
		UNKNOWN_ROTATE_Y_MACRO(0, local_40->ang.x + local_40->ang.y);
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
		FUN_0067d2d0(0, 1.2f, 1.2f, 1.2f);
		___dsDrawObject(object_saru_robo_chn2_chn2);
		njPopMatrix(1);
		return;
	}
	local_44 = tp->mwp;
	SaruDraw(local_40, (struct enemywk *)local_44);
}

// FUNCTION: SADX 0x005c6650
void SaruDraw(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_MOTION_LINK motionlink;
	struct NJS_ACTION_LINK actionlink;
	float local_ci;
	float local_8g;

	local_ci = twp->scl.x * 1.2f;
	local_8g = twp->scl.y * 1.2f;
	if (dsCheckViewV(&twp->pos, 20.0f) == 0)
	{
		return;
	}
	FUN_005c68f0(twp, (int)ewp);
	EnemyBuyoScale(twp, ewp);
	if (loop_count != 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_saru);
	ResetMaterial();
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, twp->ang.x + twp->ang.y);
	FUN_0067d2d0(0, local_ci, local_8g, local_ci);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
	if ((ewp->flag & 0x200) != 0)
	{
		actionlink.motionlink = &motionlink;
		actionlink.object = ewp->actp->object;
		motionlink.motion[0] = ewp->actp->motion;
		motionlink.motion[1] = ewp->linkactp->motion;
		motionlink.frame[0] = ewp->nframe;
		motionlink.frame[1] = ewp->lframe;
		___dsActionLink(&actionlink, (ewp->link_ratio));
		ewp->link_ratio += ewp->link_spd;
		if (ewp->link_ratio > 1.0f)
		{
			ewp->link_ratio = 0.0f;
			ewp->nframe = ewp->lframe;
			ewp->actp = ewp->linkactp;
			ewp->flag &= ~0x200;
		}
	}
	else
	{
		ds_ActionClip(ewp->actp, ewp->nframe, FUN_00500c70(local_ci, local_8g, local_ci));
	}
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x005c68f0
void FUN_005c68f0(struct taskwk *param_1, int param_2)
{
	if (param_1->flag & 0x2000)
	{
		param_1->pos.y = Shadow(param_1, 1.0f) + 4.0f;
	}
}

// FUNCTION: SADX 0x005c6930
void FUN_005c6930(struct taskwk *param_1, int param_2)
{
	CreateFlash2(param_1->pos.x, param_1->pos.y + 5.0, param_1->pos.z, 1.4f);
	CreateExpParts(param_1, saru_model, &texlist_e_saru);
	CreateExpSpring(param_1, 8);
	CreateAnimal(3, param_1->pos.x, param_1->pos.y + 15.0, param_1->pos.z);
}

// FUNCTION: SADX 0x005c69d0
void SaruWait(struct taskwk *twp, struct enemywk *ewp)
{
	float local_10;
	struct colliwk *local_ci;
	float local_8g;

	local_ci = twp->cwp;
	local_8g = (twp->ang.z & 0xff) * 0.003f;
	FUN_005c62a0(twp, ewp);
	local_10 = (float)((float)(rand() / 32768.0));
	SaruDraw(twp, ewp);
	if (SaruCheckInterrupt(twp, ewp) != 0)
	{
		return;
	}
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe = njSin(ewp->sub_angle[5]) * 0.5f + 3.0f;
		ewp->sub_angle[5] += 0x600;
	}
	if (twp->wtimer > twp->btimer)
	{
		ewp->sub_angle[5] = 0;
		if (local_10 < local_8g)
		{
			if ((twp->flag & 0x400) != 0)
			{
				ewp->old_mode = twp->mode;
				twp->mode = 0xa;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.085f;
				ewp->lframe = 0.0f;
				dsPlay_oneshot_Dolby(0x361, 0, 0, 0, 0x78, twp);
				if ((float)(rand() / 32768.0) > 0.5f)
				{
					ewp->linkactp = action_saru_robo_grad1_chn2;
				}
				else
				{
					ewp->linkactp = action_saru_robo_grad2_chn2;
				}
			}
			else if ((float)(rand() / 32768.0) > 0.5f)
			{
				ewp->old_mode = twp->mode;
				twp->mode = 1;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.3f;
				ewp->lframe = 0.0f;
				ewp->linkactp = action_saru_robo_wait_chn2;
			}
			else
			{
				ewp->old_mode = twp->mode;
				twp->mode = 2;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.085f;
				ewp->lframe = 0.0f;
				ewp->linkactp = action_saru_robo_wait2_chn2;
			}
			return;
		}
		if (local_8g * 0.5f + 0.5f > local_10)
		{
			SaruDecideAimPos(twp, ewp);
			ewp->old_mode = twp->mode;
			twp->mode = 5;
			twp->wtimer = 0;
			return;
		}
		SaruDecideAimPos(twp, ewp);
		ewp->old_mode = twp->mode;
		twp->mode = 3;
		twp->wtimer = 0;
	}
}

// FUNCTION: SADX 0x005c6cd0
void SaruDecideAimPos(struct taskwk *twp, struct enemywk *ewp)
{
	float local_1c;
	struct taskwk *local_18;
	struct NJS_POINT3 vec;

	local_18 = playertwp[0];
	vec = local_18->pos;
	njSubVector(&vec, &ewp->home);
	local_1c = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
	if ((twp->scl.z + 140.0f) * (twp->scl.z + 140.0f) < local_1c)
	{
		ewp->angx_spd = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
		return;
	}
	if ((twp->scl.z + 20.0f) * (twp->scl.z + 20.0f) < local_1c)
	{
		ewp->angx_spd = (int)(atan2((double)(local_18->pos.x - ewp->home.x), (double)(local_18->pos.z - ewp->home.z)) * 65536.0 / 6.283184) - 0x4000;
		return;
	}
	ewp->angx_spd = (int)(atan2((double)(local_18->pos.x - ewp->home.x), (double)(local_18->pos.z - ewp->home.z)) * 65536.0 / 6.283184) + 0x4000;
}

// FUNCTION: SADX 0x005c6e60
long SaruCheckInterrupt(struct taskwk *twp, struct enemywk *ewp)
{
	float local_8;

	local_8 = EnemyDist2FromPlayer(twp, 0);
	if (local_8 < 625.0f)
	{
		SaruDecideAimPos(twp, ewp);
		if ((float)(rand() / 32768.0) > 0.5f)
		{
			ewp->old_mode = twp->mode;
			twp->mode = 3;
			twp->wtimer = 0;
		}
		else
		{
			ewp->old_mode = twp->mode;
			twp->mode = 5;
			twp->wtimer = 0;
		}
		ewp->flag |= 0x200;
		ewp->link_spd = 0.5f;
		ewp->lframe = 0.0f;
		ewp->linkactp = action_saru_robo_wait_chn2;
		return 1;
	}
	else if (local_8 < 40000.0f && twp->wtimer > (unsigned short)twp->ang.z)
	{
		ewp->old_mode = twp->mode;
		twp->mode = 7;
		twp->wtimer = 0;
		ewp->flag |= 0x200;
		ewp->link_spd = 0.1f;
		ewp->lframe = 0.0f;
		ewp->linkactp = action_saru_robo_wait_chn2;
	}
	if ((twp->flag & 0x400) != 0 && (twp->flag & 0x800) != 0)
	{
		ewp->old_mode = twp->mode;
		twp->mode = 7;
		twp->wtimer = 0;
		ewp->flag |= 0x200;
		ewp->link_spd = 0.1f;
		ewp->lframe = 0.0f;
		ewp->linkactp = action_saru_robo_wait_chn2;
		twp->flag &= ~0x800;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005c7050
void SaruJump(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	SaruDraw(twp, ewp);
	if (SaruCheckInterrupt(twp, ewp) != 0)
	{
		return;
	}
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.45f;
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
			SaruRoundSmoke(twp, ewp);
			twp->btimer = (unsigned char)((float)(rand() / 32768.0) * 30.0f + 10.0f);
			ewp->old_mode = twp->mode;
			twp->mode = 0;
			twp->wtimer = 0;
			ewp->flag |= 0x200;
			ewp->link_spd = 0.1f;
			ewp->lframe = 3.0f;
			ewp->linkactp = action_saru_robo_wait_chn2;
		}
	}
}

// FUNCTION: SADX 0x005c71d0
void SaruRoundSmoke(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 local_3c;
	struct NJS_POINT3 local_30g;
	struct NJS_POINT3 local_24g;
	struct NJS_POINT3 local_18;
	int local_8g;
	local_30g.x = 1.0f;
	local_30g.y = -2.0f;
	local_30g.z = 0.0f;
	local_24g.x = 0.5f;
	local_24g.y = 0.0f;
	local_24g.z = 0.0f;
	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		njPushMatrix(&_nj_unit_matrix_);
		if ((local_8g << 0xd) != 0)
		{
			njRotateY(0, (unsigned short)(local_8g << 0xd));
		}
		njCalcVector(0, &local_24g, &local_18);
		njCalcPoint(0, &local_30g, &local_3c);
		njPopMatrix(1);
		saru_smoke1.velo = local_18;
		njAddVector(&local_3c, &twp->pos);
		saru_smoke1.pos = local_3c;
		CreateSmoke2(&saru_smoke1);
	}
}

// FUNCTION: SADX 0x005c72f0
void SaruPori(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	SaruDraw(twp, ewp);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.28f;
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
			twp->btimer = (unsigned char)((float)(rand() / 32768.0) * 40.0f + 10.0f);
			ewp->old_mode = twp->mode;
			twp->mode = 0;
			twp->wtimer = 0;
			ewp->flag |= 0x200;
			ewp->link_spd = 0.085f;
			ewp->lframe = 3.0f;
			ewp->linkactp = action_saru_robo_wait_chn2;
		}
	}
}

// FUNCTION: SADX 0x005c7440
void SaruTurnL(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	SaruDraw(twp, ewp);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.45f;
		twp->ang.y = AdjustAngle(twp->ang.y, 0x4000, 0x400);
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
			SaruRoundSmoke(twp, ewp);
			twp->btimer = (unsigned char)((float)(rand() / 32768.0) * 30.0f + 10.0f);
			ewp->old_mode = twp->mode;
			twp->mode = 4;
			twp->wtimer = 0;
			ewp->flag |= 0x200;
			ewp->link_spd = 0.3f;
			ewp->lframe = 0.0f;
			ewp->linkactp = action_saru_robo_move_chn2;
		}
	}
}

// FUNCTION: SADX 0x005c75c0
void SaruTurnR(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	SaruDraw(twp, ewp);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.45f;
		twp->ang.y = AdjustAngle(twp->ang.y, 0xc000, 0x400);
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
			SaruRoundSmoke(twp, ewp);
			twp->btimer = (unsigned char)((float)(rand() / 32768.0) * 30.0f + 10.0f);
			ewp->old_mode = twp->mode;
			twp->mode = 6;
			twp->wtimer = 0;
			ewp->flag |= 0x200;
			ewp->link_spd = 0.3f;
			ewp->lframe = 0.0f;
			ewp->linkactp = action_saru_robo_move_chn2;
		}
	}
}

// FUNCTION: SADX 0x005c7740
void SaruTurnP(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	EnemyCalcPlayerAngle(twp, ewp, 0);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.45f;
		twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle - twp->ang.x, 0x400);
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
			SaruRoundSmoke(twp, ewp);
			if ((twp->flag & 0x400) != 0)
			{
				ewp->old_mode = twp->mode;
				twp->mode = 0xa;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.085f;
				ewp->lframe = 0.0f;
				if ((float)(rand() / 32768.0) > 0.5f)
				{
					ewp->linkactp = action_saru_robo_grad1_chn2;
				}
				else
				{
					ewp->linkactp = action_saru_robo_grad2_chn2;
				}
			}
			else if (EnemyDist2FromPlayer(twp, 0) < 22500.0f && fabs(playertwp[0]->pos.y - twp->pos.y) < 60.0f && twp->smode != 2)
			{
				ewp->old_mode = twp->mode;
				twp->mode = 9;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.085f;
				ewp->lframe = 0.0f;
				ewp->linkactp = action_saru_robo_nage_chn2;
				twp->flag |= 0x200;
			}
			else if ((float)(rand() / 32768.0) > 0.5f)
			{
				ewp->old_mode = twp->mode;
				twp->mode = 1;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.3f;
				ewp->lframe = 0.0f;
				ewp->linkactp = action_saru_robo_wait_chn2;
			}
			else
			{
				ewp->old_mode = twp->mode;
				twp->mode = 2;
				twp->wtimer = 0;
				ewp->flag |= 0x200;
				ewp->link_spd = 0.085f;
				ewp->lframe = 0.0f;
				ewp->linkactp = action_saru_robo_wait2_chn2;
			}
		}
	}
	SaruDraw(twp, ewp);
}

// FUNCTION: SADX 0x005c7a80
void FUN_005c7a80(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8;

	local_8 = param_1->cwp;
	SaruDrawLow(param_1, param_2);
	if ((param_2->flag & 0x200) == 0)
	{
		param_2->nframe += 0.8f;
		param_1->ang.x = (int)(1.0f / (param_1->scl.z + 3.0f) * 65536.0 / 6.283184) + param_1->ang.x;
		SaruTraceCircle(param_1, param_2);
		param_2->force.y = (float)fabs(njSin(param_2->angz_spd)) * 6.0f;
		param_2->angz_spd += 0x670;
		if (param_2->actp->motion->nbFrame <= param_2->nframe)
		{
			param_2->nframe -= param_2->actp->motion->nbFrame;
			param_2->angz_spd = 0;
			SaruRoundSmoke(param_1, param_2);
			if (SaruCheckInterrupt(param_1, param_2) != 0)
			{
				return;
			}
			if (param_1->wtimer > 0x78 && EnemyDist2FromPlayer(param_1, 0) < 625.0f)
			{
				SaruDecideAimPos(param_1, param_2);
				param_2->old_mode = param_1->mode;
				param_1->mode = 5;
				param_1->wtimer = 0;
				param_2->flag |= 0x200;
				param_2->link_spd = 0.4f;
				param_2->lframe = 0.0f;
				param_2->linkactp = action_saru_robo_wait_chn2;
				return;
			}
			if (param_1->wtimer > (unsigned short)param_1->ang.z || DiffAngle(param_2->angx_spd, param_1->ang.x) < 0x1000)
			{
				param_1->btimer = (unsigned char)((float)(rand() / 32768.0) * 20.0f + 10.0f);
				param_2->old_mode = param_1->mode;
				param_1->mode = 7;
				param_1->wtimer = 0;
				param_2->flag |= 0x200;
				param_2->link_spd = 0.1f;
				param_2->lframe = 0.0f;
				param_2->linkactp = action_saru_robo_wait_chn2;
			}
		}
	}
}

// FUNCTION: SADX 0x005c7d60
void SaruDrawLow(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_MOTION_LINK motionlink;
	struct NJS_ACTION_LINK actionlink;
	float local_ci;
	float local_8g;

	local_ci = twp->scl.x * 1.2f;
	local_8g = twp->scl.y * 1.2f;
	FUN_005c68f0(twp, (int)ewp);
	EnemyBuyoScale(twp, ewp);
	if (loop_count != 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_saru);
	ResetMaterial();
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	FUN_0067d830(0, 0.0f, ewp->force.y - 1.5f, 0.0f);
	UNKNOWN_ROTATE_Y_MACRO(0, twp->ang.x + twp->ang.y);
	FUN_0067d2d0(0, local_ci, local_8g, local_ci);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
	if ((ewp->flag & 0x200) != 0)
	{
		actionlink.motionlink = &motionlink;
		actionlink.object = ewp->actp->object;
		motionlink.motion[0] = ewp->actp->motion;
		motionlink.motion[1] = ewp->linkactp->motion;
		motionlink.frame[0] = ewp->nframe;
		motionlink.frame[1] = ewp->lframe;
		___dsActionLink(&actionlink, (ewp->link_ratio));
		ewp->link_ratio += ewp->link_spd;
		if (ewp->link_ratio > 1.0f)
		{
			ewp->link_ratio = 0.0f;
			ewp->nframe = ewp->lframe;
			ewp->actp = ewp->linkactp;
			ewp->flag &= ~0x200;
		}
	}
	else
	{
		ds_ActionClip(ewp->actp, ewp->nframe, 1.0f);
	}
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x005c7ff0
void FUN_005c7ff0(struct taskwk *param_1, struct enemywk *param_2)
{
	struct colliwk *local_8;

	local_8 = param_1->cwp;
	SaruDrawLow(param_1, param_2);
	if ((param_2->flag & 0x200) == 0)
	{
		param_2->nframe += 1.2f;
		param_1->ang.x -= (long)(1.0f / (param_1->scl.z + 3.0f) * 65536.0 / 6.283184);
		SaruTraceCircle(param_1, param_2);
		param_2->force.y = (float)fabs(njSin(param_2->angz_spd)) * 7.0f;
		param_2->angz_spd += 0x9a8;
		if (param_2->actp->motion->nbFrame <= param_2->nframe)
		{
			param_2->nframe -= param_2->actp->motion->nbFrame;
			param_2->angz_spd = 0;
			SaruRoundSmoke(param_1, param_2);
			dsPlay_oneshot_v(0x21, 0, 0, 0, param_1->pos.x, param_1->pos.y, param_1->pos.z);
			if (SaruCheckInterrupt(param_1, param_2) != 0)
			{
				return;
			}
			if (param_1->wtimer > 0x78 && EnemyDist2FromPlayer(param_1, 0) < 625.0f)
			{
				SaruDecideAimPos(param_1, param_2);
				param_2->old_mode = param_1->mode;
				param_1->mode = 3;
				param_1->wtimer = 0;
				param_2->flag |= 0x200;
				param_2->link_spd = 0.4f;
				param_2->lframe = 0.0f;
				param_2->linkactp = action_saru_robo_wait_chn2;
				return;
			}
			if (param_1->wtimer > (unsigned short)param_1->ang.z || DiffAngle(param_2->angx_spd, param_1->ang.x) < 0x1000)
			{
				param_1->btimer = (unsigned char)((float)(rand() / 32768.0) * 20.0f + 10.0f);
				param_2->old_mode = param_1->mode;
				param_1->mode = 7;
				param_1->wtimer = 0;
				param_2->flag |= 0x200;
				param_2->link_spd = 0.1f;
				param_2->lframe = 0.0f;
				param_2->linkactp = action_saru_robo_wait_chn2;
			}
		}
	}
}

// FUNCTION: SADX 0x005c8300
void SaruGrad(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8g;

	local_8g = twp->cwp;
	SaruDraw(twp, ewp);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.4f;
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			SaruRoundSmoke(twp, ewp);
			if ((float)(rand() / 32768.0) < 0.5f)
			{
				ewp->nframe = ewp->actp->motion->nbFrame - 0.1f;
				twp->btimer = (unsigned char)((float)(rand() / 32768.0) * 10.0f + 10.0f);
				ewp->old_mode = twp->mode;
				twp->mode = 0;
				twp->wtimer = 0;
				ewp->flag = ewp->flag | 0x200;
				ewp->link_spd = 0.1f;
				ewp->lframe = 3.0f;
				ewp->linkactp = action_saru_robo_wait_chn2;
				return;
			}
			dsPlay_oneshot_Dolby(0x361, 0, 0, 0, 0x78, twp);
			(ewp->nframe -= ewp->actp->motion->nbFrame);
		}
	}
}

// FUNCTION: SADX 0x005c84d0
void SaruThrow(struct task *tp, struct enemywk *ewp)
{
	struct taskwk *local_cg;
	struct colliwk *local_8g;

	local_cg = tp->twp;
	local_8g = local_cg->cwp;
	EnemyBackToPreviousPosition(local_cg, ewp);
	SaruDraw2(tp, ewp);
	if ((ewp->flag & 0x200) == 0)
	{
		ewp->nframe += 0.3f;
		if (ewp->actp->motion->nbFrame <= ewp->nframe)
		{
			ewp->nframe = ewp->actp->motion->nbFrame - 2.0f;
			local_cg->btimer = (signed char)local_cg->ang.z;
			ewp->old_mode = local_cg->mode;
			local_cg->mode = 0;
			local_cg->wtimer = 0;
			ewp->flag |= 0x200;
			ewp->link_spd = 0.07f;
			ewp->lframe = 3.0f;
			ewp->linkactp = action_saru_robo_wait_chn2;
			dsPlay_oneshot_Dolby(0x362, 0, 0, 0, 0x78, local_cg);
		}
	}
}

// FUNCTION: SADX 0x005c8620
void SaruDraw2(struct task *tp, struct enemywk *ewp)
{
	struct task *local_a0g;
	struct taskwk *local_9cl;
	float local_98m;
	float local_94p;
	float local_90l;
	float local_8cq;
	struct NJS_MOTION_LINK motionlink;
	struct NJS_ACTION_LINK actionlink;
	struct NJS_POINT3 local_70h;
	NJS_MATRIX local_64l;
	struct taskwk *local_20h;
	float local_1ch;
	float local_18l;
	struct NJS_POINT3 local_14m;

	local_20h = tp->twp;
	local_1ch = local_20h->scl.x * 1.2f;
	local_18l = local_20h->scl.y * 1.2f;
	EnemyBuyoScale(local_20h, ewp);
	if (loop_count != 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_saru);
	ResetMaterial();
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	local_70h.x = 0.0f;
	local_70h.y = 0.0f;
	local_70h.z = 0.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	FUN_0067d2d0(0, local_1ch, local_18l, local_1ch);
	CalcMMMatrix(0, ewp->actp, ewp->nframe, 0xe, (float (*)[16])&local_64l);
	njCalcPoint(&local_64l, &local_70h, &local_14m);
	njPopMatrix(1);
	njPushMatrix(0);
	njTranslateV(0, &local_20h->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, local_20h->ang.x + local_20h->ang.y);
	if ((ewp->flag & 0x200) != 0)
	{
		actionlink.motionlink = &motionlink;
		actionlink.object = ewp->actp->object;
		motionlink.motion[0] = ewp->actp->motion;
		motionlink.motion[1] = ewp->linkactp->motion;
		motionlink.frame[0] = ewp->nframe;
		motionlink.frame[1] = ewp->lframe;
		FUN_0067d2d0(0, local_1ch, local_18l, local_1ch);
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
		___dsActionLink(&actionlink, (ewp->link_ratio));
		ewp->link_ratio += ewp->link_spd;
		if (ewp->link_ratio > 1.0f)
		{
			ewp->link_ratio = 0.0f;
			ewp->nframe = ewp->lframe;
			ewp->actp = ewp->linkactp;
			ewp->flag &= ~0x200;
		}
	}
	else
	{
		njPushMatrix(0);
		FUN_0067d2d0(0, local_1ch, local_18l, local_1ch);
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
		ds_ActionClip(ewp->actp, ewp->nframe, local_1ch > local_18l ? local_1ch : local_18l);
		njPopMatrix(1);
		___dsSetPalette(0);
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
		if ((local_20h->flag & 0x200) != 0)
		{
			ewp->force.z += 0.1f;
			if (ewp->force.z > 1.0f)
			{
				ewp->force.z = 1.0f;
			}
			local_8cq = ewp->force.z;
			njTranslateV(0, &local_14m);
			FUN_0067d830(0, 0.0f, 1.0f * local_8cq, 0.0f);
			FUN_0067d2d0(0, local_8cq, local_8cq, local_8cq);
			if (local_20h->smode == 0)
			{
				___njSetTexture(&texlist_bomb_bmerge1);
				___dsDrawObject(object_bomb_bmerge1_bmerge1);
			}
			else
			{
				___njSetTexture(&texlist_togeball_togeball);
				___dsDrawObject(object_togeball_togeball_togeball);
			}
			if (ewp->nframe > 9.5f)
			{
				local_98m = 0.0f;
				local_94p = 0.0f;
				local_90l = 0.0f;
				local_20h->flag &= ~0x200;
				ewp->force.z = 0.0f;
				local_a0g = CreateChildTask(2, SaruBombA, tp);
				if (local_a0g != 0)
				{
					local_9cl = local_a0g->twp;
					local_9cl->smode = local_20h->smode;
					local_9cl->pos = local_20h->pos;
					local_9cl->ang = local_20h->ang;
				}
			}
		}
	}
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x005c8b50
void SaruBombA(struct task *tp)
{
	struct taskwk *local_1c;
	struct enemywk *local_18g;
	struct NJS_POINT3 tmp_velo;

	local_1c = tp->twp;
	CCL_Init(tp, bomb1_info, 3, 3);
	tp->twp->cwp->flag &= ~0x40;
	if (local_1c->smode == 0)
	{
		tp->twp->cwp->info->attr &= ~0x10;
	}
	SET_COLLI_RANGE(tp->twp->cwp, 40.0f);
	local_18g = EnemyInitialize(tp, local_1c);
	local_18g->flag |= 2;
	tmp_velo.x = njSqrt(EnemyDist2FromPlayer(local_1c, 0)) * 0.013f;
	tmp_velo.y = 2.0f;
	tmp_velo.z = 0.0f;
	if (tmp_velo.x > 1.2f)
	{
		tmp_velo.x = 1.2f;
	}
	ObjectMovableInitialize(local_1c, tp->mwp, 4);
	local_1c->flag &= ~0x800;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	UNKNOWN_ROTATE_Y_MACRO(0, local_1c->ang.x + local_1c->ang.y);
	njCalcVector(0, &tmp_velo, &local_18g->velo);
	njPopMatrix(1);
	local_1c->scl.x = 1.0f;
	local_1c->scl.y = 1.0f;
	local_1c->scl.z = 0.0f;
	local_1c->btimer = 0;
	local_1c->wtimer = 0;
	local_18g->height = 0.0f;
	local_18g->angy_spd = 0xe0;
	local_1c->ang.x = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
	local_1c->ang.z = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
	local_18g->aim_angle = local_1c->ang.y;
	local_18g->nframe = 0.0f;
	local_18g->colli_center.x = 0.0f;
	local_18g->colli_center.y = 0.0f;
	local_18g->colli_center.z = 0.0f;
	local_18g->colli_top = 3.0f;
	local_18g->colli_radius = 3.0f;
	local_18g->colli_bottom = -3.0f;
	local_18g->bound_side = 0.7f;
	local_18g->bound_floor = 0.68f;
	local_18g->bound_friction = 0.5f;
	local_18g->bound_ceiling = 0.7f;
	local_18g->shadow_scl = 0.7f;
	local_18g->shadow_scl_ratio = 1.0f;
	local_18g->height = 1.0f;
	EnemyPreserveHomePosition(local_1c, local_18g);
	tp->dest = (void (*)( task *))FUN_005c34a0;
	tp->exec = SaruBombAExecutor;
	tp->disp = SaruBombADisplayer;
}

// FUNCTION: SADX 0x005c8e80
void SaruBombAExecutor(struct task *tp)
{
	struct taskwk *local_cg;
	struct enemywk *local_8g;

	local_cg = tp->twp;
	local_8g = (struct enemywk *)tp->mwp;
	if (CheckEditMode() != 0)
	{
		return;
	}
	switch (local_cg->mode)
	{
	case 0:
		SaruBombNormal(local_cg, local_8g);
		break;
	case 1:
		SaruBombCountDown(local_cg, local_8g);
		break;
	case 2:
		FUN_005c9d00(local_cg, local_8g);
		if (local_cg->cwp->hit_cwp != 0 && local_cg->cwp->hit_cwp->id == 0)
		{
			tp->ptp->twp->flag |= 0xc00;
			tp->ptp->twp->timer.l = 0;
		}
		break;
	case 3:
		FUN_005c4350(tp, (int)local_cg, (int)local_8g);
	}
	EnemyPreservePreviousPosition(local_cg, local_8g);
	if ((local_cg->flag & 0x1000) == 0)
	{
		EntryColliList(local_cg);
		local_cg->wtimer++;
		local_cg->btimer++;
		return;
	}
	local_cg->flag |= 0x800;
}

// FUNCTION: SADX 0x005c8fe0
void SaruBombNormal(struct taskwk *twp, struct enemywk *ewp)
{
	if (twp->wtimer > 0x14)
	{
		SaruBombCollision(twp, ewp);
	}
	FUN_005c9060(twp, ewp);
	EnemyCheckGroundCollision(twp, ewp);
	SaruBombDraw(twp, ewp);
	if (twp->wtimer > 0x78)
	{
		ewp->old_mode = twp->mode;
		twp->mode = 1;
		twp->wtimer = 0;
		twp->smode = 0xf;
	}
}

// FUNCTION: SADX 0x005c9060
void FUN_005c9060(struct taskwk *param_1, struct enemywk *param_2)
{
	param_2->velo.y = param_2->acc.y - 0.05999999865889549 + param_2->velo.y;
	param_1->pos.x = param_1->pos.x + param_2->velo.x;
	param_1->pos.y = param_1->pos.y + param_2->velo.y;
	param_1->pos.z = param_1->pos.z + param_2->velo.z;
	param_2->acc.x = 0.0f;
	param_2->acc.y = 0.0f;
	param_2->acc.z = 0.0f;
}

// FUNCTION: SADX 0x005c90d0
void SaruBombDraw(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 local_28;
	float local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	local_1c = twp->scl.x;
	local_18 = twp->scl.y;
	if (dsCheckViewV(&twp->pos, 20.0f) == 0)
	{
		return;
	}
	EnemyBuyoScale(twp, ewp);
	if ((ewp->flag & 0x10) != 0)
	{
		if (twp->smode == 0)
		{
			if (fabs(ewp->velo.y) > 0.3f)
			{
				ewp->buyoscale = 0.4f;
				SaruRoundSmoke(twp, ewp);
			}
		}
		else
		{
			ewp->old_mode = twp->mode;
			twp->mode = 2;
			twp->wtimer = 0;
			twp->scl.x = 5.0f;
			twp->scl.y = 0.0f;
			CreateFlash2(twp->pos.x, twp->pos.y + 3.0f, twp->pos.z, 4.0f);
			twp->cwp->info[1].attr &= ~0x10;
			twp->cwp->info->attr |= 0x10;
			CreateSaruBombExplosion(&twp->pos);
		}
	}
	ResetMaterial();
	if (twp->smode == 0)
	{
		___njSetTexture(&texlist_bomb_bmerge1);
		njPushMatrix(0);
		njTranslateV(0, &twp->pos);
		FUN_0067d2d0(0, local_1c, local_18, local_1c);
		___dsDrawModel(model_bomb_bmerge1_bmerge1);
		FUN_0067d830(0, 0.0f, 2.3f, 0.0f);
		FUN_0067d2d0(0, 1.0f, ewp->height * 1.25f, 1.0f);
		___dsDrawModel(model_bomb_bmerge1_fuse);
		njPopMatrix(1);
		if (ssGameMode == 0x10)
		{
			ResetMaterial();
			return;
		}
		ewp->height -= 0.003f;
		local_28.x = twp->pos.x;
		local_28.y = twp->pos.y + 2.3f + ewp->height * 2.5f;
		local_28.z = twp->pos.z;
		local_14.x = (0.5f - (float)(rand() / 32768.0)) * 1.2f;
		local_14.y = ((float)(rand() / 32768.0) + 0.2f) * 0.9f;
		local_14.z = (0.5f - (float)(rand() / 32768.0)) * 1.2f;
		CreateSpark(&local_28, &local_14, 0.6f);
	}
	else
	{
		___njSetTexture(&texlist_togeball_togeball);
		njPushMatrix(0);
		njTranslateV(0, &twp->pos);
		FUN_0067d2d0(0, local_1c, local_18, local_1c);
		___dsDrawObject(object_togeball_togeball_togeball);
		njPopMatrix(1);
	}
	ResetMaterial();
}

// FUNCTION: SADX 0x005c9460
void CreateSaruBombExplosion(struct NJS_POINT3 *pos)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(2, 5, SaruBombExplosion);
	local_cg->disp = SaruBombDisplayer;
	if (local_cg != NULL)
	{
		local_8g = local_cg->twp;
		local_8g->pos = *pos;
	}
}

// FUNCTION: SADX 0x005c94b0
void SaruBombExplosion(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
	case 0:
		local_8->wtimer = 0x3c;
		local_8->timer.l = 0;
		local_8->value.f = 4.0f;
		local_8->scl.x = 2.0f;
		local_8->scl.z = 1.0f;
		SphericalExplosionInit();
		local_8->mode = 1;
		break;
	case 1:
		if (--local_8->wtimer == 0)
		{
			local_8->mode = 2;
			break;
		}
		if (local_8->wtimer < 0x1e)
		{
			local_8->scl.z -= 0.033f;
		}
		local_8->value.f += 0.1f;
		local_8->value.f *= 0.8f;
		local_8->scl.x += local_8->value.f;
		local_8->timer.l += 0xa;
		break;
	case 2:
		FreeTask(tp);
		return;
	}
	njPushMatrix(0);
	SphericalExplosionUV(local_8->timer.l);
	SphericalExplosionPos(local_8->scl.z);
	SphericalExplosionAlpha(local_8->scl.z);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	FUN_0067d2d0(0, local_8->scl.x, local_8->scl.x, local_8->scl.x);
	___njSetTexture(&texlist_expoly);
	SphericalExplosionDraw();
	njPopMatrix(1);
	EntryColliList(local_8);
}

// FUNCTION: SADX 0x005c9690
void SaruBombDisplayer(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	njPushMatrix(0);
	SphericalExplosionUV(local_8->timer.l);
	SphericalExplosionPos(local_8->scl.z);
	SphericalExplosionAlpha(local_8->scl.z);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	FUN_0067d2d0(0, local_8->scl.x, local_8->scl.x, local_8->scl.x);
	___njSetTexture(&texlist_expoly);
	SphericalExplosionDraw();
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005c9750
void SaruBombCollision(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	if (((twp->flag & 1) != 0 && twp->smode == 1) || ((twp->flag & 8) != 0 && twp->smode == 1) || (twp->flag & 4) != 0)
	{
		ewp->old_mode = twp->mode;
		twp->mode = 2;
		twp->wtimer = 0;
		twp->scl.x = 5.0f;
		twp->scl.y = 0.0f;
		CreateFlash2(twp->pos.x, twp->pos.y + 3.0f, twp->pos.z, 4.0f);
		twp->cwp->info[1].attr &= ~0x10;
		twp->cwp->info->attr |= 0x10;
		CreateSaruBombExplosion(&twp->pos);
	}
	if ((twp->flag & 0x800) != 0 && (twp->flag & 8) != 0 && (local_8->hit_cwp->id == 2 || local_8->hit_cwp->id == 3))
	{
		ewp->old_mode = twp->mode;
		twp->mode = 2;
		twp->wtimer = 0;
		twp->scl.x = 5.0f;
		twp->scl.y = 0.0f;
		CreateFlash2(twp->pos.x, twp->pos.y + 3.0f, twp->pos.z, 4.0f);
		twp->cwp->info[1].attr &= ~0x10;
		twp->cwp->info->attr |= 0x10;
		CreateSaruBombExplosion(&twp->pos);
	}
}

// FUNCTION: SADX 0x005c9950
void SaruBombCountDown(struct taskwk *twp, struct enemywk *ewp)
{
	SaruBombCollision(twp, ewp);
	if (njScalor(&ewp->velo) < 0.05f && (ewp->flag & 0x10) != 0)
	{
		UNKNOWN_NO_CODE();
	}
	else if ((twp->flag & 0x1000) == 0)
	{
		FUN_005c9060(twp, ewp);
		EnemyCheckGroundCollision(twp, ewp);
	}
	SaruBombCountDraw(twp, ewp);
	if (twp->wtimer > 0x96 && (twp->flag & 0x1000) == 0)
	{
		ewp->old_mode = twp->mode;
		twp->mode = 2;
		twp->wtimer = 0;
		twp->scl.x = 5.0f;
		twp->scl.y = 0.0f;
		CreateFlash2(twp->pos.x, twp->pos.y + 3.0f, twp->pos.z, 4.0f);
		twp->cwp->info[1].attr &= ~0x10;
		twp->cwp->info->attr |= 0x10;
		CreateSaruBombExplosion(&twp->pos);
	}
}

// FUNCTION: SADX 0x005c9ab0
void SaruBombCountDraw(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 pos;
	struct NJS_POINT3 velo;

	___njSetTexture(&texlist_bomb_bmerge1);
	if (twp->btimer > twp->smode)
	{
		twp->btimer = 0;
		if (twp->smode > 0)
		{
			twp->smode--;
		}
		SetMaterial(0.5f, 2.0f, -2.0f, -2.0f);
		if ((twp->btimer | twp->smode) == 0 && (gu32LocalCnt & 1) != 0)
		{
			goto LAB_005c9b56;
		}
	}
	else
	{
LAB_005c9b56:
		ResetMaterial();
		njPushMatrix(0);
		njTranslateV(0, &twp->pos);
		___dsDrawModel(model_bomb_bmerge1_bmerge1);
		FUN_0067d830(0, 0.0f, 2.3f, 0.0f);
		FUN_0067d2d0(0, 1.0f, ewp->height * 1.25f, 1.0f);
		___dsDrawModel(model_bomb_bmerge1_fuse);
		njPopMatrix(1);
	}
	if (ssGameMode == 0x10)
	{
		ResetMaterial();
		return;
	}
	ewp->height -= 0.003f;
	if (ewp->height < 0.0f)
	{
		ewp->height = 0.0f;
	}
	pos.x = twp->pos.x;
	pos.y = twp->pos.y + 2.3f + ewp->height * 2.5f;
	pos.z = twp->pos.z;
	velo.x = (0.5f - (float)(rand() / 32768.0)) * 1.2f;
	velo.y = ((float)(rand() / 32768.0) + 0.2f) * 0.9f;
	velo.z = (0.5f - (float)(rand() / 32768.0)) * 1.2f;
	CreateSpark(&pos, &velo, 0.6f);
	ResetMaterial();
}

// FUNCTION: SADX 0x005c9d00
void FUN_005c9d00(struct taskwk *param_1, struct enemywk *param_2)
{
	SaruBombExplosionDraw(param_1, param_2);
}

// FUNCTION: SADX 0x005c9d20
void SaruBombExplosionDraw(struct taskwk *twp, struct enemywk *ewp)
{
	struct CCL_INFO *local_8;

	local_8 = twp->cwp->info + 1;
	if (twp->wtimer % 2 != 0)
	{
		SetMaterial(twp->scl.y, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		SetMaterial(twp->scl.y, 0.5f, 0.5f, 0.0f);
	}
	if (twp->scl.x < 25.0f)
	{
		twp->scl.x += 1.0f;
		local_8->a += 1.0f;
	}
	else
	{
		twp->scl.y -= 0.05f;
		if (twp->scl.y < -1.0f)
		{
			ewp->old_mode = twp->mode;
			twp->mode = 3;
			twp->wtimer = 0;
		}
	}
	twp->ang.y += 0x100;
	ResetMaterial();
}

// FUNCTION: SADX 0x005c9e30
void SaruBombADisplayer(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->mwp;
	switch (local_cg->mode)
	{
		case 0:
			SaruBombDraw(local_cg, (struct enemywk *)local_8g);
			break;
		case 1:
			SaruBombCountDraw(local_cg, (struct enemywk *)local_8g);
			break;
		case 2:
			SaruBombExplosionDraw(local_cg, (struct enemywk *)local_8g);
			break;
	}
}
