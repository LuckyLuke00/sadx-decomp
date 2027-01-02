#include "decls.h"
#include <windows.h>
#include "../advertise.h"
#include "../ConfigManager.h"

extern struct FUN_0040edc0_2 DAT_0629948c;

// GLOBAL: SADX 0x01c76eb8
static struct _GUID DAT_01c76eb8 = {0x01010101, 0x0101, 0x0101, {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01}};

// GLOBAL: SADX 0x05ada104
static struct _GUID DAT_05ada104;

struct FUN_00431d10_0
{
	SOCController::ControllerButton field_0x0;
	int field_0x4;
};

// GLOBAL: SADX 0x01c76f28
static struct FUN_00431d10_0 DAT_01c76f28[15] = {
	{SOCController::BTN_START, 7},
	{SOCController::BTN_UP, 32},
	{SOCController::BTN_DOWN, 33},
	{SOCController::BTN_LEFT, 34},
	{SOCController::BTN_RIGHT, 35},
	{SOCController::BTN_A, 0},
	{SOCController::BTN_B, 1},
	{SOCController::BTN_X, 2},
	{SOCController::BTN_Y, 3},
	{SOCController::BTN_LS, 4},
	{SOCController::BTN_RS, 5},
	{SOCController::AXIS_LX, 38},
	{SOCController::AXIS_LY, 39},
	{SOCController::AXIS_RX, 40},
	{SOCController::AXIS_RY, 41},
};

// FUNCTION: SADX 0x00431c30
SOCController::SOCController(Magic::INPUT::Input* param_1, int param_2) : m_pInput(param_1), m_ControllerIndex(param_2), m_bTimeLapse(false), m_VibTime(0.0), m_PreVibSpeed(0)
{
}

// FUNCTION: SADX 0x00431c60
bool SOCController::IsPress(ControllerButton param_1) const
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		return var1->ToJoystick()->IsPress((Magic::INPUT::JOYBTN_CODE)param_1);
	}
	if (var1->IsKeyboard())
	{
		ConfigManager::FUN_0040efd0();
		FUN_0040edc0_0* var2 = DAT_0629948c.FUN_0040edc0(DAT_05ada104, 0, param_1);
		if (var2 != 0)
		{
			return var1->ToKeyboard()->IsPress((Magic::INPUT::KEYBTN_CODE)(var2->field_0x0 == 5 ? var2->field_0x4 : -1));
		}
	}
	return false;
}

// FUNCTION: SADX 0x00431d10
bool SOCController::IsDown(ControllerButton param_1) const
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		if (param_1 == BTN_LS)
		{
			if (DAT_01c76f28[BTN_LS].field_0x4 == 4 && var1->ToJoystick()->GetValue((Magic::INPUT::JOYBTN_CODE)param_1) > 0.5f)
			{
				return true;
			}
		}
		else if (param_1 == BTN_RS)
		{
			if (DAT_01c76f28[BTN_RS].field_0x4 == 5 && var1->ToJoystick()->GetValue((Magic::INPUT::JOYBTN_CODE)param_1) > 0.5f)
			{
				return true;
			}
		}
		if (DAT_01c76f28[param_1].field_0x4 == 36 || DAT_01c76f28[param_1].field_0x4 == 37)
		{
			if (var1->ToJoystick()->GetValue((Magic::INPUT::JOYBTN_CODE)param_1) > 0.5f)
			{
				return true;
			}
		}
		return var1->ToJoystick()->IsDown((Magic::INPUT::JOYBTN_CODE)param_1);
	}
	if (var1->IsKeyboard() && param_1 < AXIS_LX)
	{
		ConfigManager::FUN_0040efd0();
		FUN_0040edc0_0* var2 = DAT_0629948c.FUN_0040edc0(DAT_05ada104, 0, param_1);
		if (var2 != 0)
		{
			return var1->ToKeyboard()->IsDown((Magic::INPUT::KEYBTN_CODE)(var2->field_0x0 == 5 ? var2->field_0x4 : -1));
		}
	}
	return false;
}

// FUNCTION: SADX 0x00431e50
float SOCController::GetValue(ControllerButton param_1) const
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		return var1->ToJoystick()->GetValue((Magic::INPUT::JOYBTN_CODE)param_1);
	}
	return 0.0f;
}

// FUNCTION: SADX 0x00431e90
bool SOCController::VibStop()
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick() && !m_bTimeLapse)
	{
		m_VibTime = -1.0;
		m_PreVibSpeed = 0;
		return var1->ToJoystick()->VibStop();
	}
	return false;
}

// FUNCTION: SADX 0x00431ee0
bool SOCController::IsValid()
{
	return m_pInput->GetController(m_ControllerIndex)->IsValid();
}

// FUNCTION: SADX 0x00431f00
struct _GUID SOCController::FUN_00431f00()
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		return var1->ToJoystick()->FUN_009266c0();
	}
	if (var1->IsKeyboard())
	{
		return DAT_05ada104;
	}
	return DAT_01c76eb8;
}

// FUNCTION: SADX 0x00431fa0
struct _GUID SOCController::FUN_00431fa0()
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		return var1->ToJoystick()->FUN_009265f0();
	}
	return DAT_01c76eb8;
}

// FUNCTION: SADX 0x00432010
bool SOCController::VibStart(int param_1, int param_2)
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick() && m_PreVibSpeed != param_1)
	{
		m_bTimeLapse = false;
		m_VibTime = 1000.0;
		m_PreVibSpeed = param_1;
		m_VibStartTime = FUN_0041a800()->TimeGetTime();
		return var1->ToJoystick()->VibStart(param_1, param_2);
	}
	return false;
}

// FUNCTION: SADX 0x00432100
bool SOCController::Vib(int param_1, int param_2, double param_3)
{
	Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
	if (var1->IsJoystick())
	{
		m_VibTime = param_3;
		m_bTimeLapse = true;
		m_PreVibSpeed = param_1;
		m_VibStartTime = FUN_0041a800()->TimeGetTime();
		return var1->ToJoystick()->VibStart(param_1, param_2);
	}
	return false;
}

// FUNCTION: SADX 0x004321e0
void SOCController::Update()
{
	if (m_VibTime > 0.0 && FUN_0041a800()->TimeGetTime() >= m_VibStartTime + m_VibTime)
	{
		Magic::INPUT::Controller* var1 = m_pInput->GetController(m_ControllerIndex);
		if (var1->IsJoystick())
		{
			var1->ToJoystick()->VibStop();
		}
		if (m_bTimeLapse)
		{
			m_VibTime = -1.0;
			m_PreVibSpeed = 0;
		}
	}
}

// FUNCTION: SADX 0x004322d0
bool SOCControllerAll::IsPress(ControllerButton param_1) const
{
	for (int var1 = 0; var1 < 8; var1++)
	{
		if (FUN_00405f00()->GetController(var1)->IsPress(param_1))
		{
			return true;
		}
	}
	return false;
}

// FUNCTION: SADX 0x00432380
bool SOCControllerAll::IsDown(ControllerButton param_1) const
{
	for (int var1 = 0; var1 < 8; var1++)
	{
		if (FUN_00405f00()->GetController(var1)->IsDown(param_1))
		{
			return true;
		}
	}
	return false;
}
