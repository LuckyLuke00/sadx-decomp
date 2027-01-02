#pragma once

#include "../advertise.h"

// GLOBAL: SADX 0x009a4980
static const struct _GUID DAT_009a4980 = {0x01010101, 0x0101, 0x0101, {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01}};

namespace Magic
{
namespace INPUT
{
// VTABLE: SADX 0x00a5ca00
class MouseNull : public Mouse
{
public:
	MouseNull() : Mouse(-1) {}
	// FUNCTION: SADX 0x0040adf0
	virtual bool IsValid() const { return false; }
	virtual void Initialize() {}
	virtual void Finalize() {}
	virtual void Update() {}
	// FUNCTION: SADX 0x0040ad80
	virtual bool IsPress(MOUSEBTN_CODE param_1) const { return false; }
	virtual bool IsRelease(MOUSEBTN_CODE param_1) const { return false; }
	virtual bool IsLast(MOUSEBTN_CODE param_1) const { return false; }
	virtual bool IsDown(MOUSEBTN_CODE param_1) const { return false; }
	virtual int GetLX() const { return 0; }
	virtual int GetLY() const { return 0; }
	virtual int GetLZ() const { return 0; }
	// FUNCTION: SADX 0x0040ad90
	virtual void GetPos(int& param_1, int& param_2) const {}
	// FUNCTION: SADX 0x0040ada0
	virtual IPoint GetNormalPos() const { return IPoint::NIL; }
	static MouseNull* Instance();
private:
	static MouseNull s_Instance;
};

// VTABLE: SADX 0x00a5ca48
class JoystickNull : public Joystick
{
public:
	JoystickNull() : Joystick(-1) {}
	virtual bool IsValid() const { return false; }
	virtual void Initialize() {}
	virtual void Finalize() {}
	virtual void Update() {}
	virtual bool IsPress(JOYBTN_CODE param_1) const { return false; }
	virtual bool IsRelease(JOYBTN_CODE param_1) const { return false; }
	virtual bool IsLast(JOYBTN_CODE param_1) const { return false; }
	virtual bool IsDown(JOYBTN_CODE param_1) const { return false; }
	// FUNCTION: SADX 0x0040ae10
	virtual struct _GUID FUN_009266c0() const { return DAT_009a4980; }
	virtual struct _GUID FUN_009265f0() const { return DAT_009a4980; }
	static JoystickNull* Instance();
private:
	static JoystickNull s_Instance;
};

// VTABLE: SADX 0x00a5ca94
class ControllerNull : public Controller
{
public:
	ControllerNull() : Controller(-1) {}
	virtual bool IsMouse() const { return false; }
	virtual bool IsKeyboard() const { return false; }
	virtual bool IsJoystick() const { return false; }
	virtual bool IsValid() const { return false; }
	static ControllerNull* Instance();
private:
	static ControllerNull s_Instance;
};

// VTABLE: SADX 0x00a5caf4
class KeyboardNull : public Keyboard
{
public:
	KeyboardNull() : Keyboard(-1) {}
	virtual bool IsValid() const { return false; }
	virtual void Initialize() {}
	virtual void Finalize() {}
	virtual void Update() {}
	virtual bool IsPress(KEYBTN_CODE param_1) const { return false; }
	virtual bool IsRelease(KEYBTN_CODE param_1) const { return false; }
	virtual bool IsLast(KEYBTN_CODE param_1) const { return false; }
	virtual bool IsDown(KEYBTN_CODE param_1) const { return false; }
	virtual bool GetKeystroke(Keystroke& param_1) { return false; }
	static KeyboardNull* Instance();
private:
	static KeyboardNull s_Instance;
};
}
}
