#include <string.h>

#include "decls.h"
#include <stdlib.h>
struct AlrRoot;
struct alifewk;
static void AlrReal_checkGoal(struct AlrReal *___this);
long AlrReal_checkCommendation(struct AlrReal *___this);
int AlrFanFan_checkFanFan(struct AlrFanFan *___this);
static void AlrReal_controlMode(struct AlrReal *___this);
static void AlrReal_controlCamera(struct AlrReal *___this);
static void AlrReal_dspHead(struct AlrReal *___this);
static int AlrReal_onSonic(struct AlrReal *___this);
struct AlrData;
static void AlrReal_raceEndAlr(struct AlrReal *___this);
static void AlrReal_setRanking(struct AlrReal *___this);
struct task;
struct Alr;
void A_Life_for_ALR(struct task *);
enum eCourseNumDX AL_GetCourseNum();
static int AlrReal_createChaoALR(struct AlrReal *___this);
int AlrReal_createChao(struct AlrReal *___this, int alr_or_alre_or_demo);
static void AlrReal_changeAct_for_Race(struct AlrReal *___this);
struct AlrReal;
extern struct AlrData alrdata;

extern struct AlrReal *AlrReal_Ptr;
void FUN_00488c50(struct AlrMemory *param_1);
void FUN_004897f0(struct AlrRoot *param_1, struct pathtag **param_2, int param_3, float param_4);

// PLACEHOLDER: UNKNOWN_ALR_MODE_TIMER_MACRO: likely a macro, since the code is a do-while (0) block that sets the race mode and clears its timer.
#define UNKNOWN_ALR_MODE_TIMER_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->mode = (param_2); \
		(param_1)->stimer = 0; \
	} while (0)

// PLACEHOLDER: UNKNOWN_ALR_MODE_MACRO: likely a macro, since the code is a do-while (0) block around this one assignment.
#define UNKNOWN_ALR_MODE_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->mode = (param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_ALR_RANK_MACRO: likely a macro, since the code is a do-while (0) block around this one assignment.
#define UNKNOWN_ALR_RANK_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->rank = (param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_ALR_FLAG_ON_MACRO: likely a macro, since the code is a do-while (0) block around this one assignment.
#define UNKNOWN_ALR_FLAG_ON_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->flag |= (param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_ALR_FLAG_OFF_MACRO: likely a macro, since the code is a do-while (0) block around this one assignment.
#define UNKNOWN_ALR_FLAG_OFF_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->flag &= ~(param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_CAMERA_MODE_MACRO: likely a macro, since the code is a do-while (0) block that releases the camera and sets its mode.
#define UNKNOWN_CAMERA_MODE_MACRO(param_1, param_2) \
	do \
	{ \
		AlrCam_CheckAndRelease(param_1); \
		(param_1)->mode = (param_2); \
		(param_1)->smode = 0; \
	} while (0)

// PLACEHOLDER: UNKNOWN_COPY_POINT_MACRO: likely a macro, since the code is a do-while (0) block that copies x, y and z one by one.
#define UNKNOWN_COPY_POINT_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->x = (param_2)->x; \
		(param_1)->y = (param_2)->y; \
		(param_1)->z = (param_2)->z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_FANFAN_CONDITION: the original tests a constant that is not 0 here; its text is unknown.
#define UNKNOWN_FANFAN_CONDITION 1

// PLACEHOLDER: UNKNOWN_DEBUG_CONDITION: the original tests a constant 0 before the code that reads the pad's debug buttons; its text is unknown.
#define UNKNOWN_DEBUG_CONDITION 0

