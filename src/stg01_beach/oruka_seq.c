#include "decls.h"
extern long OrukaFlag;
extern struct NJS_POINT3 attackoruka_head_pos;
extern struct task *OrukaTask;
extern long pier_se_flag;

// GLOBAL: SADX 0x060ce9f8
struct task *WaveTask;

// FUNCTION: SADX 0x007f75f0
void orInitOrukaSequence()
{
	OrukaTask = 0;
	attackoruka_head_pos.x = 0.0f;
	attackoruka_head_pos.y = 0.0f;
	attackoruka_head_pos.z = 0.0f;
	CreateYurehasi();
	WaveTask = CreateElementalTask(6, 6, ObjectBeachWave25);
	pier_se_flag = 0;
}

// FUNCTION: SADX 0x007f7640
void orDestructOrukaSequence()
{
	DestructYurehasi();
	if (OrukaTask != 0)
	{
		FreeTask(OrukaTask);
	}
	if (WaveTask != 0)
	{
		FreeTask(WaveTask);
	}
}

// FUNCTION: SADX 0x007f7670
long orCreateAttackOruka(float pos_x, float pos_y, float pos_z, long ang_y)
{
	struct task *var1;
	struct taskwk *var2;
	if (OrukaTask != 0)
	{
		FreeTask(OrukaTask);
	}
	OrukaFlag = 0;
	var1 = CreateElementalTask(3, 3, ObjectBeachAttackoruka);
	OrukaTask = var1;
	var2 = var1->twp;
	var2->pos.x = pos_x;
	var2->ang.y = ang_y;
	var2->pos.y = pos_y;
	var2->pos.z = pos_z;
	return 1;
}

// FUNCTION: SADX 0x007f76d0
long orDeleteAttackOruka()
{
	if (OrukaTask == 0)
		return 0;
	OrukaFlag = 1;
	return 1;
}

// FUNCTION: SADX 0x007f76f0
void orFreeAttackOruka(struct task *o_tp)
{
	if (OrukaTask == o_tp)
	{
		attackoruka_head_pos.x = 0.0f;
		attackoruka_head_pos.y = 0.0f;
		attackoruka_head_pos.z = 0.0f;
		OrukaTask = 0;
	}
}

// FUNCTION: SADX 0x007f7720
long orCreatePathOruka()
{
	if (OrukaTask != 0)
	{
		return 0;
	}
	OrukaFlag = 0;
	OrukaTask = CreateElementalTask(3, 3, ObjectBeachPathoruka);
	return 1;
}

// FUNCTION: SADX 0x007f7760
void orFreePathOruka(struct task *o_tp)
{
	if (OrukaTask == o_tp)
	{
		OrukaTask = 0;
	}
}

// FUNCTION: SADX 0x007f7780
long orCreateRippleSource(float pos_x, float pos_z, float start_rad, float end_rad, float scl)
{
	CreateRippleSource25(WaveTask, pos_x, pos_z, start_rad, end_rad, scl);
	return 1;
}

// FUNCTION: SADX 0x007f77c0
float orGetWaveHeight(float pos_x, float pos_z)
{
	float local_8;
	local_8 = 0.0;
	if (WaveTask != NULL)
	{
		local_8 = (float)GetWaveHeight25(WaveTask, pos_x, pos_z);
	}
	return local_8;
}
