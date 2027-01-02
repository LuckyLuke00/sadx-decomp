#include "decls.h"
extern "C" int rand(void);

// GLOBAL: SADX 0x03a0c778
static long piece_num[5];

// GLOBAL: SADX 0x03a0c78c
static struct obj **objs_list[5];

// GLOBAL: SADX 0x03a0c860
static struct CCL_INFO *c_infos[5];

// FUNCTION: SADX 0x007fe000
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)var1->ang.z);
	}
	if (var1->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)var1->ang.x);
	}
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	ds_DrawObjectClip(objs_list[var1->btimer][0], 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007fe090
static void PieceDisp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)var1->ang.x);
	}
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	SetMaterial(var1->value.f, 0.0f, 0.0f, 0.0f);
	if (var1->value.f < 1.0f)
	{
		late_DrawModel(((struct obj *)var1->timer.ptr)->model, 1);
	}
	else
	{
		___dsDrawModel(((struct obj *)var1->timer.ptr)->model);
	}
	ResetMaterial();
	LoadConstantAttr();
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007fe160
static void PieceExec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;

	var1->pos.x += var2->spd.x;
	var1->pos.y += var2->spd.y;
	var1->pos.z += var2->spd.z;
	var2->spd.y -= 0.1f;
	var1->ang.y += var2->ang_spd.y;
	var1->ang.x += var2->ang_spd.x;
	if (var1->wtimer > 20)
	{
		var1->value.f -= 0.02f;
	}
	else
	{
		var1->wtimer++;
	}
	PieceDisp(tp);
}

// FUNCTION: SADX 0x007fe1d0
static void PieceInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;

	var1->value.f = 0.0f;
	var1->wtimer = 0;
	var2->spd.x = ((float)(rand() / 32768.0) - 0.5) * 1.6f;
	var2->spd.y = (float)(rand() / 32768.0) * 1.5 + 2.0;
	var2->spd.z = ((float)(rand() / 32768.0) - 0.5) * 1.6f;
	var2->ang_spd.y = (int)(((float)(rand() / 32768.0) - 0.5) * 2000.0);
	var2->ang_spd.x = (int)(((float)(rand() / 32768.0) - 0.5) * 3500.0);
	tp->exec = PieceExec;
	tp->disp = PieceDisp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x007fe2e0
static void BombInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	switch (var1->mode)
	{
	case 0:
		{
			struct NJS_POINT3 var2;
			long var3;
			long var4;
			struct obj **var5;
			int var8;

			var4 = piece_num[var1->btimer];
			var5 = objs_list[var1->btimer];
			var2.x = var1->pos.x;
			var2.y = var1->pos.y;
			var2.z = var1->pos.z;
			var3 = var1->ang.y;
			for (var8 = 1; var8 < var4; var8++)
			{
				struct taskwk *var6 = CreateChildTask(3, PieceInit, tp)->twp;
				struct obj *var7 = var5[var8];

				var6->timer.ptr = var7;
				var6->ang.y = var3;
				var6->pos.x = var7->pos[0] + var2.x;
				var6->pos.y = var7->pos[1] + var2.y;
				var6->pos.z = var7->pos[2] + var2.z;
			}
			var1->wtimer = 0;
			tp->dest = ExplosionRockDestructor;
			var1->mode = 2;
		}
		break;
	case 2:
		if (++var1->wtimer > 300)
		{
			FreeTask(tp);
		}
		LoopTaskC(tp);
		break;
	}
}

// FUNCTION: SADX 0x007fe3d0
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		if (FUN_004c39c0(tp) != 0)
		{
			var1->btimer = (unsigned char)var1->scl.x % 5;
			njPrintC(0x110013, "-> KIND OF PARASOL");
			Disp(tp);
			return;
		}
		switch (var1->mode)
		{
		case 0:
			if (EnemyCheckDamage(var1, (struct enemywk *)tp->mwp) != 0)
			{
				struct taskwk *var2;

				if (GetPlayerCharacterName(0) == 6)
				{
					struct NJS_POINT3 pos;

					pos.x = var1->pos.x;
					pos.y = var1->pos.y + 10.0;
					pos.z = var1->pos.z;
					CreateBomb(&pos, 0.4f);
				}
				var1->mode = 1;
				var2 = CreateElementalTask(3, 3, BombInit)->twp;
				var2->mode = 0;
				var2->btimer = var1->btimer;
				var2->ang.y = var1->ang.y;
				var2->pos.x = var1->pos.x;
				var2->pos.y = var1->pos.y;
				var2->pos.z = var1->pos.z;
			}
			else
			{
				EntryColliList(var1);
			}
			Disp(tp);
			break;
		case 1:
			DeadOut(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x007fe540
void ObjectBeachParasol(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	EnemyInitialize(tp, var1);
	var1->mode = 0;
	var1->btimer = (unsigned char)var1->scl.x % 5;
	var1->wtimer = 0;
	var1->counter.f = 0.0f;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, c_infos[var1->btimer], 2, 2);
	}
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = FUN_00850d10;
}
