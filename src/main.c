#include "decls.h"
#include <windows.h>
#include "advertise.h"
extern int DAT_05a92378;
extern unsigned char DAT_05ab834c;
extern float DAT_05ab4248;
extern int vsync_syoriOchiTaisakuFlgRq;
extern unsigned char SaveCount;
extern unsigned char SaveReady;
extern unsigned long gu32GameCnt;
extern unsigned long gu32LocalCnt;
extern unsigned char SaveExecFlag;
extern unsigned char TEXTURE_FLAG;
extern struct MSGC savemsgc;
extern Magic::RenderCore::Texture *MenuBackTex;
extern Magic::RenderCore::Texture *ExitTipsTex;
extern Magic::RenderCore::Texture *MenuTipsTex;
extern Magic::RenderCore::Texture *DCTitleTex;
extern Magic::RenderCore::Texture *DCTitleTex1;
extern Magic::RenderCore::Texture *NewExitTipTex;
extern unsigned long ulFrame;
extern unsigned long ulFrame_s;
void FUN_007d21b0(...);
void FUN_004cb840();
void FUN_0056a5d0();
void FUN_00573280(int param_1);
void FUN_004ade40();
extern char *AlertMsgBuf;
extern struct MSGC *pMsgDVD;
extern int YesNoDialog;
extern short ssEditorStatus;
extern float fog_table[128];
extern void voicevolresume();
extern void npSetZCompareMode(int flag);
extern void late_execCancel();
extern void BGM_RequestClear();
extern void Serif_RequestClear();
extern int dsStop_all();
extern void StopPCM(int ch);
extern void wmastop(int ch);
extern void Draw_Reset();
extern void InitMemory();
extern void InitTask();
extern void ReleaseModule(unsigned long u32ModuleType);
extern void l_edit_Init();
extern void ___njFogEnable();
extern "C" void srand(unsigned int param_1);
extern void MSG_Disp(struct MSGC *msgc);
extern long ulGlobalMode;
extern long GD_Door_Open;
void FUN_004addf0();
void ADX_Init();
int le_load_stagelight();
void NH_MSG_Close(struct MSGC *msgc);
extern void *jimakubuf;
extern int DAT_05b3e06c;
extern int jimakucnt;
extern struct MSGC jimakumsgc;

// DIFF: frame: the original frame has 12 more bytes; their source is unknown.
// FUNCTION: SADX 0x004abe70
void _prolog()
{
	njUserInit();
	mesdatareserve = 0;
	FUN_005b5aa0();
	if (!DCTitleTex)
	{
		SOCFileStream local_b4;

		if (local_b4.ReadFile("system\\DC\\DC_Title2.dds"))
		{
			DCTitleTex = new Magic::RenderCore::Texture;
			DCTitleTex->Load(local_b4.GetBuffer(), 1, local_b4.GetSize(), 0, 1, 0);
		}
	}
	if (!DCTitleTex1)
	{
		SOCFileStream local_bc;

		if (local_bc.ReadFile("system\\DC\\DC_Title0.dds"))
		{
			DCTitleTex1 = new Magic::RenderCore::Texture;
			DCTitleTex1->Load(local_bc.GetBuffer(), 1, local_bc.GetSize(), 0, 1, 0);
		}
	}
	npSetZCompareMode(1);

	const int local_a0h = 45;
	const int local_ac = 16;
	const int local_50p = 356;
	int local_9c = 0;
	int local_54h = 0;
	int local_a4k = 0;
	int local_a8i = 0;
	int local_98g[16] = { 0 };

	while (1)
	{
		MSG local_d8;

		if (giExit)
			break;
		if (PeekMessageA(&local_d8, 0, 0, 0, 1))
		{
			TranslateMessage(&local_d8);
			DispatchMessageA(&local_d8);
		}
		else if (DAT_05a92378 || !DAT_05ab834c)
		{
			FUN_004b5ad0();
			local_54h = FUN_0041a800()->TimeGetTime();
			if (local_9c)
			{
				local_a8i -= local_98g[local_a4k];
				local_98g[local_a4k] = local_54h - local_9c;
				local_a8i += local_98g[local_a4k];
				local_a4k++;
				if (local_a4k == 16)
					local_a4k = 0;
			}
			local_9c = local_54h;
			DAT_05ab4248 = 16000.0 / local_a8i;
			if (UNKNOWN_CONDITION)
			{
				UNKNOWN_NO_CODE();
			}
			vsync_syoriOchiTaisakuFlgRq = 1;
			FUN_007d21b0();
			input_padUpdate();
			if (!DAT_05a92378)
			{
				FUN_00422e20();
				FUN_00422e70();
				continue;
			}
			gc_draw_start();
			FUN_004a27c0();
			FUN_00422560(3);
			njUserMain();
			dsSoundServer();
			if ((gFogEmu.u8Emulation & 2) >> 1 && gFogEmu.u8Emulation & 1 && gu8FogEnbale)
			{
				FUN_00573280(0);
				FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
			}
			late_exec();
			if ((gFogEmu.u8Emulation & 2) >> 1 && gFogEmu.u8Emulation & 1 && gu8FogEnbale)
				FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
			if (SaveReady)
			{
				SaveCount++;
				now_saving = 1;
				SaveExecFlag = 1;
			}
			if (now_saving == 1 || now_saving == -1)
			{
				UNKNOWN_NO_CODE();
			}
			else if (TEXTURE_FLAG)
			{
				NH_MSG_Close(&savemsgc);
				TEXTURE_FLAG = 0;
			}
			if (YesNoDialog)
				DialogDisplay();
			MSG_Disp2();
			drawmouseshot();
			FUN_0056a5d0();
			MSG_ReleaseTexture2();
			gc_draw_end();
			FUN_004cb840();
			if (SaveExecFlag)
			{
				SaveExecFlag = 0;
				FUN_00503160();
			}
			if (now_saving == 0)
			{
				if (TEXTURE_FLAG)
				{
					NH_MSG_Close(&savemsgc);
					TEXTURE_FLAG = 0;
				}
				if (pause_flg == 2)
					pause_flg = 1;
			}
			gu32GameCnt++;
			if (ssGameMode != 16)
				gu32LocalCnt++;
			if (KeyCtrlGetOn() & 0x44 && KeyGetOn(0x3d))
				giExit = 1;
		}
		else if (DAT_05ab834c)
			g_pSOCRender->FUN_004207c0();
	}
	if (MenuBackTex)
	{
		delete MenuBackTex;
		MenuBackTex = 0;
	}
	if (MenuTipsTex)
	{
		PopDrawTexture(MenuTipsTex);
		delete MenuTipsTex;
		MenuTipsTex = 0;
	}
	if (ButtonTex)
	{
		FUN_004b5e70(&ButtonTex);
		PopDrawTexture(ButtonTex);
		delete ButtonTex;
		ButtonTex = 0;
	}
	if (ExitTipsTex)
	{
		PopDrawTexture(ExitTipsTex);
		delete ExitTipsTex;
		ExitTipsTex = 0;
	}
	if (DCTitleTex)
	{
		PopDrawTexture(DCTitleTex);
		delete DCTitleTex;
		DCTitleTex = 0;
	}
	if (DCTitleTex1)
	{
		PopDrawTexture(DCTitleTex1);
		delete DCTitleTex1;
		DCTitleTex1 = 0;
	}
	if (NewFileTex1)
	{
		PopDrawTexture(NewFileTex1);
		delete NewFileTex1;
		NewFileTex1 = 0;
	}
	if (NewFileTex2)
	{
		PopDrawTexture(NewFileTex2);
		delete NewFileTex2;
		NewFileTex2 = 0;
	}
	if (NewExitTipTex)
	{
		PopDrawTexture(NewExitTipTex);
		delete NewExitTipTex;
		NewExitTipTex = 0;
	}
	njDirectReleaseAll();
	if (InGameGear)
		FUN_007f2150();
	FUN_004adc90();
}

