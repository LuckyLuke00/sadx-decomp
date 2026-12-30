#include "decls.h"
extern struct particle_info DAT_04c38e24;
extern long player_collision_flag;
extern struct CART_PLAYER_PARAMETER CartParameter[1];
extern struct obj object_b_cart_cart_cart[];
extern struct obj object_e_cart_cart_cart[];
extern struct obj object_sarucart_sarucart_sarucart[];
extern struct task *taskOfPlayerOn;
void FUN_008d0810(void);
void FUN_008d0870(void);
extern long bodyListNum[3];
extern long checkGoodLuck;
void GetAngleYZV(const struct NJS_POINT3 *vec, long *ang_y, long *ang_z);
extern float _nj_unit_matrix_[16];
extern struct ENEMY_CART_DATA *cart_data;
extern long ego_flag;
extern short ssStageNumber;
extern short ssActNumber;
void FUN_008cf820(int param_1, int param_2);
void FUN_008cfbb0(int param_1, int param_2);

// GLOBAL: SADX 0x04c38b98
// cart_se_num
struct
{
	long tp_se;
	long ct_se;
} cart_se_num[6] = {
	{0x49, 0x2c0}, {0x4a, 0x2bc}, {0x19, 0x19}, {0x7, 0x2bd}, {0x7, 0x2be}, {0x7, 0x2bf},
};

// GLOBAL: SADX 0x060dfeac
static long player_no;

// FUNCTION: SADX 0x008cb900
void CartGetOffPlayer(struct task *tp)
{
	struct taskwk *local_cg;
	struct CCL_INFO *local_8g;
	local_cg = tp->twp;
	local_8g = local_cg->cwp->info;
	cart_data = (struct ENEMY_CART_DATA *)tp->awp->work.ptr[0];
	local_8g->attr &= 0xffffffef;
	GetOutOfCartP(0, 0.0, 2.0, 2.0);
	cart_data->ignor_collision = 0x1e;
	returnSonicCollision(tp);
	local_cg->mode = 9;
}

// STUB: SADX 0x008cb980
void SetCartVelocity(struct task *tp, struct NJS_POINT3 *spd)
{
}

// FUNCTION: SADX 0x008cbb40
void SetCartBonusAdd(float spd)
{
	cart_data->bonus_add = spd;
}

// FUNCTION: SADX 0x008cbd30
void cartSnatchPlayerInfo(struct task *tp)
{
	if ((playertwp[0]->cwp->flag & 1) != 0)
	{
		player_collision_flag = 1;
	}
	else
	{
		player_collision_flag = 0;
	}
}

// STUB: SADX 0x008cccc0
void *FUN_008cccc0(void)
{
	return (void *)0;
}

// FUNCTION: SADX 0x008ccd10
void searchAnimationMaterial()
{
	if (checkGoodLuck == 0x309)
	{
		return;
	}
	bodyListNum[0] = 0;
	reflexiveModel((struct obj *)&object_sarucart_sarucart_sarucart, 0);
	bodyListNum[1] = 0;
	reflexiveModel((struct obj *)&object_b_cart_cart_cart, 1);
	bodyListNum[2] = 0;
	reflexiveModel((struct obj *)&object_e_cart_cart_cart, 2);
	checkGoodLuck = 0x309;
}

// FUNCTION: SADX 0x008ccd80
void reflexiveModel(struct obj *object, long scan_type)
{
	if (object->model != 0)
	{
		reflexiveMaterial(object->model, scan_type);
	}
	if (object->child != 0)
	{
		reflexiveModel(object->child, scan_type);
	}
	if (object->sibling != 0)
	{
		reflexiveModel(object->sibling, scan_type);
	}
}

// STUB: SADX 0x008ccde0
void reflexiveMaterial(struct NJS_MODEL *model, long scan_type)
{
}

// FUNCTION: SADX 0x008cd6a0
void cartShadowPos(struct task *tp, struct taskwk *twp)
{
	cart_data->shadow_pos = GetShadowPos(twp->pos.x, CartParameter[player_no].hover_point + twp->pos.y, twp->pos.z, (struct Angle3 *)((char *)cart_data + 0x54));
}

