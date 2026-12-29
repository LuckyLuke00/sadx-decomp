#include "decls.h"

// GLOBAL: SADX 0x02b76514
static const struct HintMessageString *chaos_message000[5];

extern int c7_message_flag[4];
extern long Language;
long GetCountKilledPlayer();

// FUNCTION: SADX 0x00700f30
void c7CheckTikalMessage(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	var1->timer.l++;
	if (var1->counter.l != 0)
	{
		var1->counter.l--;
		return;
	}
	if (GetCountKilledPlayer() >= 1 && var1->timer.l > 0x3c && c7_message_flag[0] == 0)
	{
		c7_message_flag[0] = 1;
		var1->counter.l = 0x2d0;
		ObjectTikalBoss(chaos_message000[Language], 0x7b0);
	}
}
