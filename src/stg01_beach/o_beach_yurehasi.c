#include "decls.h"
extern struct obj object_col_hasi_a_hasi_a[1];
extern struct CCL_INFO hasi_a0_info[1];
extern struct CCL_INFO hasi_a1_info[1];
extern float hasi_a_posy[2];
extern int loop_count;
extern struct obj object_seaobj_hasi_b_hasi_b[];
extern struct task *yurehasi_tp;

void A_Init(struct task *tp);
void B_Init(struct task *tp);
extern "C" double atan2(double v, double u);

// FUNCTION: SADX 0x00802290
void DestructYurehasi(void)
{
	if (yurehasi_tp != NULL)
	{
		FreeTask(yurehasi_tp);
	}
}

// FUNCTION: SADX 0x008022b0
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawObjectClip(object_seaobj_hasi_a_hasi_a, 1.0f);
		FUN_0067d830((float *)0, 75.0f, 9.5f, 0.0f);
		for (var2 = 0; var2 < 24; var2++)
		{
			FUN_0067d830((float *)0, 20.0f, 0.0f, 0.0f);
			ds_DrawObjectClip(object_seaobj_hasi_b_hasi_b, 1.0f);
			FUN_0067d830((float *)0, 20.0f, 0.0f, 0.0f);
			ds_DrawObjectClip(object_seaobj_hasi_c_hasi_c, 1.0f);
		}
		FUN_0067d830((float *)0, 20.0f, 0.0f, 0.0f);
		ds_DrawObjectClip(object_seaobj_hasi_b_hasi_b, 1.0f);
		FUN_0067d830((float *)0, 95.0f, 0.0f, 0.0f);
		ds_DrawObjectClip(object_seaobj_hasi_a2_hasi_a2, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x00802400
void A_Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	if (var1->smode)
	{
		return;
	}
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	___dsDrawObject((struct obj *)var1->value.ptr);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00802460
void B_Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		if (var1->smode == 0)
		{
			SetObjectTexture();
			njPushMatrix(0);
			njTranslateV(0, &var1->pos);
			if (var1->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)var1->ang.z);
			}
			if (var1->ang.z != 0)
			{
				njRotateX(0, (unsigned short)var1->ang.z);
			}
			ds_DrawObjectClip(object_seaobj_hasi_b_hasi_b, 1.0f);
			njPopMatrix(1);
		}
	}
}

