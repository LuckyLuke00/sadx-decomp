#include "decls.h"
#include "../advertise.h"

extern float DAT_025acd78;
extern Magic::Base::Singleton<FUN_004261d0_0> DAT_05ad9670;
float FUN_00425ce0(const float& param_1, const float& param_2, const float& param_3);
std::string FUN_00433df0(const std::string& param_1);
std::string FUN_0092cd20(const std::string& param_1);

// FUNCTION: SADX 0x00425a40
SOCAudio::SOCAudio()
{
	field_0x0 = 0;
}

// FUNCTION: SADX 0x00425a50
void SOCAudio::Stop()
{
	if (field_0x0)
	{
		field_0x0->FUN_00923a60();
	}
}

// FUNCTION: SADX 0x00425a60
void SOCAudio::FUN_00425a60()
{
	if (field_0x0)
	{
		field_0x0->FUN_00923ab0();
	}
}

// FUNCTION: SADX 0x00425a70
void SOCAudio::FUN_00425a70()
{
	if (field_0x0)
	{
		field_0x0->FUN_00923a80();
	}
}

// FUNCTION: SADX 0x00425a80
void SOCAudio::FUN_00425a80(float param_1)
{
	if (field_0x0)
	{
		field_0x0->FUN_00924020(param_1);
	}
}

// FUNCTION: SADX 0x00425aa0
int SOCAudio::FUN_00425aa0()
{
	if (field_0x0)
	{
		return field_0x0->FUN_009237c0();
	}
	return 2;
}

// FUNCTION: SADX 0x00425ac0
bool SOCAudioSystem::FUN_00425ac0()
{
	return field_0x0;
}

// FUNCTION: SADX 0x00425ad0
bool SOCAudioSystem::FUN_00425ad0(int param_1)
{
	if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
	{
		return field_0x4[param_1]->FUN_00923f30(0);
	}
	return false;
}

// FUNCTION: SADX 0x00425b00
void SOCAudioSystem::FUN_00425b00(int param_1)
{
	if (param_1 != -1)
	{
		if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
		{
			field_0x4[param_1]->FUN_00923a60();
		}
	}
	else
	{
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (field_0x4[var1])
			{
				field_0x4[var1]->FUN_00923a60();
			}
		}
	}
}

// FUNCTION: SADX 0x00425b50
void SOCAudioSystem::FUN_00425b50()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if ((unsigned int)var1 <= 35 && field_0x4[var1] && (field_0x4[var1]->FUN_009237c0() == 4 || field_0x4[var1]->FUN_009237c0() == 3))
		{
			field_0x4[var1]->FUN_00923ab0();
		}
	}
}

// FUNCTION: SADX 0x00425ba0
void SOCAudioSystem::FUN_00425ba0()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if (field_0x4[var1])
		{
			field_0x4[var1]->FUN_00923a80();
		}
	}
}

// FUNCTION: SADX 0x00425bd0
void SOCAudioSystem::FUN_00425bd0(int param_1, int param_2)
{
	if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
	{
		field_0x4[param_1]->FUN_009238b0((float)(param_2 / 32.0));
	}
}

// FUNCTION: SADX 0x00425c10
bool SOCAudioSystem::FUN_00425c10(int param_1, float param_2, float param_3, float param_4)
{
	if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
	{
		return field_0x4[param_1]->FUN_00923d00(param_2, param_3, param_4);
	}
	return false;
}

// FUNCTION: SADX 0x00425c50
bool SOCAudioSystem::FUN_00425c50(int param_1, float param_2, float param_3)
{
	if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
	{
		return field_0x4[param_1]->FUN_00923880(param_2) && field_0x4[param_1]->FUN_00923860(param_3);
	}
	return false;
}

// FUNCTION: SADX 0x00425cb0
void SOCAudioSystem::FUN_00425cb0(int param_1, float param_2)
{
	if ((unsigned int)param_1 <= 35 && field_0x0 && field_0x4[param_1])
	{
		field_0x4[param_1]->FUN_00923eb0(param_2);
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
	if (field_0x0)
	{
		field_0x0->FUN_00924020(param_1);
		field_0x0->FUN_00923f30(param_2 != 0);
	}
}

// FUNCTION: SADX 0x00425db0
void SOCAudioSystem::FUN_00425db0()
{
	if (!field_0x0)
	{
		field_0x1b4->FUN_0092c4c0(Magic::Base::App::Get("hInstance"), Magic::Base::App::Get("hWnd"));
		memset(field_0x4, 0, sizeof(field_0x4));
		memset(field_0x94, 0, sizeof(field_0x94));
		memset(field_0x124, 0, sizeof(field_0x124));
		field_0x0 = true;
	}
}

// FUNCTION: SADX 0x00425e30
void SOCAudioSystem::FUN_00425e30()
{
	if (field_0x0)
	{
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (field_0x94[var1])
			{
				_SOCFree(field_0x94[var1], "..\\src\\soc\\SOCAudioSystem.cpp", 171);
				field_0x94[var1] = 0;
			}
			if (field_0x4[var1])
			{
				field_0x4[var1]->FUN_00923a60();
				if (field_0x0)
				{
					field_0x1b4->FUN_0092c480(field_0x4[var1]);
				}
				field_0x4[var1] = 0;
			}
		}
		field_0x1b4->FUN_0092c6b0();
		field_0x0 = false;
	}
}

