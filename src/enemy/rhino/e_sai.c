#include "decls.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: SADX 0x04c6a3d0
static struct CCL_INFO colli_info[2];
void CreateSaiJetSmoke(struct taskwk *twp, struct enemywk *ewp);
void FUN_00609b40(int param_1);
extern struct NJS_MODEL model_rhino_catarpl[];
extern struct NJS_MODEL model_rhino_catarpr[];
extern union NJS_COLOR vuvS_0_rhino_catarpl[];
extern union NJS_COLOR vuvS_0_rhino_catarpr[];
extern struct NJS_ACTION action_rhino_attack[];
// GLOBAL: SADX 0x04c6a3ac
static struct NJS_POINT3 jet_pos[3];
void SaiJetDraw(struct taskwk *twp, struct enemywk *ewp);
void FUN_008d8580(int param_1, char *param_2);
void FUN_008d76c0(int *param_1, int *param_2);
void FUN_008d7730(struct taskwk *param_1);
void FUN_008d8710(struct taskwk *param_1, struct enemywk *param_2);
void FUN_008d8800(struct task *param_1, struct taskwk *param_2, struct enemywk *param_3);
void CalcAimAngle(struct taskwk *twp, struct enemywk *ewp);
void SaiSearch(struct taskwk *twp, struct enemywk *ewp, struct taskwk *ptwp);
void SaiScramble(struct taskwk *twp, struct taskwk *ptwp, struct enemywk *ewp);
void SaiDash(struct taskwk *twp, struct enemywk *ewp);
void CreateSaiCatSmoke(struct taskwk *twp);
void SaiCatAnimation(struct taskwk *twp, struct enemywk *ewp);
void SaiMove(struct taskwk *twp, struct enemywk *ewp);
void SaiDraw(struct taskwk *twp, struct enemywk *ewp);
void SaiNormal(struct taskwk *twp, struct enemywk *ewp);
void SaiDisplayer(struct task *tp);
void SaiEditMode(struct taskwk *twp);
void CreateFlash2(float x, float y, float z, float scl);
void CreateExpParts(struct taskwk *twp, struct NJS_MODEL **model, struct NJS_TEXLIST *tex);
void CreateExpSpring(struct taskwk *twp, unsigned char num);
extern struct NJS_TEXLIST texlist_e_sai;
extern struct NJS_MODEL *sai_model[];
void FUN_008d75f0(struct taskwk *param_1, struct enemywk *param_2);
extern struct NJS_ACTION action_rhino[];
extern struct obj object_rhino_jet[1];
void FUN_008d75c0(int param_1, char *param_2);
void FUN_008d88b0(struct taskwk *param_1, struct enemywk *param_2);
extern struct NJS_MATERIAL matlist_rhino_jet[1];

// FUNCTION: SADX 0x008d6ec0
void EnemySai(struct task *tp)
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
		SaiEditMode(local_14);
		return;
	}
	switch (local_14->mode)
	{
	case 0:
		SaiInit(tp, local_14);
		tp->disp = SaiDisplayer;
		return;
	case 1:
		CalcAimAngle(local_14, local_10);
		SaiSearch(local_14, local_10, local_ci);
		SaiNormal(local_14, local_10);
		SaiRangeOut(tp, local_14, local_10);
		break;
	case 2:
		FUN_008d76c0((int *)local_14, (int *)local_10);
		SaiSearch(local_14, local_10, local_ci);
		SaiNormal(local_14, local_10);
		SaiRangeOut(tp, local_14, local_10);
		break;
	case 3:
		SaiScramble(local_14, local_ci, local_10);
		SaiNormal(local_14, local_10);
		SaiRangeOut(tp, local_14, local_10);
		dsPlay_Dolby_time(0x363, (int)tp, 1, 0, 2, local_14);
		break;
	case 4:
		SaiDash(local_14, local_10);
		SaiNormal(local_14, local_10);
		SaiRangeOut(tp, local_14, local_10);
		dsPlay_Dolby_time(0x364, (int)tp, 1, 0, 2, local_14);
		break;
	case 5:
		FUN_008d7e80(local_14, (struct taskwk *)local_10);
		SaiNormal(local_14, local_10);
		SaiRangeOut(tp, local_14, local_10);
		break;
	case 7:
		SaiCatAnimation(local_14, local_10);
		SaiMove(local_14, local_10);
		FUN_008d8710(local_14, local_10);
		SaiDraw(local_14, local_10);
		if (local_14->counter.b[0]++ > 0xa)
		{
			local_14->mode = 8;
		}
		break;
	case 8:
		FUN_008d7730(local_14);
		CreateAnimal(2, local_14->pos.x, local_14->pos.y + 15.0f, local_14->pos.z);
		FUN_008d8800(tp, local_14, local_10);
		DeadOut(tp);
		return;
	}
	local_14->btimer++;
	local_14->wtimer++;
	if (local_14->mode == 2)
	{
		local_14->cwp->info->push |= 0x70;
	}
	local_10->pre.x = local_14->pos.x;
	local_10->pre.y = local_14->pos.y;
	local_10->pre.z = local_14->pos.z;
}

