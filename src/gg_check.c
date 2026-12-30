#include "decls.h"
extern short ssStageNumber;
extern short ssActNumber;
extern long ulGlobalMode;
void CameraSetEventCameraFunc(void (*fnCamera)(struct _OBJ_CAMERAPARAM *), unsigned char ucAdjustType, signed char scCameraDirect);
void CameraStay(struct _OBJ_CAMERAPARAM *pParam);
void GGMessageMain(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
extern void NH_MSG_Close(struct MSGC *msgc);
extern void MSG_ReleaseTexture2();
extern void MSG_Disp(struct MSGC *msgc);
extern void *DAT_05ccdebc;
extern struct MSGC DAT_05ccdec0;
void GGMessageDest(struct task *tp);
extern unsigned char gu8GGFlag;

// STUB: SADX 0x0056f4b0
long isCheckGGApper_Mission()
{
	return (long)0;
}

// STUB: SADX 0x0056f5b0
unsigned char GetGGClearNum(long s32Emblem, long s32Mission)
{
	return (unsigned char)0;
}

// STUB: SADX 0x0056f630
long isCheckGGApper_Emblem()
{
	return (long)0;
}

// FUNCTION: SADX 0x0056f770
long InitGGMessage()
{
	struct task *local_cg;
	struct taskwk *local_8g;
	gu8GGFlag = 0;
	local_cg = CreateElementalTask(2, 8, GGMessageMain);
	if (local_cg == 0)
	{
		return 0;
	}
	local_8g = local_cg->twp;
	local_8g->mode = 0;
	gu8GGFlag = 1;
	local_cg->dest = GGMessageDest;
	if ((ssStageNumber << 8 | ssActNumber) != 0x902 && ulGlobalMode != 0x16)
	{
		CameraSetEventCameraFunc(CameraStay, 0, 0);
	}
	return 1;
}

// FUNCTION: SADX 0x0056f800
void GGMessageDest(struct task *tp)
{
	if (DAT_05ccdebc != 0)
	{
		syFree(DAT_05ccdebc);
		DAT_05ccdebc = 0;
	}
	NH_MSG_Close(&DAT_05ccdec0);
	MSG_ReleaseTexture2();
	MSG_Disp(0);
	gu8GGFlag = 0;
}

// FUNCTION: SADX 0x0056f850
unsigned char isGGMessageEnable()
{
	return gu8GGFlag;
}

// STUB: SADX 0x0056f860
void GGMessageMain(struct task *tp)
{
}

// STUB: SADX 0x0056fb80
long GetGGName(char *pString, unsigned char u8No)
{
	return (long)0;
}
