#include "decls.h"
#include "../advertise.h"

extern int DAT_025acd6c;
extern float DAT_025acd74;
extern float DAT_025acd7c;
extern int DAT_025acd80;
extern int DAT_05a92330;
extern int DAT_05a92334;
extern int DAT_05b3dfc4;
extern class SOCAudio *DAT_05b3dfc8;
extern class SOCAudio *DAT_05b3dfcc;
extern int DAT_05b3dfd0;
extern class SOCAudio *DAT_05b3dfd4;
extern class SOCAudio *DAT_05b3dfd8;
extern class SOCAudio *DAT_05b3dfdc;
extern int DAT_05b3dfe0;
extern int DAT_05b3dfe4;
extern int DAT_05b3dfe8;
extern int DAT_05b3dfec;
extern int DAT_05b3dff0;
extern int DAT_05b3dff4;
extern unsigned char DAT_05cd27e8;

// FUNCTION: SADX 0x004ab380
void voicevolchange(int vol)
{
	DAT_05b3dfc4 = VOICE_VOLUME;
	if (VOICE_VOLUME > vol)
	{
		VOICE_VOLUME = VOICE_VOLUME - vol;
	}
}

// FUNCTION: SADX 0x004ab3b0
void voicevolresume()
{
	VOICE_VOLUME = DAT_05b3dfc4;
}

// FUNCTION: SADX 0x004ab3c0
void wmainit()
{
	if (IsSoundSystem() && DAT_05a92334)
	{
		DAT_05b3dfd4 = new SOCAudio();
		DAT_05b3dfdc = new SOCAudio();
	}
	else
	{
		DAT_05b3dfd4 = 0;
		DAT_05b3dfdc = 0;
	}
	DAT_05b3dfe0 = 0;
	DAT_05b3dfe8 = 0;
	DAT_05b3dfd0 = 0;
	DAT_05b3dff0 = 0;
	if (IsSoundSystem() && DAT_05a92330)
	{
		DAT_05b3dfcc = new SOCAudio();
	}
	else
	{
		DAT_05b3dfcc = 0;
	}
}

// FUNCTION: SADX 0x004ab540
void wmaend()
{
	if (DAT_05b3dfd4)
	{
		wmastop(0);
		delete DAT_05b3dfd4;
		DAT_05b3dfd4 = 0;
	}
	if (DAT_05b3dfdc)
	{
		delete DAT_05b3dfdc;
		DAT_05b3dfdc = 0;
	}
	if (DAT_05b3dfcc)
	{
		wmastop(1);
		delete DAT_05b3dfcc;
		DAT_05b3dfcc = 0;
	}
}

// FUNCTION: SADX 0x004ab9d0
int FUN_004ab9d0()
{
	if (DAT_05b3dfe0 && DAT_05b3dfd4)
	{
		float local_8 = FUN_0092c9e0((float)((DAT_05b3dff4 ? -1000000 : DAT_025acd6c) / 100.0)) * DAT_025acd74;
		if (DAT_05b3dfd4->FUN_00425aa0() == 2 || DAT_05b3dfd4->FUN_00425aa0() == 5)
		{
			if (DAT_05b3dfe8)
			{
				DAT_05b3dfd4->Stop();
				DAT_05b3dfd4->Play(local_8, 0);
			}
			else
			{
				DAT_05b3dfe0 = 0;
				DAT_05b3dfd0 = 5;
				DAT_05b3dfd4->Stop();
				DAT_05b3dfd4->SOCAudio::~SOCAudio();
			}
		}
		else if (DAT_025acd80 != DAT_025acd6c)
		{
			DAT_05b3dfd4->FUN_00425a80(local_8);
			DAT_025acd80 = DAT_025acd6c;
		}
	}
	return DAT_05b3dfe0;
}

// FUNCTION: SADX 0x004abae0
int wmaplaystat()
{
	return DAT_05b3dfd0;
}

// FUNCTION: SADX 0x004abaf0
void wmastop(int param_1)
{
	switch (param_1)
	{
	case 0:
		if (DAT_05b3dfe0)
		{
			DAT_05b3dfd4->Stop();
			DAT_05b3dfd4->SOCAudio::~SOCAudio();
			DAT_05b3dfe0 = 0;
			DAT_05b3dfd0 = 0;
		}
		if (DAT_05cd27e8 && DAT_05b3dfc8 != DAT_05b3dfd4)
		{
			SOCAudio *local_8 = DAT_05b3dfd4;
			DAT_05b3dfd4 = DAT_05b3dfd8;
			DAT_05b3dfd8 = local_8;
		}
		break;
	case 1:
		if (DAT_05b3dfcc)
		{
			DAT_05b3dfcc->Stop();
			DAT_05b3dfcc->SOCAudio::~SOCAudio();
		}
		break;
	}
	DAT_05b3dff0 = 0;
}

// FUNCTION: SADX 0x004abbb0
void wmapause()
{
	if (DAT_05b3dfe0)
	{
		DAT_05b3dff0++;
		DAT_05b3dfd4->FUN_00425a60();
	}
	if (DAT_05b3dfcc)
	{
		DAT_05b3dfcc->Stop();
		DAT_05b3dfcc->SOCAudio::~SOCAudio();
	}
}

// FUNCTION: SADX 0x004abc00
void wmaresume()
{
	if (DAT_05b3dfe0)
	{
		DAT_05b3dff0--;
		if (DAT_05b3dff0 <= 0)
		{
			DAT_05b3dfd4->FUN_00425a70();
			DAT_05b3dff0 = 0;
		}
	}
}

// FUNCTION: SADX 0x004abc40
int FUN_004abc40(const char *param_1)
{
	std::string local_30(param_1);
	int local_34g = local_30.length();
	((char *)local_30.c_str())[local_34g - 3] = 'a';
	((char *)local_30.c_str())[local_34g - 2] = 'd';
	((char *)local_30.c_str())[local_34g - 1] = 'x';
	if (DAT_05b3dfcc)
	{
		DAT_05b3dfcc->Stop();
		DAT_05b3dfcc->SOCAudio::~SOCAudio();
		if (!DAT_05b3dfcc->Open(local_30))
		{
			return 0;
		}
		float local_38 = FUN_0092c9e0((float)(VOICE_VOLUME / 100)) * DAT_025acd7c;
		DAT_05b3dfcc->Play(local_38, 0);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004abe00
int FUN_004abe00()
{
	if (DAT_05b3dfcc)
	{
		if (DAT_05b3dfcc->FUN_00425aa0() == 5 || DAT_05b3dfcc->FUN_00425aa0() == 2)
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
	DAT_05b3dfe0 = DAT_05b3dfe4;
	DAT_05b3dfd0 = DAT_05b3dfec;
}
