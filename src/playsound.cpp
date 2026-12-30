#include "decls.h"
#include "advertise.h"

extern int s_3DFlag;
extern float normalflag[20];

// FUNCTION: SADX 0x004ab080
long IsSoundSystem()
{
	return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->IsInited();
}

// FUNCTION: SADX 0x004ab0b0
bool FUN_004ab0b0()
{
	return true;
}

// FUNCTION: SADX 0x004ab0c0
bool EndPlaySound()
{
	wmaend();
	return true;
}

// FUNCTION: SADX 0x004ab0d0
void Set3Dmode(int flag)
{
	s_3DFlag = flag;
}

// FUNCTION: SADX 0x004ab0e0
int Get3Dmode()
{
	return s_3DFlag;
}

// FUNCTION: SADX 0x004ab0f0
bool LoadPCM(int ch, void *wavememory, int wavesize, int loopflag)
{
	return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->LoadPCM(ch, wavememory, wavesize, loopflag);
}

// FUNCTION: SADX 0x004ab120
bool FUN_004ab120(int param_1, int param_2)
{
	return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->PlayPCM(param_1);
}

// FUNCTION: SADX 0x004ab150
bool PlayPCM(int ch, void *wavememory, int wavesize, int loopflag, bool bBGMLike)
{
	if (LoadPCM(ch, wavememory, wavesize, loopflag))
	{
		return FUN_004ab120(ch, bBGMLike);
	}
	return false;
}

// FUNCTION: SADX 0x004ab190
bool Load3DPCM(int ch, void *wavememory, int wavesize, int loopflag)
{
	if (s_3DFlag)
	{
		return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->Load3DPCM(ch, wavememory, wavesize, loopflag);
	}
	else
	{
		return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->LoadPCM(ch, wavememory, wavesize, loopflag);
	}
}

// FUNCTION: SADX 0x004ab200
void StopPCM(int ch)
{
	Magic::Base::Singleton<SOCAudioSystem>::s_Instance->StopPCM(ch);
}

// FUNCTION: SADX 0x004ab220
void FUN_004ab220()
{
	Magic::Base::Singleton<SOCAudioSystem>::s_Instance->FUN_00425b50();
}

// FUNCTION: SADX 0x004ab240
void FUN_004ab240()
{
	Magic::Base::Singleton<SOCAudioSystem>::s_Instance->FUN_00425ba0();
}

// FUNCTION: SADX 0x004ab260
void SetVolumePCM(int ch, int volume)
{
	Magic::Base::Singleton<SOCAudioSystem>::s_Instance->SetVolumePCM(ch, volume);
}

// FUNCTION: SADX 0x004ab290
void FUN_004ab290(int param_1, float param_2)
{
	if (param_1 < 20)
	{
		normalflag[param_1] = param_2;
		Magic::Base::Singleton<SOCAudioSystem>::s_Instance->SetFreqencyPCM(param_1, param_2);
	}
}

// FUNCTION: SADX 0x004ab2d0
void SetPanPCM(int ch, long pan)
{
	Magic::Base::Singleton<SOCAudioSystem>::s_Instance->SetPanPCM(ch, pan);
}

// FUNCTION: SADX 0x004ab300
bool Set3DPositionPCM(int ch, float x, float y, float z)
{
	return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->Set3DPositionPCM(ch, x, y, z);
}

// FUNCTION: SADX 0x004ab340
bool Set3DMinMaxPCM(int ch, float min, float max)
{
	return Magic::Base::Singleton<SOCAudioSystem>::s_Instance->Set3DMinMaxPCM(ch, min, max);
}
