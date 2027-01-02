#include "decls.h"
#include <stdlib.h>

extern struct obj DAT_05a580cc;
extern struct obj DAT_05a5d094;
void FUN_005b47c0(struct taskwk *param_1);
void FUN_005b47c0(struct taskwk *param_1);
void FUN_0049e8b0(struct task *param_1);

// FUNCTION: SADX 0x005b44c0
void EffectCrash(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	CrashInit(local_8);
	CrashStarGenerate(local_8);
	FUN_0049e8b0(tp);
}

// FUNCTION: SADX 0x005b4500
void CrashInit(struct taskwk *twp)
{
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	twp->mode = 1;
	local_8g = playertwp[twp->counter.b[0]];
	if (local_8g != 0)
	{
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = 5.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_8g->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_8g->ang.z);
		}
		if (local_8g->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8g->ang.x);
		}
		if (-local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-local_8g->ang.y);
		}
		njCalcVector(0, &local_24, &local_18);
		njPopMatrix(1);
		twp->pos.x = local_8g->pos.x + local_18.x;
		twp->pos.y = local_8g->pos.y + local_18.y;
		twp->pos.z = local_8g->pos.z + local_18.z;
	}
}

// FUNCTION: SADX 0x005b4600
void CrashStarGenerate(struct taskwk *twp)
{
	struct task *local_14;
	struct taskwk *local_10;
	float local_ci;
	int local_8g;

	for (local_8g = 0; local_8g < 6; local_8g++)
	{
		local_14 = CreateElementalTask(2, 5, CrashStar);
		if (local_14 == 0)
		{
			return;
		}
		local_ci = (float)((float)(rand() / 32768.0));
		local_10 = local_14->twp;
		local_10->ang.y = (unsigned int)(local_ci * 32.0f) << 0xb;
		local_10->ang.x = (unsigned int)(local_ci * 12288.0f) & 0x3fff;
		local_10->ang.x = 0x10000 - local_10->ang.x;
		local_10->btimer = (unsigned char)(local_ci * 64.0f) & 1;
		local_10->pos = twp->pos;
	}
}

// FUNCTION: SADX 0x005b4730
void CrashStar(struct task *tp)
{
	struct taskwk *local_8g;

	local_8g = tp->twp;
	switch (local_8g->mode)
	{
		case 0:
			FUN_005b47c0(local_8g);
			tp->disp = CrashStarDisplayer;
			break;
		case 1:
			CrashStarDraw(local_8g);
			break;
		case 2:
			FUN_0049e8b0(tp);
			break;
	}
}

// FUNCTION: SADX 0x005b47a0
void CrashStarDisplayer(struct task *tp)
{
	CrashStarDraw(tp->twp);
}

// FUNCTION: SADX 0x005b47c0
void FUN_005b47c0(struct taskwk *param_1)
{
	param_1->mode = 1;
}

// FUNCTION: SADX 0x005b47d0
void CrashStarDraw(struct taskwk *twp)
{
	struct NJS_POINT3 u;
	struct NJS_POINT3 v;

	if (ChkPause() == 0 && twp->wtimer++ >= 0xa)
	{
		twp->mode = 2;
		return;
	}
	if (loop_count == 0)
	{
		njPushMatrix(0);
		njTranslateV(0, &twp->pos);
		if (camera_twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)camera_twp->ang.y);
		}
		if (twp->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)twp->ang.z);
		}
		if ((twp->btimer & 1) != 0)
		{
			___dsDrawObject(&DAT_05a580cc);
		}
		else
		{
			___dsDrawObject(&DAT_05a5d094);
		}
		njPopMatrix(1);
	}
	u.x = 2.0f;
	u.z = 0.0f;
	u.y = 0.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	njCalcVector(0, &u, &v);
	njPopMatrix(1);
	if (ChkPause() == 0)
	{
		twp->pos.x += v.x;
		twp->pos.y += v.y;
		twp->pos.z += v.z;
		twp->ang.z += 0x1000;
	}
}
