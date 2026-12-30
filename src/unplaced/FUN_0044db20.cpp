#include "decls.h"
extern int gRefCount;
void FUN_0044cb60();

// FUNCTION: SADX 0x0044db20
void AlMsgFontExit()
{
	if (--gRefCount == 0)
		FUN_0044cb60();
}
