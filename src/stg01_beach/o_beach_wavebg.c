#include "decls.h"

// GLOBAL: SADX 0x060ce9f4
static struct task *WaveTask;

// FUNCTION: SADX 0x007f62d0
void DestructBeachWaveBG()
{
	FreeTask(WaveTask);
}

// FUNCTION: SADX 0x007f62e0
static void Disp2(struct task *tp)
{
	struct NJS_POINT3 var1;
	float var4;
	float var5;
	float var6;
	float var7;

	___njSetTexture(&texlist_seates);
	late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_1, &gasPoolStat[0], -17952.0f, 0);
	var1.x = gasPoolStat[1].f32x0;
	var1.y = gasPoolStat[1].f32y0;
	var1.z = gasPoolStat[1].f32z0;
	var5 = var1.x - camera_twp->pos.x;
	var6 = var1.y - camera_twp->pos.y;
	var7 = var1.z - camera_twp->pos.z;
	var4 = var5 * var5 + var6 * var6 + var7 * var7;
	if (var4 < 9000000.0f)
	{
		late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_1, &gasPoolStat[1], -17952.0f, 0);
	}
}

// FUNCTION: SADX 0x007f63b0
static void Disp3(struct task *tp)
{
	struct NJS_POINT3 var1;
	float var4;
	float var5;
	float var6;
	float var7;

	___njSetTexture(&texlist_seates);
	late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_1, &gasPoolStat[0], -37952.0f, 0);
	var1.x = gasPoolStat[1].f32x0;
	var1.y = gasPoolStat[1].f32y0;
	var1.z = gasPoolStat[1].f32z0;
	var5 = var1.x - camera_twp->pos.x;
	var6 = var1.y - camera_twp->pos.y;
	var7 = var1.z - camera_twp->pos.z;
	var4 = var5 * var5 + var6 * var6 + var7 * var7;
	if (var4 < 9000000.0f)
	{
		late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_1, &gasPoolStat[1], -37952.0f, 0);
	}
}

// FUNCTION: SADX 0x007f6480
static void Exec2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 player_pos;
	float var2;
	float var3;
	float var4;
	float var5;
	float var6;
	float var7;

	var1->wtimer++;
	if (var1->wtimer > 4)
	{
		var1->wtimer = 0;
		object_sea_wt_60x04nbg_wt_60x04nbg[0].model->mats->attr_texId = var1->btimer;
		var1->btimer = (unsigned char)(var1->btimer + 1) % 10;
	}
	GetPlayerPosition(0, 0, &player_pos, 0);
	var2 = var1->pos.x;
	var3 = var1->pos.z;
	var6 = player_pos.x;
	var7 = player_pos.z;
	var4 = njRoundOff((var6 - var2) * 0.04f);
	var5 = njRoundOff((var7 - var3) * 0.04f);
	var1->pos.x = var4 * 25.0f + var2;
	var1->pos.z = var5 * 25.0f + var3;
	Disp2(tp);
}

// FUNCTION: SADX 0x007f6580
static void Exec3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 player_pos;
	float var2;
	float var3;
	float var4;
	float var5;
	float var6;
	float var7;

	var1->wtimer++;
	if (var1->wtimer > 4)
	{
		var1->wtimer = 0;
		object_sea_wt_60x04nbg_wt_60x04nbg[0].model->mats->attr_texId = var1->btimer;
		var1->btimer = (unsigned char)(var1->btimer + 1) % 10;
	}
	if (CheckCollisionP(&act3_pos, 300.0f))
	{
		var1->smode = 1;
	}
	else
	{
		var1->smode = 0;
	}
	GetPlayerPosition(0, 0, &player_pos, 0);
	var2 = var1->pos.x;
	var3 = var1->pos.z;
	var6 = player_pos.x;
	var7 = player_pos.z;
	var4 = njRoundOff((var6 - var2) * 0.04f);
	var5 = njRoundOff((var7 - var3) * 0.04f);
	var1->pos.x = var4 * 25.0f + var2;
	var1->pos.z = var5 * 25.0f + var3;
	Disp3(tp);
}

// FUNCTION: SADX 0x007f6690
static void ObjectBeachWaveBG2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->pos.y = -1.5f;
	var1->ang.x = 0;
	var1->ang.y = 0;
	var1->ang.z = 0;
	var1->smode = 0;
	var1->wtimer = 0;
	var1->btimer = 0;
	tp->exec = Exec2;
	tp->disp = Disp2;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x007f66d0
static void ObjectBeachWaveBG3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->pos.y = -1.5f;
	var1->ang.x = 0;
	var1->ang.y = 0;
	var1->ang.z = 0;
	var1->smode = 0;
	var1->wtimer = 0;
	var1->btimer = 0;
	var1->counter.l = 0;
	tp->exec = Exec3;
	tp->disp = Disp3;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x007f6720
void CreateBeachWaveBG(long act)
{
	struct task *var1;
	struct taskwk *var2;
	if (act == 2)
	{
		var1 = CreateElementalTask(6, 6, ObjectBeachWaveBG2);
		WaveTask = var1;
		var2 = var1->twp;
		var2->mode = 2;
	}
	else if (act == 3)
	{
		var1 = CreateElementalTask(2, 6, ObjectBeachWaveBG3);
		var2 = var1->twp;
		WaveTask = var1;
		var2->mode = 3;
	}
}
