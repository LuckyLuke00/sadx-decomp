#include "decls.h"
extern float second_alpha;
extern bool bSuimenDis;
extern int texno_numa_f;
extern float first_alpha;
extern struct NJS_TEXNAME texture_chaos4_numa[12];
extern struct NJS_TEXLIST texlist_chaos4_numa;
extern struct NJS_TEXLIST texlist_numa_f;
void ___njSetTexture(struct NJS_TEXLIST *texlist);
void ___njSetConstantMaterial(struct NJS_ARGB *argb);
void ResetMaterial();
struct NJS_POINT3;
extern int loop_count;
struct SuimenTask;
struct task;
struct obj;
void RegisterCollisionEntry(long slAttribute, struct task *pTask, struct obj *pObject);
struct obj *GetMobileLandObject();
void C4PondObjCreate(struct SuimenTask *st, struct task *pTask);

// STUB: SADX 0x006f0390
void C4PondObjCreate(struct SuimenTask *st, struct task *pTask)
{
}

// STUB: SADX 0x006f05f0
void FUN_006f05f0(float *param_1)
{
}

// FUNCTION: SADX 0x006f0680
void Dsp_SuimenYurashi(struct task *pTask)
{
	struct anywk *var1;
	struct taskwk *var2;

	var1 = pTask->awp;
	var2 = pTask->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (second_alpha > -1.0f)
	{
		*(float *)((char *)var1 + 0x154) = second_alpha;
		*(float *)((char *)var1 + 0x158) = 0.0f;
		*(float *)((char *)var1 + 0x15c) = 0.0f;
		*(float *)((char *)var1 + 0x160) = 0.0f;
		___njSetConstantMaterial((struct NJS_ARGB *)((char *)var1 + 0x154));
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 0xa);
		___njSetTexture(&texlist_chaos4_object);
		njPushMatrix(NULL);
		njTranslateV(NULL, &var2->pos);
		if (late_suimen_draw_flag != 0)
		{
			late_z_ofs___ = -17952.0f;
		}
		late_DrawObjectClipMesh((struct obj *)var1->work.ptr[1], 0, 1.0f);
		late_z_ofs___ = 0.0f;
		njPopMatrix(1);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		ResetMaterial();
		bSuimenDis = 1;
	}
}

// STUB: SADX 0x006f0770
void End_SuimenYurashi(struct task *pTask)
{
}

// STUB: SADX 0x006f07e0
void C4HamonMake(struct NJS_POINT3 *pos)
{
}

// FUNCTION: SADX 0x006f0830
void Dsp_first_pond(struct task *pTask)
{
	struct NJS_ARGB argb;

	if (first_alpha > -1.0f)
	{
		if (loop_count == 0)
		{
			___njSetTexture(&texlist_numa_f);
			argb.a = first_alpha;
			argb.b = 0.0f;
			argb.g = 0.0f;
			argb.r = 0.0f;
			___njSetConstantMaterial(&argb);
			ResetMaterial();
		}
	}
}

// FUNCTION: SADX 0x006f0a20
void Exe_side_collision(struct task *pTask)
{
	if (playertwp[0]->pos.y < 0.0f)
	{
		ADX_Close();
		KillHimByFallingDownP(0);
	}
}

// FUNCTION: SADX 0x006f0a50
void End_side_collision(struct task *pTask)
{
	ReleaseMobileLandObject((struct obj *)pTask->awp);
	pTask->awp = NULL;
}

// STUB: SADX 0x006f0a70
void Exe_SuimenYurashi(struct task *pTask)
{
}

// FUNCTION: SADX 0x006f0b30
void FUN_006f0b30()
{
	struct NJS_ARGB local_18;

	if (first_alpha > -1.0f)
	{
		if (loop_count == 0)
		{
			___njSetTexture(&texlist_numa_f);
			local_18.a = first_alpha;
			local_18.b = 0.0f;
			local_18.g = 0.0f;
			local_18.r = 0.0f;
			___njSetConstantMaterial(&local_18);
			ResetMaterial();
		}
	}
	if (loop_count == 0)
	{
		texlist_numa_f.textures = &texture_chaos4_numa[texno_numa_f];
		texno_numa_f++;
		if ((unsigned int)texno_numa_f >= texlist_chaos4_numa.nbTexture)
		{
			texno_numa_f = 0;
		}
	}
}

// FUNCTION: SADX 0x006f0be0
void Chaos4SuimenChange(long inorder)
{
	struct task *local_4;
	struct taskwk *local_8;

	local_4 = CreateElementalTask(2, 3, Exe_suimen_change);
	if (local_4 != NULL)
	{
		local_8 = local_4->twp;
		EnemyInitialize(local_4, local_8);
		local_8->timer.l = 0x1e;
		local_8->counter.l = inorder;
		local_4->exec = Exe_suimen_change;
	}
}

// FUNCTION: SADX 0x006f0c20
void Chaos4SideCollisionSet()
{
	struct task *local_8;
	struct obj *local_4;

	local_8 = CreateElementalTask(6, 3, Exe_side_collision);
	if (local_8 != 0)
	{
		EnemyInitialize(local_8, local_8->twp);
		local_4 = GetMobileLandObject();
		*(struct obj *)local_4 = object_c4_ar_s_kabeb_ar_s_kabeb[0];
		local_4->evalflags &= 0xfffffffc;
		local_8->awp = (struct anywk *)local_4;
		local_8->twp->flag |= 0x100;
		RegisterCollisionEntry(0x20200001, local_8, local_4);
		local_8->exec = Exe_side_collision;
		local_8->dest = End_side_collision;
	}
}
