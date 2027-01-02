#include "decls.h"
extern struct ripple_source rs_buf[];

extern "C" double ceil(double param_1);
extern "C" double floor(double param_1);
void DrawSaltWater3D_1(unsigned long *pu32SaltStat);
extern struct stcWaterSurface gasPoolStat[2];
// GLOBAL: SADX 0x060ceaa8
static long calc_points;
// GLOBAL: SADX 0x060ceaac
static long task_num;
// GLOBAL: SADX 0x060ced80
static float center_z;
// GLOBAL: SADX 0x060ced84
static float DAT_060ced84;

// FUNCTION: SADX 0x00801860
static void Disp(struct task *tp)
{
	// GLOBAL: SADX 0x03a0cb94
	static float f32Y = -1.5f;
	struct taskwk *var1 = tp->twp;

	___njSetTexture(&texlist_seates);
	if (var1->counter.l == 0)
	{
		if (-1.5 < f32Y)
		{
			f32Y -= 0.1f;
		}
		gasPoolStat[0].f32y0 = f32Y;
	}
	else
	{
		f32Y = njSin(gu32LocalCnt << 11) * 3.0f + 2.5f;
		gasPoolStat[0].f32y0 = f32Y;
	}
	late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_1, &gasPoolStat[0], -17952.0f, 0);
}

// FUNCTION: SADX 0x008018f0
void CreateRippleSource25(struct task *tp, float pp_x, float pp_z, float start_rad, float end_rad, float scl)
{
	struct taskwk *var1 = tp->twp;
	int var2 = (int)var1->counter.l;
	if ((unsigned)var2 < 0x1e)
	{
		var1->counter.l = var2 + 1;
		struct ripple_source *var3 = &rs_buf[var2];
		var3->sx = pp_x;
		var3->sz = pp_z;
		var3->scl = scl;
		var3->rad = start_rad * 436.90668f;
		var3->rad0 = end_rad * 436.90668f;
		var3->count = 200.0f;
	}
}

// FUNCTION: SADX 0x00801950
float GetWaveHeight25(struct task *tp, float pos_x, float pos_z)
{
	struct taskwk *var1 = tp->twp;
	struct ripple_source *var2 = rs_buf;
	float var4;
	int var3;
	int var11;

	if (var1 == NULL)
	{
		return 0.0f;
	}
	var3 = var1->counter.l;
	var4 = -1.5f;
	for (var11 = 0; var11 < var3; var11++, var2++)
	{
		float var5 = var2->rad;
		float var6 = var2->rad0;
		float var7 = pos_x - var2->sx;
		float var8 = pos_z - var2->sz;
		float var9 = njSqrt(var7 * var7 + var8 * var8);

		var6 = var5 < var6 ? 0.0f : var5 - var6;
		if (var6 < var9 && var9 < var5)
		{
			float var10 = var9 - var5;

			var10 *= 150.0f;

			var4 += njSin((int)var10) * var2->scl * 2.0f;
		}
	}
	return var4;
}

// FUNCTION: SADX 0x00801a60
static void RippleWave(float rad, float rad0, float scl, float pos_x, float pos_z, float sx, float sz, float mx, float mz)
{
	struct NJS_POINT3 *var1;
	float var2;
	float var3;
	float var4;
	float var5;

	if (sx > 500.0f)
	{
		return;
	}
	if (sx < -500.0f)
	{
		sx = 0.0f;
	}
	else
	{
		sx = (float)floor((float)(sx * 0.025f)) + 13.0f;
	}
	if (mx < -500.0f)
	{
		return;
	}
	if (mx > 500.0f)
	{
		mx = 26.0f;
	}
	else
	{
		mx = (float)ceil((float)(mx * 0.025f)) + 13.0f;
	}
	if (sz > 500.0f)
	{
		return;
	}
	if (sz < -500.0f)
	{
		sz = 0.0f;
	}
	else
	{
		sz = (float)floor((float)(sz * 0.025f)) + 13.0f;
	}
	if (mz < -500.0f)
	{
		return;
	}
	if (mz > 500.0f)
	{
		mz = 26.0f;
	}
	else
	{
		mz = (float)ceil((float)(mz * 0.025f)) + 13.0f;
	}
	var1 = object_sea_wt_2525umi_wt_2525umi[0].model->points;
	var2 = sx * 26.0f;
	var3 = rad < rad0 ? 0.0f : rad - rad0;
	for (var4 = sx; var4 < mx; var2 += 26.0f, var4 += 1.0f)
	{
		for (var5 = sz; var5 < mz; var5 += 1.0f)
		{
			int var6 = var5 + var2;

			if (var6 >= 0 && var6 < 676)
			{
				struct NJS_POINT3 *var7 = &var1[var6];
				float var8 = var7->x - pos_x;
				float var9 = var7->z - pos_z;
				float var10 = njSqrt(var8 * var8 + var9 * var9);

				if ((var3 < var10) & (var10 <= rad))
				{
					float var11 = var10 - rad;

					var11 *= 150.0f;
					var7->y += njSin((int)var11) * 2.0f * scl;
				}
				calc_points++;
			}
		}
	}
}