// FUNCTION: SADX 0x004ac820
void DialogJimakuInit()
{
	if (jimakubuf == 0)
	{
		jimakubuf = syMalloc(0x40040);
		DAT_05b3e06c = 0;
		NH_MSG_Open(&jimakumsgc, 0x40, 0x190, 0x200, 0x28, 0xd0000030, (char *)jimakubuf);
		jimakumsgc.sx = 0;
		jimakumsgc.sy = 0;
		jimakumsgc.bc.color = 0x80000000;
		jimakucnt = 1;
	}
}

// FUNCTION: SADX 0x004ac8a0
void DialogJimakuEnd()
{
	if (jimakucnt > 0)
	{
		jimakucnt = jimakucnt - 1;
	}
	if (jimakubuf != 0 && jimakucnt == 0)
	{
		NH_MSG_Close(&jimakumsgc);
		syFree((void *)jimakubuf);
		jimakubuf = 0;
	}
}

// FUNCTION: SADX 0x004ac900
void DialogJimakuPut(char *str)
{
	if (!jimakubuf)
	{
		return;
	}
	if (!str)
	{
		return;
	}
	if (!*str)
	{
		return;
	}
	jimakucnt = 2;
	if ((char *)DAT_05b3e06c != str)
	{
		MSG_Cls(&jimakumsgc);
		MSG_Puts(&jimakumsgc, str);
		MSG_LoadTexture(&jimakumsgc);
		DAT_05b3e06c = (int)str;
	}
	MSG_Disp(&jimakumsgc);
}

// FUNCTION: SADX 0x004ac980
void njUserInit()
{
	FUN_004addf0();
	ulGlobalMode = 0;
	ADX_Init();
	GD_Door_Open = 0;
	le_load_stagelight();
}

// FUNCTION: SADX 0x004adc90
void FUN_004adc90(void)
{
	EndPlaySound();
	Clear();
}

// FUNCTION: SADX 0x004adca0
void Clear()
{
	ReleaseTextureForEachGameMode();
	ReleaseAllPlayersTexture();
	njExitTexture();
}

// FUNCTION: SADX 0x004adcc0
void Reset()
{
	unsigned int local_8;
	voicevolresume();
	npSetZCompareMode(1);
	pdVibMxStop(0);
	YesNoDialog = 0;
	ssEditorStatus = 0;
	late_execCancel();
	BGM_RequestClear();
	Serif_RequestClear();
	dsStop_all();
	StopPCM(-1);
	wmastop(0);
	wmastop(1);
	Draw_Reset();
	MSG_Disp(0);
	InitMemory();
	InitTask();
	for (local_8 = 0; local_8 <= 9; local_8++)
	{
		ReleaseModule(local_8);
	}
	l_edit_Init();
	if (AlertMsgBuf != 0)
	{
		syFree(AlertMsgBuf);
		AlertMsgBuf = 0;
	}
	if (pMsgDVD != 0)
	{
		syFree(pMsgDVD);
		pMsgDVD = 0;
	}
	FUN_005b5aa0(-1);
	FUN_005b5aa0(0xff12);
	FUN_005b5aa0(fog_table);
	FUN_005b5aa0(fog_table);
	___njFogEnable();
	srand(0xdead0cab);
}

// FUNCTION: SADX 0x004addf0
void FUN_004addf0()
{
	ulFrame_s = 0;
	ulFrame = ulFrame_s;
	InitSystemTV();
	FUN_007d21b0(0);
	dsInitInt(1, 1);
	FUN_004ade40();
	Reset();
	input_reset();
}