// FUNCTION: SADX 0x00425ec0
void SOCAudioSystem::FUN_00425ec0()
{
	if (field_0x0)
	{
		field_0x1b4->FUN_0092c530();
		for (int var1 = 0; var1 < 36; var1++)
		{
			if (field_0x4[var1] && field_0x4[var1]->FUN_009237c0() == 5)
			{
				field_0x4[var1]->FUN_00923a60();
				if (field_0x0)
				{
					field_0x1b4->FUN_0092c480(field_0x4[var1]);
				}
				field_0x4[var1] = 0;
			}
		}
	}
}

// FUNCTION: SADX 0x00425f20
bool SOCAudioSystem::FUN_00425f20(int param_1, void *param_2, int param_3, int param_4)
{
	if ((unsigned int)param_1 <= 35)
	{
		if (field_0x4[param_1])
		{
			field_0x4[param_1]->FUN_00923a60();
			if (field_0x0)
			{
				field_0x1b4->FUN_0092c480(field_0x4[param_1]);
			}
		}
		if (!field_0x94[param_1])
		{
			field_0x94[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 219);
			field_0x124[param_1] = param_3;
		}
		else if (field_0x124[param_1] < param_3 || field_0x124[param_1] >> 1 > param_3)
		{
			_SOCFree(field_0x94[param_1], "..\\src\\soc\\SOCAudioSystem.cpp", 227);
			field_0x94[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 228);
			field_0x124[param_1] = param_3;
		}
		memcpy(field_0x94[param_1], param_2, param_3);
		void* var1 = field_0x94[param_1];
		return (field_0x4[param_1] = field_0x0 ? field_0x1b4->FUN_0092c6d0(var1, param_3, 0) : 0) != 0;
	}
	return false;
}

// FUNCTION: SADX 0x00426020
bool SOCAudioSystem::FUN_00426020(int param_1, void *param_2, int param_3, int param_4)
{
	if ((unsigned int)param_1 <= 35)
	{
		if (field_0x4[param_1])
		{
			field_0x4[param_1]->FUN_00923a60();
			if (field_0x0)
			{
				field_0x1b4->FUN_0092c480(field_0x4[param_1]);
			}
		}
		if (!field_0x94[param_1])
		{
			field_0x94[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 250);
			field_0x124[param_1] = param_3;
		}
		else if (field_0x124[param_1] < param_3 || field_0x124[param_1] >> 1 > param_3)
		{
			_SOCFree(field_0x94[param_1], "..\\src\\soc\\SOCAudioSystem.cpp", 258);
			field_0x94[param_1] = _SOCMalloc(param_3, "..\\src\\soc\\SOCAudioSystem.cpp", 259);
			field_0x124[param_1] = param_3;
		}
		memcpy(field_0x94[param_1], param_2, param_3);
		void* var1 = field_0x94[param_1];
		FUN_0040b860_0* var2;
		if (field_0x0)
		{
			int local_8 = 1;
			var2 = field_0x1b4->FUN_0092c6d0(var1, param_3, &local_8);
		}
		else
		{
			var2 = 0;
		}
		return (field_0x4[param_1] = var2) != 0;
	}
	return false;
}

// DIFF: code: the original reads the sound object once for the null test and again before the volume math; this code reads it once.
// FUNCTION: SADX 0x00426130
void SOCAudioSystem::FUN_00426130(int param_1, int param_2)
{
	if ((unsigned int)param_1 <= 35 && field_0x4[param_1])
	{
		FUN_0040b860_0* var1 = field_0x4[param_1];
		var1->FUN_00924020(FUN_0092c9e0((float)((float)(FUN_00425ce0((float)((param_2 + 128) / 255.0 + 0.1f), 0.0f, 1.0f) * 1.3f) / 100.0)) * DAT_025acd78);
	}
}

// FUNCTION: SADX 0x004261d0
SOCAudioSystem::SOCAudioSystem()
{
	field_0x0 = false;
	memset(field_0x4, 0, sizeof(field_0x4));
	memset(field_0x94, 0, sizeof(field_0x94));
	memset(field_0x124, 0, sizeof(field_0x124));
	field_0x1b4 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_05ad9670)->FUN_009247e0(0, 0);
}

// FUNCTION: SADX 0x00426240
SOCAudioSystem::~SOCAudioSystem()
{
	for (int var1 = 0; var1 < 36; var1++)
	{
		if (field_0x94[var1])
		{
			_SOCFree(field_0x94[var1], "..\\src\\soc\\SOCAudioSystem.cpp", 119);
			field_0x94[var1] = 0;
		}
	}
	if (field_0x0)
	{
		FUN_00425e30();
	}
	UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_05ad9670)->FUN_009247c0(field_0x1b4);
}

// FUNCTION: SADX 0x004262b0
SOCAudio::~SOCAudio()
{
	if (field_0x0)
	{
		SOCAudioSystem* var1 = Magic::Base::Singleton<SOCAudioSystem>::s_Instance.GetSubject();
		if (var1->field_0x0)
		{
			var1->field_0x1b4->FUN_0092c480(field_0x0);
		}
		field_0x0 = 0;
	}
}

// FUNCTION: SADX 0x00426350
bool SOCAudio::Open(const std::string& param_1)
{
	SOCAudioSystem* var1 = Magic::Base::Singleton<SOCAudioSystem>::s_Instance.GetSubject();
	field_0x0 = var1->field_0x0 ? var1->field_0x1b4->FUN_0092c910() : 0;
	if (!field_0x0)
	{
		return false;
	}
	return field_0x0->FUN_00924190(FUN_0092cd20(FUN_00433df0(param_1)), 0, 1);
}
