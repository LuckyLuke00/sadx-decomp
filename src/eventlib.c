#include "decls.h"
#include <string.h>
void FUN_005b30b0(struct taskwk *param_1, char *param_2);
struct thread;
void FUN_0056b810(int param_1, unsigned char *param_2);
void FUN_0056b8b0(void);
struct thread *TH_CreateChild(struct thread *parent, void (*func)(void *), void *pParam, unsigned int stack_size);
extern unsigned char DAT_0098b338;
void FUN_0056b6d0(struct task *param_1);
void EV_LookFree(struct task *tp);
void PClearSpeed(struct motionwk2 *mwp, struct playerwk *pwp);
void *TH_GetWork(struct thread *tp);
void EV_Destruct();
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
void ___njSetPerspective(long a);
int HokanInt(int mode, int time, int count, int va, int vb);
void FUN_0056ccc0(int param_1);
extern struct EV_CAMERA_W evCameraW;
void FUN_0056cc30(int param_1);
extern unsigned char cameraTest;
void FUN_0056a200(struct task *param_1);
struct eventwk;
void ___OutputDebugString(char *str, ...);
extern struct TEX_PVMTABLE *EVReleaseTable;
extern struct EVINFO2 evInfo;
extern struct EVINFO2 *canselEvent;
extern char evExecFlag[512];
extern struct EVTABLE2 *evTable;
extern unsigned char eventNum;
extern unsigned char padRecord;
extern char evMessageOn;
extern int pause_flg;
extern int fadeout_flg;
extern short ssStageNumber;
extern short ssActNumber;
extern int canselcansel;
extern int canselcanseltimer;
extern struct thread *cThread;
extern long perspective_value;
extern struct EVINFO2 *DAT_05ccddf4;
extern long DemoFlag;
extern short ssGameMode;
int FUN_0056ab50(struct EVINFO2 *param_1);
void TH_Wait();
void EV_ReleasePvm(struct TEX_PVMTABLE *param_1);
void NH_MSG_Close(struct MSGC *msgc);
void EV_LoadPvm(struct TEX_PVMTABLE *param_1);
void FUN_0056ab30();
void EV_Create(struct EVINFO2 *param_1, void (*param_2)(void (*)(int)));
void FUN_0056aea0(int param_1);
void FUN_0056b2f0(struct task **param_1);
static void dsEventFinish();
static void dsEventADXReinit(struct task *tp);
static void EV_CanselThread(void (*func)(int));

// GLOBAL: SADX 0x02603708
struct EVTABLE2 *eventrytable[0x200];

// FUNCTION: SADX 0x0056a200
void FUN_0056a200(struct task *param_1)
{
	struct motionwk *local_8g;
	struct playerwk *local_cg;
	if (param_1 != 0)
	{
		if (param_1->mwp != 0)
		{
			local_8g = param_1->mwp;
			if (local_8g->work.ptr != 0)
			{
				local_cg = (struct playerwk *)local_8g->work.ptr;
				PClearSpeed((struct motionwk2 *)local_8g, local_cg);
			}
		}
	}
}

// FUNCTION: SADX 0x0056a250
void EV_Init()
{
	memset(evExecFlag, 0, 0x200);
	evTable = 0;
	canselEvent = 0;
	eventNum = 0;
	evMessageOn = 1;
	padRecord = 0;
	current_event = -1;
}

// FUNCTION: SADX 0x0056a2a0
void FUN_0056a2a0()
{
	PadReadOn();
}

// FUNCTION: SADX 0x0056a2b0
void FUN_0056a2b0()
{
	PadReadOff();
}

// FUNCTION: SADX 0x0056a2c0
void FUN_0056a2c0()
{
	void *local_8;
	local_8 = TH_GetWork(0);
	if (canselEvent == 0)
	{
		canselEvent = *(struct EVINFO2 **)local_8;
	}
}

// FUNCTION: SADX 0x0056a2f0
void dsFadeout_flgend(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (local_8->mode == 0)
	{
		local_8->wtimer = 0;
		local_8->mode = 1;
	}
	else
	{
		local_8->wtimer++;
		if (local_8->wtimer == 7)
		{
			pause_flg = 0;
		}
		else if (local_8->wtimer == 8)
		{
			fadeout_flg = 0;
			DestroyTask(tp);
		}
	}
}

