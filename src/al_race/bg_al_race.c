#include "decls.h"
extern struct obj object_cr4_fr_haikei_fr_haikei[];
extern struct NJS_TEXLIST texlist_bg_al_race02;
static void initBg(struct task *task_p, const void *param_p);
static void execBg(struct task *task_p);
static void dispBg(struct task *task_p);
static void destBg(struct task *task_p);

// GLOBAL: SADX 0x0099226c
static struct TaskInfo BgTaskInfo = {12, 2, (void (__cdecl *)(struct task *, void *))initBg, execBg, dispBg, destBg};

// FUNCTION: SADX 0x005a51d0
void Bg_AL_Race(struct task *task_p)
{
	MirenInitTask(task_p, &BgTaskInfo, 0);
}

// FUNCTION: SADX 0x005a51f0
static void initBg(struct task *task_p, const void *param_p)
{
	struct BgTask *local_cg = (struct BgTask *)task_p->mwp;
	unsigned int local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg->stage = (unsigned char)((local_8g & 0xff00) >> 8);
	local_cg->act = (unsigned char)(local_8g & 0xff);
	local_cg->mode = 0;
	local_cg->texList_p = 0;
	local_cg->obj_p = 0;
	execBg(task_p);
}

// FUNCTION: SADX 0x005a5260
static void execBg(struct task *task_p)
{
	struct BgTask *local_10 = (struct BgTask *)task_p->mwp;
	unsigned int local_8g = ssStageNumber << 8 | ssActNumber;
	unsigned char local_9;
	struct NJS_TEXLIST *local_14t;
	if ((local_8g & 0xff00) >> 8 != local_10->stage)
	{
		FreeTask(task_p);
		return;
	}
	local_9 = (unsigned char)(local_8g & 0xff);
	switch (local_10->mode)
	{
	case 0:
		if (local_9 != local_10->act)
		{
			local_10->act = local_9;
		}
		if (local_10->texList_p == 0)
		{
			local_14t = &texlist_bg_al_race02;
			local_10->texList_p = local_14t;
			texLoadTexturePvmFile("BG_AL_RACE02", local_14t);
		}
		local_10->obj_p = object_cr4_fr_haikei_fr_haikei;
		local_10->mode = 1;
	case 1:
		if (local_9 != local_10->act)
		{
			local_10->act = local_9;
			local_10->mode = 0;
		}
		break;
	default:
		FreeTask(task_p);
		break;
	}
	dispBg(task_p);
}

// FUNCTION: SADX 0x005a5360
static void dispBg(struct task *task_p)
{
	struct BgTask *local_10 = (struct BgTask *)task_p->mwp;
	struct NJS_TEXLIST *local_14o = local_10->texList_p;
	struct obj *local_cz = local_10->obj_p;
	struct NJS_POINT3 *local_8r = &camera_twp->pos;
	struct NJS_POINT3 pos;
	pos.x = local_8r->x;
	pos.y = local_8r->y - 140.0;
	pos.z = local_8r->z;
	___njFogDisable();
	if (loop_count == 0 && local_14o != 0 && local_cz != 0 && local_10->act == 1)
	{
		SaveControl3D();
		OffControl3D(0x40);
		njPushMatrix(0);
		njTranslateV(0, &pos);
		FUN_005723e0(2.0f);
		___njSetTexture(local_14o);
		___dsDrawObject(local_cz);
		njPopMatrix(1);
		LoadControl3D();
	}
}

// FUNCTION: SADX 0x005a5450
static void destBg(struct task *task_p)
{
	struct BgTask *local_8g = (struct BgTask *)task_p->mwp;
	struct NJS_TEXLIST *local_cg = local_8g->texList_p;

	if (local_cg != 0)
	{
		late_ReleaseTexture(local_cg);
		local_8g->texList_p = 0;
	}
}
