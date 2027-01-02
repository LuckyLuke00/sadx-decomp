#include "decls.h"

// FUNCTION: SADX 0x00430e40
void syHwInit(void)
{
	stDirect3DInit();
	syTmrInit();
}

// FUNCTION: SADX 0x00430e50
void syHwFinish(void)
{
	stFinishVertex();
	stDirect3DFinish();
}
