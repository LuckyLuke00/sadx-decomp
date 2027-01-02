#include "decls.h"
#include <string.h>
#include "advertise.h"
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
static struct LE_PALIGHT_ENV *le_find_paenv(int stg, int act, int chr);
static struct LE_PALIGHT_ENV *le_find_paenv(int, int, int);

extern struct LE_LIGHT_ENV le_env[4];
extern struct LE_LIGHT_ENV le_ctrl;
extern struct LE_PALIGHT_ENV le_paenv;
extern char le_env_typ[4];
extern char le_load_flg;
extern long c_roty;
extern int le_mode;
extern long c_rotz;

void FUN_007d21b0(...);
void FUN_005b5aa0(...);

void FUN_0049f340(struct task *);
void FUN_0049f4a0(struct task *);
void FUN_0049f5e0(struct task *);
static void cnv_stg_act(int *, int *);

extern struct NJS_POINT3 CasinoVector;

// GLOBAL: SADX 0x05b39d40
struct _D3DLIGHT9 light;

// FUNCTION: SADX 0x0049f2c0
void ChangePowerMaterial()
{
	g_pSOCRender->FUN_004199f0(le_paenv.spow);
}

// FUNCTION: SADX 0x0049f2e0
void Light(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	switch (local_8->mode)
	{
	case 0:
		le_load_stagelight();
		dsEditLightInit();
		tp->dest = FUN_0049f340;
		local_8->mode++;
		break;
	case 1:
		break;
	case 2:
		FreeTask(tp);
		break;
	}
}

// FUNCTION: SADX 0x0049f340
void FUN_0049f340(struct task *)
{
	le_DeleteLight(0);
}

// FUNCTION: SADX 0x0049f350
struct task *asSetLight(struct task *tp, struct NJS_LIGHT *glp, struct LightInfo *lip)
{
	struct taskwk *local_8g;
	struct task *local_cj;
	struct taskwk *local_10;
	local_10 = tp->twp;
	local_cj = CreateChildTask(2, FUN_0049f4a0, tp);
	if (local_cj == 0)
	{
		return 0;
	}
	local_8g = local_cj->twp;
	if (local_8g)
	{
		if (local_10)
		{
			struct NJS_POINT3 local_20g;
			struct NJS_POINT3 local_2c = lip->pos;
			njPushMatrix(&_nj_unit_matrix_);
			njTranslateV(0, &local_10->pos);
			if (local_10->ang.z)
			{
				njRotateZ(0, (unsigned short)local_10->ang.z);
			}
			if (local_10->ang.x)
			{
				njRotateX(0, (Uint16)local_10->ang.x);
			}
			if (local_10->ang.y)
			{
				njRotateY(0, (Uint16)local_10->ang.y);
			}
			njCalcVector(0, &local_2c, &local_20g);
			njPopMatrixEx();
			local_8g->pos.x = local_10->pos.x + local_2c.x;
			local_8g->pos.y = local_10->pos.y + local_2c.y;
			local_8g->pos.z = local_10->pos.z + local_2c.z;
		}
		local_8g->counter.ptr = glp;
		local_8g->timer.ptr = lip;
	}
	return local_cj;
}

// FUNCTION: SADX 0x0049f4a0
void FUN_0049f4a0(struct task *param_1)
{
	struct taskwk *local_8 = param_1->twp;
	switch (local_8->mode)
	{
	case 0:
	{
		struct LightInfo *local_c = (struct LightInfo *)local_8->timer.ptr;
		local_8->wtimer = ((short)ssStageNumber << 8) | (short)ssActNumber;
		le_CreateLight(3, local_c->lsrc);
		le_SetLightIntensity(3, local_c->spc, local_c->dif, local_c->amb);
		le_SetLightColor(3, local_c->argb.r, local_c->argb.g, local_c->argb.b);
		if (local_c->lsrc & 0xa)
		{
			le_SetLightDirection(3, local_c->vec.x, local_c->vec.y, local_c->vec.z);
		}
		param_1->dest = FUN_0049f5e0;
		local_8->mode++;
		break;
	}
	case 1:
		if (local_8->wtimer != (((short)ssStageNumber << 8) | (short)ssActNumber))
		{
			local_8->mode = 2;
		}
		break;
	case 2:
		FreeTask(param_1);
		break;
	}
}

