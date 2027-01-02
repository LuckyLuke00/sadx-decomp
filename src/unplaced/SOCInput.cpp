#include "decls.h"
#include <windows.h>
#include "../advertise.h"
#include "../ConfigManager.h"

// GLOBAL: SADX 0x01c6e898
static struct _GUID DAT_01c6e898 = {0x01010101, 0x0101, 0x0101, {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01}};

// GLOBAL: SADX 0x05ad9644
static struct _GUID DAT_05ad9644;

// GLOBAL: SADX 0x05ad9654
struct _GUID DAT_05ad9654 = DAT_05ad9644;

// GLOBAL: SADX 0x05ad9664
static int DAT_05ad9664;

extern "C" void pdMouseInit(void);
extern "C" void pdMouseExit(void);
extern "C" void pdKbdInit(void);
extern "C" void pdKbdExit(void);
extern struct FUN_0040edc0_2 DAT_0629948c;
extern bool DAT_05ab42ba;

// GLOBAL: SADX 0x05ad9668
SOCControllerAll* DAT_05ad9668;

// FUNCTION: SADX 0x00424910
int SOCInput::WhoPress(SOCController::ControllerButton param_1)
{
	int var1;

	for (var1 = 0; var1 < 8; var1++)
	{
		if (m_pController[var1]->IsPress(param_1))
		{
			return var1;
		}
	}
	return -1;
}

// FUNCTION: SADX 0x00424970
SOCInput::SOCInput() : m_Peri(0), m_Keyboard(0), m_MouseInfo(0), m_MouseButton(0), m_MouseAxis(0)
{
	m_pInput = new Magic::INPUT::Input;
	for (int var1 = 0; var1 < 8; var1++)
	{
		m_pController[var1] = new SOCController(m_pInput, var1);
	}
	m_ActiveIndex = -1;
	field_0x48 = SOCController::BTN_A;
}

// FUNCTION: SADX 0x00424a70
SOCController::ControllerButton SOCInput::GetEnterButtonAssign() const
{
	return field_0x48;
}

// FUNCTION: SADX 0x00424a80
SOCController::ControllerButton SOCInput::FUN_00424a80() const
{
	return field_0x48 == SOCController::BTN_A ? SOCController::BTN_B : SOCController::BTN_A;
}

// FUNCTION: SADX 0x00424a90
void SOCInput::Initialize(void* param_1, void* param_2)
{
	m_pInput->Initialize(param_1, param_2);
	pdKbdInit();
	pdMouseInit();
}

// FUNCTION: SADX 0x00424ac0
void SOCInput::Finalize()
{
	pdKbdExit();
	pdMouseExit();
	m_pInput->Finalize();
}