// FUNCTION: SADX 0x008d7230
void SaiInit(struct task *tp, struct taskwk *twp)
{
	struct Angle3 ang;
	struct enemywk *local_c;
	float *local_8gk;

	local_8gk = &sprite_jet2.p.x;
	CCL_Init(tp, colli_info, 2, 3);
	local_c = EnemyInitialize(tp, twp);
	twp->mode = 1;
	twp->wtimer = 0;
	twp->scl.x = 1.0f;
	twp->scl.y = 1.0f;
	twp->scl.z = 0.0f;
	local_c->flag |= 7;
	local_c->nframe = (float)(rand() / 32768.0) * action_rhino[0].motion->nbFrame;
	local_c->view_range = 10000.0f;
	local_c->hear_range = 225.0f;
	local_c->velo.x = 0.0f;
	local_c->velo.z = 0.0f;
	local_c->colli_center.x = 0.0f;
	local_c->colli_center.y = 8.0f;
	local_c->colli_center.z = 0.0f;
	local_c->colli_top = 6.0f;
	local_c->colli_radius = 15.0f;
	local_c->colli_bottom = -8.0f;
	local_c->bound_friction = 1.0f;
	local_c->bound_floor = 0.2f;
	local_c->home = twp->pos;
	local_c->pre = twp->pos;
	*(int *)((char *)local_8gk + 0x18) = (int)&texlist_jet2;
	*(int *)((char *)local_8gk + 0x1c) = (int)anim_jet2;
	local_8gk[3] = 0.19f;
	local_8gk[4] = 0.19f;
	*local_8gk = 0.0f;
	local_8gk[1] = 0.0f;
	local_8gk[2] = 0.0f;
	twp->timer.l = (long)MAlloc((model_rhino_catarpl[0].meshsets->nbMesh << 2) * 3);
	if (twp->timer.l != 0)
	{
		memcpy((void *)twp->timer.l, model_rhino_catarpl[0].meshsets->vertuv, model_rhino_catarpl[0].meshsets->nbMesh * 3 << 2);
	}
	twp->value.l = (long)MAlloc(model_rhino_catarpr[0].meshsets->nbMesh * 3 << 2);
	if (twp->value.l != 0)
	{
		memcpy((void *)twp->value.l, model_rhino_catarpr[0].meshsets->vertuv, model_rhino_catarpr[0].meshsets->nbMesh * 3 << 2);
	}
	twp->pos.y = GetShadowPos(twp->pos.x, twp->pos.y, twp->pos.z, &ang);
	twp->ang.z = 0;
	twp->ang.x = 0;
}

// FUNCTION: SADX 0x008d74f0
void CalcAimAngle(struct taskwk *twp, struct enemywk *ewp)
{
	short local_14;
	struct colliwk *local_10;
	struct taskwk *local_cj;
	struct colliwk *local_8g;

	local_cj = playertwp[0];
	local_14 = local_cj->flag;
	local_10 = twp->cwp;
	local_8g = twp->cwp->hit_cwp;
	ewp->velo.z = 0.02f;
	if (ewp->velo.x > 0.48f)
	{
		ewp->velo.x = 0.48f;
	}
	ewp->angy_spd = 0;
	if ((local_10->flag & 1) && local_8g->id == 4)
	{
		FUN_008d75f0(twp, ewp);
		twp->mode = 2;
		twp->wtimer = 0;
		twp->pos.x = ewp->pre.x;
		twp->pos.z = ewp->pre.z;
	}
	FUN_008d75c0((int)twp, (char *)&ewp->sub.b[0]);
}