// FUNCTION: SADX 0x00482320
int AlrReal_Exe(struct AlrReal *___this)
{
	AlrReal_exe_for_Race(___this);
	if (___this->total_timer != 0xffff)
	{
		___this->total_timer++;
	}
	else
	{
		___this->total_timer = 0;
	}
	if (___this->flag & 4)
	{
		___this->flag = ___this->flag & ~4;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004823a0
void AlrReal_exe_for_Race(struct AlrReal *___this)
{
	int cnt;

	if (___this == 0)
	{
		return;
	}
	AlrReal_controlColliMode(___this);
	AlrReal_controlMode(___this);
	if (1 && (___this->flag & 1))
	{
		___this->flag = ___this->flag & ~1;
		AlrReal_changeAct_for_Race(___this);
	}
	AlrReal_controlCamera(___this);
	for (cnt = 0; cnt < 8; cnt++)
	{
		Alr_Exe(&___this->alr[cnt], &___this->alrroot, AL_GetCourseNum());
	}
	AlrCam_Exe(&___this->alrcam, ___this);
	AlrReal_Dsp(___this);
}

// FUNCTION: SADX 0x00482480
void AlrReal_Dsp(struct AlrReal *___this)
{
	AlrTimer_Dsp(&___this->alrtimer);
	AlrRank_Dsp(&___this->alrrank, ___this->alr, ___this->look);
	AlrReal_dspHead(___this);
}

// FUNCTION: SADX 0x004824d0
void AlrReal_Destructor(struct AlrReal *___this)
{
	if (___this == 0)
	{
		return;
	}
	AlrReal_Ptr = 0;
	AlrRoot_Del(&___this->alrroot);
	AlrReal_onSonic(___this);
	WinDestructor();
	ClearPanel();
	Free(___this);
}

// FUNCTION: SADX 0x00482520
int GetChaoId(struct task *tp)
{
	int current;
	struct Alr *alr;
	struct alifewk *local_10g;
	struct task *local_14i;

	if (AlrReal_Ptr && tp)
	{
		for (current = 0; current < 8; current++)
		{
			alr = &AlrReal_Ptr->alr[current];
			local_10g = Alr_GetAwp(alr);
			if (local_10g)
			{
				local_14i = local_10g->mytask;
				if (local_14i == tp)
				{
					return current;
				}
			}
		}
	}
	return -1;
}

// FUNCTION: SADX 0x004825a0
int AlrReal_ini(struct AlrReal *___this)
{
	int current;

	___this->entry_num = AL_GetnbPlayer();
	___this->look = 0;
	___this->average = 0.0f;
	___this->vms_lane = 0;
	___this->mode = 0;
	___this->stage_exe = AlrStage00_Exe;
	___this->total_timer = 0;
	___this->player = GetPlayerCharacterName(0);
	AlrCam_Ini(&___this->alrcam);
	FUN_004897f0(&___this->alrroot, pathdata_race, 2, alrdata.endpathpos[AL_GetCourseNum()]);
	___this->alrmemory = (struct AlrMemory *)ADV1_AL_GetRaceTimeRam();
	FUN_00488c50(___this->alrmemory);
	for (current = 0; current < 8; current++)
	{
		memcpy(&___this->status[current], ADV1_ALR_GetEntryStatus(current), 0x198);
	}
	AlrTimer_Clear(&___this->alrtimer);
	AlrRank_Clear(&___this->alrrank);
	AlrWhite_Init();
	return 1;
}

// FUNCTION: SADX 0x004826e0
void AlrReal_controlColliMode(struct AlrReal *___this)
{
	CL_ColPolListUpModeSetAll();
}

// FUNCTION: SADX 0x004826f0
static void AlrReal_controlMode(struct AlrReal *___this)
{
	int local_8;

	___this->stimer++;
	if (AlrReal_checkCommendation(___this) == 1)
	{
		for (local_8 = 0; local_8 < 8; local_8++)
		{
			Alr_ConstraintLookAt(&___this->alr[local_8], &alrdata.fixedposition[16]);
		}
	}
	switch (___this->mode)
	{
	case 0:
		AlrReal_SetCameraMode(___this, 3);
		___this->look = 0;
		AlrObjSetManageTask();
		AlrConfetti_Init();
		ObjectAlrCracker_Init();
		AlrReal_offSonic(___this);
		for (local_8 = 0; local_8 < 8; local_8++)
		{
			UNKNOWN_ALR_MODE_MACRO(&___this->alr[local_8], 2);
		}
		UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 2);
		break;
	case 1:
		UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 2);
		break;
	case 2:
		if (___this->stimer % 0x30 == 0x2f)
		{
			___this->look++;
			___this->camera_timer = 0;
		}
		if (___this->look >= 8)
		{
			___this->look = 0;
			AlrReal_SetCameraMode(___this, 4);
			for (local_8 = 0; local_8 < 8; local_8++)
			{
				UNKNOWN_ALR_MODE_MACRO(&___this->alr[local_8], 8);
			}
			CallStart();
			dsPlay_oneshot(0x2b2, 0, 0, 0);
			dsPlay_oneshot(0x562, 0, 0, 0);
			SetCommandToDialog(0, 9);
			___this->flag |= 0x800;
			UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 3);
		}
		break;
	case 3:
		FUN_004881d0(&___this->alrtimer);
		if (UNKNOWN_FANFAN_CONDITION)
		{
			AlrFanFan_exe(&___this->alrfanfan, ___this);
		}
		for (local_8 = 0; local_8 < 8; local_8++)
		{
			struct Alr *alr;
			float diff;

			alr = &___this->alr[local_8];
			diff = alr->pathpos - ___this->average;
			if (!Alr_CheckRace(alr))
			{
				continue;
			}
			if (diff > 160.0 && AlrFanFan_checkFanFan(&___this->alrfanfan) != 1)
			{
				if (alr->mode != 7 && alr->mode != 5)
				{
					UNKNOWN_ALR_MODE_MACRO(alr, 6);
				}
			}
			else
			{
				if (alr->mode == 7 || (alr->mode == 5 && Alr_GetRank(alr)))
				{
					UNKNOWN_ALR_MODE_MACRO(alr, 8);
				}
			}
		}
		AlrReal_checkGoal(___this);
		___this->stage_exe(___this);
		if (___this->stimer > 36000)
		{
			UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 4);
		}
		AlrReal_calcAverage(___this);
		AlrReal_setRanking(___this);
		if (UNKNOWN_DEBUG_CONDITION)
		{
			if (per[0]->press & 2)
			{
				___this->flag |= 1;
			}
			if (ssEditorStatus == 0 && (per[0]->on & 0x200))
			{
				UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[___this->look], 0x4000);
			}
		}
		break;
	case 4:
		AlrReal_raceEndAlr(___this);
		if (___this->stimer == 100)
		{
			AlrWhite_Out(0x24);
		}
		if (___this->stimer == 0x6e)
		{
			StopAdvaBGM();
		}
		if (___this->stimer > 168.0)
		{
			UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 5);
			for (local_8 = 0; local_8 < 8; local_8++)
			{
				Alr_DisconnectObj(&___this->alr[local_8]);
				UNKNOWN_ALR_MODE_MACRO(&___this->alr[local_8], 0xc);
			}
		}
		break;
	case 5:
	{
		MirenSoundStartBgm(0x11);
		ObjectAlrCracker_Start();
		if (___this->flag & 0x20)
		{
			struct NJS_POINT3 jewel_pos;

			UNKNOWN_COPY_POINT_MACRO(&jewel_pos, &alrdata.fixedposition[8]);
			dsPlay_oneshot(0x564, 0, 0, 0);
			jewel_pos.y = jewel_pos.y + 10.0;
			Jewel_Create(AL_GetCourseNum(), &jewel_pos);
		}
		else if (AL_GetRaceNum() == 1)
		{
			if (!(___this->alrmemory->flag & AL_GetCourseNum()))
			{
				dsPlay_oneshot(0x565, 0, 0, 0);
			}
		}
		{
			int local_24;

			local_24 = ___this->alrrank.rank[0];
			if (___this->entry[local_24].garden != 4)
			{
				if (___this->flag & 0x40)
				{
					CallJewelGet();
					SetCommandToDialog(0, 0xb);
				}
				else
				{
					CallCool();
					SetCommandToDialog(0, 0xb);
				}
			}
		}
		AlrWhite_In(0x30);
		AlrReal_checkSaveJewel(___this);
		___this->mode = 6;
		___this->scnt = 0;
		___this->stimer = 0;
	}
	case 6:
	{
		struct alifewk *awp;
		struct AlrEntry *entry;

		do
		{
			if (___this->alr[___this->scnt].flag & 0x80)
			{
				UNKNOWN_ALR_FLAG_OFF_MACRO(&___this->alr[___this->scnt], 0x80);
				entry = &___this->entry[___this->scnt];
				awp = Alr_GetAwp(&___this->alr[___this->scnt]);
				if (entry->garden == 3 && awp)
				{
					___this->mode = 7;
				}
				else
				{
					___this->flag |= 0x80;
				}
			}
			___this->scnt++;
			if (___this->scnt >= 8)
			{
				___this->mode = 8;
				break;
			}
		} while (1);
		break;
	}
	case 7:
		___this->mode = 6;
		break;
	case 8:
	{
		if (ssEditorStatus != 0)
		{
			___this->stimer = 0;
		}
		if (___this->stimer < 2)
		{
			int local_30;

			for (local_30 = 0; local_30 < 8; local_30++)
			{
				AL_IconResetPos(___this->alr[local_30].awp->pAdv2ChaoTask);
			}
		}
		if (___this->stimer > 540.0)
		{
			AllClearEntryDialog();
			if (___this->flag & 0x20)
			{
				int local_38;
				int local_34;

				local_34 = GetPlayerCharacterName(0);
				local_38 = (((short)ssStageNumber << 8) | (short)ssActNumber) >> 8;
				if (CheckEmblemofStageClear(SaveData, local_34, local_38, AL_GetCourseNum()) != 1)
				{
					GetEmblemofStageClear(SaveData, local_34, local_38, AL_GetCourseNum());
					InitGetEmblem();
					___this->stimer = 0;
					___this->mode = 9;
					if (isCheckGGApper_Emblem())
					{
						InitGGMessage();
					}
				}
				else
				{
					___this->flag |= 1;
					___this->mode++;
				}
			}
			else
			{
				___this->flag |= 1;
				___this->mode++;
			}
		}
		break;
	}
	case 9:
		if (___this->stimer > 300.0 && !isGGMessageEnable())
		{
			___this->flag |= 1;
			___this->mode++;
		}
		break;
	}
}

