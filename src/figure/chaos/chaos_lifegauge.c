#include "decls.h"
extern signed char boss_life;
extern float boss_life_f;
extern float ScreenRaitoX;
extern float ScreenRaitoY;
extern int loop_count;
extern signed char score_display;
void late_SetFunc(void (*fnc)(void *), void *arg, float zprio, int flgs);
void late_ChaosLifeGaugeDisplay(struct task *tp);

// GLOBAL: SADX 0x05edc418
static signed char life_max;

// FUNCTION: SADX 0x005d11a0
void SetChaosLifeGauge(int xpos, int ypos, int max)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(2, 6, (void (*)(struct task *))ChaosLifeGauge);
	local_8g = local_cg->twp;
	if (xpos > 0)
	{
		local_8g->pos.x = (float)xpos;
		local_8g->pos.y = (float)ypos;
	}
	else
	{
		local_8g->pos.x = ScreenRaitoX * 600.0 - 35.0;
		local_8g->pos.y = ScreenRaitoY * 48.0 + 10.0;
	}
	life_max = (unsigned char)max;
	boss_life = life_max;
	boss_life_f = (float)max;
}

// STUB: SADX 0x005d1230
void ChaosLifeGauge(struct task *tp)
{
}

// FUNCTION: SADX 0x005d13f0
void ChaosLifeGaugeDisplay(struct task *tp)
{
	if (loop_count)
		return;
	if (score_display < 0)
		return;
	late_SetFunc((void (*)(void *))late_ChaosLifeGaugeDisplay, tp, 22047.99f, 1);
}

// FUNCTION: SADX 0x005d18e0
void SetChaosLifeGaugeC(int xpos, int ypos, int max, struct task *ptp)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateChildTask(2, ChaosLifeGauge, ptp);
	local_8g = local_cg->twp;
	if (xpos > 0)
	{
		local_8g->pos.x = (float)xpos;
		local_8g->pos.y = (float)ypos;
	}
	else
	{
		local_8g->pos.x = ScreenRaitoX * 600.0f - 35.0f;
		local_8g->pos.y = ScreenRaitoY * 48.0f + 10.0f;
	}
	life_max = (unsigned char)max;
	boss_life = life_max;
	boss_life_f = (float)max;
}
