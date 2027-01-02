#include "decls.h"
#include "../advertise.h"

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
