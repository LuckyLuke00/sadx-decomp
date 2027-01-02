#include "decls.h"
#include "sg_sd.h"
extern volatile int vsync_const;
extern int loop_const;
extern int loop_count;
extern struct NES_LIB_PARAM nesparam;
extern int DAT_05b9d858;
extern float DAT_05b9d85c;

// FUNCTION: SADX 0x004cb7d0
void dsInitInt(int vsync, int loop)
{

	vsync_const = vsync;
	loop_const = loop;
	loop_count = 0;
	switch (vsync)
	{
	case 1:
		njSetWaitVsyncCount(nesparam.Count);
		break;
	case 2:
		if (nesparam.Count == 1)
		{
			njSetWaitVsyncCount(2);
		}
		break;
	}
	njSetVSyncFunction(dsVSyncServer);
}

// FUNCTION: SADX 0x004cb840
void FUN_004cb840()
{
	unsigned int local_10;
	unsigned long local_ci;
	unsigned int local_8g;

	if (gu8FrameRecalcFlag != 0)
	{
		vsync_syoriOchi = nesparam.Count - 1;
		gu8FrameRecalcFlag = 0;
	}
	else
	{
		local_ci = syTmrGetCount();
		local_10 = FUN_004230f0(syTmrDiffCount(DAT_05b9d858, local_ci));
		DAT_05b9d858 = local_ci;
		DAT_05b9d85c = local_10 * 60.5f / 1000000.0f - 1.0f + DAT_05b9d85c;
		if (DAT_05b9d85c < 0.0f)
		{
			DAT_05b9d85c = 0.0f;
		}
		local_8g = (unsigned long)DAT_05b9d85c;
		DAT_05b9d85c -= local_8g;
		vsync_syoriOchi = local_8g;
	}
	vsync_syoriOchiTaisakuFlg = vsync_syoriOchiTaisakuFlgRq;
	vsync_syoriOchiTaisakuFlgRq = 0;
	if (pause_flg == 0 || pause_flg == 3)
	{
		_neExecServer();
		_neDoneRender();
		_neSwapBuffers();
		_neRenderClear();
		_neBeforeRender();
		if (pause_flg != 0)
		{
			pause_flg--;
		}
	}
	else
	{
		_neExecServer();
		_neDoneRender();
		_neRenderClear();
		_neBeforeRender();
	}
	_neWaitVsync();
}

// FUNCTION: SADX 0x004cb9b0
void dsVSyncServer()
{
	sdSysServer();
	CheckSoftResetTiming();
}
