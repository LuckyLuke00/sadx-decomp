#include "decls.h"
#include <string.h>
extern struct EXTRA extra_list[10];
void FUN_004ff2a0(void);
void FUN_004ff280(void);
void FUN_004ff2a0();
extern short ssStageNumber;
extern short ssActNumber;
void FUN_0049e8b0(struct task *param_1);
extern signed char WarpFlag;
extern struct _al_status *warp_status;
extern unsigned char nbExtra;
extern signed char DAT_05cbeff8;
extern signed char DAT_05cbeffa;
extern signed char DAT_05cbeffc[10];
extern unsigned char DAT_05cbf008[384];
extern int DAT_05cbf198;
extern signed char DAT_05cbf1a0[];

// FUNCTION: SADX 0x004ff1f0
void ClearExtraDisplay()
{
	int local_8;

	for (local_8 = 0; local_8 < 0xa; local_8++)
	{
		extra_list[local_8].num = -1;
		extra_list[local_8].scale = 1.0f;
	}
	for (local_8 = 0; local_8 < 0xa; local_8++)
	{
		DAT_05cbeffc[local_8] = -1;
	}
	nbExtra = 0;
	DAT_05cbeff8 = 0;
	DAT_05cbf198 = 0;
	FUN_004ff2a0();
	FUN_004ff280();
}

// FUNCTION: SADX 0x004ff280
void FUN_004ff280(void)
{
	WarpFlag = 0xff;
	warp_status = 0;
}

// FUNCTION: SADX 0x004ff2a0
void FUN_004ff2a0()
{
	unsigned int local_14;
	unsigned char *local_10;
	int local_ci;
	signed char *local_8g;

	local_14 = 0x3400;
	local_8g = DAT_05cbf1a0;
	local_10 = DAT_05cbf008;
	DAT_05cbeffa = 1;
	memset(local_8g, 0, local_14);
	memset(local_8g, 0, 0x180);
	for (local_ci = 0; local_ci < 0x1a; local_ci++)
	{
		DAT_05cbf1a0[local_ci * 0x200] = 8;
	}
}

// FUNCTION: SADX 0x004ff3e0
void ExtraDisplay(struct task *tp)
{
	unsigned short local_8;
	local_8 = (unsigned short)((((short)ssStageNumber << 8) | (short)ssActNumber) >> 8 & 0xff);
	if (local_8 == 0x27 || local_8 == 0x28 || local_8 == 0x29)
	{
		tp->exec = FUN_0049e8b0;
	}
	else
	{
		tp->exec = ExtraDisplayExecutor;
	}
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
}

// FUNCTION: SADX 0x004ff450
void ExtraDisplayExecutor(struct task *tp)
{
	float local_1c;
	float local_18;
	struct taskwk *local_14;
	signed char local_dg;
	int local_ci;
	float local_8g;

	local_14 = tp->twp;
	switch (local_14->mode)
	{
	case 0:
		if (DAT_05cbf198 != 0)
		{
			local_14->mode++;
			local_14->wtimer = 0;
			local_14->pos.y = ScreenRaitoX * 35.0f * 10.0f + 30.0f;
			local_14->ang.x = 0;
			DAT_05cbf198 = 0;
			local_14->pos.z = 0.0f;
		}
		break;
	case 1:
		local_14->pos.x = (1.0f - njSin(local_14->ang.x)) * local_14->pos.y;
		for (local_ci = 0; local_ci < nbExtra; local_ci++)
		{
			local_dg = extra_list[local_ci].num;
			local_8g = extra_list[local_ci].scale;
			extra_list[local_ci].scale -= 0.04f;
			if (extra_list[local_ci].scale < 1.0f)
			{
				extra_list[local_ci].scale = 1.0f;
			}
			if (score_display >= 0 && local_dg != -1)
			{
				sprite_extra.p.x = local_14->pos.x + local_14->pos.z + ScreenRaitoX * 595.0f - local_ci * (ScreenRaitoX * 35.0f);
				sprite_extra.p.y = ScreenRaitoY * 480.0f - 45.0f;
				sprite_extra.sx = (float)(local_8g * 0.8f) * ScreenRaitoX;
				sprite_extra.sy = (float)(local_8g * 0.8f) * ScreenRaitoY;
				local_18 = -1.0f;
				if (local_18 >= -3.0f && local_18 < 12048.0f)
				{
					local_18 += 22048.0f;
				}
				late_DrawSprite2D(&sprite_extra, local_dg, local_18, 0, 4);
			}
		}
		if (local_14->ang.x < 0x4000)
		{
			local_14->ang.x += 0x400;
		}
		if (local_14->wtimer++ > 0x96)
		{
			local_14->mode++;
			local_14->wtimer = 0;
		}
		else if (DAT_05cbf198 != 0)
		{
			DAT_05cbf198 = 0;
			local_14->wtimer = 0;
		}
		break;
	case 2:
		local_14->pos.x = (1.0f - njSin(local_14->ang.x)) * local_14->pos.y;
		for (local_ci = 0; local_ci < nbExtra; local_ci++)
		{
			local_dg = extra_list[local_ci].num;
			local_8g = extra_list[local_ci].scale;
			extra_list[local_ci].scale -= 0.02f;
			if (extra_list[local_ci].scale < 1.0f)
			{
				extra_list[local_ci].scale = 1.0f;
			}
			if (score_display >= 0 && local_dg != -1)
			{
				sprite_extra.p.x = ScreenRaitoX * 595.0f + local_14->pos.x - local_ci * (ScreenRaitoX * 35.0f);
				sprite_extra.p.y = ScreenRaitoY * 480.0f - 45.0f;
				sprite_extra.sx = (float)(local_8g * 0.8f) * ScreenRaitoX;
				sprite_extra.sy = (float)(local_8g * 0.8f) * ScreenRaitoY;
				local_1c = -1.0f;
				if (local_1c >= -3.0f && local_1c < 12048.0f)
				{
					local_1c += 22048.0f;
				}
				late_DrawSprite2D(&sprite_extra, local_dg, local_1c, 0, 4);
			}
		}
		local_14->ang.x -= 0x200;
		if (local_14->ang.x == 0)
		{
			local_14->mode = 0;
			local_14->wtimer = 0;
		}
	}
}

// FUNCTION: SADX 0x004ff8b0
void ExtraDisplayInit()
{
	CreateElementalTask(2, 2, ExtraDisplay);
}

// FUNCTION: SADX 0x004ff8d0
long Extra_Get(long pno)
{
	int local_8 = -1;
	if ((int)nbExtra > 0)
	{
		nbExtra--;
		local_8 = extra_list[nbExtra].num;
	}
	return local_8;
}

// FUNCTION: SADX 0x004ff910
long GetNumOfExtra()
{
	return nbExtra;
}
