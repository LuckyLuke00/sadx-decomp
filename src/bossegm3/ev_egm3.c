#include "decls.h"
extern struct task *eggman_taskptr;

// GLOBAL: SADX 0x04c7d76c
static void (*egm3_exec[5])(struct task *);

extern struct NJS_TEXLIST texlist_egm3mdl;
extern int loop_count;
extern struct obj *egm3_object_list[];
extern struct task *egm3_taskptr;
extern float egm3_matrix_buffer[64][16];
extern struct NJS_MOTION *egm3_motion_list[];
extern long eventflag;
extern long oldmode;
extern void egm3CalcObjMatrix(struct obj *object, float (*matbuf)[16]);
extern void EV_Egm3Draw(struct task *tp);
extern void FUN_0067d830(float *, float, float, float);

// STUB: SADX 0x00903090
void EV_EggViperKesu()
{
}

// FUNCTION: SADX 0x00903100
void EV_EggViperEggmanToujou()
{
	egm3_taskptr->twp->mode = 2;
}

// FUNCTION: SADX 0x00903110
void EV_EggViperEggmanShaberu()
{
	eventflag |= 1;
}

// FUNCTION: SADX 0x00903120
void EV_EggViperEggmanShaberiYame()
{
	eventflag |= 2;
}

// FUNCTION: SADX 0x00903130
void EV_EggViperEggmanHikkomu()
{
	egm3_taskptr->twp->mode = 3;
}

// FUNCTION: SADX 0x00903140
void EV_EggViperJoushou()
{
	egm3_taskptr->twp->mode = 4;
}

// FUNCTION: SADX 0x00903490
void EV_EggmanDraw(struct task *tp)
{
	struct taskwk *var1;
	struct anywk *var2;

	var1 = tp->twp;
	var2 = tp->awp;
	if (loop_count == 0)
	{
		SaveConstantAttr();
		___njSetTexture(&texlist_egm3mdl);
		njPushMatrix(0);
		FUN_0067d830(0, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.y != 0)
		{
			njRotateY(0, (unsigned short)var1->ang.y);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(0, (unsigned short)var1->ang.x);
		}
		if (var1->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)var1->ang.z);
		}
		FUN_004a8800(egm3_object_list[5],*(struct NJS_MOTION **)((char *)var2 + 0x6c), *(float *)((char *)var2 + 0x78), 1.0f);
		njPopMatrix(1);
		LoadConstantAttr();
	}
}

// FUNCTION: SADX 0x009035a0
void EV_Egm3(struct task *tp)
{
	struct taskwk *var1;
	int var2;

	var1 = tp->twp;
	var2 = (int)var1->mode;
	if (var2 != oldmode)
	{
		oldmode = var2;
		var1->smode = 0;
	}
	egm3_exec[var2](tp);
	njPushMatrix(0);
	njUnitMatrix(0);
	FUN_0067d830(0, var1->pos.x, var1->pos.y, var1->pos.z);
	if (var1->ang.y != 0)
	{
		njRotateY(0, (unsigned short)var1->ang.y);
	}
	if (var1->ang.x != 0)
	{
		njRotateX(0, (unsigned short)var1->ang.x);
	}
	if (var1->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)var1->ang.z);
	}
	egm3CalcObjMatrix(egm3_object_list[0], &egm3_matrix_buffer[0]);
	njPopMatrix(1);
	EV_Egm3Draw(tp);
}

// STUB: SADX 0x00903660
void EV_Egm3Init(struct task *tp)
{
}

// FUNCTION: SADX 0x009036c0
void EV_Egm3EggmanHikkomu(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct anywk *var2 = tp->awp;
	int var3 = var1->smode;
	switch (var3)
	{
		case 0:
			*(void **)((char *)var2 + 0x6c) = egm3_motion_list[2];
			*(int *)((char *)var2 + 0x70) = 0;
			var1->smode = 1;
		case 1:
			eventflag |= 4;
			var1->smode = 2;
		case 2:
			if ((eventflag & 8) != 0)
			{
				eventflag &= ~8;
				var1->smode = 3;
				return;
			}
			break;
		case 3:
			*(float *)((char *)var2 + 0x7c) = 1.0f;
			var1->smode = 4;
		case 4:
			*(float *)((char *)var2 + 0x78) -= *(float *)((char *)var2 + 0x7c);
			if (*(float *)((char *)var2 + 0x78) <= 0.0f)
			{
				eventflag |= 0x20;
				*(float *)((char *)var2 + 0x78) = 0.0f;
				var1->mode = 1;
				return;
			}
			break;
	}
}

// FUNCTION: SADX 0x00903a20
void EV_Egm3EggmanToujou(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct anywk *var2 = tp->awp;
	int var3 = var1->smode;
	int var4;
	float var5;
	float var6;
	float var7;

	switch (var3)
	{
		case 0:
			*(int *)((char *)var2 + 0x70) = 0;
			*(int *)((char *)var2 + 0x6c) = 0;
			var1->smode = 1;
		case 1:
			*(void **)((char *)var2 + 0x6c) = egm3_motion_list[2];
			*(float *)((char *)var2 + 0x78) = 0.0f;
			*(float *)((char *)var2 + 0x7c) = 0.5f;
			*(int *)((char *)var2 + 0x70) = 0;
			eggman_taskptr = CreateElementalTask(2, 2, EV_Eggman);
			eggman_taskptr->awp = (struct anywk *)CAlloc(1, 0x80);
			var1->smode = 2;
		case 2:
			var5 = *(float *)((char *)var2 + 0x7c);
			var6 = *(float *)((char *)var2 + 0x78);
			var7 = var5 + var6;
			*(float *)((char *)var2 + 0x78) = var7;
			var4 = *(int *)((char *)var2 + 0x6c);
			var5 = (float)(unsigned int)(*(int *)((char *)var4 + 4) - 1);
			if (var5 <= var7)
			{
				eventflag |= 0x10;
				*(float *)((char *)var2 + 0x78) = var5;
				var1->mode = 1;
				return;
			}
			break;
	}
}
