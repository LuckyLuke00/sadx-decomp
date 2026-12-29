#include "decls.h"

// FUNCTION: SADX 0x007d1c90
void playModel(int model_id, int mot_id, float mot_spd, int loop_num)
{
	struct taskwk *var1 = p_ModelTask[model_id]->twp;
	char *var2 = (char *)var1->value.ptr;
	*(float *)(var2 + 0x34) = mot_spd;
	*(int *)(var2 + 0x3c) = mot_id;
	var1->counter.f = 0.0f;
	var1->timer.l = loop_num;
	var1->mode = 1;
}