// FUNCTION: SADX 0x0049f5e0
void FUN_0049f5e0(struct task *param_1)
{
	void *local_8g;
	struct taskwk *local_cg = param_1->twp;
	local_8g = local_cg->counter.ptr;
	FUN_007d21b0(local_8g);
}

// FUNCTION: SADX 0x0049f610
void get_stg_act(int *a_stg, int *a_act)
{
	int act;
	int stg;
	act = ((short)ssStageNumber << 8) | (short)ssActNumber;
	stg = act >> 8;
	act = (unsigned char)act;
	if (stg == 0x1a || stg == 0x21 || stg == 0x1d)
	{
		cnv_stg_act(&stg, &act);
	}
	*a_act = act;
	*a_stg = stg;
}

// FUNCTION: SADX 0x0049f680
static void cnv_stg_act(int *a_stg, int *a_act)
{
	int local_cg;
	int local_8g;
	local_8g = *a_stg;
	local_cg = *a_act;
	if (local_8g == 0x1a)
	{
		int local_10;
		switch (local_cg)
		{
		case 2:
			break;
		case 5:
			local_cg = 0;
			break;
		case 4:
			if (checkInSsHodel() == 2)
			{
				local_cg = 0;
				break;
			}
		default:
			local_10 = SeqGetTime();
			if (local_10 == 1)
			{
				local_cg = 1;
			}
			else if (local_10 == 2)
			{
				local_cg = 3;
			}
			else
			{
				local_cg = 0;
			}
		}
	}
	else if (local_8g == 0x21)
	{
		if (local_cg < 3)
		{
			local_cg = SeqGetTime();
		}
	}
	else if (local_8g == 0x1d)
	{
		local_8g = 1;
		local_cg = 0;
	}
	*a_act = local_cg;
	*a_stg = local_8g;
}

// FUNCTION: SADX 0x0049f750
void le_titleLightInit()
{
	ssStageNumber = 0;
	ssActNumber = 1;
	le_load_stagelight();
	le_lightInit(0, 0);
}

// FUNCTION: SADX 0x0049f780
void FUN_0049f780()
{
	FUN_005b5aa0();
}

// FUNCTION: SADX 0x0049f790
void dsEditLightInit()
{
	int act;
	int stg;
	get_stg_act(&stg, &act);
	le_lightInit(stg, act);
}

// FUNCTION: SADX 0x0049f7c0
void le_loadLight(int stg, int act)
{
	int local_cg;
	int local_8g;
	local_cg = 0;
	local_cg = GetPlayerNumber();
	if (local_cg != 6)
	{
		local_cg = 0;
	}
	local_8g = local_cg;
	cnv_stg_act(&stg, &act);
	FUN_005b5aa0();
	le_set_env(stg, act);
	le_ctrl = le_ctrl_dflt;
	dsGDLoadPalette(stg, act);
	FUN_005b5aa0();
}

// FUNCTION: SADX 0x0049f840
void le_lightInit(int stg, int act)
{
	int local_cg;
	int local_8g;
	local_cg = 0;
	local_cg = GetPlayerNumber();
	if (local_cg != 6)
	{
		local_cg = 0;
	}
	local_8g = local_cg;
	cnv_stg_act(&stg, &act);
	le_mode = 0;
	c_roty = 0;
	c_rotz = 0;
	FUN_005b5aa0();
	le_set_env(stg, act);
	le_ctrl = le_ctrl_dflt;
	dsGDLoadPalette(stg, act);
	FUN_005b5aa0();
}

// FUNCTION: SADX 0x0049f8e0
void le_CreateLight(int no, int typ)
{
	if (no)
	{
		le_env_typ[no & 3] = typ;
		if (typ & 2)
		{
			le_env[no & 3].flgs |= 1;
		}
	}
}

// FUNCTION: SADX 0x0049f930
void le_DeleteLight(int no)
{
	if (no)
	{
		le_env_typ[no & 3] = 0;
		le_env[no & 3].flgs &= ~1;
	}
}

// FUNCTION: SADX 0x0049f970
void le_SetLightIntensity(int no, float spe, float dif, float amb)
{
	int local_8g;
	struct LE_LIGHT_ENV *local_cg;
	if (no)
	{
		local_cg = &le_ctrl;
		local_8g = -1;
		if (no)
		{
			local_cg = &le_env[no & 3];
			local_8g = le_env_typ[no & 3];
		}
		local_cg->dif = dif;
		if (local_8g & 0x10)
		{
			local_cg->spe = spe;
		}
		if (local_8g & 1)
		{
			local_cg->ambB = amb;
			local_cg->ambG = amb;
			local_cg->ambR = amb;
		}
	}
}

