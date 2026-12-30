#include "decls.h"
#include "../advertise.h"

extern float DAT_025acd78;
extern Magic::Base::Singleton<Magic::MEDIA::MC_AudioSystemFactory> DAT_05ad9670;
float FUN_00425ce0(const float& param_1, const float& param_2, const float& param_3);
std::string FUN_0092cd20(const std::string& param_1);

// FUNCTION: SADX 0x00425a40
SOCAudio::SOCAudio()
{
	m_pAudio = 0;
}

// FUNCTION: SADX 0x00425a50
void SOCAudio::Stop()
{
	if (m_pAudio)
	{
		m_pAudio->Stop();
	}
}

// FUNCTION: SADX 0x00425a60
void SOCAudio::Pause()
{
	if (m_pAudio)
	{
		m_pAudio->Pause();
	}
}

// FUNCTION: SADX 0x00425a70
void SOCAudio::Resume()
{
	if (m_pAudio)
	{
		m_pAudio->Resume();
	}
}

// FUNCTION: SADX 0x00425a80
void SOCAudio::SetVolume(float param_1)
{
	if (m_pAudio)
	{
		m_pAudio->SetVolume(param_1);
	}
}

// FUNCTION: SADX 0x00425aa0
Magic::MEDIA::AudioStat SOCAudio::GetStat() const
{
	if (m_pAudio)
	{
		return m_pAudio->GetStat();
	}
	return Magic::MEDIA::AUDIO_STAT_STOP;
}

// FUNCTION: SADX 0x00425ac0
bool SOCAudioSystem::IsInited()
{
	return m_InitFlag;
}

// FUNCTION: SADX 0x00425ad0
bool SOCAudioSystem::PlayPCM(int param_1)
{
	if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
	{
		return m_Channel[param_1]->Play(Magic::MEDIA::AUDIO_PLAY_DEFAULT);
	}
	return false;
}

// FUNCTION: SADX 0x00425b00
void SOCAudioSystem::StopPCM(int param_1)
{
	if (param_1 != -1)
	{
		if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
		{
			m_Channel[param_1]->Stop();
		}
	}
	else
	{
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (m_Channel[var1])
			{
				m_Channel[var1]->Stop();
			}
		}
	}
}

// FUNCTION: SADX 0x00425b50
void SOCAudioSystem::FUN_00425b50()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if ((unsigned int)var1 <= 35 && m_Channel[var1] && (m_Channel[var1]->GetStat() == Magic::MEDIA::AUDIO_STAT_PLAYING || m_Channel[var1]->GetStat() == Magic::MEDIA::AUDIO_STAT_PREP))
		{
			m_Channel[var1]->Pause();
		}
	}
}

// FUNCTION: SADX 0x00425ba0
void SOCAudioSystem::FUN_00425ba0()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if (m_Channel[var1])
		{
			m_Channel[var1]->Resume();
		}
	}
}

// FUNCTION: SADX 0x00425bd0
void SOCAudioSystem::SetPanPCM(int param_1, int param_2)
{
	if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
	{
		m_Channel[param_1]->SetPan((float)(param_2 / 32.0));
	}
}

// FUNCTION: SADX 0x00425c10
bool SOCAudioSystem::Set3DPositionPCM(int param_1, float param_2, float param_3, float param_4)
{
	if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
	{
		return m_Channel[param_1]->Set3DPosition(param_2, param_3, param_4);
	}
	return false;
}

// FUNCTION: SADX 0x00425c50
bool SOCAudioSystem::Set3DMinMaxPCM(int param_1, float param_2, float param_3)
{
	if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
	{
		return m_Channel[param_1]->SetMinDistance(param_2) && m_Channel[param_1]->SetMaxDistance(param_3);
	}
	return false;
}

// FUNCTION: SADX 0x00425cb0
void SOCAudioSystem::SetFreqencyPCM(int param_1, float param_2)
{
	if ((unsigned int)param_1 <= 35 && m_InitFlag && m_Channel[param_1])
	{
		m_Channel[param_1]->SetSpeed(param_2);
	}
}

// FUNCTION: SADX 0x00425ce0
float FUN_00425ce0(const float& param_1, const float& param_2, const float& param_3)
{
	if (param_2 <= param_3)
	{
		return param_1 < param_2 ? param_2 : (param_1 > param_3 ? param_3 : param_1);
	}
	else
	{
		return param_1 < param_2 ? param_2 : (param_1 > param_3 ? param_3 : param_1);
	}
}

// FUNCTION: SADX 0x00425d70
void SOCAudio::Play(float param_1, int param_2)
{
	if (m_pAudio)
	{
		m_pAudio->SetVolume(param_1);
		m_pAudio->Play(param_2 != 0 ? Magic::MEDIA::AUDIO_PLAY_LOOP : Magic::MEDIA::AUDIO_PLAY_DEFAULT);
	}
}

// FUNCTION: SADX 0x00425db0
void SOCAudioSystem::Initialize()
{
	if (!m_InitFlag)
	{
		m_pSubject->Initialize(Magic::Base::App::Get("hInstance"), Magic::Base::App::Get("hWnd"));
		memset(m_Channel, 0, sizeof(m_Channel));
		memset(wavMemPtr, 0, sizeof(wavMemPtr));
		memset(wavMemLen, 0, sizeof(wavMemLen));
		m_InitFlag = true;
	}
}

// FUNCTION: SADX 0x00425e30
void SOCAudioSystem::Finalize()
{
	if (m_InitFlag)
	{
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (wavMemPtr[var1])
			{
				_SOCFree(wavMemPtr[var1], "..\\src\\soc\\SOCAudioSystem.cpp", 171);
				wavMemPtr[var1] = 0;
			}
			if (m_Channel[var1])
			{
				m_Channel[var1]->Stop();
				if (m_InitFlag)
				{
					m_pSubject->DestroyAudio(m_Channel[var1]);
				}
				m_Channel[var1] = 0;
			}
		}
		m_pSubject->Finalize();
		m_InitFlag = false;
	}
}

