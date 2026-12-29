#include "decls.h"
extern struct task *pTask_Particle;

// FUNCTION: SADX 0x005b9950
void E102Hit_Exit()
{
	FUN_005b9960();
}

// FUNCTION: SADX 0x005b9960
void FUN_005b9960()
{
	if (pTask_Particle != 0)
	{
		FreeTask(pTask_Particle);
		pTask_Particle = 0;
	}
}

// STUB: SADX 0x005b9990
void E102Hit(struct NJS_POINT3 *pPos, float fOffsetZ)
{
}

// STUB: SADX 0x005b9a10
void partile_Set(struct NJS_POINT3 *pPos, float fOffsetZ)
{
}