// FUNCTION: SADX 0x00483070
static void AlrReal_changeAct_for_Race(struct AlrReal *___this)
{
	int current;

	___this->stimer = 0;
	AlrRank_Clear(&___this->alrrank);
	AlrRoot_Clear(&___this->alrroot, alrdata.endpathpos[AL_GetCourseNum()]);
	AlrObjFreeManageTask();
	for (current = 0; current < 8; current++)
	{
		Alr_Kill(&___this->alr[current]);
	}
	for (current = 0; current < 8; current++)
	{
	}
	AlrReal_onSonic(___this);
	___this->flag |= 4;
}

// FUNCTION: SADX 0x00483140
void AlrReal_changeAct_for_Entrance(struct AlrReal *___this)
{
	int current;
	___this->stimer = 0;
	AlrRank_Clear(&___this->alrrank);
	AlrTimer_Clear(&___this->alrtimer);
	AlrTimer_SetBest(&___this->alrtimer, ___this->alrmemory, AL_GetCourseNum());
	AlrReal_SetCameraMode(___this, 9);
	AlrRoot_Clear(&___this->alrroot, alrdata.endpathpos[AL_GetCourseNum()]);
	AlrFanFan_clear(&___this->alrfanfan);
	AlrReal_createChao(___this, 2);
	for (current = 0; current < 8; current++)
	{
		UNKNOWN_ALR_MODE_MACRO(&___this->alr[current], 0xe);
	}
	AlrObjFreeManageTask();
	UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 0);
}

