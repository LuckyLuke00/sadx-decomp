#include "decls.h"
#include "TimerWin32.h"

// FUNCTION: SADX 0x009283a0
void Magic::Base::TimerImpl::Reset()
{
	memset(&m_PerfFreq, 0, sizeof(m_PerfFreq));
	memset(&m_InitCounter, 0, sizeof(m_InitCounter));
	QueryPerformanceFrequency(&m_PerfFreq);
	QueryPerformanceCounter(&m_InitCounter);
}

// FUNCTION: SADX 0x009283c0
double Magic::Base::TimerImpl::GetAbsoluteTime() const
{
	LARGE_INTEGER var1;
	var1.QuadPart = 0;
	QueryPerformanceCounter(&var1);
	return (double)(var1.QuadPart - m_InitCounter.QuadPart) / (double)m_PerfFreq.QuadPart * 1000.0;
}

// FUNCTION: SADX 0x00928400
Magic::Base::TimerImpl::~TimerImpl()
{
}

// FUNCTION: SADX 0x00928410
Magic::Base::TimerImpl::TimerImpl()
{
	Reset();
}