// FUNCTION: SADX 0x0049fa00
void le_SetLightColor(int no, float r, float g, float b)
{
	struct LE_LIGHT_ENV *local_8;
	if (no)
	{
		local_8 = &le_ctrl;
		if (no)
		{
			local_8 = &le_env[no & 3];
		}
		local_8->r = r;
		local_8->g = g;
		local_8->b = b;
	}
}

// FUNCTION: SADX 0x0049fa50
void le_SetLightDirection(int no, float x, float y, float z)
{
	struct LE_LIGHT_ENV *local_8;
	if (no)
	{
		local_8 = &le_ctrl;
		if (no)
		{
			local_8 = &le_env[no & 3];
		}
		local_8->vec.x = x;
		local_8->vec.y = y;
		local_8->vec.z = z;
	}
}

// FUNCTION: SADX 0x0049faa0
void SetLight2()
{
	struct LE_PALIGHT_ENV *local_24q;
	struct LE_LIGHT_ENV *local_20j;
	int local_1cgh;
	struct NJS_POINT3 v0;
	int local_8g;

	memset(&light, 0, sizeof(light));
	light.Type = D3DLIGHT_DIRECTIONAL;
	local_20j = &le_ctrl;
	local_24q = &le_paenv;
	local_1cgh = 0;
	light.Ambient.r = local_24q->amb.r;
	light.Ambient.g = local_24q->amb.g;
	light.Ambient.b = local_24q->amb.b;
	light.Diffuse.r = local_24q->dif;
	light.Diffuse.g = local_24q->dif;
	light.Diffuse.b = local_24q->dif;
	light.Diffuse.a = 1.0f;
	light.Specular.r = local_24q->spe.r;
	light.Specular.g = local_24q->spe.g;
	light.Specular.b = local_24q->spe.b;
	if (le_paenv.flgs & 2)
	{
		v0 = le_paenv.vec;
	}
	else
	{
		v0 = le_env[0].vec;
	}
	if (ssStageNumber == 9 && ssActNumber == 0)
	{
		light.Direction.x = CasinoVector.x;
		light.Direction.y = CasinoVector.y;
		light.Direction.z = CasinoVector.z;
	}
	else if (le_paenv.flgs & 4)
	{
		light.Direction.x = -v0.x;
		light.Direction.y = -v0.y;
		light.Direction.z = -v0.z;
	}
	else
	{
		light.Direction.x = v0.x;
		light.Direction.y = v0.y;
		light.Direction.z = v0.z;
	}
	g_pSOCRender->SetLight(0, &light);
	g_pSOCRender->LightEnable(0, true);
	g_pSOCRender->SetLightEnable(true);
	g_pSOCRender->SetSpecularEnable(true);
	g_pRenderDevice->SetRenderState(7, 1);
	g_pRenderDevice->SetRenderState(1, 1);
	for (local_8g = 1; local_8g < 4; local_8g++)
	{
		if ((ssStageNumber == 8 || (le_paenv.flgs & 8)) && local_8g == 3)
		{
			if (ssStageNumber == 8)
			{
				light.Specular.r = 0.2f;
				light.Specular.g = 0.2f;
				light.Specular.b = 0.2f;
			}
			light.Direction.x = -light.Direction.x;
			light.Direction.y = -light.Direction.y;
			light.Direction.z = -light.Direction.z;
			g_pSOCRender->SetLight(local_8g, &light);
			g_pSOCRender->LightEnable(local_8g, true);
		}
		else
		{
			g_pSOCRender->LightEnable(local_8g, false);
		}
	}
}

// FUNCTION: SADX 0x0049fd70
int le_load_stagelight()
{
	le_load_flg = 1;
	if (le_stg[0].stgNo == 0)
	{
		le_env_dflt = le_stg[0];
		le_env_dflt.stgNo = 0;
		le_env_dflt.actNo = 0;
		le_env_dflt.ligNo = 0;
		le_env_dflt.flgs = 1;
	}
	le_stg[0].stgNo = 0;
	le_stg[255].stgNo = 0xff;
	return 1;
}