// FUNCTION: SADX 0x00483240
int AlrReal_createChao(struct AlrReal *___this, int alr_or_alre_or_demo)
{

	switch (alr_or_alre_or_demo)
	{
	case 2:
		if (AlrReal_createChaoALR(___this) == 0)
		{
			return 0;
		}
		break;
	}
	return 1;
}

// FUNCTION: SADX 0x00483270
static int AlrReal_createChaoALR(struct AlrReal *___this)
{
	int current;
	int max_racer_id;
	int cpu_drive;
	const struct NJS_POINT3 *start;
	struct taskwk *twp;
	struct task *tp;
	cpu_drive = 0;
	max_racer_id = -1;
	start = alrdata.startpos[AL_GetCourseNum()];
	for (current = 0; current < 8; current++)
	{
		tp = CreateChao_for_ALR_ALRE(A_Life_for_ALR, &___this->status[current]);
		if (___this->status[current].flag & 2)
		{
			max_racer_id = current;
		}
		___this->entry[current].id = current;
		if (___this->status[current].IsCPU)
		{
			___this->entry[current].garden = 4;
		}
		else
		{
			___this->entry[current].garden = 0;
		}
		if (tp == 0)
		{
			return 0;
		}
		twp = tp->twp;
		twp->pos = start[current];
		twp->value.ptr = Alr_SetId(&___this->alr[current], current);
		if (max_racer_id >= 0)
		{
			UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[max_racer_id], 0x100);
		}
	}
	return 1;
}

