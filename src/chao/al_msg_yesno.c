#include "decls.h"

struct SWork
{
	int field_0x0[5];
	struct SAlMsgFontStr field_0x14[4];
};

// GLOBAL: SADX 0x05b313a8
static struct SWork gWork[4];

// GLOBAL: SADX 0x05b313a0
static struct task *gTask;

// GLOBAL: SADX 0x05b314b8
static int gRefCount;

// FUNCTION: SADX 0x0044e0e0
void AlMsgSelectSetCStr(int winid, int itemid, const char *cstr)
{
	AlMsgFontColorSet(0, 0xffffffff);
	AlMsgFontCreateCStr(&gWork[winid].field_0x14[itemid], cstr, Language == 0, 0x270f);
}

// STUB: SADX 0x0044e170
void AlMsgSelectInit()
{
}

// FUNCTION: SADX 0x0044e1a0
void AlMsgSelectExit()
{
	if (--gRefCount == 0)
	{
		if (gTask)
		{
			FreeTask(gTask);
			gTask = 0;
		}
	}
}
