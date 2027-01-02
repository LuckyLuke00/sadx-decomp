#include "decls.h"
#include <windows.h>
#include "../advertise.h"
void __stdcall FUN_00929140(int *param_1);

namespace Magic
{
namespace Base
{
class MutexImpl
{
public:
	MutexImpl() : m_hObject(NULL) {}
	void* m_hObject;
};
}
}

// FUNCTION: SADX 0x00928840
Magic::Base::Mutex::~Mutex()
{
	if (m_pImpl->m_hObject != NULL)
	{
		CloseHandle(m_pImpl->m_hObject);
		m_pImpl->m_hObject = NULL;
	}
	if (m_pImpl != NULL)
	{
		delete m_pImpl;
	}
}

// FUNCTION: SADX 0x00928870
Magic::Base::Mutex::Mutex(const std::string& param_1, bool param_2)
{
	m_pImpl = new MutexImpl;
	m_pImpl->m_hObject = CreateMutexA(NULL, param_2, param_1.c_str());
}

namespace Magic
{
namespace Base
{
class CriticalSectionImpl
{
public:
	CriticalSectionImpl() { InitializeCriticalSection(&m_Handle); }
	~CriticalSectionImpl() { DeleteCriticalSection(&m_Handle); }
	void Acquire() { EnterCriticalSection(&m_Handle); }
	void Release() { LeaveCriticalSection(&m_Handle); }
private:
	CRITICAL_SECTION m_Handle;
};
}
}

// FUNCTION: SADX 0x009288c0
void Magic::Base::CriticalSection::Release()
{
	m_pImpl->Release();
}

// FUNCTION: SADX 0x009288d0
void Magic::Base::CriticalSection::Acquire()
{
	m_pImpl->Acquire();
}

// FUNCTION: SADX 0x009288e0
Magic::Base::CriticalSection::~CriticalSection()
{
	delete m_pImpl;
}

// FUNCTION: SADX 0x00928900
Magic::Base::CriticalSection::CriticalSection() : m_pImpl(0)
{
	m_pImpl = new CriticalSectionImpl;
}

// STUB: SADX 0x00928940
void FUN_00928940(void *param_1)
{
}

// FUNCTION: SADX 0x00928950
void __fastcall FUN_00928950(int *param_1, int param_2, double param_3)
{
	*(double *)((char *)param_1 + 0x68) += param_3;
	if (*(double *)((char *)param_1 + 0x68) > *(double *)((char *)param_1 + 0x60))
	{
		*(byte *)((char *)param_1 + 0x70) = 1;
		*(double *)((char *)param_1 + 0x68) = 0.0;
	}
	else
	{
		*(byte *)((char *)param_1 + 0x70) = 0;
	}
}

// STUB: SADX 0x00928980
int __fastcall FUN_00928980(int param_1, int param_2)
{
	return (int)0;
}

// FUNCTION: SADX 0x009289b0
int __fastcall FUN_009289b0(int param_1)
{
	return (*(int *)(param_1 + 0x50) - *(int *)(param_1 + 0x4c)) >> 2;
}

// FUNCTION: SADX 0x009289c0
void __fastcall FUN_009289c0(struct FUN_009289c0_0 *param_1, int param_2, double param_3)
{
	*(byte *)((char *)param_1 + 0x44) = 1;
	*(double *)((char *)param_1 + 0x60) = param_3;
}

// STUB: SADX 0x009289e0
int __fastcall FUN_009289e0(struct FUN_009289e0_0 *param_1)
{
	return (int)0;
}

// STUB: SADX 0x00928a20
float __fastcall FUN_00928a20(int param_1)
{
	return (float)0;
}

// FUNCTION: SADX 0x00928a60
double __fastcall FUN_00928a60(void *param_1)
{
	return *(double *)((char *)param_1 + 0x80);
}

// FUNCTION: SADX 0x00928a70
char __fastcall FUN_00928a70(void *param_1)
{
	return *(char *)((char *)param_1 + 0x44);
}

// STUB: SADX 0x00928af0
void __fastcall FUN_00928af0(struct FUN_009289c0_0 *param_1)
{
}

// STUB: SADX 0x00928bc0
double __fastcall FUN_00928bc0(struct FUN_009289c0_0 *param_1)
{
	return (double)0;
}

// STUB: SADX 0x00928bf0
float __fastcall FUN_00928bf0(void *param_1)
{
	return (float)0;
}

// STUB: SADX 0x00928c70
void FUN_00928c70(int param_1)
{
}

// STUB: SADX 0x00928cd0
void FUN_00928cd0(int param_1)
{
}

// STUB: SADX 0x00928d30
void __fastcall FUN_00928d30(int *param_1)
{
}

// STUB: SADX 0x00929020
int FUN_00929020(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00929140
void __stdcall FUN_00929140(int *param_1)
{
}

// STUB: SADX 0x009291a0
void __fastcall FUN_009291a0(int param_1)
{
}

// STUB: SADX 0x00929210
void __fastcall FUN_00929210(struct FUN_009289c0_0 *param_1)
{
}

// STUB: SADX 0x009292e0
void __fastcall FUN_009292e0(char *param_1, char *param_2, int param_3, char *param_4)
{
}