// FUNCTION: SADX 0x004833e0
void A_Life_for_ALR(struct task *tp)
{
	ALR_Init(tp);
	*(void (**)(struct task *))((char *)tp + 0x10) = ALR_Executor;
	*(void (**)(struct task *))((char *)tp + 0x18) = ALR_Destructor;
}

// FUNCTION: SADX 0x00483410
static void AlrReal_setRanking(struct AlrReal *___this)
{
	int local_8;

	AlrRank_CalcRank(&___this->alrrank, ___this->alr, ___this->look);
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		int local_c;

		local_c = AlrRank_GetId(&___this->alrrank, local_8);
		UNKNOWN_ALR_RANK_MACRO(&___this->alr[local_c], local_8);
	}
}

// FUNCTION: SADX 0x00483490
void AlrReal_calcAverage(struct AlrReal *___this)
{
	int current;

	___this->average = 0.0f;
	for (current = 0; current < 8; current++)
	{
		___this->average += *(float *)((char *)___this + current * 0xf4 + 0xd90);
	}
	___this->average *= 0.125f;
}

// FUNCTION: SADX 0x00483500
static void AlrReal_checkGoal(struct AlrReal *___this)
{
	int local_10;
	int local_c;
	float goal;

	goal = alrdata.endpathpos[AL_GetCourseNum()];
	local_10 = 8 - ___this->entry_num;
	for (local_c = 0; local_c < 8; local_c++)
	{
		struct AlrEntry *entry;
		struct Alr *alr;

		alr = &___this->alr[local_c];
		entry = &___this->entry[local_c];
		if (alr->pathpos > goal && Alr_CheckRace(alr))
		{
			UNKNOWN_ALR_MODE_MACRO(alr, 0x10);
		}
		if (alr->mode == 0x10)
		{
			if (AlrRoot_CheckGoal(&___this->alrroot, &alr->twp->pos))
			{
				UNKNOWN_ALR_MODE_MACRO(alr, 0xa);
				if (alr->rank == 0)
				{
					CallGoalin();
					SetCommandToDialog(0, 0xa);
					dsPlay_oneshot(0x563, 0, 0, 0);
					___this->tmp_look = ___this->look;
					___this->look = alr->id;
					AlrReal_SetCameraMode(___this, 6);
				}
				if (entry->garden != 4)
				{
					if (AL_GetRaceNum() != 2)
					{
						UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 4);
					}
					if (alr->rank == 0)
					{
						struct alifewk *awp;
						int local_24;
						struct CHAO_PARAM_GC *pParam;
						struct AL_TIME NewTime;

						local_24 = AlrRank_GetId(&___this->alrrank, 0);
						awp = Alr_GetAwp(&___this->alr[local_24]);
						pParam = *(struct CHAO_PARAM_GC **)((char *)awp->pAdv2ChaoTask->twp + 0x6c);
						NewTime.frame = ___this->alrtimer.current.timer[0];
						NewTime.second = ___this->alrtimer.current.timer[1];
						NewTime.minute = ___this->alrtimer.current.timer[2];
						{
							struct AL_TIME *pMyRecord;

							pMyRecord = &pParam->raceDX.PersonalRecord[AL_GetCourseNum()];
							if (pMyRecord->minute == 0 && pMyRecord->second == 0 && pMyRecord->frame == 0)
							{
								memcpy(pMyRecord, &NewTime, 3);
							}
							else
							{
								unsigned long local_34;
								unsigned long local_30;

								local_34 = NewTime.minute * 60 * 60 + NewTime.second * 60 + NewTime.frame;
								local_30 = pMyRecord->minute * 60 * 60 + pMyRecord->second * 60 + pMyRecord->frame;
								if (local_34 < local_30)
								{
									memcpy(pMyRecord, &NewTime, 3);
								}
							}
						}
						{
							struct AL_RECORD local_70;

							AL_GetCourseRecord(AL_GetCourseNum(), &local_70);
							{
								unsigned long local_78;
								unsigned long local_74;

								local_78 = NewTime.minute * 60 * 60 + NewTime.second * 60 + NewTime.frame;
								local_74 = local_70.time.minute * 60 * 60 + local_70.time.second * 60 + local_70.time.frame;
								if (local_74 == 0 || !local_70.RecordFlag || local_78 < local_74)
								{
									struct AL_RECORD local_b0;

									memcpy(&local_b0.time, &NewTime, 3);
									local_b0.RecordFlag = 1;
									AL_SetCourseRecord(AL_GetCourseNum(), &local_b0);
								}
							}
						}
						if (AL_GetRaceNum() == 0)
						{
							if (AL_GetCourseClearedLevel(AL_GetCourseNum()) < 0)
							{
								AL_CourseClearedLevelUp(AL_GetCourseNum());
							}
							if (AL_GetCourseNum() == 4)
							{
								AL_SetRaceNew((enum eRaceNum)1);
							}
						}
						else if (AL_GetRaceNum() == 1)
						{
							___this->flag |= 0x20;
							if (AL_GetCourseClearedLevel(AL_GetCourseNum()) < 1)
							{
								AL_CourseClearedLevelUp(AL_GetCourseNum());
								___this->flag |= 0x40;
							}
						}
					}
				}
			}
		}
		if (entry->garden != 4)
		{
			if (Alr_CheckGoal(alr))
			{
				local_10++;
			}
		}
	}
	if (local_10 == 8)
	{
		UNKNOWN_ALR_MODE_TIMER_MACRO(___this, 4);
	}
}

