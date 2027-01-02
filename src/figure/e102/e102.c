#include "decls.h"
void SE_RDASH_OFF(struct taskwk *twp, struct E102WK *ewk);
extern signed char timeover_flag;
extern struct E102WK *e102_work_ptr;
extern struct obj **___E102_OBJECTS;
struct taskwk;
struct E102WK;
int dsPlay_oneshot(int tone, int id, int pri, int volofs);
extern signed char e102_se_flag;
extern signed char e102_laser_enable_table[61];

// FUNCTION: SADX 0x005125a0
void FUN_005125a0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	param_1->mode = 1;
	param_3->waittimer = 0;
	E102ChangeWaitingMotion(param_1, param_2, param_3);
}

// STUB: SADX 0x005126e0
void E102Destruct(struct task *tp)
{
}

// STUB: SADX 0x00513840
int FUN_00513840(char *param_1, int param_2, int param_3)
{
	return (int)0;
}

// FUNCTION: SADX 0x00513900
long E102CheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8g;
	struct E102WK *local_cj;

	local_cj = (struct E102WK *)pwp->free.ptr[0];
	if (PCheckJump(twp, pwp))
	{
		if (twp->flag & 0x800)
		{
			local_8g = PCheckHoldObject(twp);
			if (local_8g & 0x200)
			{
				if (twp->mode == 0x22)
				{
					twp->mode = 0x24;
				}
				else
				{
					twp->mode = 0x17;
					pwp->mj.reqaction = 0x29;
					SE_RDASH_OFF(twp, local_cj);
				}
				pwp->spd.y = pwp->p.jmp_y_spd;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				if (e102_se_flag)
				{
					dsPlay_oneshot(0x33c, 0, 0, 0);
				}
				return 1;
			}
			else
			{
				E102ThrowTheObjectOut(twp, mwp, pwp);
			}
		}
		if (twp->mode == 0x21)
		{
			twp->mode = 0x23;
		}
		else
		{
			twp->mode = 4;
			pwp->mj.reqaction = 6;
		}
		pwp->spd.y = pwp->p.jmp_y_spd;
		if (pwp->ttp)
		{
			struct forcewk *local_10 = pwp->ttp->fwp;
			if (local_10)
			{
				SetAccelerationP(twp->counter.b[0], local_10->pos_spd.x, local_10->pos_spd.y, local_10->pos_spd.z);
			}
		}
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		SE_RDASH_OFF(twp, local_cj);
		if (e102_se_flag)
		{
			dsPlay_oneshot(0x33c, 0, 0, 0);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00513ad0
int FUN_00513ad0(struct taskwk *param_1, int param_2, struct motionwk2 *param_3)
{
	if (perG[param_1->counter.b[0]].press & jump_button)
	{
		*(float *)((char *)param_3 + 0x40) = 0.0f;
		param_3->frict = 0.0f;
		param_3->accel = 0.0f;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005146a0
long E102CheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((twp->flag & 3) == 0)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0x200) != 0)
			{
				twp->mode = 0x16;
				pwp->mj.reqaction = 0x21;
				return 1;
			}
			E102ThrowTheObjectOut(twp, mwp, pwp);
		}
		twp->mode = 7;
		pwp->mj.reqaction = 8;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00514730
long E102CheckStop(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((unsigned short)pwp->mj.reqaction == 9)
	{
		return 0;
	}
	if (PCheckPower(twp, 0, 0) == 0 && pwp->spd.x == 0.0f)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0xc00) != 0)
			{
				twp->mode = 0x12;
				pwp->mj.reqaction = 0x1e;
			}
			else
			{
				twp->mode = 0x11;
				pwp->mj.reqaction = 0x19;
			}
		}
		else
		{
			FUN_005125a0(twp, mwp, pwp);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005147e0
long FUN_005147e0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	long local_8;

	PAdjustHoldingPosition(param_1, param_2, param_3);
	if (param_3->mj.nframe >= 6.0f)
	{
		local_8 = PCheckHoldObject(param_1);
		if (local_8)
		{
			switch (PCheckColliAngle(param_1, param_2))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					param_1->mode = 0x38;
					return 1;
				}
				break;
			}
			FUN_005125a0(param_1, param_2, param_3);
		}
	}
	return 0;
}

