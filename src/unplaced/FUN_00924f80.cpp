#include "decls.h"
#include <windows.h>
#include <stdio.h>
#include "../advertise.h"
#include "FUN_00927e20.h"
void FUN_00926590(int param_1, int param_2);
struct FUN_00924f80_0;

using namespace Magic::INPUT;

extern bool DAT_06298e08;

class Magic::INPUT::InputImpl
{
public:
	virtual void FUN_00927b20(void* param_1, void* param_2) = 0;
	virtual void FUN_00927570() = 0;
	virtual void FUN_00927470() = 0;
	virtual Mouse* FUN_00927550(int param_1) const = 0;
	virtual Keyboard* FUN_00927450(int param_1) const = 0;
	virtual Joystick* FUN_00927520(int param_1) const = 0;
	virtual Controller* FUN_009274f0(int param_1) const = 0;
	virtual void FUN_00927430(void* param_1, unsigned int param_2, unsigned int param_3, long param_4) = 0;
	virtual int FUN_00927410() const = 0;
	virtual int FUN_009273f0() const = 0;
	virtual int FUN_009273b0() const = 0;
};

// VTABLE: SADX 0x00a5caa8
class FUN_00928090_0 : public InputImpl
{
public:
	FUN_00928090_0()
	{
		field_0x14 = 0;
		field_0x10 = 0;
		field_0x4 = 0;
	}
	virtual void FUN_00927b20(void* param_1, void* param_2);
	virtual void FUN_00927570();
	virtual void FUN_00927470();
	virtual Mouse* FUN_00927550(int param_1) const;
	virtual Keyboard* FUN_00927450(int param_1) const;
	virtual Joystick* FUN_00927520(int param_1) const;
	virtual Controller* FUN_009274f0(int param_1) const;
	virtual void FUN_00927430(void* param_1, unsigned int param_2, unsigned int param_3, long param_4);
	virtual int FUN_00927410() const;
	virtual int FUN_009273f0() const;
	virtual int FUN_009273b0() const;
private:
	int field_0x4;
	void* field_0x8;
	void* field_0xc;
	Mouse* field_0x10;
	Keyboard* field_0x14;
	std::vector<Joystick*> field_0x18;
	std::vector<Controller*> field_0x28;
};

// GLOBAL: SADX 0x05ab1584
Magic::INPUT::MouseNull Magic::INPUT::MouseNull::s_Instance;

// GLOBAL: SADX 0x05ab158c
Magic::INPUT::JoystickNull Magic::INPUT::JoystickNull::s_Instance;

// GLOBAL: SADX 0x05ab1594
Magic::INPUT::ControllerNull Magic::INPUT::ControllerNull::s_Instance;

// GLOBAL: SADX 0x05ab159c
Magic::INPUT::KeyboardNull Magic::INPUT::KeyboardNull::s_Instance;

// GLOBAL: SADX 0x05ab15a4
const Magic::INPUT::IPoint Magic::INPUT::IPoint::NIL = Magic::INPUT::IPoint(-1.0e10f, -1.0e10f);

// GLOBAL: SADX 0x06299460
const Magic::INPUT::IPoint Magic::INPUT::IPoint::ZERO = Magic::INPUT::IPoint(0.0f, 0.0f);

// STUB: SADX 0x00924f80
void __fastcall FUN_00924f80(struct FUN_00924f80_0 *param_1, int param_2, float *param_3)
{
}

// STUB: SADX 0x00924fd0
void __fastcall FUN_00924fd0(int param_1)
{
}

// STUB: SADX 0x00925a10
void __fastcall FUN_00925a10(int param_1, int param_2, int param_3)
{
}

// FUNCTION: SADX 0x00925cd0
int __fastcall FUN_00925cd0(int param_1)
{
	int var1;
	var1 = *(int *)(param_1 + 0x38);
	var1 += var1;
	return *(int *)(param_1 + 0x1c + var1 * 8);
}