// FUNCTION: SADX 0x008d75c0
void FUN_008d75c0(int param_1, char *param_2)
{
	*param_2 = (char)((char)*param_2 - 8);
	if ((char)*param_2 < 0x23)
	{
		*param_2 = 0x23;
	}
}

// FUNCTION: SADX 0x008d75f0
void FUN_008d75f0(struct taskwk *param_1, struct enemywk *param_2)
{
	struct NJS_POINT3 local_14;

	local_14.x = ((float)(rand() / 32768.0) - 0.5f) * 40000.0f * 0.2f + param_2->home.x;
	local_14.z = ((float)(rand() / 32768.0) - 0.5f) * 40000.0f * 0.2f + param_2->home.z;
	param_2->aim_angle = (long)(atan2((double)(local_14.x - param_1->pos.x), (double)(local_14.z - param_1->pos.z)) * 65536.0 / 6.283184);
}

// FUNCTION: SADX 0x008d76c0
void FUN_008d76c0(int *param_1, int *param_2)
{
	*(float *)((char *)param_2 + 4) = 0.0f;
	*(long *)((char *)param_1 + 0x18) = AdjustAngle(*(long *)((char *)param_1 + 0x18), *(long *)((char *)param_2 + 0x1d0), 0xf0);
	*(long *)((char *)param_2 + 0x1a8) = 0xf0;
	if (SubAngle(*(long *)((char *)param_1 + 0x18), *(long *)((char *)param_2 + 0x1d0)) < 0x800)
	{
		*(char *)param_1 = 1;
		*(short *)((char *)param_1 + 6) = 0;
	}
}

// FUNCTION: SADX 0x008d7730
void FUN_008d7730(struct taskwk *param_1)
{
	CreateFlash2(param_1->pos.x, param_1->pos.y + 5.0, param_1->pos.z, 1.4f);
	CreateExpParts(param_1, sai_model, &texlist_e_sai);
	CreateExpSpring(param_1, 8);
}

// FUNCTION: SADX 0x008d77a0
void SaiSearch(struct taskwk *twp, struct enemywk *ewp, struct taskwk *ptwp)
{
	if ((float)fabs(twp->pos.y - ptwp->pos.y) < ewp->view_range && EnemySearchPlayer(twp, ewp) != 0)
	{
		twp->mode = 3;
		if (EnemyCheckFrameIn(&twp->pos) != 0)
		{
			ewp->aim = playertwp[0]->pos;
			return;
		}
		EnemyAimAroundPlayer(twp, ewp, 0, (int)((float)(rand() / 32768.0) * 4.0f));
	}
}

// FUNCTION: SADX 0x008d7880
void SaiScramble(struct taskwk *twp, struct taskwk *ptwp, struct enemywk *ewp)
{
	long local_8j;
	long local_cg;

	ewp->velo.z = -0.5f;
	ewp->angy_spd = 0;
	local_cg = twp->ang.y;
	ewp->aim_angle = (long)(atan2((double)(ptwp->pos.x - twp->pos.x), (double)(ptwp->pos.z - twp->pos.z))
		* 65536.0 / 6.283184) - 0x4000;
	local_8j = SubAngle(ewp->aim_angle, local_cg);
	local_8j &= 0xffff;
	twp->ang.y = AdjustAngle(local_cg, ewp->aim_angle, 0x300);
	FUN_008d75c0((int)twp, (char *)&ewp->sub.b[0]);
	if (twp->wtimer % 2 != 0)
	{
		CreateSaiJetSmoke(twp, ewp);
	}
	if (twp->wtimer > 100)
	{
		twp->wtimer = 0;
		twp->mode = 4;
	}
}

