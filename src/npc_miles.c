#include "decls.h"
#include "advertise.h"
extern struct STAGENAME_DATA stagedata[];
extern struct STAGENAME_DATA AdventureStageData[];
extern struct STAGENAME_DATA MiniGameStageData[];
extern struct STAGENAME_DATA stagedataE[];
extern struct STAGENAME_DATA AdventureStageDataE[];
extern struct STAGENAME_DATA MiniGameStageDataE[];
extern struct NJS_TEXLIST texlist_stagename;
void ___njClipZ(float param_1, float param_2);
char *FUN_005ae2a0(struct STAGENAME_DATA *param_1, int param_2);

struct STAGENAME_WORK {
	unsigned char mode;
	unsigned char timer;
	unsigned char StageNo;
	unsigned char StageType;
	unsigned short DispTime;
	struct NJS_TEXLIST *texlist;
};

// GLOBAL: SADX 0x05edbde8
static struct STAGENAME_WORK StageNameWork;

// GLOBAL: SADX 0x05edbe00
static int startTime;

extern int NpcMilesStandByFlag;
extern "C" double atan2(double v, double u);
void SetInputP(unsigned char pno, signed char mode);
extern struct task *pNpcMilesTask;
void EV_NpcMilesStandByOff();

// STUB: SADX 0x005ac960
struct task *NpcMilesSet(struct task *tp1p)
{
	return (struct task *)0;
}

// FUNCTION: SADX 0x005aca60
void NpcMilesControlDestructor(struct task *tp)
{
	pNpcMilesTask = 0;
	EV_NpcMilesStandByOff();
}

// FUNCTION: SADX 0x005aca80
int FUN_005aca80(void)
{
	int local_8;
	local_8 = (int)pNpcMilesTask;
	if (local_8 == 0)
	{
		return 0;
	}
	*(char *)*(int **)((char *)local_8 + 0x20) = 0;
	return 1;
}

// FUNCTION: SADX 0x005acab0
long ComeBackNpcMiles()
{
	int local_8;

	local_8 = (int)pNpcMilesTask;
	if (local_8 == 0)
	{
		return 0;
	}
	SetInputP(1, 0x18);
	PadReadOffP(1);
	*(char *)(*(int **)((char *)local_8 + 0x20)) = 2;
	return 1;
}

// STUB: SADX 0x005acaf0
long FreeNpcMilesPlayerTask()
{
	return (long)0;
}

// FUNCTION: SADX 0x005acb60
struct task *CreateNpcMilesPlayerTask()
{
	struct task *local_8;
	if (pNpcMilesTask == 0)
	{
		return 0;
	}
	local_8 = CreateElementalTask(7, 1, MilesTalesPrower);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[1] = 2;
		local_8->twp->counter.b[0] = 1;
	}
	return local_8;
}

// FUNCTION: SADX 0x005ad150
void SetPlayerFlyMode(unsigned char plno)
{
	struct csts *local_8g;
	struct playerwk *local_cg;

	local_8g = (struct csts *)playermwp[plno];
	local_cg = GetPlayerWorkPointer(plno);
	if ((local_8g != 0) && (local_cg != 0))
	{
		local_8g->pos.z = 0.0f;
		local_8g->pos.y = 0.0f;
		local_8g->pos.x = 0.0f;
		local_cg->spd.z = 0.0f;
		local_cg->spd.y = 0.0f;
		local_cg->spd.x = 0.0f;
		SetInputP(plno, 0x30);
	}
}

// FUNCTION: SADX 0x005ad7f0
float FUN_005ad7f0(float *param_1)
{
	return njSqrt(param_1[0] * param_1[0] + param_1[1] * param_1[1] + param_1[2] * param_1[2]);
}

// FUNCTION: SADX 0x005ad830
float FUN_005ad830(float *param_1, float *param_2)
{
	float local_ci;
	float local_10;
	float local_8g;

	local_10 = param_2[0] - param_1[0];
	local_8g = param_2[1] - param_1[1];
	local_ci = param_2[2] - param_1[2];
	local_10 = local_10 * local_10 + local_8g * local_8g + local_ci * local_ci;
	return njSqrt(local_10);
}