// FUNCTION: SADX 0x008024e0
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct task *var2;
	float local_2c;
	float local_3c;
	float local_34;
	float local_40;
	float local_44;
	float local_24;
	float local_20;
	float local_18;
	float local_30;
	struct NJS_POINT3 pp;
	float var6;
	float var7;
	float var8;
	float var3;
	int var4;
	int var9;

	local_2c = camera_twp->pos.x;
	local_3c = camera_twp->pos.y;
	local_34 = camera_twp->pos.z;
	{
		float *var22 = &var1->pos.x;

		var6 = local_2c - *var22++ - 575.0;
		var7 = local_3c - *var22++;
		var8 = local_34 - *var22;
	}
	var3 = var6 * var6 + var7 * var7 + var8 * var8;
	if (var3 > 2250000.0f)
	{
		var1->counter.f += 300.0;
		return;
	}
	if (FUN_004c39c0(tp) != 0)
	{
		Disp(tp);
		return;
	}
	var2 = tp->ctp;
	GetPlayerPosition(0, 0, &pp, 0);
	local_40 = pp.x;
	local_44 = pp.y;
	local_24 = pp.z;
	GetPlayerPosition(1, 0, &pp, 0);
	local_20 = pp.x;
	local_18 = pp.y;
	local_30 = pp.z;
	while (var2)
	{
		struct taskwk *var10 = var2->twp;
		float var11;
		float var12;
		float var13;
		float var14;
		float var15;
		float var16;

		var11 = var10->pos.x;
		var12 = var10->pos.y;
		var13 = var10->pos.z;
		var14 = local_40 - var11;
		var15 = var14 * var14;
		var14 = local_44 - var12;
		var15 += var14 * var14;
		var14 = local_24 - var13;
		var15 += var14 * var14;
		var14 = local_20 - var11;
		var16 = var14 * var14;
		var14 = local_18 - var12;
		var16 += var14 * var14;
		var14 = local_30 - var13;
		var16 += var14 * var14;
		if (var15 > 9025.0f && var16 > 9025.0f)
		{
			var10->flag &= ~0x100;
		}
		else
		{
			var10->flag |= 0x100;
		}
		var14 = local_2c - var11;
		var15 = var14 * var14;
		var14 = local_3c - var12;
		var15 += var14 * var14;
		var14 = local_34 - var13;
		var15 += var14 * var14;
		if (var15 > 360000.0f)
		{
			var10->smode = 1;
		}
		else
		{
			var10->smode = 0;
		}
		var2 = var2->next;
	}
	{
		float var17;
		float var18;
		float var19;
		float var20;
		float var21;
		float *var23;
		long *var24;

		var9 = 1;
		var17 = var1->pos.x + 75.0;
		var18 = var1->pos.z;
		var19 = orGetWaveHeight(var17, var18);
		hasi_a_posy[0] = var19;
		var21 = var1->pos.y + 9.5;
		var23 = hasi_b_posy;
		var24 = hasi_b_angz;
		for (var4 = 0; var4 < 25; var4++, var23++, var24++)
		{
			var17 += 40.0;
			var20 = orGetWaveHeight(var17, var18);
			if (var20 != -1.5f)
			{
				var9 = 0;
			}
			*var23 = (var20 + var19) * 0.5 + var21;
			*var24 = (long)(atan2(var20 - var19, 40.0) * 65536.0 / 6.283184);
			var19 = var20;
		}
		hasi_a_posy[1] = var20;
	}
	if (var1->timer.l == 1 && var9 == 1)
	{
		dsStop_id((int)var1);
		var1->timer.l = 0;
	}
	else if (var1->timer.l == 0 && var9 == 0)
	{
		dsPlay_iloop(0x29, (int)var1, 1, 2000);
		var1->timer.l = 1;
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x008028c0
void A_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	A_Disp(tp);
	{
		float var2 = hasi_a_posy[var1->btimer];
		var1->pos.y = var2;
		*(float *)((char *)var1->counter.ptr + 0xc) = var2;
	}
	EntryColliList(var1);
}

// FUNCTION: SADX 0x00802900
static void B_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	B_Disp(tp);
	{
		float var2 = hasi_b_posy[var1->btimer];
		long var3 = hasi_b_angz[var1->btimer];

		var1->ang.z = var3;
		var1->pos.y = var2;
		((struct obj *)var1->counter.ptr)->pos[1] = var2;
		((struct obj *)var1->counter.ptr)->ang[2] = var3;
		((struct obj *)var1->counter.ptr)->ang[0] = var3;
	}
	EntryColliList(var1);
}

// FUNCTION: SADX 0x00802950
void A_Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct forcewk *var2 = tp->fwp;
	struct obj *var3;

	var1->smode = 0;
	var2->pos_spd.x = 0.0f;
	var2->pos_spd.y = 0.0f;
	var2->pos_spd.z = 0.0f;
	var2->ang_spd.x = 0;
	var2->ang_spd.y = 0;
	var2->ang_spd.z = 0;
	var3 = GetMobileLandObject();
	var1->counter.ptr = var3;
	var3->scl[0] = 1.0f;
	var3->scl[1] = 1.0f;
	var3->scl[2] = 1.0f;
	var3->evalflags = 0x10;
	var3->ang[0] = 0;
	var3->ang[1] = var1->ang.y;
	var3->ang[2] = 0;
	var3->pos[0] = var1->pos.x;
	var3->pos[1] = var1->pos.y;
	var3->pos[2] = var1->pos.z;
	var3->model = object_col_hasi_a_hasi_a[0].model;
	var3->child = 0;
	var3->sibling = 0;
	RegisterCollisionEntry(0x68000001, tp, var3);
	var1->flag |= 0x100;
	if (var1->btimer == 0)
	{
		CCL_Init(tp, hasi_a0_info, 4, 4);
	}
	else
	{
		CCL_Init(tp, hasi_a1_info, 4, 4);
	}
	SET_COLLI_RANGE(var1->cwp, 80.0f);
	tp->exec = A_Exec;
	tp->disp = A_Disp;
	tp->dest = FUN_00825de0;
}