// FUNCTION: SADX 0x0056a370
void dsEventBGMRestart(struct task *tp)
{
	struct taskwk *local_8g = tp->twp;
	int local_cj;
	int local_10;
	if (local_8g->mode == 0)
	{
		local_8g->wtimer = 0;
		local_8g->mode = 1;
		local_8g->smode = (ssStageNumber << 8 | ssActNumber) & 0xff;
	}
	else
	{
		local_8g->wtimer++;
		if (local_8g->wtimer == 8)
		{
			if (current_event < 0 && local_8g->smode == ((ssStageNumber << 8 | ssActNumber) & 0xff))
			{
				local_cj = ssStageNumber << 8 | ssActNumber;
				local_10 = local_cj & 0xff;
				local_cj >>= 8;
				switch (local_cj)
				{
				case 0x1a:
					ADXTaskInit();
					BGM_Play(0x4c);
					break;
				case 0x1d:
				case 0x1e:
				case 0x1f:
				case 0x20:
					ADXTaskInit();
					BGM_Play(0x1f);
					break;
				case 0x21:
					switch (local_10)
					{
					case 0:
					case 1:
					case 2:
						ADXTaskInit();
						BGM_Play(0x43);
						break;
					case 3:
						ADXTaskInit();
						BGM_Play(0x2a);
						break;
					}
					break;
				case 0x22:
					ADXTaskInit();
				}
			}
			DestroyTask(tp);
		}
	}
}

// FUNCTION: SADX 0x0056a500
void dsEventCtrlPauseflg(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (local_8->mode == 0)
	{
		local_8->wtimer = 0;
		local_8->mode = 1;
	}
	else
	{
		local_8->wtimer++;
		if (local_8->wtimer == 0x10)
		{
			pause_flg = 0;
			DestroyTask(tp);
		}
		else
		{
			pause_flg = 1;
		}
	}
}

// FUNCTION: SADX 0x0056a570
int dsCheckBGMActive()
{
	int local_8g = 1;
	int *local_cg;
	if (current_event < 0)
	{
		return 1;
	}
	local_cg = evbgmtbl;
	while (*local_cg >= 0 || local_8g != 0)
	{
		if (current_event == *local_cg)
		{
			local_8g = 0;
			break;
		}
		local_cg++;
	}
	return local_8g;
}

// FUNCTION: SADX 0x0056a6a0
void EV_MainThread(void (*func)(int))
{
	struct EVINFO2 **local_8g = (struct EVINFO2 **)TH_GetWork(0);
	int local_cj;
	int local_10m;
	int local_14;
	canselcansel = 0;
	canselcanseltimer = 0x3c;
	if (func == 0)
	{
		___OutputDebugString("\nERROR : EV_MainThread() func=NULL\n\n");
	}
	else
	{
		EV_FreeNpcMilesPlayerTask();
		TH_SetStatus(0, 1);
		if (func != 0)
		{
			func(1);
		}
		pause_flg = 1;
		TH_SetStatus(0, 2);
		if (func != 0)
		{
			func(2);
		}
		ResetCameraTimer();
		SpDestroyTaskAll();
		EV_MsgClose();
		EV_ReleasePvm(evTable->pvmtable);
		FUN_004f3f60(cThread);
		late_execCancelNoErase();
		pdVibMxStop(0);
		local_cj = (int)TH_GetWork(0);
		for (local_10m = 0x20; local_10m != 0; local_10m--)
		{
			local_14 = local_cj;
			dsStop_id(local_14);
			local_cj++;
		}
		TH_Wait();
		dsEventFinish();
		TH_Wait();
		___njSetPerspective(0x31c7);
		perspective_value = 0x31c7;
		EV_CreateNpcMilesPlayerTask();
		if (canselEvent == *local_8g)
		{
			canselEvent = 0;
		}
		ReleaseModule(5);
	}
}

