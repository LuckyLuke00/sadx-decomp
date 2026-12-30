#include "decls.h"
extern long MoguraEndScoreFlag;
extern struct MOGURA_SCORE MoguraScore[3];

// GLOBAL: SADX 0x060ce904
static struct ENEMY_MOGURA_DATA *mogura_data;

// FUNCTION: SADX 0x007f30c0
void FUN_007f30c0(unsigned char *param_1)
{
	if (mogura_data->wait-- <= 0)
	{
		*param_1 = 3;
		dsPlay_oneshot(0x23f, 0, 0, 0);
		MoguraScore[0].hit = 0;
		MoguraScore[0].mogura_score = 0x1f4;
		MoguraScore[1].hit = 0;
		MoguraScore[1].mogura_score = 0x64;
		MoguraScore[2].hit = 0;
		MoguraScore[2].mogura_score = -0xc8;
	}
}

// STUB: SADX 0x007f3130
void moguraGameEndCheck(struct task *tp, struct taskwk *twp)
{
}

// STUB: SADX 0x007f4410
void FUN_007f4410(void)
{
}

// STUB: SADX 0x007f4490
void DisplayLoading()
{
}

// FUNCTION: SADX 0x007f4560
void EndMoguraScore()
{
	MoguraEndScoreFlag = 1;
}
