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

// STUB: SADX 0x00573590
long SegaLogo()
{
	return (long)0;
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

// STUB: SADX 0x00573790
void dsGoDemoLoop()
{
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

// STUB: SADX 0x00573a50
int dsReturnCheck()
{
	return (int)0;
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

// STUB: SADX 0x00573b50
void DisplayLogo(unsigned char index)
{
}
