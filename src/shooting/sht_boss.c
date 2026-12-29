#include "decls.h"
extern float act_frame[4];

// STUB: SADX 0x007f0480
void BossFire(struct task *tp)
{
}

// FUNCTION: SADX 0x007f0650
void FUN_007f0650()
{
	act_frame[0] = act_frame[0] + 1.0;
	act_frame[1] = act_frame[1] + 1.0;
	act_frame[2] = act_frame[2] + 1.0;
	act_frame[3] = act_frame[3] + 1.0;
}
