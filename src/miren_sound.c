#include "decls.h"
extern struct taskwk *camera_twp;
struct StartBgmParam {
	int bgmId;
	int timer;
};
extern struct TaskInfo StartBgmTaskInfo;
struct StartBgmParam;
extern struct task *StartBgmTask_p;

// FUNCTION: SADX 0x0056efd0
struct task *MirenSoundSetStartBgmTask(int bgmId, int time)
{
	struct StartBgmParam param;
	struct task *local_8g;

	if (StartBgmTask_p == NULL)
	{
		param.bgmId = bgmId;
		param.timer = time;
		local_8g = MirenSetTask((enum tasklevel)0, &StartBgmTaskInfo, &param);
		StartBgmTask_p = local_8g;
	}
	else
	{
		local_8g = NULL;
	}
	return local_8g;
}

// FUNCTION: SADX 0x0056f020
void MirenSoundInitBgm(int bgmId)
{
	ADXTaskInit();
	MirenSoundStartBgm(bgmId);
	if (StartBgmTask_p != NULL)
	{
		DestroyTask(StartBgmTask_p);
	}
}

// FUNCTION: SADX 0x0056f050
void MirenSoundFinishBgm()
{
	ADX_Close();
	if (StartBgmTask_p != 0)
	{
		DestroyTask(StartBgmTask_p);
	}
}

// FUNCTION: SADX 0x0056f080
void MirenSoundStartBgm(int bgmId)
{
	RoundBGM_Play(bgmId);
}

// FUNCTION: SADX 0x0056f0a0
void MirenSoundPlayOneShotSE(int se, const struct NJS_POINT3 *pos_p, const struct VolumeInfo *info_p)
{
	struct NJS_POINT3 *local_8g;
	int local_cg;

	if (camera_twp == NULL)
	{
		dsPlay_oneshot(se, 0, 0, 0);
	}
	else
	{
		local_8g = (struct NJS_POINT3 *)((char *)camera_twp + 0x20);
		local_cg = MirenSoundGetVolumeOffset(pos_p, info_p);
		dsPlay_oneshot_v(se, 0, 0, local_cg, local_8g->x, local_8g->y, local_8g->z);
	}
}

// FUNCTION: SADX 0x0056f120
void MirenSoundPlayLoopSE(int se, const struct task *task_p, const struct NJS_POINT3 *pos_p, const struct VolumeInfo *info_p)
{
	struct NJS_POINT3 *local_cg;
	int local_8g;

	if (task_p != NULL)
	{
		local_8g = MirenSoundGetVolumeOffset(pos_p, info_p);
		if (camera_twp == NULL)
		{
			dsPlay_timer(se, (int)task_p, 1, 0, 2);
			if (local_8g != 0)
			{
				dsVolume_id((int)task_p, local_8g);
			}
		}
		else
		{
			local_cg = (struct NJS_POINT3 *)((char *)camera_twp + 0x20);
			dsPlay_timer_v(se, (int)task_p, 1, local_8g, 2, local_cg->x, local_cg->y, local_cg->z);
		}
	}
}

// FUNCTION: SADX 0x0056f1c0
void MirenSoundStopLoopSE(const struct task *task_p)
{
	if (task_p)
	{
		dsStop_id((int)task_p);
	}
}

// STUB: SADX 0x0056f1e0
int MirenSoundGetVolumeOffset(const struct NJS_POINT3 *pos_p, const struct VolumeInfo *info_p)
{
	return (int)0;
}

// FUNCTION: SADX 0x0056f3c0
void initStartBgm(struct task *task_p, const struct StartBgmParam *param_p)
{
	struct motionwk *local_8;

	local_8 = task_p->mwp;
	*(int *)local_8 = *(int *)param_p;
	*(int *)((char *)local_8 + 4) = *(int *)((char *)param_p + 4);
}

// FUNCTION: SADX 0x0056f3f0
void execStartBgm(struct task *task_p)
{
	struct StartBgmParam *local_8;

	local_8 = (struct StartBgmParam *)task_p->mwp;
	if (local_8->timer > 0)
	{
		local_8->timer--;
	}
	else
	{
		StartBgmTask_p = NULL;
		MirenSoundInitBgm(local_8->bgmId);
		DestroyTask(task_p);
	}
}

// FUNCTION: SADX 0x0056f440
void destStartBgm(struct task *task_p)
{
	StartBgmTask_p = 0;
}