// FUNCTION: SADX 0x00425ec0
void SOCAudioSystem::Update()
{
	if (m_InitFlag)
	{
		m_pSubject->Update();
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (m_Channel[var1] && m_Channel[var1]->GetStat() == Magic::MEDIA::AUDIO_STAT_END)
			{
				m_Channel[var1]->Stop();
				if (m_InitFlag)
				{
					m_pSubject->DestroyAudio(m_Channel[var1]);
				}
				m_Channel[var1] = 0;
			}
		}
	}
}

// FUNCTION: SADX 0x00425f20
bool SOCAudioSystem::LoadPCM(int param_1, void *param_2, int param_3, int param_4)
{
	if ((unsigned int)param_1 <= 35)
	{
		if (m_Channel[param_1])
		{
			m_Channel[param_1]->Stop();
			if (m_InitFlag)
			{
				m_pSubject->DestroyAudio(m_Channel[param_1]);
			}
		}
		if (!wavMemPtr[param_1])
		{
			wavMemPtr[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 219);
			wavMemLen[param_1] = param_3;
		}
		else if (wavMemLen[param_1] < param_3 || wavMemLen[param_1] >> 1 > param_3)
		{
			_SOCFree(wavMemPtr[param_1], "..\\src\\soc\\SOCAudioSystem.cpp", 227);
			wavMemPtr[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 228);
			wavMemLen[param_1] = param_3;
		}
		memcpy(wavMemPtr[param_1], param_2, param_3);
		void* var1 = wavMemPtr[param_1];
		return (m_Channel[param_1] = m_InitFlag ? m_pSubject->CreateAudioMem(var1, param_3, 0) : 0) != 0;
	}
	return false;
}

// FUNCTION: SADX 0x00426020
bool SOCAudioSystem::Load3DPCM(int param_1, void *param_2, int param_3, int param_4)
{
	if ((unsigned int)param_1 <= 35)
	{
		if (m_Channel[param_1])
		{
			m_Channel[param_1]->Stop();
			if (m_InitFlag)
			{
				m_pSubject->DestroyAudio(m_Channel[param_1]);
			}
		}
		if (!wavMemPtr[param_1])
		{
			wavMemPtr[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 250);
			wavMemLen[param_1] = param_3;
		}
		else if (wavMemLen[param_1] < param_3 || wavMemLen[param_1] >> 1 > param_3)
		{
			_SOCFree(wavMemPtr[param_1], "..\\src\\soc\\SOCAudioSystem.cpp", 258);
			wavMemPtr[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 259);
			wavMemLen[param_1] = param_3;
		}
		memcpy(wavMemPtr[param_1], param_2, param_3);
		void* var1 = wavMemPtr[param_1];
		Magic::MEDIA::MC_Audio* var2;
		if (m_InitFlag)
		{
			Magic::MEDIA::AudioParam local_8;
			local_8.field_0x0 = 1;
			var2 = m_pSubject->CreateAudioMem(var1, param_3, &local_8);
		}
		else
		{
			var2 = 0;
		}
		return (m_Channel[param_1] = var2) != 0;
	}
	return false;
}

// FUNCTION: SADX 0x00426130
void SOCAudioSystem::SetVolumePCM(int param_1, int param_2)
{
	if ((unsigned int)param_1 <= 35 && m_Channel[param_1])
	{
		float var1 = (float)((float)(FUN_00425ce0((float)((param_2 + 128) / 255.0 + 0.1f), 0.0f, 1.0f) * 1.3f) / 100.0);
		m_Channel[param_1]->SetVolume(FUN_0092c9e0(var1) * DAT_025acd78);
	}
}

// FUNCTION: SADX 0x004261d0
SOCAudioSystem::SOCAudioSystem()
{
	m_InitFlag = false;
	memset(m_Channel, 0, sizeof(m_Channel));
	memset(wavMemPtr, 0, sizeof(wavMemPtr));
	memset(wavMemLen, 0, sizeof(wavMemLen));
	m_pSubject = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_05ad9670)->Create((Magic::MEDIA::AudioSystemType)0, 0);
}

// FUNCTION: SADX 0x00426240
SOCAudioSystem::~SOCAudioSystem()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if (wavMemPtr[var1])
		{
			_SOCFree(wavMemPtr[var1], "..\\src\\soc\\SOCAudioSystem.cpp", 119);
			wavMemPtr[var1] = 0;
		}
	}
	if (m_InitFlag)
	{
		Finalize();
	}
	UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_05ad9670)->Destroy(m_pSubject);
}

// FUNCTION: SADX 0x004262b0
SOCAudio::~SOCAudio()
{
	if (m_pAudio)
	{
		SOCAudioSystem* var1 = Magic::Base::Singleton<SOCAudioSystem>::s_Instance.GetSubject();
		if (var1->m_InitFlag)
		{
			var1->m_pSubject->DestroyAudio(m_pAudio);
		}
		m_pAudio = 0;
	}
}

// FUNCTION: SADX 0x00426350
bool SOCAudio::Open(const std::string& param_1)
{
	SOCAudioSystem* var1 = Magic::Base::Singleton<SOCAudioSystem>::s_Instance.GetSubject();
	m_pAudio = var1->m_InitFlag ? var1->m_pSubject->CreateAudio() : 0;
	if (!m_pAudio)
	{
		return false;
	}
	return m_pAudio->Open(FUN_0092cd20(SOCFile::ToLower(param_1)), 0, true);
}