// FUNCTION: SADX 0x0056a800
static void dsEventFinish()
{
	int local_8g;
	int *local_cg;
	ADX_Close();
	dsInitInt(2, 2);
	dsLoadCharacterVoice();
	EV_PcNpcInit();
	CreateElementalTask(2, 0, dsFadeout_flgend);
	fadeout_flg = -1;
	local_8g = 0;
	local_cg = evnobgmtbl;
	while (*local_cg >= 0 || local_8g != 0)
	{
		if (current_event == *local_cg)
		{
			local_8g = -1;
			break;
		}
		local_cg++;
	}
	if (local_8g == 0)
	{
		CreateElementalTask(2, 0, dsEventBGMRestart);
	}
	else if (current_event == 0x166)
	{
		CreateElementalTask(2, 0, dsEventADXReinit);
	}
	current_event = -1;
}

// FUNCTION: SADX 0x0056a8c0
static void dsEventADXReinit(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (local_8->mode == 0)
	{
		local_8->wtimer = 0;
		local_8->mode = 1;
		local_8->smode = (ssStageNumber << 8 | ssActNumber) & 0xff;
	}
	else
	{
		local_8->wtimer++;
		if (local_8->wtimer == 8)
		{
			if (current_event < 0 && local_8->smode == ((ssStageNumber << 8 | ssActNumber) & 0xff))
			{
				ADXTaskInit();
			}
			DestroyTask(tp);
		}
	}
}

// FUNCTION: SADX 0x0056a970
void EV_ReleasePvm(struct TEX_PVMTABLE *param_1)
{
	EVReleaseTable = param_1;
}

// FUNCTION: SADX 0x0056a980
void EV_Load2(int no)
{
	char str[32];

	gbLoadTexByThread = 1;
	if (no < 0)
	{
		goto LAB_0056a9d3;
	}
	SPrintf(str, "ev%04X.rel", no);
	ADX_Close();
	njWaitVSync();
	if (FUN_004c39c0(str, 5) != -1)
	{
LAB_0056a9d3:
		evTable = eventrytable[no];
		eventNum = 1;
		evInfo.tp = 0;
		evInfo.func = evTable->func;
		evInfo.no = no;
		PadReadOff();
		EV_LoadPvm(evTable->pvmtable);
		if (evInfo.func != 0)
		{
			evInfo.func(0);
		}
	}
	ADXTaskInit();
	gbLoadTexByThread = 0;
}

// FUNCTION: SADX 0x0056aa50
void EV_LoadPvm(struct TEX_PVMTABLE *param_1)
{
	if (param_1 == 0)
	{
		___OutputDebugString("ERROR : EV_LoadPvm(NULL)\n");
	}
	else
	{
		while (param_1->ptexlist != 0)
		{
			if (param_1->pname != 0)
			{
				texLoadTexturePvmFile(param_1->pname, param_1->ptexlist);
			}
			else
			{
				NeonuLoadTexture(param_1->ptexlist);
			}
			param_1++;
		}
	}
}

// FUNCTION: SADX 0x0056aab0
void EV_Exec2()
{
	if (FUN_0056ab50(&evInfo) == 4)
	{
		pause_flg = 1;
		CreateElementalTask(2, 0, dsEventCtrlPauseflg);
		EV_Create(&evInfo, EV_MainThread);
		evExecFlag[evInfo.no] = 1;
		FUN_0056ab30();
		current_event = evInfo.no;
		HintMessageStop();
	}
	else
	{
		dsEventFinish();
	}
	DemoFlag = 0;
}

// STUB: SADX 0x0056ab80
void EV_Create(struct EVINFO2 *info, void (*func)(void (*)(int)))
{
}

// FUNCTION: SADX 0x0056ac20
void EV_Destruct()
{
	struct EVINFO2 **local_8g = (struct EVINFO2 **)TH_GetWork(0);
	struct EVINFO2 *local_cg = *local_8g;
	NH_MSG_Close((struct MSGC *)(local_8g + 1));
	if (canselEvent == local_cg)
	{
		canselEvent = 0;
	}
	if (DAT_05ccddf4 == local_cg)
	{
		EV_CameraOff();
	}
	local_cg->tp = 0;
}

// FUNCTION: SADX 0x0056ac80
void FUN_0056ac80()
{
	___OutputDebugString("EV_Cansel\n");
	if (canselEvent != 0)
	{
		if (FUN_0056ab50(canselEvent) == 1)
		{
			EV_Create(canselEvent, EV_CanselThread);
		}
	}
}

