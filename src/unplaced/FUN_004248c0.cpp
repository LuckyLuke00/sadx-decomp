#include "decls.h"
#include "../advertise.h"

// STUB: SADX 0x004248c0
void __fastcall FUN_004248c0(void *param_1, int param_2)
{
}

// FUNCTION: SADX 0x004248f0
float __stdcall FUN_004248f0(int param_1)
{
	return 0.0f;
}

// FUNCTION: SADX 0x00424900
char __stdcall FUN_00424900(int param_1, int param_2, int param_3, int param_4)
{
	return 0;
}

// STUB: SADX 0x00424910
int SOCInput::WhoPress(SOCController::ControllerButton param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x00424950
void SOCInput::SetActiveIndex(int param_1)
{
	m_ActiveIndex = param_1;
}

int SOCInput::GetActiveIndex()
{
	return m_ActiveIndex;
}

// FUNCTION: SADX 0x00424960
char* SOCFileStream::GetBuffer() const
{
	return field_0x0;
}
