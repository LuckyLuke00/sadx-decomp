#include "decls.h"
extern int gMaxId;
extern struct task **gCEventSePP;

// FUNCTION: SADX 0x00717f80
void EventSeInitInit()
{
	gMaxId = 0;
	gCEventSePP = 0;
}
