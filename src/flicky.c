#include "decls.h"

// PLACEHOLDER: UNKNOWN_FLICKY_GRAVITY_MACRO: likely a macro, since the code is a do-while (0) block of this one line in several functions.
#define UNKNOWN_FLICKY_GRAVITY_MACRO(param_1) \
	do \
	{ \
		(param_1)->transaccel.y += -0.28095f; \
	} while (0)

#include "___now/___draw.h"
#include <stdlib.h>
struct motionwk;
extern struct obj object_al_barria_barria[1];
extern struct NJS_TEXLIST texlist_al_barria;
void Flicky_checkGet(struct Flicky *__this, struct taskwk *twp, struct task *tp);
void FUN_00618630(struct Flicky *param_1, struct taskwk *param_2);
void FUN_0061a280(struct Flicky *param_1, struct taskwk *param_2, int param_3);
void FUN_0061a3c0(struct Flicky *param_1, struct taskwk *param_2, int param_3);
void FUN_006184e0(int param_1, char *param_2);
void Flicky_transformBaloon(struct Flicky *__this, struct taskwk *twp);
void FUN_0061ea50(struct NJS_POINT3 *param_1, unsigned short param_2);
void Flicky_exe_chao(struct Flicky *__this, struct taskwk *twp, struct task *tp);
void Flicky_dsp(struct Flicky *__this, struct taskwk *twp);
void FUN_004ff320(int param_1);
struct FUN_00618530_0;

// FUNCTION: SADX 0x00617a00
struct taskwk *Flicky_Create(float xpos, float ypos, float zpos, void (*FlickyXXXX_New)(struct task *))
{
	struct taskwk *local_10;
	struct task *local_ci;
	void *local_8g;

