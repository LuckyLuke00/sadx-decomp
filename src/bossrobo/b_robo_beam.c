#include "decls.h"
long CheckRangeOut(struct task *pTask);
static void dispTrackBeam(struct task *pTask);
void init();
void FUN_006dfc40();
extern int DAT_060bd114;
extern float DAT_060bd118;
extern int DAT_060bcfe0;
extern union NJS_COLOR zanzo_c[18];
extern int nBeamStart;
extern int nAfterImage;
extern int flagLockOn;
long chkColli();
extern enum ROBO_BEAM_MODE nBeamMode;
extern struct NJS_POINT3 *pPosOrigin;

// FUNCTION: SADX 0x006df690
void RoboBeam_Init(struct NJS_POINT3 *pPos, struct NJS_POINT3 *pVec, long *pAng)
{
	int var1;
	DAT_060bd118 = 0.0f;
	nBeamMode = (enum ROBO_BEAM_MODE)0;
	nBeamStart = 0;
	nAfterImage = 0;
	pPosOrigin = pPos;
	DAT_060bd114 = (int)pVec;
	DAT_060bcfe0 = (int)pAng;
	for (var1 = 0; var1 < 18; var1++)
		zanzo_c[var1].color = 0xc0c000;
}

// FUNCTION: SADX 0x006df730
void RoboBeam_Exit()
{
	pPosOrigin = 0;
}

// FUNCTION: SADX 0x006df740
void RoboBeam_SetMode(enum ROBO_BEAM_MODE nMode)
{
	nBeamMode = nMode;
}

// FUNCTION: SADX 0x006df8d0
long RoboBeam_ChkLockOn()
{
	if ((flagLockOn & 1) != 0)
	{
		return 1;
	}
	if ((flagLockOn & 2) == 0)
	{
		if (chkColli() != 0)
		{
			flagLockOn |= 1;
			return 1;
		}
	}
	return 0;
}

// STUB: SADX 0x006df900
void init()
{
}

// FUNCTION: SADX 0x006dfc40
void FUN_006dfc40()
{
	nBeamStart++;
	if (nBeamStart >= 9)
	{
		nBeamStart = 0;
	}
	nAfterImage++;
	if (nAfterImage >= 8)
	{
		nAfterImage = 8;
	}
}

#pragma optimize("", off)
// STUB: SADX 0x006dfdf0
static void dispTrackBeam(struct task *pTask)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x006dfef0
void execTrackBeam(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;

	var1->wtimer++;
	if (var1->wtimer >= 0x2d)
	{
		FreeTask(pTask);
		return;
	}
	dispTrackBeam(pTask);
	CheckRangeOut(pTask);
}

// STUB: SADX 0x006e0100
void FUN_006e0100()
{
}
