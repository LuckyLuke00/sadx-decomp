#include "decls.h"
extern struct task *pE102Lightning;

// FUNCTION: SADX 0x007d8b60
void ef_e102lightning_loop(struct task *tp)
{
	LoopTaskC(tp);
}

// STUB: SADX 0x007d8ce0
void Create_e102lightning(float x, float y, float z, long childtask_num)
{
}

// FUNCTION: SADX 0x007d8d30
void Delete_e102lightning()
{
	if (pE102Lightning)
	{
		FreeTask(pE102Lightning);
		pE102Lightning = 0;
	}
}
