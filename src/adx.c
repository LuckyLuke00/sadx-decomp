#include "decls.h"
#include <windows.h>
extern int BgmRound;
extern int BgmBackup;
extern unsigned char JinglePlayingFlag;
extern int ADX_SERIF_FLAG;
extern int SerifNo;
extern int ADX_BGM_FLAG;
extern int BgmNo;
extern int BgmLast;
extern int SerifStat;
extern int BgmStat;
extern struct task *ADXtaskP;

long wmaplay(char *filename, int flag);
int wmaplay2(char *param_1);
int wmastat2();
int wmaplayloop();
int wmaplaystat();
void FUN_004f6250(unsigned int param_1);
int FUN_004f6280();

struct DAT_025da870_0
{
	char *fname;
	int loopflag;
};

// GLOBAL: SADX 0x025da870
struct DAT_025da870_0 adx_bgm_table[125] = {
	{ "advamy", 1 },
	{ "advbig", 1 },
	{ "adve102", 1 },
	{ "advknkls", 1 },
	{ "advmiles", 1 },
	{ "advsonic", 1 },
	{ "amy", 0 },
	{ "big", 0 },
	{ "bossall", 1 },
	{ "bosse101", 1 },
	{ "bossevnt", 1 },
	{ "bosstrgt", 1 },
	{ "casino1", 1 },
	{ "casino2", 1 },
	{ "casino3", 1 },
	{ "casino4", 1 },
	{ "chao", 1 },
	{ "chaogoal", 0 },
	{ "chaohall", 1 },
	{ "chaorace", 1 },
	{ "chaos", 1 },
	{ "chaos_6", 1 },
	{ "chaos_p1", 1 },
	{ "chaos_p2", 1 },
	{ "charactr", 1 },
	{ "circuit", 1 },
	{ "continue", 0 },
	{ "e102", 0 },
	{ "ecoast1", 1 },
	{ "ecoast2", 1 },
	{ "ecoast3", 1 },
	{ "egcarer1", 1 },
	{ "egcarer2", 1 },
	{ "eggman", 1 },
	{ "eggmbl23", 1 },
	{ "eggrobo", 1 },
	{ "evtbgm00", 1 },
	{ "evtbgm01", 1 },
	{ "evtbgm02", 1 },
	{ "evtbgm03", 0 },
	{ "evtbgm04", 0 },
	{ "evtbgm05", 0 },
	{ "finaleg1", 1 },
	{ "finaleg2", 1 },
	{ "fishget", 0 },
	{ "fishing", 1 },
	{ "fishmiss", 0 },
	{ "hammer", 1 },
	{ "highway1", 1 },
	{ "highway2", 0 },
	{ "highway3", 1 },
	{ "hurryup", 1 },
	{ "icecap1", 1 },
	{ "icecap2", 1 },
	{ "icecap3", 1 },
	{ "invncibl", 0 },
	{ "item1", 0 },
	{ "jingle_1", 1 },
	{ "jingle_2", 1 },
	{ "jingle_3", 1 },
	{ "jingle_4", 1 },
	{ "jingle_5", 1 },
	{ "KNUCKLES", 0 },
	{ "lstwrld1", 1 },
	{ "lstwrld2", 1 },
	{ "lstwrld3", 1 },
	{ "mainthem", 0 },
	{ "mstcln", 1 },
	{ "nights_a", 0 },
	{ "nights_k", 0 },
	{ "nights_s", 0 },
	{ "one_up", 0 },
	{ "option", 1 },
	{ "redmntn1", 1 },
	{ "redmntn2", 1 },
	{ "rndclear", 0 },
	{ "s_square", 1 },
	{ "sandhill", 1 },
	{ "scramble", 1 },
	{ "shelter1", 1 },
	{ "shelter2", 1 },
	{ "skydeck1", 1 },
	{ "skydeck2", 1 },
	{ "sonic", 0 },
	{ "sonic_cd", 0 },
	{ "speedup", 0 },
	{ "sprsonic", 1 },
	{ "ssracing", 0 },
	{ "tails", 0 },
	{ "theamy", 1 },
	{ "thebig", 1 },
	{ "thee102", 1 },
	{ "theknkls", 1 },
	{ "themiles", 1 },
	{ "thesonic", 1 },
	{ "tical", 1 },
	{ "timer", 0 },
	{ "titl_egg", 0 },
	{ "titl_mr1", 0 },
	{ "titl_mr2", 0 },
	{ "titl_ss", 0 },
	{ "title", 0 },
	{ "title2", 0 },
	{ "trial", 1 },
	{ "twnklpk1", 1 },
	{ "twnklpk2", 1 },
	{ "twnklpk3", 1 },
	{ "wndyvly1", 1 },
	{ "wndyvly2", 1 },
	{ "wndyvly3", 1 },
	{ "MSTART_44", 0 },
	{ "MCLEAR_44", 0 },
	{ "chao_k_net_fine", 0 },
	{ "chao_g_iede", 1 },
	{ "chao_r_e", 1 },
	{ "c_btl_cv", 1 },
	{ "chao_r_gate_open", 0 },
	{ "chao_g_born_h2", 0 },
	{ "chao_g_born_d2", 0 },
	{ "chao_g_born_c", 0 },
	{ "chao_g_born_h", 0 },
	{ "chao_g_born_d", 0 },
	{ "chao_g_dead", 0 },
	{ "chao_g_dance", 0 },
	{ "chao_k_m", 1 },
};

// FUNCTION: SADX 0x004f5f90
void ADX_Init()
{
	wmainit();
}

