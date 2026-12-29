#include "decls.h"
extern signed char tornade_life;
extern float tornade_life_f;

// GLOBAL: SADX 0x060ce44c
static signed char life_max;

// FUNCTION: SADX 0x007eb620
void SetTornadeLifeGauge(int xpos, int ypos, int max)
{
	struct task *var1 = CreateElementalTask(2, 6, TornadeLifeGauge);
	struct taskwk *var2 = var1->twp;
	if (xpos > 0)
	{
		var2->pos.x = (float)xpos;
		var2->pos.y = (float)ypos;
	}
	else
	{
		var2->pos.x = 323.0f;
		var2->pos.y = 410.0f;
	}
	life_max = (unsigned char)max;
	tornade_life = (unsigned char)max;
	tornade_life_f = (float)max;
}
