#include "decls.h"
extern struct NJS_ACTION action_c4_s_skusa[1];
extern struct NJS_TEXLIST texlist_chaos4_object;
extern struct NJS_ACTION action_c4_s_skusa[];
void Tmit_MaterialInit();
void ___njSetTexture(struct NJS_TEXLIST *texlist);
void late_ActionClipMS(NJS_ACTION *action, float frame, int flgs, float clipScl);
extern int loop_count;
extern int late_suimen_draw_flag;
extern float late_z_ofs___;

// FUNCTION: SADX 0x006f14f0
void Dsp_Leaf(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct anywk *var2 = pTask->awp;
	if (loop_count == 0)
	{
		Tmit_MaterialInit();
		___njSetTexture(&texlist_chaos4_object);
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)(short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)(short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)(short)var1->ang.y);
		}
		if (late_suimen_draw_flag != 0)
		{
			if (var2->work.sw[7] > 0)
			{
				late_z_ofs___ = -17952.0f;
			}
		}
		late_DrawObjectClipMS((struct obj *)&object_c4_nc_s_asiba_nc_s_asiba, 1, 1.0f);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x006f16a0
int FUN_006f16a0(float *param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x006f1750
void Dsp_small_leaf(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;

	if (loop_count == 0)
	{
		Tmit_MaterialInit();
		___njSetTexture(&texlist_chaos4_object);
		njPushMatrix(0);
		njTranslateV(0, &var1->pos);
		if (var1->ang.y != 0)
		{
			njRotateY(0, (unsigned short)var1->ang.y);
		}
		late_ActionClipMS((struct NJS_ACTION *)&action_c4_s_skusa, var1->counter.f, 1, 1.0f);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x006f1b20
void Exe_small_leaf(struct task *pTask)
{
}
