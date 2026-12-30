#include "decls.h"
extern struct MOGURA_SCORE MoguraScore[3];
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern int padstop;
extern long ulGlobalMode;
extern int GB_vmsdisable;
extern unsigned char SaveReady;
void PadReadOnP(unsigned char pno);
void Free(void *mp);
void CreateSaveData();

// GLOBAL: SADX 0x060b867c
static struct ENEMY_MOGURA_DATA *mogura_data;

// FUNCTION: SADX 0x0069fb60
void moguraExit(struct task *tp)
{
	if (tp->awp->work.ptr[0] != 0)
	{
		Free(tp->awp->work.ptr[0]);
		tp->awp->work.ptr[0] = 0;
	}
	if (padstop != 0)
	{
		PadReadOnP(0);
	}
	padstop = 0;
	if (ulGlobalMode == 0xa)
	{
		if (GB_vmsdisable == 0)
		{
			SaveReady = 1;
		}
		else
		{
			CreateSaveData();
		}
	}
}

// FUNCTION: SADX 0x0069fbc0
void *FUN_0069fbc0()
{
	void *var1;
	var1 = MAlloc(0x190);
	memset(var1, 0, 0x190);
	return var1;
}

// FUNCTION: SADX 0x0069fc90
void FUN_0069fc90(unsigned char *param_1)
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

// FUNCTION: SADX 0x006a0560
void put3Dsprite(struct NJS_SPRITE *sprite, long sprite_no, long attr)
{
	if (mogura_data->disp_wait <= 0)
	{
		___njColorBlendingMode(0, 0xa);
		___njColorBlendingMode(1, 0xa);
		njPushMatrix(NULL);
		njTranslateV(NULL, &mogura_data->notice_pos);
		if (mogura_data->notice_ang.z != 0)
		{
			njRotateZ(NULL, (Uint16)mogura_data->notice_ang.z);
		}
		if (mogura_data->notice_ang.x != 0)
		{
			njRotateX(NULL, (Uint16)mogura_data->notice_ang.x);
		}
		if (mogura_data->notice_ang.y != 0)
		{
			njRotateY(NULL, (Uint16)mogura_data->notice_ang.y);
		}
		FUN_0067d2d0(NULL, 0.2f, -0.2f, 0.2f);
		dsDrawSprite3D(sprite, sprite_no, attr);
		njPopMatrix(1);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
}

// FUNCTION: SADX 0x006a0f90
void FUN_006a0f90(void)
{
	struct ENEMY_MOGURA_DATA *var1 = mogura_data;
	long var2 = var1->score;
	if (SaveData[0].miniMole.score[0] < var2)
	{
		SaveData[0].miniMole.score[2] = SaveData[0].miniMole.score[1];
		SaveData[0].miniMole.score[1] = SaveData[0].miniMole.score[0];
		SaveData[0].miniMole.score[0] = var1->score;
		return;
	}
	if (SaveData[0].miniMole.score[1] < var2)
	{
		SaveData[0].miniMole.score[2] = SaveData[0].miniMole.score[1];
		SaveData[0].miniMole.score[1] = var1->score;
		return;
	}
	if (SaveData[0].miniMole.score[2] < var2)
	{
		SaveData[0].miniMole.score[2] = var2;
	}
}