// FUNCTION: SADX 0x0056acd0
static void EV_CanselThread(void (*func)(int))
{
	int local_8g;
	int local_cj;
	int local_10;
	___OutputDebugString("EV_CanselThread\n");
	pause_flg = 1;
	MSG_Disp(0);
	if (func == 0)
	{
		___OutputDebugString("\nERROR : EV_CanselThread() func=NULL\n\n");
	}
	else
	{
		TH_SetStatus(0, 2);
		func(2);
		SpDestroyTaskAll();
		EV_MsgClose();
		___OutputDebugString("before EV_ReleasePvm on EV_Cansel_Thread\n");
		EV_ReleasePvm(evTable->pvmtable);
		___OutputDebugString("before deleteThreadTask on EV_Cansel_Thread\n");
		FUN_004f3f60(canselEvent->tp);
		___OutputDebugString("before deleteThreadTask on EV_Cansel_Thread\n");
		late_execCancelNoErase();
		ResetCameraTimer();
		___OutputDebugString("before pdVibMxStop on EV_Cansel_Thread\n");
		pdVibMxStop(0);
		local_8g = (int)TH_GetWork(0);
		for (local_cj = 0x20; local_cj != 0; local_cj--)
		{
			local_10 = local_8g;
			dsStop_id(local_10);
			local_8g++;
		}
		TH_Wait();
		dsEventFinish();
		TH_Wait();
		___OutputDebugString("before njSetPerspective on EV_Cansel_Thread\n");
		___njSetPerspective(0x31c7);
		perspective_value = 0x31c7;
		EV_CreateNpcMilesPlayerTask();
		ReleaseModule(5);
		if (ssGameMode == 4)
		{
			ssGameMode = 0xf;
		}
		pause_flg = 1;
		canselcansel = 0x3c;
	}
}

