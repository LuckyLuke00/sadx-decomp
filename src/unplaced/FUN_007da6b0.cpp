#include "decls.h"
extern struct task *task_dark;

// FUNCTION: SADX 0x007da6b0
void dark_off()
{
	if (task_dark)
	{
		FreeTask(task_dark);
		task_dark = 0;
	}
}