// FUNCTION: SADX 0x00483930
static void AlrReal_raceEndAlr(struct AlrReal *___this)
{
	int current;
	float goal;
	struct Alr *alr;
	goal = alrdata.endpathpos[AL_GetCourseNum()];
	for (current = 0; current < 8; current++)
	{
		alr = &___this->alr[current];
		if (alr->pathpos > goal && Alr_CheckRace(alr))
		{
			UNKNOWN_ALR_MODE_MACRO(alr, 0x10);
		}
		if (alr->mode == 0x10)
		{
			if (AlrRoot_CheckGoal(&___this->alrroot, &alr->twp->pos))
			{
				UNKNOWN_ALR_MODE_MACRO(alr, 0xa);
			}
		}
	}
}

// FUNCTION: SADX 0x00483a00
void AlrReal_SetCameraMode(struct AlrReal *___this, int mode)
{
	UNKNOWN_CAMERA_MODE_MACRO(&___this->alrcam, mode);
	___this->camera_timer = 0;
}

// FUNCTION: SADX 0x00483a40
static void AlrReal_controlCamera(struct AlrReal *___this)
{
	int cmode;

	cmode = FUN_00484d90(&___this->alrcam);
	if (UNKNOWN_DEBUG_CONDITION)
	{
		if (cmode != 0xc)
		{
			if (!ssEditorStatus && (per[0]->press & 0x400))
			{
				AlrReal_SetCameraMode(___this, 0xc);
			}
		}
		else
		{
			if (!ssEditorStatus && (per[0]->press & 0x400))
			{
				AlrReal_SetCameraMode(___this, 9);
			}
		}
	}
	if (UNKNOWN_DEBUG_CONDITION)
	{
		if (cmode != 0xb)
		{
			if (!ssEditorStatus && (per[0]->press & 0x400))
			{
				AlrReal_SetCameraMode(___this, 0xb);
			}
		}
		else
		{
			if (!ssEditorStatus && (per[0]->press & 0x400))
			{
				AlrReal_SetCameraMode(___this, 9);
			}
		}
	}
	if (___this->mode == 5)
	{
		AlrReal_SetCameraMode(___this, 0xa);
	}
	switch (cmode)
	{
	case 2:
		break;
	case 3:
		if (___this->camera_timer < 45.0)
		{
			UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[___this->look], 0x2000);
		}
		break;
	case 4:
		if (___this->camera_timer > 138.0)
		{
			AlrReal_SetCameraMode(___this, 9);
		}
		break;
	case 9:
		if ((___this->flag & 0x10) || ssEditorStatus)
		{
			break;
		}
		if (SWDATAE[0] & 0x80)
		{
			AlrReal_incLook(___this);
		}
		if (SWDATAE[0] & 0x40)
		{
			AlrReal_decLook(___this);
		}
		if (SWDATAE[0] & 0x20)
		{
			AlrReal_SetCameraMode(___this, 5);
		}
		break;
	case 5:
		if (Alr_GetCurrentEvent(&___this->alr[___this->look]) == 1)
		{
			AlrCam_ConstraintAroundAng(&___this->alrcam, 0);
		}
		if ((___this->flag & 0x10) || ssEditorStatus)
		{
			break;
		}
		if (SWDATAE[0] & 0x80)
		{
			AlrReal_incLook(___this);
			___this->camera_timer = 0;
		}
		if (SWDATAE[0] & 0x40)
		{
			AlrReal_decLook(___this);
			___this->camera_timer = 0;
		}
		if (SWDATAE[0] & 0x10)
		{
			AlrReal_SetCameraMode(___this, 9);
		}
		if (___this->camera_timer < 108.0 && ___this->camera_timer > 30.0)
		{
			UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[___this->look], 0x2000);
		}
		break;
	case 6:
		if (___this->camera_timer > 150.0)
		{
			___this->look = ___this->tmp_look;
			AlrReal_SetCameraMode(___this, 9);
		}
	case 7:
	case 8:
		if (___this->camera_timer < 45.0)
		{
			UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[___this->look], 0x2000);
		}
		break;
	case 10:
		if (___this->camera_timer < 180.0)
		{
			UNKNOWN_ALR_FLAG_ON_MACRO(&___this->alr[___this->alrrank.rank[0]], 0x2000);
		}
		___this->look = AlrRank_GetId(&___this->alrrank, 0);
		break;
	}
	___this->flag&=~0x10;
	___this->camera_timer++;
}

