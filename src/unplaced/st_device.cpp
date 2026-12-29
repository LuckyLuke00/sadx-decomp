#include "decls.h"
extern unsigned int _st_depthtbl_;

// FUNCTION: SADX 0x00419690
void _stCreateDevice(void)
{
	SOCCreateDevice();
}

// FUNCTION: SADX 0x004196a0
void _stSetDepthHigh(void)
{
	_st_depthtbl_ = 0x1c6e3f4;
}
