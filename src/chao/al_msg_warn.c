#include "decls.h"
void FUN_0044c7e0(struct task *param_1);

struct SWork
{
	signed char field_0x0;
	float field_0x4;
	float field_0x8;
	float field_0xc;
	float field_0x10;
	struct SAlMsgWin *field_0x14;
};

// GLOBAL: SADX 0x05b2ca48
static struct task *gTask;

// GLOBAL: SADX 0x05b2ca50
static struct SWork gWork[4];

// GLOBAL: SADX 0x05b2cab0
static int gRefCount;

// STUB: SADX 0x0044c7e0
void FUN_0044c7e0(struct task *param_1)
{
}

// FUNCTION: SADX 0x0044c830
void AlMsgWarnCreate(int winid, float px, float py, float sx, float sy)
{
	struct SWork *var1 = &gWork[winid];
	if (var1->field_0x0 == 0)
	{
		var1->field_0x4 = px;
		var1->field_0x0 = 1;
		var1->field_0x8 = py;
		var1->field_0xc = sx;
		var1->field_0x10 = sy;
		var1->field_0x14 = (struct SAlMsgWin *)MAlloc(sizeof(struct SAlMsgWin));
		AlMsgWinCreate(var1->field_0x14);
		AlMsgWinSetPos(var1->field_0x14, px + 16.0, py + 16.0, -1.0f);
		AlMsgWinSetSize(var1->field_0x14, sx - 32.0, sy - 40.0);
	}
}

// FUNCTION: SADX 0x0044c900
void AlMsgWarnDelete(int winid)
{
	struct SWork *var1;

	var1 = &gWork[winid];
	if (var1->field_0x0)
	{
		AlMsgWinDelete(var1->field_0x14);
		Free(var1->field_0x14);
		var1->field_0x0 = 0;
	}
}

// FUNCTION: SADX 0x0044c940
enum EAlMsgWinStatus AlMsgWarnGetStatus(int winid)
{
	return AlMsgWinGetStatus(gWork[winid].field_0x14);
}

// STUB: SADX 0x0044c960
void AlMsgWarnOpen(int winid)
{
}

// FUNCTION: SADX 0x0044c990
void AlMsgWarnClear(int winid)
{
	AlMsgWinClear(gWork[winid].field_0x14);
}

// STUB: SADX 0x0044c9b0
void AlMsgWarnAddLineC(int winid, const char *cstr)
{
}

// FUNCTION: SADX 0x0044c9f0
void AlMsgWarnWaitCont(int winid)
{
	AlMsgWinWaitCont(gWork[winid].field_0x14);
}

// FUNCTION: SADX 0x0044ca10
void AlMsgWarnWaitClose(int winid)
{
	AlMsgWinWaitClose(gWork[winid].field_0x14);
}

// STUB: SADX 0x0044ca30
void AlMsgWarnInit()
{
}

// FUNCTION: SADX 0x0044ca80
void AlMsgWarnExit()
{
	int var1;

	if (--gRefCount == 0)
	{
		for (var1 = 0; var1 < 4; var1++)
		{
			if (gWork[var1].field_0x0)
			{
				AlMsgWinDelete(gWork[var1].field_0x14);
				Free(gWork[var1].field_0x14);
				gWork[var1].field_0x0 = 0;
			}
		}
		if (gTask != 0)
		{
			AL_WaitForSaveHookRemove(gTask);
			FreeTask(gTask);
			gTask = 0;
		}
	}
}