// FUNCTION: SADX 0x008d7990
void CreateSaiJetSmoke(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 local_58;
	int local_4cg;
	struct NJS_POINT3 local_48w;
	float local_3c;
	float local_38o;
	struct NJS_POINT3 local_34q;
	unsigned int local_28;
	struct NJS_POINT3 local_24;
	unsigned long local_18;
	struct NJS_POINT3 local_14;

	local_18 = (unsigned long)ewp->nframe;
	local_28 = local_18 + 1;
	local_38o = njFraction((ewp->nframe));
	local_28 = local_28 % 0x10;
	local_3c = pos_rhino_attack_rhino[local_28].key[2] - pos_rhino_attack_rhino[local_18].key[2];
	ewp->height = pos_rhino_attack_rhino[local_18].key[2] + local_3c * local_38o;
	local_4cg = rot_rhino_attack_rhino[local_28].key[1] - rot_rhino_attack_rhino[local_18].key[1];
	ewp->angz_spd = rot_rhino_attack_rhino[local_18].key[1] + (int)(local_4cg * 360.0 / 65536.0 * local_38o * 65536.0 / 360.0);
	local_34q.x = -4.0f;
	local_34q.y = 1.0f;
	local_34q.z = -4.0f;
	local_48w.x = -4.0f;
	local_48w.y = 1.0f;
	local_48w.z = 4.0f;
	local_14.x = -3.0f;
	local_14.y = 0.0f;
	local_14.z = 0.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, &twp->pos);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	UNKNOWN_ROTATE_Y_MACRO(0, twp->ang.y + ewp->angz_spd);
	njCalcPoint(0, &local_34q, &local_58);
	njCalcVector(0, &local_14, &local_24);
	CreateSmoke(&local_58, &local_24, 0.7f);
	njCalcPoint(0, &local_48w, &local_58);
	njCalcVector(0, &local_14, &local_24);
	CreateSmoke(&local_58, &local_24, 0.7f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008d7be0
void SaiDash(struct taskwk *twp, struct enemywk *ewp)
{
	float local_28;
	struct NJS_POINT3 local_24;
	struct taskwk *local_18;
	struct NJS_POINT3 local_14;

	local_18 = playertwp[0];
	ewp->angy_spd = 0x40;
	EnemyTurnToAim(twp, ewp);
	if (twp->wtimer % 2 != 0)
	{
		CreateSaiCatSmoke(twp);
	}
	ewp->velo.z = 0.1f;
	FUN_008d7d00((int)twp, (char *)ewp);
	local_14.x = njCos(twp->ang.y);
	local_14.y = 0.0f;
	local_14.z = -njSin(twp->ang.y);
	local_24.x = local_18->pos.x - twp->pos.x;
	local_24.y = 0.0f;
	local_24.z = local_18->pos.z - twp->pos.z;
	local_28 = njInnerProduct(&local_14, &local_24);
	if (local_28 < 0.0f || twp->wtimer > 0xb4)
	{
		twp->mode = 5;
		twp->wtimer = 0;
	}
}

// FUNCTION: SADX 0x008d7d00
void FUN_008d7d00(int param_1, char *param_2)
{
	*param_2 = *param_2 + 2;
	if (*param_2 > 0xfc)
	{
		*param_2 = 0xfc;
	}
}

// FUNCTION: SADX 0x008d7d30
void CreateSaiCatSmoke(struct taskwk *twp)
{
	struct NJS_POINT3 pos;
	struct NJS_POINT3 left;
	struct NJS_POINT3 right;
	struct NJS_POINT3 velo;
	if ((int)twp->wtimer % 2 != 0)
	{
		left.x = -1.0;
		left.y = 0.0;
		left.z = -4.0;
		right.x = -1.0;
		right.y = 0.0;
		right.z = 4.0;
		velo.x = 0.0;
		velo.y = 0.0;
		velo.z = 0.0;
		njPushMatrix(&_nj_unit_matrix_);
		njTranslateV(0, &twp->pos);
		if (twp->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)twp->ang.z);
		}
		if (twp->ang.x != 0)
		{
			njRotateX(0, (unsigned short)twp->ang.x);
		}
		if (twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)twp->ang.y);
		}
		njCalcPoint(0, &left, &pos);
		CreateSmoke(&pos, &velo, 0.7);
		njCalcPoint(0, &right, &pos);
		CreateSmoke(&pos, &velo, 0.7);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x008d7e80