// FUNCTION: SADX 0x0056ae50
int EV_Check(int no)
{
	if (FUN_0056ab50(&evInfo) != 4)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0056ae70
int EV_CheckCansel()
{
	return canselEvent != 0;
}

// FUNCTION: SADX 0x0056ae90
int EV_CheckExec(int no)
{
	return evExecFlag[no];
}

// FUNCTION: SADX 0x0056b020
void EV_Msg(char *str)
{
	char *local_8g = (char *)TH_GetWork(0);
	struct MSGC *local_cg = (struct MSGC *)(local_8g + 4);
	if (str == 0)
	{
		return;
	}
	if (local_cg->bitmap == 0)
	{
		NH_MSG_OpenMain(local_cg);
		local_cg->kind = 1;
		local_cg->fc.argb.a = 0;
		local_cg->bc.argb.a = 0;
		if (local_cg->bitmap == 0)
		{
			return;
		}
	}
	else if (local_cg->fc.argb.a != 0)
	{
		MSG_FadeOut(local_cg);
	}
	MSG_Cls(local_cg);
	MSG_Puts(local_cg, str);
	MSG_LoadTexture(local_cg);
	if (local_cg->bc.argb.a == 0)
	{
		MSG_WinFadeIn(local_cg);
	}
	else
	{
		MSG_FadeIn(local_cg);
	}
}

// FUNCTION: SADX 0x0056b0f0
void EV_MsgW(int time, char *str)
{
	time += GetGlobalTime();
	EV_Msg(str);
	time -= GetGlobalTime();
	if (time > 0)
	{
		FUN_0056aea0(time);
	}
}

// FUNCTION: SADX 0x0056b130
void EV_MsgClose()
{
	char *local_8g = (char *)TH_GetWork(0);
	struct MSGC *local_cg = (struct MSGC *)(local_8g + 4);
	___OutputDebugString("EV_MsgClose 1\n");
	if (local_cg->bitmap != 0)
	{
		___OutputDebugString("EV_MsgClose 2\n");
		MSG_WinFadeOut(local_cg);
		___OutputDebugString("EV_MsgClose 3\n");
		NH_MSG_Close(local_cg);
		___OutputDebugString("EV_MsgClose 4\n");
	}
	___OutputDebugString("EV_MsgClose 5\n");
	TH_Wait();
}

// FUNCTION: SADX 0x0056b1c0
void EV_MsgCls()
{
	char *local_8g = (char *)TH_GetWork(0);
	struct MSGC *local_cg = (struct MSGC *)(local_8g + 4);
	MSG_FadeOut(local_cg);
}

// FUNCTION: SADX 0x0056b1f0
struct task *FUN_0056b1f0(unsigned char param_1)
{
	return GetPlayerTaskPointer(param_1);
}

// FUNCTION: SADX 0x0056b210
void EV_CreateObject(struct task **tp, float px, float py, float pz, long ax, long ay, long az)
{
	struct taskwk *local_8;
	FUN_0056b2f0(tp);
	*tp = CreateEventObject();
	local_8 = (*tp)->twp;
	local_8->pos.x = px;
	local_8->pos.y = py;
	local_8->pos.z = pz;
	local_8->ang.x = ax;
	local_8->ang.y = ay;
	local_8->ang.z = az;
}

// FUNCTION: SADX 0x0056b270
void EV_CreateObjectFunc(struct task **tp, struct task *(*func)(), float px, float py, float pz, long ax, long ay, long az)
{
	struct taskwk *local_8;
	FUN_0056b2f0(tp);
	if (func == 0)
	{
		___OutputDebugString("\nERROR : EV_CreateObjectFunc() func=NULL\n\n");
	}
	else
	{
		*tp = func();
		local_8 = (*tp)->twp;
		local_8->pos.x = px;
		local_8->pos.y = py;
		local_8->pos.z = pz;
		local_8->ang.x = ax;
		local_8->ang.y = ay;
		local_8->ang.z = az;
	}
}

// FUNCTION: SADX 0x0056b2f0
void FUN_0056b2f0(struct task **param_1)
{
	if (*param_1 != 0)
	{
		FreeTask(*param_1);
	}
	*param_1 = 0;
}

// FUNCTION: SADX 0x0056b320
void FUN_0056b320(struct task *param_1)
{
	if (param_1)
	{
		FUN_0056b6d0(param_1);
		EV_ClrPath(param_1);
		EV_LookFree(param_1);
		EV_MoveFree(param_1);
		EV_ClrFace(param_1);
	}
}

// FUNCTION: SADX 0x0056b370
void FUN_0056b370(struct task *param_1, float param_2, float param_3, float param_4)
{
	struct taskwk *local_8;

	if (param_1 != 0)
	{
		local_8 = param_1->twp;
		FUN_0056a200(param_1);
		local_8->pos.x = param_2;
		local_8->pos.y = param_3;
		local_8->pos.z = param_4;
		if (local_8->cwp != 0)
		{
			if (local_8->cwp->id == 0)
			{
				SetPlayerPosition(local_8->counter.b[0], 0, &local_8->pos, 0);
			}
		}
	}
}

// FUNCTION: SADX 0x0056b3e0
void FUN_0056b3e0(struct task *param_1, long param_2, long param_3, long param_4)
{
	struct taskwk *local_8;
	if (param_1 != 0)
	{
		local_8 = param_1->twp;
		FUN_0056a200(param_1);
		local_8->ang.x = param_2;
		local_8->ang.y = 0x4000 - param_3;
		local_8->ang.z = param_4;
	}
}

// FUNCTION: SADX 0x0056b430
void EV_SetMode(struct task *tp, int mode)
{
	if (tp != 0)
	{
		tp->twp->ewp->mode = mode;
	}
}

// FUNCTION: SADX 0x0056b450
void EV_SetShadow(struct task *tp, float size)
{
	if (tp != 0)
	{
		tp->twp->ewp->shadowSize = size;
	}
}

// FUNCTION: SADX 0x0056b470
void EV_SetColli(struct task *tp, float size)
{
	if (tp != 0)
	{
		tp->twp->cwp->info->a = size;
	}
}

// STUB: SADX 0x0056b490
void EV_CreatePlayer(int n, void (*func)(struct task *), float px, float py, float pz, long ax, long ay, long az)
{
}

// STUB: SADX 0x0056b510
void FUN_0056b510(unsigned char param_1)
{
}

// STUB: SADX 0x0056b540
void EV_InitPlayer(int n)
{
}

// FUNCTION: SADX 0x0056b650
void FUN_0056b650(struct task *param_1, struct NJS_ACTION *param_2, struct NJS_TEXLIST *param_3, float param_4, int param_5, int param_6)
{
	if (param_1 != 0)
	{
		EntryEventAction(param_1->twp, param_2, param_3, param_4, param_5, param_6);
	}
}

// FUNCTION: SADX 0x0056b6d0
void FUN_0056b6d0(struct task *param_1)
{
	if (param_1 != 0)
	{
		FreeEventAction(param_1->twp);
	}
}

// FUNCTION: SADX 0x0056b6f0
void EV_WaitAction(struct task *tp)
{
	if (0 != tp)
	{
		while (tp->twp->ewp->action.list != 0)
		{
			FUN_0056aea0(1);
		}
	}
}

// FUNCTION: SADX 0x0056b720
void FUN_0056b720(struct task *param_1, struct EPATHTAG *param_2, float param_3, int param_4)
{
	if (param_1 != 0)
	{
		EntryEventPath(param_1->twp, param_2, param_3, param_4);
	}
}

// FUNCTION: SADX 0x0056b750
void EV_ClrPath(struct task *tp)
{
	if (tp != 0)
	{
		FreeEventPath(tp->twp);
	}
}

// FUNCTION: SADX 0x0056b770
void FUN_0056b770(struct task *param_1)
{
	if (0 != param_1)
	{
		while (param_1->twp->ewp->path.list != 0)
		{
			FUN_0056aea0(1);
		}
	}
}

// FUNCTION: SADX 0x0056b7a0
void EV_PlayPad(int no, const struct PADREC_DATA_TAG *tag)
{
	void *local_cg;
	struct thread *local_8g;

	FUN_0056aea0(1);
	local_8g = TH_CreateChild(0, (void (__cdecl *)(void *))FUN_0056b8b0, 0, 0);
	if (local_8g != 0)
	{
		local_cg = TH_GetWork(local_8g);
		*(char *)local_cg = (char)no;
		*(const struct PADREC_DATA_TAG **)((char *)local_cg + 4) = tag;
	}
	FUN_0056b810(no, &DAT_0098b338);
	FUN_0056aea0(1);
}

// STUB: SADX 0x0056b810
void FUN_0056b810(int param_1, unsigned char *param_2)
{
}

// FUNCTION: SADX 0x0056b920
void EV_LookFree(struct task *tp)
{
	if (tp != 0)
		tp->twp->ewp->look.mode = 0;
}

// FUNCTION: SADX 0x0056b940
void EV_LookObject(struct task *tp, struct task *target, float x, float y, float z)
{
	struct eventwk *local_8;
	if (tp != 0)
	{
		local_8 = tp->twp->ewp;
		local_8->look.mode = 3;
		local_8->look.obj = target;
		local_8->look.pos.x = x;
		local_8->look.pos.y = y;
		local_8->look.pos.z = z;
	}
}

// FUNCTION: SADX 0x0056b990
void EV_LookPoint(struct task *tp, float x, float y, float z)
{
	struct eventwk *local_8;
	if (tp != 0)
	{
		local_8 = tp->twp->ewp;
		local_8->look.mode = 2;
		local_8->look.pos.x = x;
		local_8->look.pos.y = y;
		local_8->look.pos.z = z;
	}
}

// FUNCTION: SADX 0x0056b9d0
void EV_LookAngle(struct task *tp, long x, long y, long z)
{
	if (tp != 0)
	{
		void *local_8 = (void *)tp->twp->ewp;
		*(char *)((char *)local_8 + 4) = 1;
		*(long *)((char *)local_8 + 8) = x;
		*(long *)((char *)local_8 + 0xc) = y;
		*(long *)((char *)local_8 + 0x10) = z;
	}
}

// FUNCTION: SADX 0x0056ba10
void EV_MoveFree(struct task *tp)
{
	struct eventwk *local_8;
	if (tp != 0)
	{
		local_8 = tp->twp->ewp;
		local_8->move.mode = 0;
		local_8->move.run_speed = 0.0f;
		local_8->move.run_accel = 0.0f;
	}
}

// FUNCTION: SADX 0x0056ba50
void EV_MovePoint(struct task *tp, float x, float y, float z)
{
	struct taskwk *local_8g;
	if (tp != 0)
	{
		local_8g = (struct taskwk *)tp->twp->ewp;
		FUN_0056a200(tp);
		*(unsigned char *)((char *)local_8g + 0x24) = 2;
		local_8g->pos.z = x;
		local_8g->scl.x = y;
		local_8g->scl.y = z;
		local_8g->scl.z = 0.0f;
		*(float *)((char *)local_8g + 0x38) = 0.0f;
	}
	return;
}

// FUNCTION: SADX 0x0056bab0
void EV_MovePoint2(struct task *tp, float x, float y, float z, float s, float a)
{
	char *local_8;
	if (tp != 0)
	{
		local_8 = (char *)tp->twp->ewp;
		FUN_0056a200(tp);
		*(char *)(local_8 + 0x24) = 2;
		*(float *)(local_8 + 0x28) = x;
		*(float *)(local_8 + 0x2c) = y;
		*(float *)(local_8 + 0x30) = z;
		*(float *)(local_8 + 0x34) = s;
		*(float *)(local_8 + 0x38) = a;
	}
}

// FUNCTION: SADX 0x0056bb10
void EV_MoveRotation(struct task *tp, long x, long y, long z)
{
	if (tp != 0)
	{
		struct eventwk *local_8 = tp->twp->ewp;
		local_8->move.mode = 5;
		local_8->move.param.ang.x = x;
		local_8->move.param.ang.y = y;
		local_8->move.param.ang.z = z;
	}
}

// FUNCTION: SADX 0x0056bb50
void FUN_0056bb50(struct task *param_1)
{
	struct eventwk *local_8;
	if (param_1 != 0)
	{
		local_8 = param_1->twp->ewp;
		while (local_8->move.mode != 0)
		{
			FUN_0056aea0(1);
		}
	}
}

// FUNCTION: SADX 0x0056bcd0
void EV_CameraOff()
{
	struct EVINFO2 **local_8g = (struct EVINFO2 **)TH_GetWork(0);
	struct EV_CAMERA_W *local_cg = &evCameraW;
	if (local_cg->event == *local_8g)
	{
		local_cg->event = 0;
		CameraReleaseEventCamera();
	}
}

// STUB: SADX 0x0056bd10
void CalcEventCameraPers()
{
}

// STUB: SADX 0x0056bdc0
int HokanInt(int mode, int time, int count, int va, int vb)
{
	return (int)0;
}

// FUNCTION: SADX 0x0056be40
void CalcEventCamera()
{
	if (cameraTest == 0)
	{
		CalcEventCameraPos();
		CalcEventCameraAng();
		CalcEventCameraPers();
	}
	camera_twp->pos = evCameraW.pos;
	camera_twp->ang = evCameraW.ang;
}

// FUNCTION: SADX 0x0056c640
float HokanFloat(int mode, int time, int count, float va, float vb)
{
	float c;
	switch (mode)
	{
	case 0:
		c = (float)count / (float)time;
		break;
	case 1:
		c = (-njCos((count << 0xf) / time) + 1.0) / 2.0;
		break;
	}
	return (vb - va) * c + va;
}

// STUB: SADX 0x0056c6a0
int ExecCameraPath()
{
	return (int)0;
}

// FUNCTION: SADX 0x0056cab0
int FUN_0056cab0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
	float local_8;

	switch (param_1)
	{
	case 0:
		return (short)(param_5 - param_4) * param_3 / param_2 + param_4;
	case 1:
		local_8 = (-njCos(param_3 * 0x8000 / param_2) + 1.0) / 2.0;
		return (int)((short)(param_5 - param_4) * local_8 + 0.5) + param_4;
	}
	return 0;
}