// FUNCTION: SADX 0x008cef80
void cartSpdForceOfNature(struct task *tp, struct taskwk *twp)
{
	struct NJS_POINT3 _vec;
	float local_8g;
	cart_data->add_nature.y = -CartParameter[player_no].gravitation;
	local_8g = twp->pos.y - cart_data->shadow_pos;
	if (local_8g <= CartParameter[player_no].hover_point + 3.0f)
	{
		cart_data->flag = cart_data->flag & ~0x10;
	}
	else
	{
		cart_data->flag = cart_data->flag | 0x10;
	}
	if (((cart_data->flag) & 0x10) == 0)
	{
		_vec.x = 0.0f;
		_vec.y = 0.0f;
		_vec.z = 0.0f;
		_vec.y = CartParameter[player_no].slide_spd;
		calcComponentVector((struct Angle3 *)((char *)cart_data + 0x54), &_vec);
		cart_data->add_nature.x = _vec.x;
		cart_data->add_nature.z = _vec.z;
	}
}

// STUB: SADX 0x008cf520
void cartTakeSonic(struct task *tp, struct taskwk *twp)
{
}

// STUB: SADX 0x008cf620
void FUN_008cf620(struct task *param_1, int param_2)
{
}

// FUNCTION: SADX 0x008cf7d0
void FUN_008cf7d0(int param_1, int param_2)
{
	if ((((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x2300)
	{
		FUN_008cf820(param_1, param_2);
	}
	else
	{
		FUN_008cfbb0(param_1, param_2);
	}
}

// STUB: SADX 0x008d0090
void cartSetVector(struct task *tp, struct taskwk *twp)
{
}

// STUB: SADX 0x008d01c0
int FUN_008d01c0(struct task *param_1)
{
	return (int)0;
}

// STUB: SADX 0x008d0250
void FUN_008d0250(int param_1)
{
}

// STUB: SADX 0x008d02a0
void returnSonicCollision(struct task *tp)
{
}

// FUNCTION: SADX 0x008d0460
void calcComponentVector(struct Angle3 *ang, struct NJS_POINT3 *vec)
{
	if (njScalor(vec) == 0.0)
	{
		return;
	}
	njPushMatrix(&_nj_unit_matrix_);
	if (ang->z != 0)
	{
		njRotateZ(0, (unsigned short)ang->z);
	}
	if (ang->x != 0)
	{
		njRotateX(0, (unsigned short)ang->x);
	}
	if (ang->y != 0)
	{
		njRotateY(0, (unsigned short)ang->y);
	}
	njCalcVector(0, vec, vec);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008d0500
void FUN_008d0500(float *param_1, float param_2)
{
	if (*param_1 > 0.0f)
	{
		*param_1 -= param_2;
		if (*param_1 < 0.0f)
		{
			*param_1 = 0.0f;
		}
	}
	else if (*param_1 < 0.0f)
	{
		*param_1 += param_2;
		if (*param_1 > 0.0f)
		{
			*param_1 = 0.0f;
		}
	}
	if ((cart_data->flag & 2) == 0)
	{
		if (param_1[2] > 0.0f)
		{
			param_1[2] -= param_2;
			if (param_1[2] < 0.0f)
			{
				param_1[2] = 0.0f;
			}
		}
		else if (param_1[2] < 0.0f)
		{
			param_1[2] += param_2;
			if (param_1[2] > 0.0f)
			{
				param_1[2] = 0.0f;
			}
		}
	}
}

// STUB: SADX 0x008d0600
void rotateFan(struct obj *obj)
{
}

// STUB: SADX 0x008d0700
void resetHoverPoint(struct taskwk *twp)
{
}

// FUNCTION: SADX 0x008d0810
void FUN_008d0810(void)
{
	cart_data->restless_timer = cart_data->restless_timer + 1.0;
	cart_data->restless = 1.0f * njSin((int)((cart_data->restless_timer * 65536.0) / 360.0)) + 0.5;
}

// FUNCTION: SADX 0x008d0870
void FUN_008d0870(void)
{
	cart_data->restless_timer = 0.0f;
	cart_data->restless = cart_data->restless * 0.98f;
}

// STUB: SADX 0x008d08a0
void cartRunPass(struct task *tp, struct taskwk *twp)
{
}

// FUNCTION: SADX 0x008d0a60
void setCartDirection(struct taskwk *twp, struct NJS_POINT3 *vec)
{
	GetAngleYZV(vec, &twp->ang.y, &twp->ang.z);
	twp->ang.x = 0;
	twp->ang.y = twp->ang.y + 0x4000;
	twp->ang.z = 0;
	cart_data->unstable.x = 0;
	if (twp->mode == 4)
	{
		if (vec->y == 0.0)
		{
			cart_data->unstable.z = 0;
		}
		else
		{
			cart_data->unstable.z = 0xffffeaab;
		}
	}
}

// STUB: SADX 0x008d0af0
void FUN_008d0af0(struct taskwk *param_1, int param_2)
{
}

// STUB: SADX 0x008d0b60
void FUN_008d0b60(struct task *param_1, int param_2)
{
}

// FUNCTION: SADX 0x008d0ca0
long distCheck(struct task *tp)
{
	struct NJS_POINT3 _diff;
	struct taskwk *local_18g;
	local_18g = tp->twp;
	_diff.x = local_18g->pos.x - camera_twp->pos.x;
	_diff.y = local_18g->pos.y - camera_twp->pos.y;
	_diff.z = local_18g->pos.z - camera_twp->pos.z;
	if (njScalor(&_diff) < 500.0)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x008d0d20
void cartSELoop(struct task *tp, long se_no)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	if ((((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x300)
	{
		if (distCheck(tp) != 0)
		{
			dsPlay_timer_v(cart_se_num[se_no].tp_se, (int)tp, 1, 0, 2, local_8->pos.x, local_8->pos.y, local_8->pos.z);
		}
	}
	else
	{
		dsPlay_timer_v(cart_se_num[se_no].ct_se, (int)tp, 1, 0, 2, local_8->pos.x, local_8->pos.y, local_8->pos.z);
	}
}

// FUNCTION: SADX 0x008d1090
void writeSmoke(struct task *tp, struct taskwk *twp)
{
	struct NJS_POINT3 _smoke_pos;
	static struct particle_info _info;
	static struct NJS_POINT3 _vec;
	_smoke_pos.x = twp->pos.x;
	_smoke_pos.y = cart_data->shadow_pos;
	_smoke_pos.z = twp->pos.z;
	if ((cart_data->flag & 2) != 0 && cart_data->drift_effect_timer == 0)
	{
		DAT_04c38e24.pos = _smoke_pos;
		CreateSnow2(&DAT_04c38e24);
		cart_data->drift_effect_timer = 4;
	}
	else
	{
		cart_data->drift_effect_timer = cart_data->drift_effect_timer - 1;
		if (cart_data->drift_effect_timer < 0)
		{
			cart_data->drift_effect_timer = 0;
		}
	}
	if (cart_data->smoke_timer == 0)
	{
		if ((cart_data->flag & 0x40) != 0)
		{
			CreateSmoke(&_smoke_pos, &DAT_009c610c, 1.0);
			cart_data->flag = cart_data->flag & ~0x40;
			cart_data->smoke_timer = 4;
		}
	}
	else
	{
		cart_data->smoke_timer = cart_data->smoke_timer - 1;
	}
}

// STUB: SADX 0x008d11b0
void pLockingOnTargetEnemy2(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x008d1350
void FUN_008d1350(int param_1, char *param_2)
{
	if (CartGoalFlag == 1)
	{
		*param_2 = 6;
		cart_data->load_line = 1;
		cart_data->next_point = 1;
	}
}

// FUNCTION: SADX 0x008d1380
void cartColliRangeChange(struct task *tp)
{
	SetMleriRangeRad(2000.0f);
	if (tp->twp->mode++ > 10)
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x008d13d0
void MakeEgo(float rate)
{
	struct task *local_8;
	if (ego_flag == 0)
	{
		local_8 = CreateElementalTask(2, 3, egoManager);
		local_8->twp->counter.f = rate;
		ego_flag = 2;
	}
}

// FUNCTION: SADX 0x008d1410
void egoManager(struct task *tp)
{
	struct task *local_cg;
	struct taskwk *local_8g;
	if (taskOfPlayerOn == 0)
	{
		return;
	}
	local_cg = CreateElementalTask(2, 4, ego);
	local_8g = local_cg->twp;
	local_8g->pos = taskOfPlayerOn->twp->pos;
	local_8g->ang = taskOfPlayerOn->twp->ang;
	local_8g->counter.f = tp->twp->counter.f;
	local_cg->disp = drawEgo;
	tp->twp->counter.f -= 0.009999999776482582;
	if (tp->twp->counter.f <= 0.0)
	{
		tp->twp->counter.f = 0.0;
		FreeTask(tp);
		ego_flag = 0;
	}
	else
	{
		ego_flag = 1;
	}
}

// FUNCTION: SADX 0x008d1500
void ego(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	drawEgo(tp);
	local_8->counter.f = local_8->counter.f - 0.029999999329447746;
	if (local_8->counter.f <= 0.0)
	{
		local_8->counter.f = 0.0;
		FreeTask(tp);
	}
}

// STUB: SADX 0x008d1560
void drawEgo(struct task *tp)
{
}