// FUNCTION: SADX 0x00925ce0
int __fastcall FUN_00925ce0(int param_1)
{
	int var1;
	var1 = *(int *)(param_1 + 0x38);
	var1 += var1;
	return *(int *)(param_1 + 0x18 + var1 * 8);
}

// FUNCTION: SADX 0x00925cf0
int __fastcall FUN_00925cf0(int param_1)
{
	int var1;
	var1 = *(int *)(param_1 + 0x38);
	var1 += var1;
	return *(int *)(param_1 + 0x14 + var1 * 8);
}

// STUB: SADX 0x00925d00
void __fastcall FUN_00925d00(int param_1, int param_2, int *param_3, int *param_4)
{
}

// STUB: SADX 0x00925d70
int FUN_00925d70(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00925d90
int __fastcall FUN_00925d90(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00925dc0
int __fastcall FUN_00925dc0(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00925e10
int __fastcall FUN_00925e10(int *param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00925e60
int __fastcall FUN_00925e60(int *param_1, int param_2)
{
	return (int)0;
}

// FUNCTION: SADX 0x00925ec0
void __fastcall FUN_00925ec0(int param_1)
{
	int var1 = *(int *)(param_1 + 0x10);
	if (var1 != 0)
	{
		(*(void (__stdcall **)(int))(*(int *)var1 + 0x20))(var1);
	}
	*(int *)(param_1 + 0x10) = 0;
}

// STUB: SADX 0x00925ee0
void __fastcall FUN_00925ee0(int param_1)
{
}

// STUB: SADX 0x00925fa0
void __fastcall FUN_00925fa0(struct HWND__ *param_1, float *param_2)
{
}

// STUB: SADX 0x00926040
void __fastcall FUN_00926040(int param_1)
{
}

// STUB: SADX 0x009260c0
void __fastcall FUN_009260c0(int param_1, int param_2, int param_3)
{
}

// STUB: SADX 0x009261c0
int __fastcall FUN_009261c0(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00926210
int FUN_00926210(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00926230
int __fastcall FUN_00926230(void *param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00926270
int __fastcall FUN_00926270(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x009262e0
int __fastcall FUN_009262e0(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00926350
int __fastcall FUN_00926350(int param_1, int param_2)
{
	return (int)0;
}

// FUNCTION: SADX 0x009263c0
char __fastcall FUN_009263c0(int param_1)
{
	return *(char *)(param_1 + 0x3a4);
}

// FUNCTION: SADX 0x009263d0
void __fastcall FUN_009263d0(int param_1)
{
	int var1 = *(int *)(param_1 + 0x10);
	if (var1 != 0)
	{
		(*(void (__stdcall **)(int))(*(int *)var1 + 0x20))(var1);
	}
	*(int *)(param_1 + 0x10) = 0;
}

// STUB: SADX 0x00926590
void FUN_00926590(int param_1, int param_2)
{
}

// STUB: SADX 0x009265f0
void __fastcall FUN_009265f0(int param_1, int param_2)
{
}

// STUB: SADX 0x009266c0
void __stdcall FUN_009266c0(int *param_1)
{
}

// STUB: SADX 0x00926720
int __fastcall FUN_00926720(int param_1, int param_2, int param_3, int param_4)
{
	return (int)0;
}

// FUNCTION: SADX 0x00926820
void FUN_00926820()
{
	return;
}

// STUB: SADX 0x00926830
void __fastcall FUN_00926830(int param_1)
{
}

// STUB: SADX 0x009270d0
void FUN_009270d0(int *param_1, int param_2)
{
}

// STUB: SADX 0x00927220
void FUN_00927220(float *param_1, float param_2)
{
}

// STUB: SADX 0x00927240
void FUN_00927240(float *param_1, float param_2)
{
}

// STUB: SADX 0x00927260
void FUN_00927260(float *param_1, float *param_2)
{
}

// STUB: SADX 0x00927270
void FUN_00927270(float *param_1, float *param_2)
{
}

// STUB: SADX 0x00927280
void FUN_00927280(float *param_1, float param_2)
{
}

// STUB: SADX 0x009272c0
float FUN_009272c0(float *param_1)
{
	return (float)0;
}

// STUB: SADX 0x009272f0
void FUN_009272f0(float *param_1)
{
}

// STUB: SADX 0x00927340
void FUN_00927340(float *param_1, float *param_2)
{
}

// FUNCTION: SADX 0x009273a0
KeyboardNull* KeyboardNull::Instance()
{
	return &s_Instance;
}

// FUNCTION: SADX 0x009273b0
int FUN_00928090_0::FUN_009273b0() const
{
	int var1 = 0;
	for (int var2 = 0; var2 < (int)field_0x18.size(); var2++)
	{
		if (field_0x18[var2]->IsValid())
		{
			var1++;
		}
	}
	return var1;
}

// FUNCTION: SADX 0x009273f0
int FUN_00928090_0::FUN_009273f0() const
{
	return FUN_00927450(0)->IsValid() ? 1 : 0;
}

// FUNCTION: SADX 0x00927410
int FUN_00928090_0::FUN_00927410() const
{
	return FUN_00927550(0)->IsValid() ? 1 : 0;
}

#pragma optimize("", off)
// STUB: SADX 0x00927430
void FUN_00928090_0::FUN_00927430(void* param_1, unsigned int param_2, unsigned int param_3, long param_4)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00927450
Keyboard* FUN_00928090_0::FUN_00927450(int param_1) const
{
	if (field_0x14 != 0 && param_1 == 0)
	{
		return field_0x14;
	}
	return KeyboardNull::Instance();
}

// FUNCTION: SADX 0x00927470
void FUN_00928090_0::FUN_00927470()
{
	if (DAT_06298e08)
	{
		FUN_00927570();
		FUN_00927b20(field_0x8, field_0xc);
		DAT_06298e08 = false;
	}
	if (field_0x10 != 0)
	{
		field_0x10->Update();
	}
	if (field_0x14 != 0)
	{
		field_0x14->Update();
	}
	for (int var1 = 0; var1 < (int)field_0x18.size(); var1++)
	{
		field_0x18[var1]->Update();
	}
}

// FUNCTION: SADX 0x009274f0
Controller* FUN_00928090_0::FUN_009274f0(int param_1) const
{
	if (param_1 < (int)field_0x28.size())
	{
		return field_0x28[param_1];
	}
	return ControllerNull::Instance();
}

// FUNCTION: SADX 0x00927520
Joystick* FUN_00928090_0::FUN_00927520(int param_1) const
{
	if (param_1 < (int)field_0x18.size())
	{
		return field_0x18[param_1];
	}
	return JoystickNull::Instance();
}

// FUNCTION: SADX 0x00927550
Mouse* FUN_00928090_0::FUN_00927550(int param_1) const
{
	if (field_0x10 != 0 && param_1 == 0)
	{
		return field_0x10;
	}
	return MouseNull::Instance();
}

// FUNCTION: SADX 0x00927570
void FUN_00928090_0::FUN_00927570()
{
	if (field_0x10 != 0)
	{
		field_0x10->Finalize();
		delete field_0x10;
		field_0x10 = 0;
	}
	if (field_0x14 != 0)
	{
		field_0x14->Finalize();
		delete field_0x14;
		field_0x14 = 0;
	}
	for (int var1 = 0; var1 < (int)field_0x18.size(); var1++)
	{
		field_0x18[var1]->Finalize();
		delete field_0x18[var1];
	}
	field_0x18.clear();
	field_0x28.clear();
}

// STUB: SADX 0x00927650
void __fastcall FUN_00927650(int param_1)
{
}

#pragma optimize("", off)
// STUB: SADX 0x00927b20
void FUN_00928090_0::FUN_00927b20(void* param_1, void* param_2)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00927e20
ControllerNull* ControllerNull::Instance()
{
	return &s_Instance;
}

// FUNCTION: SADX 0x00927e30
JoystickNull* JoystickNull::Instance()
{
	return &s_Instance;
}

// FUNCTION: SADX 0x00927e40
MouseNull* MouseNull::Instance()
{
	return &s_Instance;
}

// FUNCTION: SADX 0x00927e50
Joystick* Controller::ToJoystick() const
{
	return IsJoystick() ? (Joystick*)this : 0;
}

// FUNCTION: SADX 0x00927e70
Keyboard* Controller::ToKeyboard() const
{
	return IsKeyboard() ? (Keyboard*)this : 0;
}

// STUB: SADX 0x00927e90
void __fastcall FUN_00927e90(int param_1)
{
}

// FUNCTION: SADX 0x00927ea0
bool Input::IsJoystickConnected(int param_1) const
{
	return GetJoystick(param_1)->IsValid();
}

// FUNCTION: SADX 0x00927ec0
bool Input::IsKeyboardConnected(int param_1) const
{
	return GetKeyboard(param_1)->IsValid();
}

// FUNCTION: SADX 0x00927ee0
bool Input::IsMouseConnected(int param_1) const
{
	return GetMouse(param_1)->IsValid();
}

// FUNCTION: SADX 0x00927f00
int Input::GetJoystickNum() const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_009273b0();
	}
	return 0;
}

// FUNCTION: SADX 0x00927f20
int Input::GetKeyboardNum() const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_009273f0();
	}
	return 0;
}

// FUNCTION: SADX 0x00927f40
int Input::GetMouseNum() const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_00927410();
	}
	return 0;
}

// FUNCTION: SADX 0x00927f60
void Input::WndProc(void* param_1, unsigned int param_2, unsigned int param_3, long param_4)
{
	if (m_pInputImpl != 0)
	{
		m_pInputImpl->FUN_00927430(param_1, param_2, param_3, param_4);
	}
}

// FUNCTION: SADX 0x00927f80
Controller* Input::GetController(int param_1) const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_009274f0(param_1);
	}
	return ControllerNull::Instance();
}

// FUNCTION: SADX 0x00927fa0
Joystick* Input::GetJoystick(int param_1) const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_00927520(param_1);
	}
	return JoystickNull::Instance();
}

