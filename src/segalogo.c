#include "decls.h"
extern void SeqSetFlag(long no);
extern unsigned char flgPlayingSuperSonic;
void SeqSetFlag(long no);
extern int GB_demomode;
extern int DAT_05cd0f1c;
extern int sl_timer;
extern char DAT_0098c030[11];
extern int GB_endflag;
extern int GB_demoevent;
extern long DemoStage;
extern int GB_playnum;

// FUNCTION: SADX 0x005734b0
void InitSegaLogo()
{
	union NJS_COLOR col;
	InitMemory();
	InitTask();
	dsSetFade(0);
	___njSetBackColor(0, 0, 0);
	texLoadTexturePvmFile(DAT_0098c030, &texlist_segalogo);
	DAT_05cd0f1c = 0x10;
	sl_timer = 0;
	dsInitInt(1, 1);
	njSetWaitVsyncCount(1);
	col.argb.a = 0;
	col.argb.r = 0;
	col.argb.g = 0;
	col.argb.b = 0;
	SetOffsetColor(&col);
	ghInitPvrTexture();
	FUN_007d21b0((void *)3);
}

// FUNCTION: SADX 0x00573550
void InitDemoSequence()
{
	InitSegaLogo();
	DemoStage = 0;
	GB_demomode = 0;
	GB_demoevent = 0;
	GB_playnum = 0;
	CreateInitData();
}