// FUNCTION: SADX 0x00802a30
void B_Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct forcewk *var2 = tp->fwp;
	struct obj *var3;

	var1->smode = 0;
	var2->pos_spd.x = 0.0f;
	var2->pos_spd.y = 0.0f;
	var2->pos_spd.z = 0.0f;
	var2->ang_spd.x = 0;
	var2->ang_spd.y = 0;
	var2->ang_spd.z = 0;
	var3 = GetMobileLandObject();
	var1->counter.ptr = var3;
	var3->scl[0] = 1.0f;
	var3->scl[1] = 1.0f;
	var3->scl[2] = 1.0f;
	var3->evalflags = 0x10;
	var3->ang[0] = 0;
	var3->ang[1] = var1->ang.y;
	var3->ang[2] = 0;
	var3->pos[0] = var1->pos.x;
	var3->pos[1] = var1->pos.y;
	var3->pos[2] = var1->pos.z;
	var3->model = object_col_hasi_b_hasi_b[0].model;
	var3->child = 0;
	var3->sibling = 0;
	RegisterCollisionEntry(0x68000001, tp, var3);
	var1->flag |= 0x100;
	CCL_Init(tp, hasi_b_info, 2, 4);
	tp->exec = B_Exec;
	tp->disp = B_Disp;
	tp->dest = FUN_00825de0;
}

// FUNCTION: SADX 0x00802ae0
void ObjectBeachYurehasi(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->counter.f = 0.0f;
	var1->ang.y = 0;
	var1->timer.l = 0;
	if (FUN_004c39c0(tp) == 0)
	{
		struct taskwk *var2;
		float var3;
		float var4;
		int var5;

		var2 = CreateChildTask(6, A_Init, tp)->twp;
		var2->pos.x = var1->pos.x;
		var2->pos.y = var1->pos.y;
		var2->pos.z = var1->pos.z;
		var2->btimer = 0;
		var2->value.ptr = object_seaobj_hasi_a_hasi_a;
		var2 = CreateChildTask(6, A_Init, tp)->twp;
		var2->pos.x = var1->pos.x + 1000.0 + 150.0;
		var2->pos.y = var1->pos.y;
		var2->pos.z = var1->pos.z;
		var2->btimer = 1;
		var2->value.ptr = object_seaobj_hasi_a2_hasi_a2;
		var3 = var1->pos.x + 75.0 + 20.0;
		var4 = 0.0f;
		for (var5 = 0; var5 < 25; var5++)
		{
			var2 = CreateChildTask(6, B_Init, tp)->twp;
			var2->pos.x = var3;
			var2->pos.y = var1->pos.y;
			var2->pos.z = var1->pos.z;
			var2->btimer = var5;
			var2->value.f = var4;
			var3 += 40.0;
			var4 += 5242.8804f;
		}
	}
	tp->exec = Exec;
	tp->dest = ExplosionRockDestructor;
}

// FUNCTION: SADX 0x00802bf0
void CreateYurehasi(void)
{
	struct task *var1 = CreateElementalTask(2, 3, ObjectBeachYurehasi);
	yurehasi_tp = var1;
	struct taskwk *var2 = var1->twp;
	var2->pos.x = 2803.0f;
	var2->pos.y = -1.0f;
	var2->pos.z = 365.0f;
}