// STUB: SADX 0x0056cb30
void CalcAng(struct NJS_POINT3 *pos, struct NJS_POINT3 *target, struct Angle3 *ang)
{
}

// FUNCTION: SADX 0x0056cbf0
void EV_CameraAng(int mode, int time, long x, long y, long z)
{
	struct EV_CAMERA_W *local_8;

	local_8 = &evCameraW;
	local_8->angHokanMode = (char)mode;
	local_8->newang.x = x;
	local_8->newang.y = y;
	local_8->newang.z = z;
	FUN_0056cc30(time);
}

// STUB: SADX 0x0056cc30
void FUN_0056cc30(int param_1)
{
}

// FUNCTION: SADX 0x0056cc80
void EV_CameraPos(int mode, int time, float x, float y, float z)
{
	struct EV_CAMERA_W *local_8 = &evCameraW;
	local_8->posHokanMode = (char)mode;
	local_8->newpos.x = x;
	local_8->newpos.y = y;
	local_8->newpos.z = z;
	FUN_0056ccc0(time);
}

// STUB: SADX 0x0056ccc0
void FUN_0056ccc0(int param_1)
{
}

// STUB: SADX 0x0056cd10
void EV_CameraPosORY(int mode, int time, struct task *tp, float x, float y, float z)
{
}

