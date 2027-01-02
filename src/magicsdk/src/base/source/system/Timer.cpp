#include "decls.h"
#include "../../../../../advertise.h"
#include "../platform/win32/TimerWin32.h"

// DIFF: frame: the original frame has 4 more bytes; their source is unknown.
// FUNCTION: SADX 0x00929760
double Magic::Base::Timer::GetAbsoluteTime() const
{
	return m_pTimer->GetAbsoluteTime();
}

// FUNCTION: SADX 0x009297a0
Magic::Base::Timer::~Timer()
{
	delete m_pTimer;
}

// FUNCTION: SADX 0x009297b0
Magic::Base::Timer::Timer()
{
	m_pTimer = new TimerImpl();
}