void FUN_008d7e80(struct taskwk *param_1, struct taskwk *param_2)
{
	FUN_008d75c0((int)param_1, (char *)param_2);
	*(int *)((char *)param_2 + 0x1a8) = 0;
	((float *)((char *)param_2 + 0x0))[3] = -0.15f; // data + 0xc
	CreateSaiCatSmoke(param_1);
	if (*(float *)((char *)param_2 + 4) < 0.5f)
	{
		*(float *)((char *)param_2 + 4) = 0.0f;
		((float *)((char *)param_2 + 0x0))[3] = 0.0f;
		param_1->mode = 3;
	}
}

// FUNCTION: SADX 0x008d7ef0
void SaiCatAnimation(struct taskwk *twp, struct enemywk *ewp)
{
	union NJS_COLOR *local_8g;
	int local_cg;
	unsigned short local_10g;
	short local_14i;

	local_8g = (union NJS_COLOR *)twp->timer.ptr;
	local_10g = model_rhino_catarpl[0].meshsets[0].nbMesh * 3;
	local_14i = (short)(ewp->velo.x * 20.0 + ewp->angy_spd * 3.141592 / 180.0 * 1.5);
	for (local_cg = 0; local_cg < local_10g; local_cg++, local_8g++)
	{
		local_8g->tex.v += local_14i;
	}
	model_rhino_catarpl[0].meshsets[0].vertuv = (union NJS_COLOR *)twp->timer.ptr;
	local_8g = (union NJS_COLOR *)twp->value.ptr;
	local_10g = model_rhino_catarpr[0].meshsets[0].nbMesh * 3;
	local_14i = (short)(ewp->velo.x * 20.0 - ewp->angy_spd * 3.141592 / 180.0 * 1.5);
	for (local_cg = 0; local_cg < local_10g; local_cg++, local_8g++)
	{
		local_8g->tex.v += local_14i;
	}
	model_rhino_catarpr[0].meshsets[0].vertuv = (union NJS_COLOR *)twp->value.ptr;
}

// FUNCTION: SADX 0x008d8030
void SaiMove(struct taskwk *twp, struct enemywk *ewp)
{
	ewp->velo.x = ewp->velo.z + ewp->velo.x;
	if (ewp->velo.x > 3.4f)
	{
		ewp->velo.x = 3.4f;
	}
	if (ewp->velo.x < 0.0f)
	{
		ewp->velo.x = 0.0f;
	}
	ewp->velo.y += -0.4f - ewp->velo.y * 0.01f;
	twp->pos.x += UNKNOWN_DOUBLE_MACRO(ewp->velo.x) * njCos(twp->ang.y);
	twp->pos.y += ewp->velo.y;
	twp->pos.z -= UNKNOWN_DOUBLE_MACRO(ewp->velo.x) * njSin(twp->ang.y);
}

// FUNCTION: SADX 0x008d8110
void SaiDraw(struct taskwk *twp, struct enemywk *ewp)
{
	FUN_00609b40((int)twp);
	if (twp->mode == 3)
	{
		UNKNOWN_NO_CODE();
	}
	else
	{
		ewp->height = 0.0f;
		ewp->angz_spd = 0;
	}
	if (dsCheckViewV(&twp->pos, 10.0f) == 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_sai);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	FUN_0067d2d0(0, twp->scl.x, twp->scl.y, twp->scl.x);
	if (twp->mode == 3)
	{
		FUN_004a88c0(action_rhino_attack, (ewp->nframe));
		ewp->nframe += 0.75;
	}
	else
	{
		FUN_004a88c0(action_rhino, (ewp->nframe));
		ewp->nframe += 0.5;
	}
	ResetMaterial();
	njPopMatrix(1);
	___dsSetPalette(0);
	FUN_008d8580((int)twp, (char *)&ewp->sub.b[0]);
	SaiJetDraw(twp, ewp);
	model_rhino_catarpl[0].meshsets[0].vertuv = vuvS_0_rhino_catarpl;
	model_rhino_catarpr[0].meshsets[0].vertuv = vuvS_0_rhino_catarpr;
	if (UNKNOWN_DOUBLE_MACRO(ewp->nframe) > action_rhino[0].motion->nbFrame)
	{
		ewp->nframe -= action_rhino[0].motion->nbFrame;
	}
}

