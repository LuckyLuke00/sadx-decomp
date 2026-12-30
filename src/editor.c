#include "decls.h"
extern short ssEditorStatus;
extern short ssMiEditorStatus;

// FUNCTION: SADX 0x0056e3b0
unsigned long CheckEditMode()
{
	int local_8;
	local_8 = ssEditorStatus | ssMiEditorStatus;
	return (unsigned long)local_8;
}