// FUNCTION: SADX 0x00483f00
void AlrReal_incLook(struct AlrReal *___this)
{
 if(___this->flag&0x10) return;
 if(++___this->look>=8) ___this->look=0;
}

// FUNCTION: SADX 0x00483f50
void AlrReal_decLook(struct AlrReal *___this)
{
 if(___this->flag&0x10) return;
 if(--___this->look<0) ___this->look=7;
}

// FUNCTION: SADX 0x00483fa0
static void AlrReal_dspHead(struct AlrReal *___this)
{
	struct Alr *alr;
	struct taskwk *twp;
	struct NJS_POINT3 position;

	if (AlrReal_checkCommendation(___this) == 1)
	{
		return;
	}
	alr = &___this->alr[___this->look];
	twp = Alr_GetTwp(alr);
	if (twp)
	{
		UNKNOWN_COPY_POINT_MACRO(&position, &twp->pos);
		position.y = position.y + 8.0;
		AlrRank_DspHeadYa(&___this->alrrank, ___this->look + 1, &position);
	}
}

// FUNCTION: SADX 0x00484060
int AlrReal_offSonic(struct AlrReal *___this)
{
	if ((___this->flag & 2) == 0)
	{
		___this->flag = ___this->flag | 2;
		AL_PlayerDisable();
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004840a0
static int AlrReal_onSonic(struct AlrReal *___this)
{
	if (___this->flag & 2)
	{
		___this->flag &= ~2;
		AL_PlayerEnable();
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004840e0
void AlrFanFan_clear(struct AlrFanFan *___this)
{
 ___this->timer=(float)((float)rand()/32768.0)*600.0+1200.0;
 ___this->mode=0;
 ___this->extra=0;
 ___this->hit=0;
 ___this->se_timing=0;
}

// FUNCTION: SADX 0x00484150
int AlrFanFan_checkFanFan(struct AlrFanFan *___this)
{
	if (!*(unsigned char *)((char *)___this + 2))
		return 0;
	return 1;
}

// FUNCTION: SADX 0x004849a0
void AlrReal_checkSaveJewel(struct AlrReal *___this)
{
 int local_8g;
 struct alifewk *local_cj;
 int local_10;
 ___this->flag &= ~0x100;
 if(!(___this->flag&0x20)) return;
 local_8g=AlrRank_GetId(&___this->alrrank,0);
 local_cj=Alr_GetAwp(&___this->alr[local_8g]);
 if(local_cj)
 {
  switch(AL_GetCourseNum())
  {
  case 0: local_10=0xb; break;
  case 1: local_10=0xc; break;
  case 2: local_10=0xf; break;
  case 3: local_10=0xe; break;
  case 4: local_10=0xd; break;
  }
  *(char *)(*(int *)((char *)local_cj->pAdv2ChaoTask->twp+0x6c)+0xd7)=local_10;
 }
}

// FUNCTION: SADX 0x00484a90
long AlrReal_checkCommendation(struct AlrReal *___this)
{
	if (___this->mode >= 5 && ___this->mode <= 8)
	{
		return 1;
	}
	return 0;
}