// FUNCTION: SADX 0x00573590
long SegaLogo()
{
	LoopTask();
	switch (DAT_05cd0f1c)
	{
	case 1:
		if (sl_timer++ > 0x96)
		{
			sl_timer = 0x28;
			DAT_05cd0f1c = 2;
		}
		FlagHiresoWaku = 1;
		DisplayLogo(0);
		break;
	case 2:
		if (sl_timer-- <= 0)
		{
			sl_timer = 0;
			DAT_05cd0f1c = 0x10;
		}
		DisplayLogo(0);
		break;
	case 0x10:
		if (sl_timer++ > 0x96)
		{
			sl_timer = 0x28;
			DAT_05cd0f1c = 0x11;
		}
		DisplayLogo(0xc);
		break;
	case 0x11:
		if (sl_timer-- <= 0)
		{
			sl_timer = 0;
			DAT_05cd0f1c = 0xf;
		}
		DisplayLogo(0xc);
		break;
	case 0xf:
		DAT_05cd0f1c = 0;
		late_ReleaseTexture(&texlist_segalogo);
		FlagHiresoWaku = 0;
		switch (DemoStage)
		{
		case 0:
		case 6:
			return 3;
		}
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x00573740
void FUN_00573740(void)
{
	SeqSetFlag(0xa6);
	SeqSetFlag(0x119);
	if (GB_demoevent < 0)
	{
		SeqSetFlag(0x189);
	}
	SeqSetFlag(0x1d0);
	flgPlayingSuperSonic = 0;
}

// FUNCTION: SADX 0x00573790
void dsGoDemoLoop()
{
	short local_10;
	short local_ci;
	short local_8g;

	local_10 = demotbl[DemoStage][0];
	local_ci = demotbl[DemoStage][1];
	local_8g = demotbl[DemoStage][2];
	GB_demoevent = demotbl[DemoStage][3];
	GB_demomode = 1;
	InitScore();
	SeqInit();
	FUN_00573740();
	DemoPause = 2;
	DemoStage++;
	if (DemoStage >= 6)
	{
		DemoStage = 0;
	}
	SetStageNumber((unsigned char)local_10, (unsigned char)local_ci);
	SetPlayerNumberForGame((unsigned short)local_8g);
	score_display = -1;
	if (GB_demoevent < 0)
	{
		switch (local_8g)
		{
		case 0:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
			DemoInput();
			break;
		default:
			return;
		}
		switch (local_8g)
		{
		case 0:
			if (TV_System == 1)
			{
				LoadFile("K_SONIC_PAL.bin", DemoDataPtr);
				return;
			}
			else
			{
				LoadFile("K_SONIC.bin", DemoDataPtr);
				return;
			}
		case 2:
			LoadFile("K_MILES.bin", DemoDataPtr);
			return;
		case 3:
			LoadFile("K_KNUCK.bin", DemoDataPtr);
			return;
		case 5:
			LoadFile("K_AMY.bin", DemoDataPtr);
			return;
		case 6:
			LoadFile("K_E102.bin", DemoDataPtr);
			return;
		case 7:
			if (TV_System == 1)
			{
				LoadFile("K_BIG_PAL.bin", DemoDataPtr);
				return;
				break;
			}
			LoadFile("K_BIG.bin", DemoDataPtr);
		}
	}
}

// FUNCTION: SADX 0x005739a0
void dsInitTitle()
{
	union NJS_COLOR col;
	InitMemory();
	InitTask();
	GB_demomode = 0;
	GB_demoevent = 0;
	GB_endflag = 0;
	DemoFlag = 0;
	DemoPause = 0;
	ClearDownload();
	score_display = 0;
	pause_flg = 0;
	SeqStop();
	evfade = 0;
	SAVDAT = SaveData[0];
	ExtractLoadData();
	col.argb.a = 0;
	col.argb.r = 0;
	col.argb.g = 0;
	col.argb.b = 0;
	SetOffsetColor(&col);
	SetStageNumber(0, 0);
}

// FUNCTION: SADX 0x00573a50
int dsReturnCheck()
{
	if (DemoPause == 2)
	{
		if (UNKNOWN_CONDITION)
		{
			dsGoDemoLoop();
			pause_flg = 1;
			if (InitGame() == 1)
			{
				return 5;
			}
			else
			{
				return 4;
			}
		}
		else
		{
			if (DemoStage == 0)
			{
				MsMovie(0);
			}
			return 0;
		}
	}
	if (UNKNOWN_CONDITION)
	{
		DemoStage++;
		if (DemoStage >= 6)
		{
			DemoStage = 0;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00573ad0
void GM_WaitEventDemo(struct task *tp)
{
	tp->exec = GM_WaitEventDemo_exec;
	ADX_Close();
	EV_Load2(GB_demoevent);
	EV_Exec2();
	if (tp->exec != GM_WaitEventDemo_exec)
	{
		CreateElementalTask(0, 0, GM_WaitEventDemo_exec);
	}
}

// FUNCTION: SADX 0x00573b20
void GM_WaitEventDemo_exec(struct task *tp)
{
	if (EV_CheckCansel() == 0)
	{
		FreeTask(tp);
		DemoInputDestructor();
		GB_endflag = 0xffffffff;
	}
}

// FUNCTION: SADX 0x00573b50
void DisplayLogo(unsigned char index)
{
	signed char local_7g;
	signed char local_6j;
	unsigned char local_5;

	___njSetTexture(&texlist_segalogo);
	ghSetPvrTexMaterial(-1);
	ghDefaultBlendingMode();
	local_5 = (unsigned char)(sl_timer <= 32.0f ? sl_timer / 32.0f * 255.0f : 255.0f);
	ghSetPvrTexBaseColor(local_5 << 0x18 | 0xffffff);
	for (local_7g = 0; local_7g < 2; local_7g++)
	{
		for (local_6j = 0; local_6j < 3; local_6j++)
		{
			ghDrawPvrTextureS(index + local_7g * 3 + local_6j, (float)(local_6j * 256.0f + -64.0f) * ScreenRaitoX, (float)(local_7g * 256.0f + -16.0f) * ScreenRaitoY, 1.1f, ScreenRaitoX, ScreenRaitoY);
		}
	}
	ds_DrawBoxFill2D(0.0f, 0.0f, ScreenRaitoX * 640.0f, ScreenRaitoY * 480.0f, -11.0f, ghPvrVertex[0].col);
}