// FUNCTION: SADX 0x00927fc0
Keyboard* Input::GetKeyboard(int param_1) const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_00927450(param_1);
	}
	return KeyboardNull::Instance();
}

// FUNCTION: SADX 0x00927fe0
Mouse* Input::GetMouse(int param_1) const
{
	if (m_pInputImpl != 0)
	{
		return m_pInputImpl->FUN_00927550(param_1);
	}
	return MouseNull::Instance();
}

// FUNCTION: SADX 0x00928000
void Input::Update()
{
	if (m_pInputImpl != 0)
	{
		m_pInputImpl->FUN_00927470();
	}
}

// FUNCTION: SADX 0x00928020
void Input::Finalize()
{
	if (m_pInputImpl != 0)
	{
		m_pInputImpl->FUN_00927570();
	}
}

// FUNCTION: SADX 0x00928040
void Input::Initialize(void* param_1, void* param_2)
{
	if (m_pInputImpl != 0)
	{
		m_pInputImpl->FUN_00927b20(param_1, param_2);
	}
}

// FUNCTION: SADX 0x00928060
Input::~Input()
{
	if (m_pInputImpl != 0)
	{
		delete m_pInputImpl;
		m_pInputImpl = 0;
	}
}

// FUNCTION: SADX 0x00928090
Input::Input() : m_pInputImpl(0)
{
	m_pInputImpl = new FUN_00928090_0;
}
