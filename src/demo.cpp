#include "decls.h"
extern struct sDemoData *DemoDataPtr;
extern short DemoDataPtrMax;
extern short DemoDataPtrNum;

// FUNCTION: SADX 0x0059bdc0
void DemoInput()
{
	if (DemoDataPtr != 0)
	{
		DemoInputDestructor();
	}
	DemoDataPtr = (struct sDemoData *)syMalloc(0x20000);
	DemoDataPtrMax = 0x1555;
	DemoDataPtrNum = 0;
}

// FUNCTION: SADX 0x0059be00
void DemoInputDestructor()
{
	if (DemoDataPtr != 0)
	{
		syFree((void *)DemoDataPtr);
		DemoDataPtr = 0;
		DemoDataPtrMax = 0;
		DemoDataPtrNum = 0;
	}
}

// FUNCTION: SADX 0x0059be40
void GetDemoInputData()
{
	struct sDemoData *local_8;

	if (DemoFlag == 0 || GB_demoevent >= 0)
	{
		return;
	}
	else
	{
		local_8 = DemoDataPtr;
		switch (DemoType)
		{
		default:
			return;
			break;
		case 1:
			if (DemoDataPtrNum > DemoDataPtrMax || local_8[DemoDataPtrNum].on == -1)
			{
				DemoFlag = 0;
				SetChangeGameMode(6);
			}
			else
			{
				per[0]->on = local_8[DemoDataPtrNum].on | per[0]->on & 8;
				per[0]->l = local_8[DemoDataPtrNum].l;
				per[0]->r = local_8[DemoDataPtrNum].r;
				per[0]->x1 = local_8[DemoDataPtrNum].x1;
				per[0]->y1 = local_8[DemoDataPtrNum].y1;
				per[0]->off = local_8[DemoDataPtrNum].off;
				per[0]->press = local_8[DemoDataPtrNum].press | per[0]->press & 8;
				per[0]->release = local_8[DemoDataPtrNum].release;
			}
			DemoDataPtrNum++;
		}
	}
}
