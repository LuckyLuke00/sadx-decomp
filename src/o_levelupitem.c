#include "decls.h"
extern struct OBJECT_LEVELUPITEM_DATA *levelupitem_data;
extern const long seq_item_flag[18];
extern short ssStageNumber;
extern short ssActNumber;
void SeqSetFlag(long no);
extern struct obj DAT_05a91394;
extern struct obj DAT_05a914a0;
extern int loop_count;
void FUN_005e7120(void);
void putTubu(long no);

enum LEVUP_STAGE_NO
{
	SS,
	MR,
	EC,
	ANY,
};

// GLOBAL: SADX 0x00997d78
// appearStage
static const struct
{
	short player;
	enum LEVUP_STAGE_NO stage;
} appearStage[18] = {
	{0, SS}, {0, SS}, {0, MR}, {2, SS}, {2, MR}, {3, MR}, {3, MR}, {5, EC}, {5, MR},
	{6, EC}, {6, EC}, {7, MR}, {7, MR}, {7, ANY}, {7, ANY}, {7, ANY}, {7, ANY}, {7, ANY},
};

// FUNCTION: SADX 0x005e5f80
void levelupitemDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (dsCheckViewV(&local_8->pos, 20.0f) == 0)
	{
		return;
	}
	levelupitem_data = (struct OBJECT_LEVELUPITEM_DATA *)tp->awp->work.ptr[0];
	switch (local_8->mode)
	{
	case 1:
		displayEffectNormal(tp);
		displayItem(tp);
		break;
	case 2:
		displayEffectGet(tp);
		displayItem(tp);
		break;
	}
}

// STUB: SADX 0x005e6010
void *FUN_005e6010(void)
{
	return (void *)0;
}

// FUNCTION: SADX 0x005e6370
bool FUN_005e6370(short param_1, short param_2)
{
	return appearStage[param_1].player == param_2;
}

// FUNCTION: SADX 0x005e6390
int FUN_005e6390(short param_1, int param_2)
{
	if (param_1 < 0xd)
	{
		return appearStage[param_1].stage == param_2;
	}
	else
	{
		return 1;
	}
}

// STUB: SADX 0x005e63c0
void FUN_005e63c0(short param_1, int param_2, int *param_3)
{
}

// FUNCTION: SADX 0x005e6410
void displayEffectNormal(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	SetRegularTexture();
	late_DrawObjectClip(&DAT_05a914a0, 0, 1.0f);
	late_DrawObjectClip(&DAT_05a91394, 0, 1.0f);
	njPopMatrix(1);
}

// STUB: SADX 0x005e64e0
void displayEffectGet(struct task *tp)
{
}

// STUB: SADX 0x005e6990
void displayItem(struct task *tp)
{
}

// STUB: SADX 0x005e6ad0
void FUN_005e6ad0(struct task *param_1)
{
}

// STUB: SADX 0x005e6b30
void levelupitemItemSpot(struct task *tp)
{
}

// STUB: SADX 0x005e6e80
void levelupitemPlayerEyeCheck(struct task *tp)
{
}

// FUNCTION: SADX 0x005e6fb0
void FUN_005e6fb0(int param_1)
{
	if (param_1 <= 0xc)
	{
		SeqSetFlag(seq_item_flag[param_1]);
	}
	else
	{
		if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2000)
		{
			SeqSetFlag(0x1de);
		}
		else
		{
			if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x800)
			{
				SeqSetFlag(0x1df);
			}
			else
			{
				if ((((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1a00) ||
					(((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1b00) ||
					(((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1c00))
				{
					SeqSetFlag(0x1e0);
				}
				else
				{
					if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2100)
					{
						SeqSetFlag(0x1e1);
					}
				}
			}
		}
	}
}

// FUNCTION: SADX 0x005e70e0
void FUN_005e70e0(void)
{
	int local_8;

	FUN_005e7120();
	for (local_8 = 0; local_8 < 4; local_8++)
	{
		putTubu(local_8);
	}
}

// STUB: SADX 0x005e71b0
void putTubu(long no)
{
}

// STUB: SADX 0x005e7310
void init_tubu()
{
}

// FUNCTION: SADX 0x005e7430
void tikalManager(struct task *tp)
{
	struct task *local_8;

	levelupitem_data->tikal.counter = levelupitem_data->tikal.counter + 1;
	switch (levelupitem_data->tikal.mode)
	{
	case 0:
		if (levelupitem_data->tikal.counter > 0x5a)
		{
			levelupitem_data->tikal.mode = 1;
			if (levelupitem_data->item >= 0xd)
			{
				local_8 = CreateElementalTask(2, 6, messagechecker);
				*(char *)local_8->twp = 0;
				*((char *)local_8->twp + 3) = 0;
			}
		}
		break;
	case 1:
		if (levelupitem_data->tikal.counter > 0xb4)
		{
			*(char *)tp->twp = 5;
			levelupitem_data->flag = levelupitem_data->flag & ~0x2;
		}
		break;
	}
}

// STUB: SADX 0x005e74e0
void messagechecker(struct task *tp)
{
}