// FUNCTION: SADX 0x0049fdd0
struct LE_LIGHT_ENV *le_find_env(int stg, int act, int ligNo)
{
	int local_8g;
	struct LE_LIGHT_ENV *local_cg;
	for (local_cg = le_stg, local_8g = 0; local_cg->stgNo != 0xff && local_8g < 0xff; local_8g++, local_cg++)
	{
		if (local_cg->stgNo == stg && local_cg->actNo == act && local_cg->ligNo == ligNo)
		{
			return local_cg;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0049fe40
void le_set_env(int stg, int act)
{
	int local_14;
	struct LE_LIGHT_ENV *local_10;
	struct LE_LIGHT_ENV *local_ci;
	int local_8g;
	local_ci = le_stg;
	local_10 = le_env;
	memset(le_env, 0, sizeof(le_env));
	*local_10 = le_env_dflt;
	local_10->flgs = 1;
	local_10->stgNo = stg;
	local_10->actNo = act;
	local_10->ligNo = 0;
	local_10[1].ligNo = 1;
	local_10[2].ligNo = 2;
	local_10[3].ligNo = 3;
	for (local_8g = 0; local_ci->stgNo != 0xff && local_8g < 0xff; local_8g++, local_ci++)
	{
		if (local_ci->stgNo == stg && (local_ci->actNo == act || local_ci->actNo == 0))
		{
			local_14 = local_ci->ligNo & 3;
			local_10 = &le_env[local_14];
			*local_10 = *local_ci;
			local_10->stgNo = stg;
			local_10->actNo = act;
			local_10->ligNo = local_14;
		}
	}
}

// FUNCTION: SADX 0x0049ff50
void le_set_paenv(int stg, int act, int chr)
{
	struct LE_PALIGHT_ENV *local_8;
	memset(&le_paenv, 0, sizeof(le_paenv));
	local_8 = le_find_paenv(stg, act, chr);
	if (local_8 == 0)
	{
		local_8 = le_find_paenv(stg, 0, chr);
	}
	if (local_8 == 0)
	{
		local_8 = le_find_paenv(0, 0, chr);
	}
	if (local_8)
	{
		le_paenv = *local_8;
		chr = chr < 0 ? -chr : chr;
		if (chr == 6)
		{
			le_paenv.chrNo = 6;
		}
		else if (chr == 8)
		{
			le_paenv.chrNo = 8;
		}
	}
	if (!(le_paenv.flgs & 2))
	{
		le_paenv.vec = le_env[0].vec;
	}
}

// FUNCTION: SADX 0x004a0040
static struct LE_PALIGHT_ENV *le_find_paenv(int stg, int act, int chr)
{
	struct LE_PALIGHT_ENV *local_ci;
	struct LE_PALIGHT_ENV *local_14;
	int local_10m;
	int local_8g;
	local_ci = &le_plyrPal[0];
	local_14 = 0;
	local_10m = 0;
	if (chr < 0)
	{
		local_10m = 1;
		chr = -chr;
	}
	for (local_8g = 0; local_ci->stgNo != 0xff && local_8g < 0xff; local_8g++)
	{
		if (local_ci->stgNo == stg && local_ci->actNo == act &&
			(local_ci->chrNo == chr || (local_10m && local_ci->chrNo == 0)))
		{
			local_14 = local_ci;
			if (local_ci->chrNo == chr)
			{
				break;
			}
		}
		local_ci++;
	}
	return local_14;
}

// FUNCTION: SADX 0x004a0100
int dsGDLoadPalette(unsigned short stg, unsigned short act)
{
	struct LE_PALIGHT_ENV *local_8;
	local_8 = le_find_paenv(stg, act, 0);
	if (local_8 != 0 && (local_8->flgs & 1) != 0)
	{
	}
	else
	{
		act = 0;
		local_8 = le_find_paenv(stg, act, 0);
		if (local_8 == 0)
		{
			stg = 0;
		}
	}
	local_8 = le_find_paenv(stg, act, -8);
	if (local_8 != 0 && (local_8->flgs & 1) != 0)
	{
		le_set_paenv(stg, act, -8);
	}
	else
	{
		le_set_paenv(stg, act, 0);
	}
	local_8 = le_find_paenv(stg, act, -6);
	if (local_8 != 0 && (local_8->flgs & 1) != 0)
	{
		le_set_paenv(stg, act, -6);
	}
	else
	{
		le_set_paenv(stg, act, 0);
	}
	le_set_paenv(stg, act, 0);
	return 1;
}