// FUNCTION: SADX 0x0056cde0
void FUN_0056cde0(void)
{
	struct EV_CAMERA_W *local_8 = &evCameraW;
	local_8->target.mode = 0;
}

// FUNCTION: SADX 0x0056ce00
void EV_CameraTargetPos(int mode, int time, float x, float y, float z, long az)
{
	struct EV_CAMERA_W *local_8 = &evCameraW;
	local_8->angHokanMode = mode;
	local_8->target.mode = 1;
	local_8->target.pos.x = x;
	local_8->target.pos.y = y;
	local_8->target.pos.z = z;
	local_8->newang.z = az;
	FUN_0056cc30(time);
}

// FUNCTION: SADX 0x0056ce50
void FUN_0056ce50(char param_1, int param_2, int param_3, float param_4, float param_5, float param_6, int param_7)
{
	struct EV_CAMERA_W *local_8;
	local_8 = &evCameraW;
	local_8->angHokanMode = param_1;
	local_8->target.mode = 2;
	local_8->target.obj = (struct task *)param_3;
	local_8->target.pos.x = param_4;
	local_8->target.pos.y = param_5;
	local_8->target.pos.z = param_6;
	local_8->newang.z = param_7;
	FUN_0056cc30(param_2);
}

// FUNCTION: SADX 0x0056ceb0
void EV_CameraChaseFree()
{
	struct EV_CAMERA_W *local_8 = &evCameraW;
	local_8->chase.mode = 0;
}

