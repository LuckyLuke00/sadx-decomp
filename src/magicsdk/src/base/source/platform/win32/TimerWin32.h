#pragma once
#include <windows.h>

namespace Magic
{
namespace Base
{
class TimerImpl
{
public:
	TimerImpl();
	~TimerImpl();
	double GetAbsoluteTime() const;
	void Reset();
private:
	LARGE_INTEGER m_PerfFreq;
	LARGE_INTEGER m_InitCounter;
};
}
}
