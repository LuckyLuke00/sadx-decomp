#include "decls.h"
#include <stdio.h>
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
extern const char DAT_0098bcd8[];
extern const char DAT_0098bdf8[];
extern unsigned char *DAT_05ccdf0c;
long GetGGName(char *pString, unsigned char u8No);

// STUB: SADX 0x0056f4b0
long isCheckGGApper_Mission()
{
	return (long)0;
}

// FUNCTION: SADX 0x0056f5b0
unsigned char GetGGClearNum(long s32Emblem, long s32Mission)
{
	signed char local_9;
	unsigned char *local_8g;

	local_9 = 0;
	local_8g = u8EmblemTbl;
	while (*local_8g != 0)
	{
		local_9 += *local_8g <= s32Emblem;
		local_8g++;
	}
	local_8g = u8MissionTbl;
	while (*local_8g != 0)
	{
		local_9 += *local_8g <= s32Mission;
		local_8g++;
	}
	return local_9;
}

// DIFF: code: an index one below u8MessageNoTbl shows the variable in front of it, and that one belongs to another file.
// FUNCTION: SADX 0x0056f630
long isCheckGGApper_Emblem()
{
	int local_18;
	int local_14;
	unsigned char *local_10;
	long local_ci;
	unsigned char *local_8g;

	if (gu8flgPlayingMetalSonic != 0)
	{
		DAT_05ccdf0c = 0;
		return 0;
	}
	local_ci = GetTotalNumberEmblem(SaveData);
	local_14 = FUN_0056f450();
	gu8DispMessageTbl[3] = 0xff;
	gu8DispMessageTbl[2] = gu8DispMessageTbl[3];
	gu8DispMessageTbl[1] = gu8DispMessageTbl[2];
	gu8DispMessageTbl[0] = gu8DispMessageTbl[1];
	local_8g = gu8DispMessageTbl;
	local_10 = u8EmblemTbl;
	while (*local_10 != 0)
	{
		if (*local_10 == local_ci)
		{
			*local_8g = u8MessageNoTbl[GetGGClearNum(local_ci, local_14) - 1];
			local_8g++;
			break;
		}
		local_10++;
	}
	if (local_ci >= 0x82)
	{
		*local_8g = u8MessageNoTbl[0xc];
		local_8g++;
	}
	if (local_ci >= 0x82 && local_14 >= 0x3c)
	{
		*local_8g = u8MessageNoTbl[0xb];
		local_8g++;
	}
	if (local_8g == gu8DispMessageTbl)
	{
		local_18 = 0;
		DAT_05ccdf0c = 0;
	}
	else
	{
		local_18 = 1;
		DAT_05ccdf0c = gu8DispMessageTbl;
	}
	return local_18;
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

// FUNCTION: SADX 0x0056f860
void GGMessageMain(struct task *tp)
{
	struct taskwk *local_110;
	char c8Msg[256];

	local_110 = tp->twp;
	switch (local_110->mode)
	{
	case 0:
		NH_MSG_Close(&DAT_05ccdec0);
		MSG_ReleaseTexture2();
		if (DAT_05ccdebc != 0)
		{
			syFree(DAT_05ccdebc);
			DAT_05ccdebc = 0;
		}
		DAT_05ccdebc = syMalloc(0x40040);
		if (*DAT_05ccdf0c == 0)
		{
			NH_MSG_Open(&DAT_05ccdec0, 0x46, 0x168, 0x1f4, 0x34, 0xd0000004, (char *)DAT_05ccdebc);
		}
		else
		{
			NH_MSG_Open(&DAT_05ccdec0, 0x46, 0x168, 0x1f4, 0x50, 0xd0000004, (char *)DAT_05ccdebc);
		}
		DAT_05ccdec0.bc.argb.a = 0;
		DAT_05ccdec0.fc.argb.a = DAT_05ccdec0.bc.argb.a;
		DAT_05ccdec0.bc.argb.r = 0;
		DAT_05ccdec0.bc.argb.g = 0;
		DAT_05ccdec0.bc.argb.b = 0x80;
		if (GetGGName(c8Msg, *DAT_05ccdf0c) == 0)
		{
			local_110->mode = 4;
			return;
		}
		else
		{
			dsPlay_oneshot(0xc, 0, 0, 0);
		}
		MSG_Cls(&DAT_05ccdec0);
		MSG_Puts(&DAT_05ccdec0, c8Msg);
		MSG_LoadTexture2(&DAT_05ccdec0);
		local_110->mode = 1;
		break;
	case 1:
		if (DAT_05ccdec0.bc.argb.a < 0x80)
		{
			DAT_05ccdec0.bc.argb.a += 4;
			DAT_05ccdec0.fc.argb.a += 7;
		}
		else
		{
			local_110->btimer = 0x78;
			local_110->mode = 2;
		}
		break;
	case 2:
		if (local_110->btimer == 0)
		{
			if ((per[0]->x1 | per[0]->on | per[0]->y1) != 0)
			{
				local_110->mode = 3;
			}
		}
		else
		{
			local_110->btimer--;
		}
		break;
	case 3:
		if (DAT_05ccdec0.bc.argb.a > 0)
		{
			DAT_05ccdec0.bc.argb.a -= 4;
			DAT_05ccdec0.fc.argb.a -= 7;
		}
		else
		{
			DAT_05ccdf0c++;
			if (*DAT_05ccdf0c == 0xff)
			{
				local_110->mode = 4;
			}
			else
			{
				local_110->mode = 0;
			}
		}
		break;
	case 4:
		FreeTask(tp);
		if ((ssStageNumber << 8 | ssActNumber) != 0x902 && ulGlobalMode != 0x16)
		{
			CameraReleaseEventCamera();
			if ((ssStageNumber << 8 | ssActNumber) == 0x300)
			{
				CameraSetEventCamera(0x31, 0);
			}
		}
		gu8GGFlag = 0;
		return;
	}
	MSG_Disp(&DAT_05ccdec0);
}

// FUNCTION: SADX 0x0056fb80
long GetGGName(char *pString, unsigned char u8No)
{
	if (DAT_05ccdf0c == 0)
	{
		return 0;
	}
	else if (u8No == 0)
	{
		switch (Language)
		{
		case 0:
			sprintf(pString, "%s", DAT_0098bcd8);
			break;
		case 1:
			sprintf(pString, "%s", gc8MetalSonic_Eng);
			break;
		case 4:
			sprintf(pString, "%s", gc8MetalSonic_Ger);
			break;
		case 2:
			sprintf(pString, "%s", gc8MetalSonic_Fre);
			break;
		case 3:
			sprintf(pString, "%s", gc8MetalSonic_Spa);
			break;
		default:
			sprintf(pString, "%s", DAT_0098bcd8);
		}
	}
	else
	{
		switch (Language)
		{
		case 0:
			sprintf(pString, DAT_0098bdf8, gc8GGName_Jap[u8No - 1]);
			break;
		case 1:
			sprintf(pString, gc8GGMsg_Eng, gc8GGName_Pal[u8No - 1]);
			break;
		case 4:
			sprintf(pString, gc8GGMsg_Ger, gc8GGName_Pal[u8No - 1]);
			break;
		case 2:
			sprintf(pString, gc8GGMsg_Fre, gc8GGName_Pal[u8No - 1]);
			break;
		case 3:
			sprintf(pString, gc8GGMsg_Spa, gc8GGName_Pal[u8No - 1]);
			break;
		default:
			sprintf(pString, DAT_0098bdf8, gc8GGName_Pal[u8No - 1]);
		}
		return 0;
	}
	return 1;
}
