#include "decls.h"
extern struct task *task_fadein;

// FUNCTION: SADX 0x007dda80
void fadein_delete()
{
	if (task_fadein)
	{
		FreeTask(task_fadein);
		task_fadein = 0;
	}
}
