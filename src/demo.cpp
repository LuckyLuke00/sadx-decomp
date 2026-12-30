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

// STUB: SADX 0x0059be40
void GetDemoInputData()
{
}
