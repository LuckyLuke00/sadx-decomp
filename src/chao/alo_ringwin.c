#include "decls.h"
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
void FUN_00711100(long param_1);
void ALO_RingWinSetPos(float px, float py, unsigned long flag);

struct SWork
{
	float field_0x0;
	float field_0x4;
	float field_0x8;
	long field_0xc;
	int field_0x10[7];
};

// GLOBAL: SADX 0x060c60c0
static struct SWork gWork;

// GLOBAL: SADX 0x060c60ec
static struct task *gTask;

// STUB: SADX 0x00710a10
long DigitsToInt(const signed char *dig)
{
	return (long)0;
}

// FUNCTION: SADX 0x007110e0
void ALO_RingWinDelete()
{
	if (gTask)
	{
		FreeTask(gTask);
		gTask = 0;
	}
}

// FUNCTION: SADX 0x00711140
void ALO_RingWinAdd(long num)
{
	FUN_00711100(gWork.field_0xc + num);
}

// FUNCTION: SADX 0x00711160
void ALO_RingWinSetPos(float px, float py, unsigned long flag)
{
	if (flag & 1)
	{
		px = px - 94.0;
	}
	else if (flag & 2)
	{
		px = px - 188.0;
	}
	if (flag & 4)
	{
		py = py - 94.0;
	}
	else if (flag & 8)
	{
		py = py - 40.0;
	}
	gWork.field_0x0 = px;
	gWork.field_0x4 = py;
}

// FUNCTION: SADX 0x007111c0
void ALO_RingWinCreate(float px, float py, unsigned long flag)
{
	memset(&gWork, 0, sizeof(gWork));
	gTask = CreateElementalTask(0, 3, FTaskExec);
	ALO_RingWinSetPos(px, py, flag);
}
