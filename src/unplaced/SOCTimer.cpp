#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x004caf80
int SOCTimer::TimeGetTime() const
{
	return (int)GetAbsoluteTime();
}
