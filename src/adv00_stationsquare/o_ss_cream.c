#include "decls.h"
extern struct NJS_POINT3 *_CreamSplineDataBuff;
extern unsigned char flagKillCreamManager;
extern unsigned char _flagCreamCreated;

// FUNCTION: SADX 0x00691b20
void CreamManagerDestruct(struct task *tp)
{
	void *var1 = _CreamSplineDataBuff;

	_flagCreamCreated = 0;
	flagKillCreamManager = 0;
	if (var1 != 0)
	{
		syFree(var1);
		_CreamSplineDataBuff = 0;
	}
}

// STUB: SADX 0x00691d60
void FUN_00691d60(void *param_1)
{
}

// FUNCTION: SADX 0x006922a0
void CreateCreamManager(unsigned long idx)
{
	struct task *local_4;

	if (_flagCreamCreated == 0)
	{
		local_4 = CreateElementalTask(2, 4, CreamManager);
		if (local_4 != NULL)
		{
			local_4->twp->counter.l = idx;
			local_4->dest = CreamManagerDestruct;
			_flagCreamCreated = 1;
			flagKillCreamManager = 0;
		}
	}
}