// STUB: SADX 0x0056cf40
void EV_CameraChaseRM(int mode, int time, struct task *tp, float height, long x0, long y0, long z0, float d0, long x1, long y1, long z1, float d1)
{
}

// FUNCTION: SADX 0x0056d010
void EV_CameraPerspective(int mode, int time, long ang)
{
	struct EV_CAMERA_W *local_8;
	local_8 = &evCameraW;
	local_8->pers.hokanMode = (char)mode;
	local_8->pers.time = (short)time;
	local_8->pers.count = 0;
	local_8->pers.oldang = local_8->pers.ang;
	local_8->pers.newang = (int)ang;
	if (time == 0)
		CalcEventCameraPers();
}

// STUB: SADX 0x0056d070
void EV_CameraPath(struct cpathtag *path, float speed)
{
}

// FUNCTION: SADX 0x0056d0b0
void FUN_0056d0b0(struct task *param_1, char *param_2)
{
	struct taskwk *local_8;
	if (param_1 != NULL)
	{
		local_8 = param_1->twp;
		FUN_005b30b0(local_8, param_2);
	}
}

// FUNCTION: SADX 0x0056d0e0
void EV_ClrFace(struct task *tp)
{
	struct taskwk *local_8;
	if (tp != 0)
	{
		local_8 = tp->twp;
		ClrEventFace(local_8);
	}
}

// FUNCTION: SADX 0x0056d110
void FUN_0056d110()
{
	long local_8g = Serif_Status();
	while (local_8g != 0 && local_8g != 5)
	{
		FUN_0056aea0(1);
		local_8g = Serif_Status();
	}
}

// FUNCTION: SADX 0x0056d140
void EV_SerifPlay(int id)
{
	FUN_0056d110();
	Serif_Play(id);
}

// FUNCTION: SADX 0x0056d160
void EV_SerifStop()
{
	Serif_Stop();
}