// FUNCTION: SADX 0x008d8330
void SaiJetDraw(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 jpos;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 10);
	SetMaterial((float)(ewp->sub.b[0]) / 255.0, 1.0, 1.0, 1.0);
	for (int local_18 = 0; local_18 < 3; local_18++)
	{
		___njSetTexture(&texlist_jet2);
		njPushMatrix(&_nj_unit_matrix_);
		njTranslateV(0, &twp->pos);
		if (twp->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)twp->ang.z);
		}
		if (twp->ang.x != 0)
		{
			njRotateX(0, (unsigned short)twp->ang.x);
		}
		if (twp->ang.y + ewp->angz_spd != 0)
		{
			njRotateY(0, (unsigned short)(twp->ang.y + ewp->angz_spd));
		}
		FUN_0067d830(0, 0.0, 0.0, ewp->height);
		njCalcPoint(0, &jet_pos[local_18], &jpos);
		njPopMatrix(1);
	}
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y + ewp->angz_spd != 0)
	{
		njRotateY(0, (unsigned short)(twp->ang.y + ewp->angz_spd));
	}
	FUN_0067d830(0, 0.0, 0.0, ewp->height);
	___njSetTexture(&texlist_e_sai);
	late_DrawObject(&object_rhino_jet[0], 4);
	njPopMatrix(1);
	ResetMaterial();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x008d8580
void FUN_008d8580(int param_1, char *param_2)
{
	matlist_rhino_jet[0].attr_texId = (int)((unsigned char)(*(char *)(param_1 + 3)) % 3);
	matlist_rhino_jet[0].diffuse.argb.a = (char)((char)*param_2 + 3);
}

// FUNCTION: SADX 0x008d85b0
void SaiDisplayer(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->mwp;
	if (dsCheckViewV(&local_cg->pos, 10.0f) == 0)
	{
		return;
	}
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_sai);
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	if (local_cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_cg->ang.x);
	}
	if (local_cg->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_cg->ang.y);
	}
	FUN_0067d2d0(0, local_cg->scl.x, local_cg->scl.y, local_cg->scl.x);
	if (local_cg->mode == 3)
	{
		FUN_004a88c0(action_rhino_attack, (*(float *)((char *)local_8g + 0x1e0)));
	}
	else
	{
		FUN_004a88c0(action_rhino, (*(float *)((char *)local_8g + 0x1e0)));
	}
	ResetMaterial();
	njPopMatrix(1);
	___dsSetPalette(0);
	SaiJetDraw(local_cg, (struct enemywk *)local_8g);
}

// FUNCTION: SADX 0x008d8710
void FUN_008d8710(struct taskwk *param_1, struct enemywk *param_2)
{
	EnemyCheckGroundCollision(param_1, param_2);
}

// FUNCTION: SADX 0x008d8730
void SaiEditMode(struct taskwk *twp)
{
	njPrintC(0x19, "EDIT");
	___dsSetPalette(6);
	___njSetTexture(&texlist_e_sai);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	___dsDrawObject(action_rhino[0].object);
	SetMaterial(0.0, 1.0, 1.0, 1.0);
	late_DrawObject(&object_rhino_jet[0], 4);
	ResetMaterial();
	matlist_rhino_jet[0].attr_texId = twp->btimer % 3;
	njPopMatrix(1);
	___dsSetPalette(0);
}

// FUNCTION: SADX 0x008d8800
void FUN_008d8800(struct task *param_1, struct taskwk *param_2, struct enemywk *param_3)
{
	if (param_2->timer.ptr != 0)
	{
		Free(param_2->timer.ptr);
	}
	if (param_2->value.ptr != 0)
	{
		Free(param_2->value.ptr);
	}
	FUN_005b5aa0(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x008d8850
void SaiNormal(struct taskwk *twp, struct enemywk *ewp)
{
	SaiCatAnimation(twp, ewp);
	SaiMove(twp, ewp);
	FUN_008d8710(twp, ewp);
	FUN_008d88b0(twp, ewp);
	SaiDraw(twp, ewp);
}

// FUNCTION: SADX 0x008d88f0
void SaiRangeOut(struct task *tp, struct taskwk *twp, struct enemywk *ewp)
{
	if (CheckRangeOut(tp) != 0)
	{
		FUN_008d8800(tp, twp, ewp);
	}
	else
	{
		EntryColliList(twp);
	}
}