// FUNCTION: SADX 0x00424ae0
void SOCInput::PeripheralInit(struct PDS_PERIPHERAL* param_1, int param_2)
{
	m_Peri = param_1;
	m_PeriNum = param_2;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
void SOCInput::PeripheralFinish()
{
}

// FUNCTION: SADX 0x00424b00
void SOCInput::KeyboardInit(struct PDS_KEYBOARD* param_1, int param_2)
{
	m_Keyboard = param_1;
	m_KeyboardNum = param_2;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
void SOCInput::KeyboardFinish()
{
}

// FUNCTION: SADX 0x00424b20
void SOCInput::MouseInit(struct PDS_MOUSE_INFO* param_1, struct PDS_MOUSE_BUTTON* param_2, struct PDS_MOUSE_AXIS* param_3, int param_4)
{
	m_MouseInfo = param_1;
	m_MouseButton = param_2;
	m_MouseAxis = param_3;
	m_MouseNum = param_4;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
void SOCInput::MouseFinish()
{
}

// FUNCTION: SADX 0x00424b40
SOCController* SOCInput::GetActiveController()
{
	if (m_ActiveIndex >= 0 && m_ActiveIndex < 8 && m_pController[m_ActiveIndex] != 0)
	{
		return m_pController[m_ActiveIndex];
	}
	if (DAT_05ad9668 == 0)
	{
		DAT_05ad9668 = new SOCControllerAll;
	}
	return DAT_05ad9668;
}

// FUNCTION: SADX 0x00424b90
SOCController* SOCInput::GetController(int param_1)
{
	if (param_1 >= 0 && param_1 < 8 && m_pController[param_1] != 0)
	{
		return m_pController[param_1];
	}
	if (DAT_05ad9668 == 0)
	{
		DAT_05ad9668 = new SOCControllerAll;
	}
	return DAT_05ad9668;
}

struct FUN_00424be0_0
{
	int field_0x0;
	unsigned long field_0x4;
};

// PLACEHOLDER: UNKNOWN_CLAMP_INLINE: likely an inline function, since the four fields are compared as an int.
static __inline int UNKNOWN_CLAMP_INLINE(int param_1, int param_2, int param_3)
{
	if (param_1 < param_2)
	{
		return param_2;
	}
	if (param_1 > param_3)
	{
		return param_3;
	}
	return param_1;
}

// FUNCTION: SADX 0x00424be0
void SOCInput::Update()
{
	int var1;
	unsigned long var2;

	m_pInput->Update();
	for (var1 = 0; var1 < 8; var1++)
	{
		if (m_pController[var1] != 0)
		{
			m_pController[var1]->Update();
		}
	}
	var2 = 0;
	if (m_Peri != 0)
	{
		var2 = m_Peri->on;
		m_Peri->on = 0;
		m_Peri->off = 0;
		m_Peri->press = 0;
		m_Peri->release = 0;
		m_Peri->x1 = 0;
		m_Peri->y1 = 0;
		m_Peri->x2 = 0;
		m_Peri->y2 = 0;
	}

	FUN_00424be0_0 var3[11] = {{0, 8}, {1, 0x10}, {2, 0x20}, {3, 0x40}, {4, 0x80}, {5, 4}, {6, 2}, {7, 0x400}, {8, 0x200}, {9, 0x10000}, {10, 0x20000}};

	if (m_Keyboard != 0)
	{
		Magic::INPUT::Keyboard* var4 = m_pInput->GetKeyboard(0);
		if (var4 != 0)
		{
			for (var1 = 0; var1 != 11; var1++)
			{
				ConfigManager::FUN_0040efd0();
				FUN_0040edc0_0* var5 = DAT_0629948c.FUN_0040edc0(DAT_05ad9644, 0, var3[var1].field_0x0);
				if (var5 != 0 && var4->IsDown((Magic::INPUT::KEYBTN_CODE)(var5->field_0x0 == 5 ? var5->field_0x4 : -1)))
				{
					DAT_05ad9654 = DAT_05ad9644;
					m_Peri->on |= var3[var1].field_0x4;
				}
			}
			if (m_Peri->on & 0x10)
			{
				m_Peri->y1 = -0x80;
			}
			else if (m_Peri->on & 0x20)
			{
				m_Peri->y1 = 0x80;
			}
			if (m_Peri->on & 0x80)
			{
				m_Peri->x1 = 0x80;
			}
			else if (m_Peri->on & 0x40)
			{
				m_Peri->x1 = -0x80;
			}
		}
	}
	for (var1 = 0; var1 < 8; var1++)
	{
		bool var6 = false;
		SOCController* var7 = GetController(var1);
		if (var7 != 0 && var7->IsValid() && DAT_05ad9644 != var7->FUN_00431f00() && DAT_01c6e898 != var7->FUN_00431f00())
		{
			for (int var8 = 0; var8 != 11; var8++)
			{
				if (var7->IsDown((SOCController::ControllerButton)var3[var8].field_0x0))
				{
					m_Peri->on |= var3[var8].field_0x4;
					var6 = true;
				}
			}
			short var9 = (short)(var7->GetValue(SOCController::BTN_LEFT) * 127.0);
			short var10 = (short)(var7->GetValue(SOCController::BTN_RIGHT) * 127.0);
			short var11 = (short)(var7->GetValue(SOCController::BTN_UP) * 127.0);
			short var12 = (short)(var7->GetValue(SOCController::BTN_DOWN) * 127.0);
			m_Peri->x1 -= var9;
			m_Peri->x1 += var10;
			m_Peri->y1 -= var11;
			m_Peri->y1 += var12;
			if (var9 || var10 || var11 || var12 || var6)
			{
				DAT_05ad9654 = var7->FUN_00431f00();
			}
		}
	}
	m_Peri->x1 = UNKNOWN_CLAMP_INLINE(m_Peri->x1, -0x80, 0x7f);
	m_Peri->y1 = UNKNOWN_CLAMP_INLINE(m_Peri->y1, -0x80, 0x7f);
	m_Peri->x2 = UNKNOWN_CLAMP_INLINE(m_Peri->x2, -0x80, 0x7f);
	m_Peri->y2 = UNKNOWN_CLAMP_INLINE(m_Peri->y2, -0x80, 0x7f);
	if (m_Peri != 0)
	{
		if (DAT_05ab42ba == true)
		{
			DAT_05ab42ba = false;
			DAT_05ad9664 = 4;
			m_Peri->on |= 8;
		}
		if (DAT_05ad9664 > 0)
		{
			DAT_05ad9664--;
			if (DAT_05ad9664 <= 0)
			{
				m_Peri->on |= 8;
			}
		}
		if (m_Peri->on & 0x20000)
		{
			m_Peri->l = 0xff;
		}
		else
		{
			m_Peri->l = 0;
		}
		if (m_Peri->on & 0x10000)
		{
			m_Peri->r = 0xff;
		}
		else
		{
			m_Peri->r = 0;
		}
		m_Peri->off = ~m_Peri->on;
		m_Peri->press = (m_Peri->on ^ var2) & m_Peri->on;
		m_Peri->release = (m_Peri->on ^ var2) & var2;
	}
}
