#include "decls.h"
extern struct taskwk *camera_twp;

// FUNCTION: SADX 0x007f0e60
long CheckRangeInSht(struct task *pTask, float fRange)
{
	float local_c = pTask->twp->pos.x - camera_twp->pos.x;
	float var1 = pTask->twp->pos.y - camera_twp->pos.y;
	float local_8 = pTask->twp->pos.z - camera_twp->pos.z;
	if (local_c * local_c + var1 * var1 + local_8 * local_8 > fRange)
	{
		return 0;
	}
	return 1;
}
