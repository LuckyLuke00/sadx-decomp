#include "decls.h"
#include "sg_sd.h"
extern int vsync_const;
extern int loop_const;
extern int loop_count;
extern int DAT_05a922f4;

// FUNCTION: SADX 0x004cb7d0
void dsInitInt(int vsync, int loop)
{

	vsync_const = vsync;
	loop_const = loop;
	loop_count = 0;
	switch (vsync)
	{
	case 1:
		njSetWaitVsyncCount(DAT_05a922f4);
		break;
	case 2:
		if (DAT_05a922f4 == 1)
		{
			njSetWaitVsyncCount(2);
		}
		break;
	}
	njSetVSyncFunction(dsVSyncServer);
}

// FUNCTION: SADX 0x004cb9b0
void dsVSyncServer()
{
	sdSysServer();
	CheckSoftResetTiming();
}