// STUB: SADX 0x005ad890
void FUN_005ad890(struct task *param_1, float *param_2, float *param_3)
{
}

// FUNCTION: SADX 0x005ada20
void GetPlayerSidePos(struct taskwk *twp, float dist, struct NJS_POINT3 *pos)
{
	float local_8g;
	float local_cg;

	if ((twp != 0) && (pos != 0))
	{
		local_8g = njSin(twp->ang.y);
		local_cg = njCos(twp->ang.y);
		pos->x = twp->pos.x - dist * local_cg;
		pos->y = twp->pos.y;
		pos->z = twp->pos.z - dist * local_8g;
	}
}

// STUB: SADX 0x005ada90
long NpcGetAngleToTarget(struct NJS_POINT3 *ps, struct NJS_POINT3 *pd, float *dist, float *distxz)
{
	return (long)0;
}

// FUNCTION: SADX 0x005adb60
void NpcGetAnalogForBrake(struct NJS_POINT3 *spd, float *stroke, long *angle)
{
	if ((spd->x == 0.0f) && (spd->z == 0.0f))
	{
		if (stroke != 0)
		{
			*stroke = 0.0f;
		}
		if (angle != 0)
		{
			*angle = 0;
		}
	}
	else
	{
		if (stroke != 0)
		{
			*stroke = 1.0f;
		}
		if (angle != 0)
		{
			*angle = (long)(atan2((double)spd->z, (double)spd->x) * 65536.0 / 6.283184) + 0x8000;
		}
	}
}

// FUNCTION: SADX 0x005adc00
long NpcCheckBothDamage(struct task *tp1, struct task *tp2)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp1->twp;
	local_8g = tp2->twp;
	if ((tp1 == 0) || (tp2 == 0))
	{
		return 0;
	}
	if (((local_cg->flag & 0x408) == 0x408))
	{
		if (((local_cg->cwp->hit_cwp->mytask) == tp2) && ((local_8g->flag & 0x400) != 0))
		{
			return 1;
		}
	}
	else
	{
		if (((local_8g->flag & 0x408) == 0x408) && ((local_8g->cwp->hit_cwp->mytask) == tp1) && ((local_cg->flag & 0x400) != 0))
		{
			return 1;
		}
	}
	return 0;
}

// STUB: SADX 0x005adcc0
long NpcMilesCanBorn()
{
	return (long)0;
}