// FUNCTION: SADX 0x004f5fa0
void ADX_TaskInit(struct task *tp)
{
	if (ADXtaskP == 0)
	{
		ADXtaskP = tp;
		tp->dest = ADX_free;
		tp->exec = ADX_TaskLoop;
	}
	else
	{
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x004f5fe0
void ADX_TaskLoop(struct task *tp)
{
	if (BgmNo >= 0 && BgmNo != BgmBackup)
	{
		if (IsSoundSystem() && Bgm_Switch != 0)
		{
			char fname[256];

			wsprintfA(fname, "%sSoundData\\BGM\\WMA\\%s.wma", SonicCDDrive, adx_bgm_table[BgmNo].fname);
			if (wmaplay(fname, adx_bgm_table[BgmNo].loopflag) == 0)
			{
				wsprintfA(fname, "%sSoundData\\BGM\\WMA\\%s.wma", "SYSTEM\\", adx_bgm_table[BgmNo].fname);
				wmaplay(fname, adx_bgm_table[BgmNo].loopflag);
			}
		}
		BgmBackup = BgmNo;
	}
	wmaplayloop();
	BgmStat = wmaplaystat();
	if (SerifNo >= 0)
	{
		char fname[256];

		if (Speech == 0)
		{
			if (IsSoundSystem() && SeVoice_Switch != 0)
			{
				wsprintfA(fname, "%sSoundData\\VOICE_JP\\WMA\\%04d.wma", SonicCDDrive, SerifNo);
				if (wmaplay2(fname) == 0)
				{
					wsprintfA(fname, "%sSoundData\\VOICE_JP\\WMA\\%04d.wma", "SYSTEM\\", SerifNo);
					wmaplay2(fname);
				}
			}
			FUN_004f6250(duration_jp[SerifNo]);
		}
		else
		{
			if (IsSoundSystem() && SeVoice_Switch != 0)
			{
				wsprintfA(fname, "%sSoundData\\VOICE_US\\WMA\\%04d.wma", SonicCDDrive, SerifNo);
				if (wmaplay2(fname) == 0)
				{
					wsprintfA(fname, "%sSoundData\\VOICE_US\\WMA\\%04d.wma", "SYSTEM\\", SerifNo);
					wmaplay2(fname);
				}
			}
			FUN_004f6250(duration_us[SerifNo]);
		}
	}
	SerifNo = -1;
	SerifStat = wmastat2();
	if (SerifStat == 5)
	{
		SerifStat = FUN_004f6280();
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x004f62c0
void ADX_free(struct task *tp)
{
	wmastop(0);
	wmastop(1);
	BgmNo = -1;
	BgmStat = 0;
	BgmLast = -1;
	SerifNo = -1;
	SerifStat = 0;
	ADXtaskP = NULL;
}

// FUNCTION: SADX 0x004f6320
void ADX_Close()
{
	if (ADXtaskP != 0)
	{
		DestroyTask(ADXtaskP);
		ADXtaskP = 0;
	}
}

// FUNCTION: SADX 0x004f6350
void BGM_Play(int no)
{
	if (ADX_BGM_FLAG != 0)
	{
		BgmNo = no;
		BgmLast = no;
	}
}

// FUNCTION: SADX 0x004f6370
void BGM_Stop()
{
	wmastop(0);
	BgmLast = 0xffffffff;
}

// FUNCTION: SADX 0x004f6390
int BGM_Status()
{
	return BgmStat;
}

// FUNCTION: SADX 0x004f63a0
int BGM_Replay()
{
	if (BgmLast != -1)
	{
		BGM_Play(BgmLast);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004f63d0
void Serif_Play(int no)
{
	if (ADX_SERIF_FLAG != 0)
	{
		SerifNo = no;
	}
}

// FUNCTION: SADX 0x004f63f0
void Serif_Stop()
{
	wmastop(1);
}

// FUNCTION: SADX 0x004f6400
int Serif_Status()
{
	return SerifStat;
}

// FUNCTION: SADX 0x004f6410
void Jingle_Play(int no)
{
	struct task *local_8;

	if (ADX_BGM_FLAG)
	{
		BgmNo = no;
		if (ADXtaskP)
		{
			local_8 = CreateChildTask(2, JingleTask, ADXtaskP);
			local_8->twp->value.l = no;
			local_8->twp->counter.l = BgmLast;
			JinglePlayingFlag = 1;
		}
	}
}

// FUNCTION: SADX 0x004f6470
void JingleDead(struct task *tp)
{
	JinglePlayingFlag = 0;
}

// FUNCTION: SADX 0x004f6480
void JingleTask(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
	case 0:
		tp->dest = JingleDead;
		local_8->mode = 1;
		break;
	case 1:
		if (BgmLast != local_8->counter.l)
		{
			BGM_Play(BgmLast);
			JinglePlayingFlag = 0;
			FreeTask(tp);
			break;
		}
		switch (BGM_Status())
		{
		case 0:
		case 5:
			BGM_Play(BgmLast);
			JinglePlayingFlag = 0;
			FreeTask(tp);
		}
	}
}

// FUNCTION: SADX 0x004f6530
void BGM_RequestClear()
{
	BgmNo = -1;
	BgmStat = 0;
	BgmLast = -1;
	BgmBackup = -1;
}

// FUNCTION: SADX 0x004f6560
void Serif_RequestClear()
{
	SerifNo = 0xffffffff;
	SerifStat = 0;
}

// FUNCTION: SADX 0x004f6580
struct task *ADXTaskInit()
{
	struct task *local_8;

	BGM_RequestClear();
	Serif_RequestClear();
	local_8 = CreateElementalTask(0, 1, ADX_TaskInit);
	return local_8;
}

// FUNCTION: SADX 0x004f65b0
void RoundBGM_Play(int no)
{
	if (BgmNo == no)
		return;
	if (0 != ADX_BGM_FLAG)
	{
		BgmNo = no;
		BgmRound = no;
		BgmLast = no;
	}
}
