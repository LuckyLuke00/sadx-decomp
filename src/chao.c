#include "decls.h"
#include <string.h>
extern struct EXTRA extra_list[];
void FUN_004ff2a0(void);
void FUN_004ff280(void);
void FUN_004ff2a0();
extern short ssStageNumber;
extern short ssActNumber;
void FUN_0049e8b0(struct task *param_1);
extern signed char WarpFlag;
extern struct _al_status *warp_status;
extern unsigned char nbExtra;

// STUB: SADX 0x004ff1f0
void ClearExtraDisplay()
{
}

// FUNCTION: SADX 0x004ff280
void FUN_004ff280(void)
{
	WarpFlag = 0xff;
	warp_status = 0;
}

// STUB: SADX 0x004ff2a0
void FUN_004ff2a0()
{
}

// FUNCTION: SADX 0x004ff3e0
void ExtraDisplay(struct task *tp)
{
	unsigned short local_8;
	local_8 = (unsigned short)((((short)ssStageNumber << 8) | (short)ssActNumber) >> 8 & 0xff);
	if (local_8 == 0x27 || local_8 == 0x28 || local_8 == 0x29)
	{
		tp->exec = FUN_0049e8b0;
	}
	else
	{
		tp->exec = ExtraDisplayExecutor;
	}
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
}

// FUNCTION: SADX 0x004ff8b0
void ExtraDisplayInit()
{
	CreateElementalTask(2, 2, ExtraDisplay);
}

// FUNCTION: SADX 0x004ff8d0
long Extra_Get(long pno)
{
	int local_8 = -1;
	if ((int)nbExtra > 0)
	{
		nbExtra--;
		local_8 = extra_list[nbExtra].num;
	}
	return local_8;
}

// FUNCTION: SADX 0x004ff910
long GetNumOfExtra()
{
	return nbExtra;
}