// FUNCTION: SADX 0x005149c0
long E102CheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8;

	PAdjustHoldingPosition(twp, mwp, pwp);
	if (pwp->mj.nframe >= 12.0f)
	{
		local_8 = PCheckHoldObject(twp);
		if (local_8)
		{
			switch (PCheckColliAngle(twp, mwp))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					twp->mode = 0x11;
					if (e102_se_flag != 0)
					{
						dsPlay_oneshot(0x513, 0, 0, 0);
					}
					pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag = pwp->htp->twp->flag | 0x1000;
					twp->flag = twp->flag | 0x800;
					twp->flag = twp->flag & ~0x8;
					return 1;
				}
				break;
			}
			FUN_005125a0(twp, mwp, pwp);
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00515140
void E102ThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 u;
	if ((twp->flag & 0x800) != 0)
	{
		pwp->htp->twp->flag &= ~0x1000;
		twp->flag &= ~0x800;
		if ((PCheckHoldObject(twp) & 0x200) != 0)
		{
			u.x = 1.0f;
			u.y = 1.0f;
			u.z = 0.0f;
			njPushMatrix(&_nj_unit_matrix_);
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)twp->ang.x);
			}
			if (-twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)(-twp->ang.y));
			}
			njCalcVector(0, &u, (NJS_VECTOR *)((char *)pwp->htp->mwp + 4));
			njPopMatrix(1);
		}
		pwp->htp = 0;
	}
}

// STUB: SADX 0x00515550
long E102CalcHover(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x00515980
void E102ChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x00515a50
int chkE102EnableLaser(struct taskwk *twp)
{
	return e102_laser_enable_table[twp->mode];
}

// FUNCTION: SADX 0x00515a70
void FUN_00515a70(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	PGetAcceleration(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x00515a90
void FUN_00515a90(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	PGetAccelerationAir(param_1, param_2, param_3);
}

// STUB: SADX 0x00515ab0
void PGetAccelerationE102_C(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x00515c30
void FUN_00515c30(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	int local_8;
	local_8 = param_3->free.sl[0];
	PGetBreak(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x00515c60
void FUN_00515c60(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	int local_8;
	local_8 = param_3->free.sl[0];
	PGetRotation(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x00515c90
void E102MotionCallback(struct obj *obj)
{
	if (obj == *(struct obj **)((char *)___E102_OBJECTS + 0x30))
	{
		if (e102_work_ptr->head_ang != 0)
		{
			njRotateY(0, *(unsigned short *)((char *)e102_work_ptr + 0x8c));
		}
	}
	else if (obj == *(struct obj **)((char *)___E102_OBJECTS + 0x70))
	{
		FUN_0067d830(0, 0.0f, e102_work_ptr->shot_shock * 2.0f, 0.0f);
	}
}

// FUNCTION: SADX 0x00516000
int ChkTimeOverDead(struct taskwk *twp, struct playerwk *pwp)
{
	struct taskwk *local_8;

	local_8 = (struct taskwk *)pwp->free.ptr[0];
	if ((char)e102_timeover_check_flag == 0)
	{
		return 0;
	}
	if (twp->mode == 0x31 || twp->mode == 0x33)
	{
		return 0;
	}
	if ((char)timeover_flag == 0)
	{
		return 0;
	}
	if (*(char *)((char *)local_8 + 5) > 0)
	{
		return 0;
	}
	if ((short)local_8->counter.w[0] < 0x3c)
	{
		return 0;
	}
	if (EV_CheckCansel() == 1)
	{
		return 0;
	}
	if (twp->id == 3)
	{
		return 0;
	}
	switch (twp->mode)
	{
		case 0x1f:
			pwp->mj.reqaction = 0x46;
			break;
		case 0x21:
			pwp->mj.reqaction = 0x47;
			break;
		default:
			pwp->mj.reqaction = 0x45;
			break;
	}
	twp->mode = 0x31;
	KillHimP(twp->counter.b[0]);
	dsStop_id((int)twp);
	if (e102_se_flag != 0)
	{
		dsPlay_oneshot(0x5a1, 0, 0, 0);
	}
	if (local_8->mode == 3)
	{
		local_8->mode = 4;
	}
	return 1;
	return 0;
}

// STUB: SADX 0x00516140
void FUN_00516140(struct taskwk *param_1, struct E102WK *param_2, struct E102WK *param_3)
{
}

// FUNCTION: SADX 0x005161d0
void SE_RDASH_ON(struct taskwk *twp, struct E102WK *ewk)
{
	if (((*(short *)((char *)ewk + 0x16) & 1) == 0))
	{
		if (e102_se_flag != 0)
		{
			dsPlay_oneshot(0x33f, 0, 0, 0);
		}
		*(short *)((char *)ewk + 0x16) = *(short *)((char *)ewk + 0x16) | 1;
	}
}

// FUNCTION: SADX 0x00516210
void SE_RDASH_OFF(struct taskwk *twp, struct E102WK *ewk)
{
	if ((*(short *)((char *)ewk + 0x16) & 1) != 0)
	{
		dsStop_num(0x33f);
		if (e102_se_flag != 0)
		{
			dsPlay_oneshot(0x33d, 0, 0, 0);
		}
		*(short *)((char *)ewk + 0x16) = *(short *)((char *)ewk + 0x16) & 0xfffffffe;
	}
}

// FUNCTION: SADX 0x00516260
long IsE102Whistling(struct taskwk *twp)
{
	if (twp->mode == 0x3a)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x00516280
long IsE102ShakingTree(struct taskwk *twp)
{
	if (twp->mode == 0x1c)
	{
		return 1;
	}
	return 0;
}
