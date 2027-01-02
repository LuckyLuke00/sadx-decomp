#include "decls.h"
#include "../advertise.h"
#include <string.h>

extern int BGM_VOLUME;
extern float DAT_025acd74;
extern float DAT_025acd7c;
extern int DAT_025acd80;
extern int SeVoice_Switch;
extern int Bgm_Switch;
extern int vvv;
extern class SOCAudio *realBGMHandle;
extern class SOCAudio *testaudio2;
extern int stat;
extern class SOCAudio *testaudio;
extern class SOCAudio *testaudio3;
extern class SOCAudio *StaffRollBGM;
extern int playflag;
extern int realplayflag;
extern int realstat;
extern int pausecount;
extern int BGM_MUTE;
extern bool g_bUsePreMode;

// GLOBAL: SADX 0x05b3dfe8
static int loopflag;

// FUNCTION: SADX 0x004ab380
void voicevolchange(int vol)
{
	vvv = VOICE_VOLUME;
	if (VOICE_VOLUME > vol)
	{
		VOICE_VOLUME = VOICE_VOLUME - vol;
	}
}

// FUNCTION: SADX 0x004ab3b0
void voicevolresume()
{
	VOICE_VOLUME = vvv;
}

// FUNCTION: SADX 0x004ab3c0
void wmainit()
{
	if (IsSoundSystem() && Bgm_Switch)
	{
		testaudio = new SOCAudio();
		StaffRollBGM = new SOCAudio();
	}
	else
	{
		testaudio = 0;
		StaffRollBGM = 0;
	}
	playflag = 0;
	loopflag = 0;
	stat = 0;
	pausecount = 0;
	if (IsSoundSystem() && SeVoice_Switch)
	{
		testaudio2 = new SOCAudio();
	}
	else
	{
		testaudio2 = 0;
	}
}

// FUNCTION: SADX 0x004ab540
void wmaend()
{
	if (testaudio)
	{
		wmastop(0);
		delete testaudio;
		testaudio = 0;
	}
	if (StaffRollBGM)
	{
		delete StaffRollBGM;
		StaffRollBGM = 0;
	}
	if (testaudio2)
	{
		wmastop(1);
		delete testaudio2;
		testaudio2 = 0;
	}
}

// FUNCTION: SADX 0x004ab660
long wmaplay(char *filename, int flag)
{
	std::string local_30(filename);
	int local_34g = local_30.size();

	local_30[local_34g - 3] = 'a';
	local_30[local_34g - 2] = 'd';
	local_30[local_34g - 1] = 'x';
	if (g_bUsePreMode)
	{
		realBGMHandle = testaudio;
		realplayflag = playflag;
		realstat = stat;
		if (testaudio3)
		{
			delete testaudio3;
		}
		testaudio3 = new SOCAudio();
		SOCAudio *local_38 = testaudio;
		testaudio = testaudio3;
		testaudio3 = local_38;
	}
	if (testaudio)
	{
		testaudio->Stop();
		testaudio->SOCAudio::~SOCAudio();
		if (!testaudio->Open(local_30))
		{
			return 0;
		}
		playflag = 1;
		loopflag = flag;
		stat = 3;
		float local_3c = FUN_0092c9e0((float)((BGM_MUTE ? -1000000 : BGM_VOLUME) / 100.0)) * DAT_025acd74;
		if (strcmp(local_30.c_str(), "SoundData\\BGM\\WMA\\title.adx") == 0)
		{
			testaudio->Play(local_3c, 1);
		}
		else
		{
			testaudio->Play(local_3c, 0);
		}
		return 1;
	}
	else
	{
		return 0;
		playflag = 0;
		stat = 0;
	}
	pausecount = 0;
}

// FUNCTION: SADX 0x004ab9d0
int wmaplayloop()
{
	if (playflag && testaudio)
	{
		float local_8 = FUN_0092c9e0((float)((BGM_MUTE ? -1000000 : BGM_VOLUME) / 100.0)) * DAT_025acd74;
		if (testaudio->GetStat() == 2 || testaudio->GetStat() == 5)
		{
			if (loopflag)
			{
				testaudio->Stop();
				testaudio->Play(local_8, 0);
			}
			else
			{
				playflag = 0;
				stat = 5;
				testaudio->Stop();
				testaudio->SOCAudio::~SOCAudio();
			}
		}
		else if (DAT_025acd80 != BGM_VOLUME)
		{
			testaudio->SetVolume(local_8);
			DAT_025acd80 = BGM_VOLUME;
		}
	}
	return playflag;
}

// FUNCTION: SADX 0x004abae0
int wmaplaystat()
{
	return stat;
}

// FUNCTION: SADX 0x004abaf0
void wmastop(int ch)
{
	switch (ch)
	{
	case 0:
		if (playflag)
		{
			testaudio->Stop();
			testaudio->SOCAudio::~SOCAudio();
			playflag = 0;
			stat = 0;
		}
		if (g_bUsePreMode && realBGMHandle != testaudio)
		{
			SOCAudio *local_8 = testaudio;
			testaudio = testaudio3;
			testaudio3 = local_8;
		}
		break;
	case 1:
		if (testaudio2)
		{
			testaudio2->Stop();
			testaudio2->SOCAudio::~SOCAudio();
		}
		break;
	}
	pausecount = 0;
}

// FUNCTION: SADX 0x004abbb0
void wmapause()
{
	if (playflag)
	{
		pausecount++;
		testaudio->Pause();
	}
	if (testaudio2)
	{
		testaudio2->Stop();
		testaudio2->SOCAudio::~SOCAudio();
	}
}

// FUNCTION: SADX 0x004abc00
void wmaresume()
{
	if (playflag)
	{
		pausecount--;
		if (pausecount <= 0)
		{
			testaudio->Resume();
			pausecount = 0;
		}
	}
}

// FUNCTION: SADX 0x004abc40
int wmaplay2(char *param_1)
{
	std::string local_30(param_1);
	int local_34g = local_30.length();
	((char *)local_30.c_str())[local_34g - 3] = 'a';
	((char *)local_30.c_str())[local_34g - 2] = 'd';
	((char *)local_30.c_str())[local_34g - 1] = 'x';
	if (testaudio2)
	{
		testaudio2->Stop();
		testaudio2->SOCAudio::~SOCAudio();
		if (!testaudio2->Open(local_30))
		{
			return 0;
		}
		float local_38 = FUN_0092c9e0((float)(VOICE_VOLUME / 100)) * DAT_025acd7c;
		testaudio2->Play(local_38, 0);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004abe00
int wmastat2()
{
	if (testaudio2)
	{
		if (testaudio2->GetStat() == 5 || testaudio2->GetStat() == 2)
		{
			return 5;
		}
		else
		{
			return 3;
		}
	}
	return 5;
}

// FUNCTION: SADX 0x004abe50
void setPreflagstat()
{
	playflag = realplayflag;
	stat = realstat;
}