// FUNCTION: SADX 0x00801d80
static void RippleExec(struct ripple_source *rs_p)
{
	float *var12 = &rs_p->sx;
	float var1 = *var12++;
	float var2 = *var12++;
	float var3 = *var12++;
	float var4 = *var12++;
	float var5 = *var12++;
	float var6 = *var12;
	float var7;

	var1 -= DAT_060ced84;
	var2 -= center_z;
	var4 += 8.0f;
	var7 = var4 - var5;
	if (var7 <= 0.0f)
	{
		RippleWave(var4, var5, var3, var1, var2, var1 - var4, var2 - var4, var1 + var4, var2 + var4);
	}
	else
	{
		float var8;
		float var9;
		float var10;
		float var11;

		var7 *= 0.707106f;
		var8 = var1 - var4;
		var9 = var1 + var4;
		var10 = var2 - var7;
		var11 = var2 + var7;
		RippleWave(var4, var5, var3, var1, var2, var8, var2 - var4, var9, var10);
		RippleWave(var4, var5, var3, var1, var2, var8, var10 + 40.0f, var1 - var7, var11 - 40.0f);
		RippleWave(var4, var5, var3, var1, var2, var1 + var7, var10 + 40.0f, var9, var11 - 40.0f);
		RippleWave(var4, var5, var3, var1, var2, var8, var11, var9, var2 + var4);
	}
	rs_p->scl = var3 * 0.985f;
	rs_p->rad = var4;
	rs_p->count = var6 - 1.0f;
}

// FUNCTION: SADX 0x00802030
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 player_pos;
	float var2;
	float var3;
	float var4;
	float var5;
	struct NJS_POINT3 *var6;
	struct NJS_POINT3 *var7;
	struct ripple_source *var8;
	struct ripple_source *var9;
	int var10;
	int var13;

	if ((unsigned char)ssActNumber != 0)
	{
		FreeTask(tp);
	}
	GetPlayerPosition(0, 0, &player_pos, NULL);
	var2 = var1->pos.x;
	var3 = var1->pos.z;
	var4 = player_pos.x;
	var5 = player_pos.z;
	var2 += njRoundOff((var4 - var2) * 0.04f) * 25.0f;
	var3 += njRoundOff((var5 - var3) * 0.04f) * 25.0f;
	var1->pos.x = var2;
	var1->pos.z = var3;
	DAT_060ced84 = var2;
	center_z = var3;
	var6 = object_sea_wt_2525umi_wt_2525umi[0].model->points;
	for (var13 = 0; var13 < 676; var13++, var6++)
	{
		var6->y = 0.0f;
	}
	var10 = var1->counter.l;
	calc_points = 0;
	var8 = rs_buf;
	for (var13 = 0; var13 < var10; var13++, var8++)
	{
		RippleExec(var8);
	}
	var6 = object_sea_wt_2525umi_wt_2525umi[0].model->points;
	var7 = object_sea_wt_2525umi_wt_2525umi[0].model->normals;
	for (var13 = 0; var13 < 676; var13++, var6++, var7++)
	{
		var7->y = var6->y * 0.2f + 1.0f;
	}
	var10 = var1->counter.l;
	var8 = rs_buf;
	var9 = &rs_buf[var10 - 1];
	for (var13 = 0; var13 < var10; var13++)
	{
		if (var8->count <= 0.0f)
		{
			if (var13 != var10)
			{
				float *var11 = &var8->sx;
				float *var12 = &var9->sx;

				*var11++ = *var12++;
				*var11++ = *var12++;
				*var11++ = *var12++;
				*var11++ = *var12++;
				*var11++ = *var12++;
				*var11 = *var12;
			}
			var9--;
			var13--;
			var10--;
		}
		else
		{
			var8++;
		}
	}
	var1->counter.l = var10;
	Disp(tp);
}

// FUNCTION: SADX 0x00802220
void ObjectBeachWave25(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 *var2;
	int var3;

	var1->pos.y = -1.5f;
	var1->scl.x = 0.0f;
	var1->wtimer = 0;
	var1->value.f = 0.0f;
	var1->ang.x = 0;
	var1->ang.y = 0;
	var1->ang.z = 0;
	var1->btimer = 0;
	var1->counter.l = 0;
	var2 = object_sea_wt_2525umi_wt_2525umi[0].model->points;
	for (var3 = 0; var3 < 676; var3++, var2++)
	{
		var2->y = 0.0f;
	}
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
	task_num = 0;
}