// FUNCTION: SADX 0x005adf30
int FUN_005adf30()
{
	if (DAT_05cd14ea == 1)
	{
		return 1;
	}
	if (SeqCheckFlag(0x48))
	{
		return 1;
	}
	if (EV_CheckExec(0x100))
	{
		if (!EV_CheckExec(0x1a))
		{
			return 1;
		}
	}
	if (SeqCheckFlag(0xa6))
	{
		if (!EV_CheckExec(0xd))
		{
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x005adfb0
void NpcMilesSetStandByFlag(long flag)
{
	NpcMilesStandByFlag = flag;
}

// FUNCTION: SADX 0x005adfc0
long StageNameModeInit(long time)
{
	// GLOBAL: SADX 0x0263cf40
	static signed char plnotbl[9] = { 0, -1, 1, 2, -1, 3, 5, 4, 6 };

	char *local_1c;
	struct STAGENAME_WORK *local_18;
	int local_14;
	int local_10;
	long local_ci;
	unsigned short local_8g;

	local_18 = &StageNameWork;
	local_10 = 0;
	ADX_Close();
	pause_flg = 0;
	ghInitPvrTexture();
	dsInitInt(1, 1);
	ghDefaultBlendingMode();
	___njFogDisable();
	___njSetBackColor(0xff000000, 0xff000000, 0xff000000);
	___njClipZ(-1.0f, -3000.0f);
	local_18->mode = 2;
	local_18->timer = 0;
	if (time == 0)
	{
		local_18->DispTime = 0xb4;
	}
	else
	{
		local_18->DispTime = (short)time;
	}
	if (local_18->DispTime < 0x78)
	{
		local_18->DispTime = 0x78;
	}
	startTime = FUN_0041a800()->TimeGetTime();
	local_18->texlist = &texlist_stagename;
	local_8g = ssStageNumber << 8 | ssActNumber;
	local_18->StageNo = (local_8g & 0xff00) >> 8;
	if (local_18->StageNo == 0)
	{
		if (Language == 0)
		{
			local_1c = FUN_005ae2a0(MiniGameStageData, local_18->StageNo);
		}
		else
		{
			local_1c = FUN_005ae2a0(MiniGameStageDataE, local_18->StageNo);
		}
		local_18->StageType = 2;
	}
	else if (local_18->StageNo > 0 && local_18->StageNo <= 0xc)
	{
		local_14 = plnotbl[GetPlayerNumber()];
		if (local_14 == -1)
		{
			return -1;
		}
		if (Language == 0)
		{
			local_1c = FUN_005ae2a0(&stagedata[local_14], local_18->StageNo);
		}
		else
		{
			local_1c = FUN_005ae2a0(&stagedataE[local_14], local_18->StageNo);
		}
		local_18->StageType = 0;
	}
	else if (local_18->StageNo >= 0x1a && local_18->StageNo <= 0x22)
	{
		if (Language == 0)
		{
			local_1c = FUN_005ae2a0(AdventureStageData, local_18->StageNo);
		}
		else
		{
			local_1c = FUN_005ae2a0(AdventureStageDataE, local_18->StageNo);
		}
		local_18->StageType = 1;
	}
	else if (local_18->StageNo >= 0x23 && local_18->StageNo <= 0x26)
	{
		if (Language == 0)
		{
			local_1c = FUN_005ae2a0(MiniGameStageData, local_18->StageNo);
		}
		else
		{
			local_1c = FUN_005ae2a0(MiniGameStageDataE, local_18->StageNo);
		}
		local_18->StageType = 2;
	}
	else
	{
		return -1;
	}
	if (local_1c != 0)
	{
		local_18->texlist->textures->filename = local_1c;
		local_ci = NeonuLoadTexture(local_18->texlist);
		if (local_ci == -1)
		{
			return -1;
		}
	}
	else
	{
		return -1;
	}
	return local_10;
}

// FUNCTION: SADX 0x005ae2a0
char *FUN_005ae2a0(struct STAGENAME_DATA *param_1, int param_2)
{
	struct STAGENAME_PVR *local_cg;
	int local_8g;

	local_cg = param_1->PvrTbl;
	for (local_8g = 0; local_8g < param_1->nbStage; local_8g++)
	{
		if (local_cg->StageNo == param_2)
		{
			return local_cg->pvrname;
		}
		local_cg++;
	}
	return 0;
}

// FUNCTION: SADX 0x005ae2f0
long StageNameMode(void *Param)
{
	struct STAGENAME_WORK *local_8g;

	local_8g = &StageNameWork;
	if (FUN_0041a800()->TimeGetTime() - startTime > local_8g->DispTime * 0x3e8 / 0x3c)
	{
		local_8g->timer = local_8g->DispTime + 1;
	}
	if (local_8g->timer++ > local_8g->DispTime && now_saving == 0)
	{
		late_ReleaseTexture(local_8g->texlist);
		pause_flg = 1;
		return 1;
	}
	___njSetTexture(local_8g->texlist);
	switch (local_8g->StageType)
	{
	case 0:
		ghDrawPvrTextureS(0x4000000, ScreenRaitoX * 352.0f, ScreenRaitoY * 240.0f, 1.0f, ScreenRaitoX, ScreenRaitoY);
		break;
	case 1:
		ghDrawPvrTextureS(0x4000000, ScreenRaitoX * 320.0f, ScreenRaitoY * 240.0f, 1.0f, ScreenRaitoX, ScreenRaitoY);
		break;
	case 2:
		ghDrawPvrTextureS(0x4000000, ScreenRaitoX * 328.0f, ScreenRaitoY * 240.0f, 1000.0f, ScreenRaitoX, ScreenRaitoY);
	}
	return 0;
}
