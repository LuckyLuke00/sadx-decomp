#include "decls.h"
extern struct ADVERTISE_WORK AdvertiseWork;
extern struct task *pNpcMilesTask;
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);

// FUNCTION: SADX 0x00573e40
void FUN_00573e40(void)
{
	memset(&AdvertiseWork, 0, sizeof(AdvertiseWork));
	pNpcMilesTask = 0;
}