	if (FlickyXXXX_New != 0)
	{
		local_ci = CreateElementalTask(3, 4, FlickyXXXX_New);
		local_8g = CAlloc(1, 0x6c);
		if (local_ci != 0)
		{
			if (local_8g != 0)
			{
				local_10 = local_ci->twp;
				local_10->pos.x = xpos;
				local_10->pos.y = ypos;
				local_10->pos.z = zpos;
				local_10->ang.y = (long)((float)(rand() / 32768.0) * 65536.0);
				KeepPlayersEyesOnTheTaskP(0, local_ci, 0x12c);
				local_10->value.l = (long)local_8g;
				*(int *)((char *)local_8g + 0x64) = 0;
				return local_10;
			}
			else
			{
				DestroyTask(local_ci);
				return 0;
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00617ae0
struct taskwk *Flicky_CreateInStayBaloon(float xpos, float ypos, float zpos, void (*FlickyXXXX_New)(struct task *))
{
	struct taskwk *local_8;

	local_8 = Flicky_Create(xpos, ypos, zpos, FlickyXXXX_New);
	if (local_8 != NULL)
	{
		local_8->wtimer |= 0x5000;
	}
	return local_8;
}

// FUNCTION: SADX 0x00617b30
void FlickyGoma_New(struct task *tp)
{
	Flicky_New(tp, 0);
}

// FUNCTION: SADX 0x00617b50
void FlickyPeng_New(struct task *tp)
{
	Flicky_New(tp, 1);
}

// FUNCTION: SADX 0x00617b70
void FlickySwal_New(struct task *tp)
{
	Flicky_New(tp, 4);
}

// FUNCTION: SADX 0x00617b90
void FlickyPeac_New(struct task *tp)
{
	Flicky_New(tp, 3);
}

// FUNCTION: SADX 0x00617bb0
void FlickyParr_New(struct task *tp)
{
	Flicky_New(tp, 5);
}

// FUNCTION: SADX 0x00617bd0
void FlickyKoal_New(struct task *tp)
{
	Flicky_New(tp, 0xd);
}

// FUNCTION: SADX 0x00617bf0
void FlickyWara_New(struct task *tp)
{
	Flicky_New(tp, 8);
}

// FUNCTION: SADX 0x00617c10
void FlickyDeer_New(struct task *tp)
{
	Flicky_New(tp, 6);
}

// FUNCTION: SADX 0x00617c30
void FlickyBany_New(struct task *tp)
{
	Flicky_New(tp, 7);
}

// FUNCTION: SADX 0x00617c50
void FlickyMogu_New(struct task *tp)
{
	Flicky_New(tp, 0xc);
}

// FUNCTION: SADX 0x00617c70
void FlickyElep_New(struct task *tp)
{
	Flicky_New(tp, 0xb);
}

// FUNCTION: SADX 0x00617c90
void FlickyLion_New(struct task *tp)
{
	Flicky_New(tp, 0xa);
}

// FUNCTION: SADX 0x00617cb0
void FlickyGori_New(struct task *tp)
{
	Flicky_New(tp, 9);
}

// FUNCTION: SADX 0x00617cd0
void FlickySkun_New(struct task *tp)
{
	Flicky_New(tp, 0xe);
}

// FUNCTION: SADX 0x00617cf0
void FlickyRako_New(struct task *tp)
{
	Flicky_New(tp, 2);
}

// FUNCTION: SADX 0x00617d10
void Flicky_New(struct task *tp, int id)
{
	unsigned short local_10;
	struct taskwk *local_ci;
	struct Flicky *local_8g;

	local_ci = tp->twp;
	local_8g = (struct Flicky *)local_ci->value.l;
	if (playertwp[0] == 0 || Flicky_ini(local_8g, local_ci, id) == 0)
	{
		DestroyTask(tp);
		return;
	}
	local_10 = (ssStageNumber << 8 | ssActNumber) >> 8 & 0xff;
	if (local_10 == 0x27 || local_10 == 0x28 || local_10 == 0x29)
	{
		if (local_8g->id >= 0xf)
		{
			DestroyTask(tp);
			return;
		}
		CCL_Init(tp, (struct CCL_INFO *)flicky_info_garden, 2, 3);
		tp->exec = Flicky_executor_chao;
		ObjectMovableInitialize(local_ci, tp->mwp, 4);
		local_ci->wtimer &= ~0x40;
		local_ci->mode = 0;
	}
	else
	{
		CCL_Init(tp, (struct CCL_INFO *)flicky_info, 2, 6);
		tp->exec = Flicky_executor;
		local_ci->mode = 0;
	}
	tp->disp = Flicky_displayer;
	tp->dest = Flicky_destructor;
	local_ci->cwp->flag &= ~0x40;
}

// FUNCTION: SADX 0x00617e60
void Flicky_executor(struct task *tp)
{
	struct taskwk *local_cg;
	struct Flicky *local_8g;

	local_cg = tp->twp;
	local_8g = (struct Flicky *)local_cg->value.l;
	if (CheckRangeOut(tp) != 0)
	{
		if (local_cg->wtimer > 0x5dc)
		{
			local_cg->wtimer |= 0x8000;
		}
		else
		{
			return;
		}
	}
	if (0 || (local_cg->wtimer & 0x8000) != 0)
	{
		DestroyTask(tp);
		return;
	}
	Flicky_exe(local_8g, local_cg, tp);
	Flicky_dsp(local_8g, local_cg);
}

// FUNCTION: SADX 0x00617f00
void Flicky_executor_chao(struct task *tp)
{
	struct taskwk *local_cg;
	struct Flicky *local_8g;

	local_cg = tp->twp;
	local_8g = (struct Flicky *)local_cg->value.ptr;
	Flicky_exe_chao(local_8g, local_cg, tp);
	Flicky_dsp(local_8g, local_cg);
}

// FUNCTION: SADX 0x00617f40
void Flicky_displayer(struct task *tp)
{
	struct taskwk *local_cg;
	struct Flicky *local_8g;
	local_cg = tp->twp;
	local_8g = (struct Flicky *)local_cg->value.ptr;
	Flicky_dsp(local_8g, local_cg);
}

// FUNCTION: SADX 0x00617f70
void Flicky_destructor(struct task *tp)
{
	struct taskwk *local_cg;
	void *local_8g;

	local_cg = tp->twp;
	local_8g = (void *)local_cg->value.l;
	if (local_8g != 0)
	{
		if ((local_cg->wtimer & 0x2000) != 0)
		{
			Free(*(void **)((char *)local_8g + 0x68));
		}
		if (*(void **)((char *)local_8g + 0x64) != 0)
		{
			(*(void (**)(struct task *))((char *)local_8g + 0x64))(tp);
		}
		Free(local_8g);
	}
	FreeTask(tp);
}

// PLACEHOLDER: UNKNOWN_FLICKY_STOP_MACRO: likely a macro, since the code is a do-while (0) block of two such blocks that clear the speed and the acceleration.
#define UNKNOWN_FLICKY_STOP_MACRO(param_1) \
	do \
	{ \
		UNKNOWN_VECTOR_SET_MACRO((param_1)->transaccel, 0.0f, 0.0f, 0.0f); \
		UNKNOWN_VECTOR_SET_MACRO((param_1)->transvelocity, 0.0f, 0.0f, 0.0f); \
	} while (0)

// FUNCTION: SADX 0x00617fe0
int Flicky_ini(struct Flicky *__this, struct taskwk *twp, int id)
{
	__this->id = (signed char)id;
	if ((twp->wtimer & 0x2000) == 0)
	{
		__this->flickydata = (struct FlickyData *)&flickydata[id];
	}
	switch (id)
	{
	case 0:
		twp->counter.l = (unsigned long)action_goma_move_goma;
		__this->movefunc = Flicky_moveStalk;
		break;
	case 1:
		twp->counter.l = (unsigned long)action_pen_move_pen;
		__this->movefunc = Flicky_moveHop;
		break;
	case 4:
		twp->counter.l = (unsigned long)action_tuba_move_tuba;
		__this->movefunc = Flicky_moveFly;
		break;
	case 3:
		twp->counter.l = (unsigned long)action_kuja_move_kuja;
		__this->movefunc = Flicky_moveFly;
		break;
	case 5:
		twp->counter.l = (unsigned long)action_oum_move_oum;
		__this->movefunc = Flicky_moveFly;
		break;
	case 0xd:
		twp->counter.l = (unsigned long)action_koar_move_koar;
		__this->movefunc = Flicky_moveStalk;
		break;
	case 8:
		twp->counter.l = (unsigned long)action_wara_move_wara;
		__this->movefunc = Flicky_moveJump;
		break;
	case 6:
		twp->counter.l = (unsigned long)action_banb_move_banb;
		__this->movefunc = Flicky_moveStep;
		break;
	case 7:
		twp->counter.l = (unsigned long)action_usa_move_usa;
		__this->movefunc = Flicky_moveJump;
		break;
	case 0xc:
		twp->counter.l = (unsigned long)action_mogu_move_mogu;
		__this->movefunc = Flicky_moveStalk;
		break;
	case 0xb:
		twp->counter.l = (unsigned long)action_zou_move_zou;
		__this->movefunc = Flicky_moveStalk;
		break;
	case 0xa:
		twp->counter.l = (unsigned long)action_lion_move_lion;
		__this->movefunc = Flicky_moveStep;
		break;
	case 9:
		twp->counter.l = (unsigned long)action_gori_move_gori;
		__this->movefunc = Flicky_moveStalk;
		break;
	case 0xe:
		twp->counter.l = (unsigned long)action_suka_move_suka;
		__this->movefunc = Flicky_moveHop;
		break;
	case 2:
		twp->counter.l = (unsigned long)action_rako_move_rako;
		__this->movefunc = Flicky_moveStalk;
		break;
	default:
		__this->movefunc = Flicky_moveFly;
	}
	__this->wallcnt = 0;
	if (twp->counter.l != 0)
	{
		__this->frame = (float)(rand() / 32768.0) * (unsigned int)*(int *)((char *)*(int *)((char *)twp->counter.l + 4) + 4);
	}
	__this->rand = (unsigned char)((float)(rand() / 32768.0) * 255.0f + 0.0f);
	__this->targetradius = 10.0f;
	__this->targetangle = (long)((float)(rand() / 32768.0) * 65536.0);
	UNKNOWN_VECTOR_COPY_MACRO(__this->oldtrans, twp->pos);
	twp->timer.w[0] = 0;
	__this->bscl.x = 0.85f;
	__this->bscl.y = 1.3f;
	__this->bscl.z = 0.85f;
	twp->wtimer = twp->wtimer | 0x40;
	if ((twp->wtimer & 0x1000) != 0)
	{
		UNKNOWN_VECTOR_COPY_MACRO(__this->aim, twp->pos);
	}
	if (GetPlayerCharacterName(0) == 6)
	{
		twp->wtimer = twp->wtimer | 0x100;
	}
	UNKNOWN_FLICKY_STOP_MACRO(__this);
	return 1;
}

// FUNCTION: SADX 0x006183a0
void Flicky_exe(struct Flicky *__this, struct taskwk *twp, struct task *tp)
{
	twp->timer.w[0]++;
	if (twp->timer.w[0] > 0x3fff)
	{
		twp->timer.w[0] = 0x3fff;
	}
	else if (twp->timer.w[0] == 0xf)
	{
		dsPlay_oneshot_v(0x18, 0, 0, 0, twp->pos.x, twp->pos.y, twp->pos.z);
	}
	if (twp->counter.l != 0)
	{
		__this->frame += __this->flickydata->framespeed;
		if ((unsigned int)*(int *)((char *)*(int *)((char *)twp->counter.l + 4) + 4) < __this->frame)
		{
			__this->frame -= (unsigned int)*(int *)((char *)*(int *)((char *)twp->counter.l + 4) + 4);
		}
	}
	FUN_006184e0((int)__this, (char *)twp);
	Flicky_checkGet(__this, twp, tp);
	FUN_00618630(__this, twp);
	if (loop_count == 0)
	{
		Flicky_move(__this, twp);
	}
	EntryColliList(twp);
}

// FUNCTION: SADX 0x006184e0
void FUN_006184e0(int param_1, char *param_2)
{
	switch (*param_2)
	{
	case 0:
		if ((*(unsigned short *)(param_2 + 6) & 0x100) != 0)
		{
			if ((*(unsigned short *)(param_2 + 6) & 0x40) == 0)
			{
				*param_2 = 2;
			}
		}
		else
		{
			if (*(short *)(param_2 + 0xc) > 600)
			{
				*param_2 = 1;
			}
		}
		break;
	}
}

// FUNCTION: SADX 0x00618530
void Flicky_checkGet(struct Flicky *__this, struct taskwk *twp, struct task *tp)
{
	if (twp->timer.w[0] > 0x1e)
	{
		if ((twp->cwp->flag & 1) != 0)
		{
			if (twp->cwp->hit_cwp->id == 0)
			{
				dsPlay_oneshot(0x1c, 0, 0, 0);
				if ((twp->wtimer & 0x40) != 0)
				{
					FUN_0061ea50(&twp->pos, __this->flickydata->color);
				}
				FlickyEff_Particle_New(&twp->pos, __this->flickydata->color, twp->wtimer & 8);
				if (__this->id < 0xf)
				{
					FUN_004ff320(__this->id);
				}
				twp->wtimer = twp->wtimer | 0x8000;
			}
			else
			{
				if ((twp->cwp->flag & 4) != 0)
				{
					BaloonScale_force(&__this->bscl, 1);
				}
				else
				{
					BaloonScale_force(&__this->bscl, 6);
				}
			}
		}
	}
}

// FUNCTION: SADX 0x00618630
void FUN_00618630(struct Flicky *param_1, struct taskwk *param_2)
{
	if ((param_2->wtimer & 0x4000) == 0)
	{
		if (param_2->timer.w[0] == 0xb4)
		{
			param_2->wtimer &= 0xffffffbf;
			param_2->wtimer |= 0x80;
			FUN_0061ea50((struct NJS_POINT3 *)((char *)param_2 + 0x20), param_1->flickydata->color);
		}
		if (param_2->timer.w[0] == 0xb5)
		{
			param_2->wtimer &= 0xffffff7f;
		}
	}
	if ((param_2->wtimer & 0x40) != 0)
	{
		Flicky_transformBaloon(param_1, param_2);
	}
}

// PLACEHOLDER: UNKNOWN_FLICKY_STEP_MACRO: likely a macro, since the code is a do-while (0) block of five such blocks, one for each step of the movement.
#define UNKNOWN_FLICKY_STEP_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		UNKNOWN_VECTOR_ADD_MACRO(param_2, (param_1)->transvelocity); \
		UNKNOWN_VECTOR_ADD_MACRO((param_1)->transvelocity, (param_1)->transaccel); \
		UNKNOWN_VECTOR_MULTIPLE_MACRO(param_3, (param_1)->transvelocity, 0.33587f); \
		UNKNOWN_VECTOR_SUB_MACRO((param_1)->transvelocity, param_3); \
		UNKNOWN_VECTOR_SET_MACRO((param_1)->transaccel, 0.0f, 0.0f, 0.0f); \
	} while (0)

// FUNCTION: SADX 0x006186d0
void Flicky_move(struct Flicky *__this, struct taskwk *twp)
{
	int local_20;
	struct NJS_POINT3 local_1c;
	long local_cg;
	float local_8g;

	Flicky_detectAim(__this, twp);
	local_8g = __this->transvelocity.x * __this->transvelocity.x + __this->transvelocity.z * __this->transvelocity.z;
	if (local_8g > 0.0004f)
	{
		local_cg = (long)(atan2((double)__this->transvelocity.x, (double)__this->transvelocity.z) * 65536.0 / 6.283184);
		if ((local_cg - twp->ang.y & 0x8000 & 0xffff) != 0)
		{
			local_20 = local_cg - twp->ang.y | 0xffff0000;
		}
		else
		{
			local_20 = local_cg - twp->ang.y & 0xffff;
		}
		twp->ang.y = (local_20 >> 2) + twp->ang.y;
	}
	__this->movefunc(__this, twp);
	Flicky_checkColli(__this, twp);
	if ((twp->wtimer & 0x200) != 0)
	{
		__this->transaccel.x = 0.0f;
		__this->transaccel.z = 0.0f;
		__this->transvelocity.x = 0.0f;
		__this->transvelocity.z = 0.0f;
	}
	twp->wtimer = twp->wtimer & ~0x200;
	UNKNOWN_VECTOR_COPY_MACRO(__this->oldtrans, twp->pos);
	UNKNOWN_FLICKY_STEP_MACRO(__this, twp->pos, local_1c);
}

// FUNCTION: SADX 0x00618940
void Flicky_detectAim(struct Flicky *__this, struct taskwk *twp)
{
	NJS_MATRIX local_5c;
	long local_18;
	struct NJS_POINT3 local_14;

	if ((twp->wtimer & 0x1000) != 0 && (twp->wtimer & 0x40) != 0)
	{
		return;
	}
	if (playertwp[0] == 0)
	{
		return;
	}
	switch (twp->mode)
	{
	case 0:
		UNKNOWN_VECTOR_COPY_MACRO(__this->aim, playertwp[0]->pos);
		return;
	case 1:
		if ((twp->wtimer & 0x400) == 0)
		{
			if (__this->movefunc == (void (*)( Flicky *, taskwk *))Flicky_moveStalk)
			{
				UNKNOWN_VECTOR_COPY_MACRO(__this->aim, twp->pos);
			}
			else
			{
				UNKNOWN_VECTOR_COPY_MACRO(__this->aim, playertwp[0]->pos);
			}
			__this->targetradius = 10.0f;
			twp->wtimer = twp->wtimer | 0x400;
		}
		if ((twp->wtimer & 0x800) != 0)
		{
			if (__this->transvelocity.x > 0.0f)
			{
				__this->aim.x = (float)(rand() / 32768.0) * 3.0f + -4.0f + __this->aim.x;
			}
			else
			{
				__this->aim.x = (float)(rand() / 32768.0) * 3.0f + 1.0f + __this->aim.x;
			}
			if (__this->transvelocity.z > 0.0f)
			{
				__this->aim.z = (float)(rand() / 32768.0) * 3.0f + -4.0f + __this->aim.z;
			}
			else
			{
				__this->aim.z = (float)(rand() / 32768.0) * 3.0f + 1.0f + __this->aim.z;
			}
			twp->wtimer = twp->wtimer & ~0x800;
		}
		return;
	case 2:
	case 3:
	case 4:
		switch (twp->mode)
		{
		case 2:
			local_18 = 0;
			break;
		case 3:
			local_18 = 0x4000;
			break;
		default:
			local_18 = 0xc000;
		}
		if ((twp->wtimer & 0x800) != 0)
		{
			twp->mode = (char)((float)(rand() / 32768.0) * 3.0f + 0.0f);
			twp->mode = twp->mode + 2;
			twp->wtimer = twp->wtimer & ~0x800;
		}
		UNKNOWN_VECTOR_DIFF_MACRO(local_14, twp->pos, playertwp[0]->pos);
		if (local_14.x * local_14.x + local_14.y * local_14.y + local_14.z * local_14.z > 25.0f)
		{
			UNKNOWN_VECTOR_UNIT_MACRO(local_14);
			UNKNOWN_VECTOR_TURN_MACRO(&local_5c, local_14, local_18);
			UNKNOWN_VECTOR_SCALE_MACRO(local_14, 8.0f);
		}
		else
		{
			UNKNOWN_VECTOR_POLAR_MACRO(local_14, 0, local_18, 8.0f);
		}
		UNKNOWN_VECTOR_SUM_MACRO(__this->aim, local_14, twp->pos);
	}
}

// FUNCTION: SADX 0x00618db0
void Flicky_moveStalk(struct Flicky *__this, struct taskwk *twp)
{
	struct NJS_POINT3 local_18;
	long local_8g;

	if ((twp->wtimer & 0x40) != 0)
	{
		Flicky_moveFly(__this, twp);
		return;
	}
	else if ((twp->wtimer & 0x80) != 0)
	{
		__this->targetradius = 0.0f;
	}
	UNKNOWN_VECTOR_DIFF_MACRO(local_18, __this->aim, twp->pos);
	local_18.x = njCos(__this->targetangle) * __this->targetradius + local_18.x;
	local_18.z = njSin(__this->targetangle) * __this->targetradius + local_18.z;
	__this->targetangle = (int)(((__this->rand & 5) + __this->flickydata->baseangle) * 65536.0 / 360.0) + __this->targetangle;
	if (local_18.x * local_18.x + local_18.y * local_18.y + local_18.z * local_18.z > 25.0f)
	{
		local_8g = (long)((int)(atan2((double)local_18.z, (double)local_18.x) * 65536.0 / 6.283184) + njSin(__this->targetangle) * 8192.0f);
		__this->transvelocity.x = njCos(local_8g) * 0.25f;
		__this->transvelocity.z = njSin(local_8g) * 0.25f;
	}
	UNKNOWN_FLICKY_GRAVITY_MACRO(__this);
}

// FUNCTION: SADX 0x00618f70
void Flicky_moveHop(struct Flicky *__this, struct taskwk *twp)
{
	struct NJS_POINT3 local_14;

	if (Flicky_moveCmnOnTheFloor(__this, twp, &local_14) != 0)
	{
		return;
	}
	UNKNOWN_FLOAT_PULL_MACRO(__this->transaccel.x, local_14.x, twp->pos.x, 0.01f);
	UNKNOWN_FLOAT_PULL_MACRO(__this->transaccel.z, local_14.z, twp->pos.z, 0.01f);
	UNKNOWN_FLICKY_GRAVITY_MACRO(__this);
}

// FUNCTION: SADX 0x00619020
int Flicky_moveCmnOnTheFloor(struct Flicky *__this, struct taskwk *twp, struct NJS_POINT3 *target)
{
	int local_8;

	if ((twp->wtimer & 0x40) != 0)
	{
		Flicky_moveFly(__this, twp);
		return 1;
	}
	local_8 = (long)(((__this->rand & 3) + __this->flickydata->baseangle) * 65536.0 / 360.0);
	if ((__this->rand & 4) != 0)
	{
		local_8 = -local_8;
	}
	if ((twp->wtimer & 0x20) != 0)
	{
		local_8 = -local_8;
	}
	__this->targetangle += local_8;
	UNKNOWN_VECTOR_COPY_MACRO(*target, __this->aim);
	__this->targetradius = njCos(__this->targetangle >> 2) * 5.0f + 18.0f;
	target->x = njCos(__this->targetangle) * __this->targetradius + target->x;
	target->z = njSin(__this->targetangle) * __this->targetradius + target->z;
	return 0;
}

// FUNCTION: SADX 0x00619150
void Flicky_moveStep(struct Flicky *__this, struct taskwk *twp)
{
	float local_cg;
	float local_8g;

	Flicky_moveHop(__this, twp);
	switch (__this->id)
	{
	case 6:
		local_cg = 13.0f;
		local_8g = 15.0f;
		break;
	default:
		local_cg = 13.0f;
		local_8g = 15.0f;
	}
	if ((twp->wtimer & 8) != 0)
	{
		twp->wtimer &= ~4;
		if (__this->frame <= local_8g && __this->frame > local_cg)
		{
			twp->wtimer |= 0x200;
			return;
		}
		if (__this->transvelocity.x * __this->transvelocity.x + __this->transvelocity.z * __this->transvelocity.z >= 0.80999994f)
		{
			UNKNOWN_VECTOR_UNIT_MACRO(__this->transvelocity);
			UNKNOWN_VECTOR_SCALE_MACRO(__this->transvelocity, 0.9f);
			FUN_0061a7b0(__this, twp);
		}
		twp->wtimer |= 4;
	}
}

// FUNCTION: SADX 0x006192a0
void Flicky_moveJump(struct Flicky *__this, struct taskwk *twp)
{
	long local_28;
	struct NJS_POINT3 target;
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	if (Flicky_moveCmnOnTheFloor(__this, twp, &target) != 0)
	{
		return;
	}
	UNKNOWN_FLICKY_GRAVITY_MACRO(__this);
	switch (__this->id)
	{
	case 7:
		local_14 = 2.25f;
		local_10 = 2.8f;
		local_ci = 2.0f;
		local_8g = 4.0f;
		break;
	case 8:
		local_14 = 3.6f;
		local_10 = 3.6f;
		local_ci = 3.0f;
		local_8g = 4.0f;
	}
	if ((twp->wtimer & 8) != 0)
	{
		twp->wtimer &= ~4;
		twp->wtimer |= 0x200;
		if (__this->frame <= local_8g && __this->frame > local_ci)
		{
			twp->wtimer &= ~0x200;
			twp->wtimer |= 4;
			twp->pos.y += 0.01f;
			__this->transvelocity.y = 0.0f;
			UNKNOWN_VECTOR_SUB_MACRO(target, twp->pos);
			local_28 = (long)(atan2((double)target.z, (double)target.x) * 65536.0 / 6.283184);
			target.x = njCos(local_28) * local_10;
			target.z = njSin(local_28) * local_10;
			target.y = local_14;
			UNKNOWN_VECTOR_ADD_MACRO(__this->transaccel, target);
			if (__this->transvelocity.x * __this->transvelocity.x + __this->transvelocity.z * __this->transvelocity.z >= 0.80999994f)
			{
				UNKNOWN_VECTOR_UNIT_MACRO(__this->transvelocity);
				UNKNOWN_VECTOR_SCALE_MACRO(__this->transvelocity, 0.9f);
				FUN_0061a7b0(__this, twp);
			}
		}
	}
}

// FUNCTION: SADX 0x00619530
void Flicky_moveFly(struct Flicky *__this, struct taskwk *twp)
{
	long local_18;
	struct NJS_POINT3 local_14;

	if ((twp->wtimer & 0x40) != 0)
	{
		local_18 = (long)(((__this->rand & 3) + 1) * 65536.0 / 360.0);
	}
	else
	{
		local_18 = (long)(((__this->rand & 3) + __this->flickydata->baseangle) * 65536.0 / 360.0);
	}
	if ((__this->rand & 8) != 0)
	{
		local_18 = -local_18;
	}
	if ((twp->wtimer & 0x20) != 0)
	{
		local_18 = -local_18;
	}
	__this->targetangle += local_18;
	UNKNOWN_VECTOR_COPY_MACRO(local_14, __this->aim);
	__this->targetradius = njCos(__this->targetangle >> 2) * 5.0f + 22.0f;
	local_14.x = njCos(__this->targetangle) * __this->targetradius + local_14.x;
	local_14.z = njSin(__this->targetangle) * __this->targetradius + local_14.z;
	local_14.y = njSin(__this->targetangle << 1) * 4.0f + 8.0f + local_14.y;
	if ((twp->wtimer & 0x40) == 0 && (twp->wtimer & 0x100) != 0)
	{
		__this->aim.y += 0.08f;
	}
	if (__this->id == 4 && (twp->wtimer & 0x40) == 0)
	{
		UNKNOWN_VECTOR_PULL_MACRO(__this->transaccel, local_14, twp->pos, 0.049999997f);
		return;
	}
	UNKNOWN_VECTOR_PULL_MACRO(__this->transaccel, local_14, twp->pos, 0.01f);
}

// FUNCTION: SADX 0x006197f0
void Flicky_checkColli(struct Flicky *__this, struct taskwk *twp)
{
	float local_138t;
	float local_134w;
	float local_130gm;
	float local_12ci;
	float local_128gt;
	float local_124hl;
	float local_120r;
	float local_11cn;
	struct NJS_POINT3 local_118g;
	struct xyyzzxsdwstr xyzstr;
	float local_34m;
	int local_30g;
	float local_2c;
	float local_28g;
	int local_24g;
	int local_20r;
	struct _OBJ_LANDCOLL *local_1cm;
	int local_18;
	float local_14;
	int local_10;
	float local_ci;
	float local_8g;

	local_1cm = LandCollList;
	local_30g = 0;
	local_10 = 0;
	local_24g = 0;
	local_20r = 0;
	local_ci = -10000.0f;
	local_8g = 1.0f;
	local_20r = twp->wtimer & 8;
	twp->wtimer &= ~8;
	twp->wtimer &= ~0x10;
	UNKNOWN_VECTOR_COPY_MACRO(xyzstr.pos, twp->pos);
	ListGroundForCollision(twp->pos.x, twp->pos.y, twp->pos.z, 10.0f);
	if ((twp->wtimer & 0x40) != 0)
	{
		local_2c = twp->pos.x - __this->bscl.x * 8.0;
		local_34m = twp->pos.x + __this->bscl.x * 8.0;
		local_14 = twp->pos.z - __this->bscl.z * 8.0;
		local_28g = twp->pos.z + __this->bscl.z * 8.0;
	}
	else
	{
		local_2c = twp->pos.x - 2.0f;
		local_34m = twp->pos.x + 2.0f;
		local_14 = twp->pos.z - 2.0f;
		local_28g = twp->pos.z + 2.0f;
	}
	for (local_18 = 0; local_18 < numLandCollList; local_18++)
	{
		if (CL_ColPolCheckXyYzZxShadow(&xyzstr, local_1cm[local_18].pObject, local_1cm[local_18].slAttribute) != 0)
		{
			UNKNOWN_VECTOR_SET_MACRO(local_118g, 0.0f, 0.0f, 0.0f);
			if ((local_1cm[local_18].slAttribute & 2) != 0)
			{
				continue;
			}
			local_120r = xyzstr.hit[0].normal.y;
			local_11cn = xyzstr.hit[0].normal.x;
			if (xyzstr.hit[0].findflag != 0 && njCos(0x11c7) > local_120r && ((local_11cn >= 0.0f && local_2c + __this->transvelocity.x < xyzstr.hit[0].onpos) || (local_11cn < 0.0f && local_34m + __this->transvelocity.x > xyzstr.hit[0].onpos)))
			{
				if (__this->transvelocity.x < 0.0f)
				{
					__this->transvelocity.x = -__this->transvelocity.x * 0.1f;
				}
				UNKNOWN_VECTOR_ADD_MACRO(local_118g, xyzstr.hit[0].normal);
				local_30g = 1;
				__this->wallcnt++;
			}
			local_128gt = xyzstr.hit[1].normal.y;
			local_124hl = xyzstr.hit[1].normal.x;
			if (xyzstr.hit[1].findflag != 0 && njCos(0x11c7) > local_128gt && ((local_124hl <= 0.0f && local_34m + __this->transvelocity.x > xyzstr.hit[1].onpos) || (local_124hl > 0.0f && local_2c + __this->transvelocity.x < xyzstr.hit[1].onpos)))
			{
				if (__this->transvelocity.x > 0.0f)
				{
					__this->transvelocity.x = -__this->transvelocity.x * 0.1f;
				}
				UNKNOWN_VECTOR_ADD_MACRO(local_118g, xyzstr.hit[1].normal);
				local_30g = 1;
				__this->wallcnt++;
			}
			if (xyzstr.hit[2].findflag != 0 && xyzstr.hit[2].normal.y > 0.0f)
			{
				if (local_ci < xyzstr.hit[2].onpos)
				{
					local_ci = xyzstr.hit[2].onpos;
					local_8g = xyzstr.hit[2].normal.y;
				}
				twp->scl.z = xyzstr.hit[2].onpos;
				__this->shadowangx = xyzstr.hit[2].angx;
				__this->shadowangz = xyzstr.hit[2].angz;
				twp->wtimer |= 0x10;
				if (twp->pos.y - 2.0f + __this->transvelocity.y < xyzstr.hit[2].onpos)
				{
					__this->transvelocity.y = 0.0f;
					twp->pos.y = xyzstr.hit[2].onpos + 2.0f;
					twp->wtimer |= 8;
					local_24g = 1;
				}
			}
			else if (xyzstr.hit[3].findflag != 0 && xyzstr.hit[3].normal.y > 0.0f && twp->pos.y + 2.0f > xyzstr.hit[3].onpos)
			{
				twp->scl.z = xyzstr.hit[3].onpos;
				local_ci = xyzstr.hit[3].onpos;
				local_8g = xyzstr.hit[3].normal.y;
				__this->shadowangx = xyzstr.hit[3].angx;
				__this->shadowangz = xyzstr.hit[3].angz;
				twp->wtimer |= 0x10;
				twp->wtimer |= 8;
				__this->transvelocity.y = 0.0f;
				twp->pos.y = xyzstr.hit[3].onpos + 2.0f;
				local_24g = 1;
			}
			local_130gm = xyzstr.hit[4].normal.y;
			local_12ci = xyzstr.hit[4].normal.z;
			if (xyzstr.hit[4].findflag != 0 && njCos(0x11c7) > local_130gm && ((local_12ci >= 0.0f && local_14 + __this->transvelocity.z < xyzstr.hit[4].onpos) || (local_12ci < 0.0f && local_28g + __this->transvelocity.z > xyzstr.hit[4].onpos)))
			{
				if (__this->transvelocity.z < 0.0f)
				{
					__this->transvelocity.z = -__this->transvelocity.z * 0.5f;
				}
				UNKNOWN_VECTOR_ADD_MACRO(local_118g, xyzstr.hit[4].normal);
				local_10 = 1;
				__this->wallcnt++;
			}
			local_138t = xyzstr.hit[5].normal.y;
			local_134w = xyzstr.hit[5].normal.z;
			if (xyzstr.hit[5].findflag != 0 && njCos(0x11c7) > local_138t && ((local_134w <= 0.0f && local_28g + __this->transvelocity.z > xyzstr.hit[5].onpos) || (local_134w > 0.0f && local_14 + __this->transvelocity.z < xyzstr.hit[5].onpos)))
			{
				if (__this->transvelocity.z > 0.0f)
				{
					__this->transvelocity.z = -__this->transvelocity.z * 0.5f;
				}
				UNKNOWN_VECTOR_ADD_MACRO(local_118g, xyzstr.hit[5].normal);
				local_10 = 1;
				__this->wallcnt++;
			}
			if ((twp->wtimer & 0x40) != 0)
			{
				BaloonScale_force(&__this->bscl, local_30g & 1 | (local_24g & 1) << 1 | (local_24g & 1) << 2);
			}
			UNKNOWN_VECTOR_ADD_MACRO(__this->transaccel, local_118g);
			if (__this->wallcnt > (float)(rand() / 32768.0) * 5.0f + 0.0f)
			{
				__this->wallcnt = 0;
				if ((twp->wtimer & 0x20) != 0)
				{
					twp->wtimer &= ~0x20;
				}
				else
				{
					twp->wtimer |= 0x20;
				}
			}
		}
	}
	if (__this->movefunc != (void (*)( Flicky *, taskwk *))Flicky_moveFly && (twp->wtimer & 0x40) == 0 && (local_20r != 0 || (twp->wtimer & 4) != 0) && ((local_ci > -10000.0f && __this->oldtrans.y - local_ci > 15.0f) || local_ci == -10000.0f || njCos(0x238e) > local_8g))
	{
		__this->wallcnt++;
		twp->pos.x = __this->oldtrans.x;
		twp->pos.z = __this->oldtrans.z;
		twp->wtimer |= 0x200;
		twp->wtimer |= 0x800;
	}
}

// FUNCTION: SADX 0x0061a180
void Flicky_exe_chao(struct Flicky *__this, struct taskwk *twp, struct task *tp)
{
	twp->timer.w[0]++;
	if (twp->timer.w[0] > 0x3fff)
	{
		twp->timer.w[0] = 0x3fff;
	}
	if (twp->counter.l != 0)
	{
		__this->frame += __this->flickydata->framespeed;
		if ((unsigned int)*(int *)((char *)*(int *)((char *)twp->counter.l + 4) + 4) < __this->frame)
		{
			__this->frame -= (unsigned int)*(int *)((char *)*(int *)((char *)twp->counter.l + 4) + 4);
		}
	}
	switch (twp->mode)
	{
	case 0:
		FUN_0061a280(__this, twp, (int)tp);
		break;
	case 1:
		FUN_0061a3c0(__this, twp, (int)tp);
		break;
	case 2:
		FUN_0061a500(__this, twp, tp);
	}
}

// FUNCTION: SADX 0x0061a280
void FUN_0061a280(struct Flicky *param_1, struct taskwk *param_2, int param_3)
{
	struct motionwk *local_8g;
	float local_cg;

	local_8g = *(struct motionwk **)(param_3 + 0x24);
	local_8g->spd.y -= 0.05000000074505806;
	param_2->pos.x += local_8g->spd.x;
	param_2->pos.y += local_8g->spd.y;
	param_2->pos.z += local_8g->spd.z;
	param_2->ang.x = 0;
	param_2->ang.z = 0;
	local_cg = Shadow(param_2, 0.3499999940395355);
	param_2->pos.y -= 1.0;
	if ((param_2->pos.y - 2.0) < local_cg)
	{
		param_2->pos.y = local_cg + 2.0;
		if (local_8g->spd.y < 0.0)
		{
			local_8g->spd.y *= -0.6000000238418579;
		}
		local_8g->spd.x *= 0.699999988079071;
		local_8g->spd.z *= 0.699999988079071;
	}
	if ((param_2->flag & 0x1000) != 0)
	{
		param_2->mode = 2;
		param_2->wtimer = 0;
	}
	else
	{
		EntryColliList(param_2);
	}
}

// FUNCTION: SADX 0x0061a3c0
void FUN_0061a3c0(struct Flicky *param_1, struct taskwk *param_2, int param_3)
{
	struct taskwk *local_8g;
	float local_cg;

	local_8g = (struct taskwk *)*(int *)((char *)param_3 + 0x24);
	local_8g->counter.f -= 0.05f;
	param_2->pos.x += *(float *)((char *)local_8g + 4);
	param_2->pos.y += local_8g->counter.f;
	param_2->pos.z += local_8g->timer.f;
	param_2->ang.x = 0;
	param_2->ang.z = 0;
	local_cg = Shadow(param_2, 0.35f);
	if (param_2->pos.y - 2.0f < local_cg)
	{
		param_2->pos.y = local_cg + 2.0f;
		if (local_8g->counter.f < 0.0f)
		{
			local_8g->counter.f *= -0.6f;
		}
		*(float *)((char *)local_8g + 4) *= 0.7f;
		local_8g->timer.f *= 0.7f;
	}
	if (param_2->wtimer++ > 0xc8)
	{
		param_2->mode = 0;
		param_2->wtimer = 0;
	}
	EntryColliList(param_2);
}

// FUNCTION: SADX 0x0061a500
void FUN_0061a500(struct Flicky *param_1, struct taskwk *param_2, struct task *param_3)
{
	if (playertwp[0] == 0)
	{
		return;
	}
	if (param_2->wtimer++ < 0x1e)
	{
		param_2->ang.y = AdjustAngle(param_2->ang.y, -playertwp[0]->ang.y + 0x4000, 0x800);
	}
	else
	{
		param_2->ang.y = -playertwp[0]->ang.y + 0x4000;
	}
	if ((param_2->flag & 0x1000) == 0)
	{
		param_2->mode = 1;
		param_2->wtimer = 0;
	}
}

// FUNCTION: SADX 0x0061a590
void Flicky_dsp(struct Flicky *__this, struct taskwk *twp)
{
	long local_8;

	local_8 = twp->ang.y + __this->flickydata->rotate;
	if (dsCheckViewV(&twp->pos, 20.0f) == 0)
	{
		return;
	}
	FUN_0061a600(__this, twp, local_8);
	FUN_0061a6d0(__this, twp, local_8);
}

// FUNCTION: SADX 0x0061a600
void FUN_0061a600(struct Flicky *param_1, struct taskwk *param_2, long param_3)
{
	float local_8;

	if (param_2->counter.l == 0)
	{
		return;
	}
	___njSetTexture(param_1->flickydata->texlist);
	njPushMatrix(0);
	local_8 = param_1->flickydata->scale;
	FUN_0067d830(0, param_2->pos.x, param_2->pos.y - 2.0f, param_2->pos.z);
	if (param_3 != 0)
	{
		njRotateY(0, (unsigned short)param_3);
	}
	FUN_0067d2d0(0, local_8, local_8, local_8);
	FUN_004a88c0((struct NJS_ACTION *)param_2->counter.l, (param_1->frame));
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0061a6d0
void FUN_0061a6d0(struct Flicky *param_1, struct taskwk *param_2, long param_3)
{
	if (loop_count != 0)
	{
		return;
	}
	if ((param_2->wtimer & 0x40) != 0)
	{
		___njSetTexture(&texlist_al_barria);
		njPushMatrix(0);
		FUN_0067d830(0, param_2->pos.x, (float)(param_2->pos.y + 1.2000000476837158), param_2->pos.z);
		FUN_0067d2d0(0, param_1->bscl.x, param_1->bscl.y, param_1->bscl.z);
		njRotateXYZ(0, param_1->targetangle, param_1->targetangle + param_3, param_3);
		late_DrawObject(&object_al_barria_barria[0], 4);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x0061a7b0
void FUN_0061a7b0(struct Flicky *param_1, struct taskwk *param_2)
{
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_14.x = param_2->pos.x;
	local_14.y = param_2->pos.y - 0.2f;
	local_14.z = param_2->pos.z;
	local_20.x = -param_1->transvelocity.z * 0.8f;
	local_20.z = -param_1->transvelocity.x * 0.8f;
	local_20.y = 0.0001f;
}

// FUNCTION: SADX 0x0061a820
void Flicky_transformBaloon(struct Flicky *__this, struct taskwk *twp)
{
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_20.x = (__this->bscl.y + __this->bscl.z) * 0.5f;
	local_20.y = (__this->bscl.z + __this->bscl.x) * 0.5f;
	local_20.z = (__this->bscl.x + __this->bscl.y) * 0.5f;
	UNKNOWN_VECTOR_DIFF_MACRO(local_14, local_20, __this->bscl);
	UNKNOWN_VECTOR_SCALE_MACRO(local_14, 0.049999997f);
	UNKNOWN_VECTOR_ADD_MACRO(__this->bsclv, local_14);
	UNKNOWN_VECTOR_SET_MACRO(local_14, __this->bsclv.x * 0.167935f, __this->bsclv.y * 0.167935f, __this->bsclv.z * 0.167935f);
	UNKNOWN_VECTOR_SUB_MACRO(__this->bsclv, local_14);
	UNKNOWN_VECTOR_ADD_MACRO(__this->bscl, __this->bsclv);
	if (__this->bscl.x > 1.5f)
	{
		__this->bscl.x = 1.5f;
	}
	if (__this->bscl.y > 1.5f)
	{
		__this->bscl.y = 1.5f;
	}
	if (__this->bscl.z > 1.5f)
	{
		__this->bscl.z = 1.5f;
	}
	if (__this->bscl.x < 0.5f)
	{
		__this->bscl.x = 0.5f;
	}
	if (__this->bscl.y < 0.5f)
	{
		__this->bscl.y = 0.5f;
	}
	if (__this->bscl.z < 0.5f)
	{
		__this->bscl.z = 0.5f;
	}
}

// FUNCTION: SADX 0x0061aa60
void BaloonScale_force(struct NJS_POINT3 *__this, int flag)
{
	if ((flag & 1) != 0 && (flag & 4) != 0)
	{
		__this->x -= 0.15;
		__this->y += 0.3;
		__this->z -= 0.15;
	}
	else if ((flag & 1) != 0)
	{
		__this->x -= 0.3;
		__this->y += 0.15;
		__this->z += 0.15;
	}
	else if ((flag & 4) != 0)
	{
		__this->x += 0.15;
		__this->y += 0.15;
		__this->z -= 0.3;
	}
	if ((flag & 2) != 0)
	{
		__this->x += 0.15;
		__this->y -= 0.3;
		__this->z += 0.15;
	}
}
