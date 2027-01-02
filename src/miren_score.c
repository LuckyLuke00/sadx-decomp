#include "decls.h"
extern struct NJS_ARGB DAT_00a0ac90;
extern float DAT_00a0ac7c[2];
float FUN_005db5f0(float param_1, float param_2, float param_3, int param_4);
extern int DAT_05edcc7c;
extern struct NJS_SPRITE DAT_05edcc5c;
extern struct NJS_SPRITE DAT_05edcc3c;
extern struct NJS_TEXANIM DAT_00997a5c;
extern struct NJS_TEXANIM DAT_00997a48;

// FUNCTION: SADX 0x005db280
void MirenScoreDisplayScore(int score)
{
	float local_cj;
	float local_10m;
	long local_8g;
	int local_18g;
	int local_14;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_007d21b0(0);
	___njSetConstantMaterial(&DAT_00a0ac90);
	local_cj = 127.0f;
	local_10m = 43.0f;
	local_8g = score;
	if (local_8g > 99999)
	{
		local_8g = 99999;
	}
	local_18g = 10000;
	local_14 = 0;
	while (local_18g > 0)
	{
		local_cj += FUN_005db5f0(local_cj, local_10m, DAT_00a0ac7c[local_14], local_8g / local_18g);
		local_8g %= local_18g;
		local_18g /= 10;
		local_14 ^= 1;
	}
	ResetMaterial();
	FUN_007d21b0(1);
}

// FUNCTION: SADX 0x005db370
void MirenScoreDisplayScoreTitle()
{
	float local_cg;
	float local_8g;

	if ((DAT_05edcc7c & 1) == 0)
	{
		DAT_05edcc7c = DAT_05edcc7c | 1;
		DAT_05edcc5c.p.x = 43.0f * ScreenRaitoX;
		DAT_05edcc5c.p.y = 30.0f * ScreenRaitoY;
		DAT_05edcc5c.p.z = 0.0f;
		DAT_05edcc5c.sx = 1.0f * ScreenRaitoX;
		DAT_05edcc5c.sy = 1.0f * ScreenRaitoY;
		DAT_05edcc5c.ang = 0;
		DAT_05edcc5c.tlist = &texlist_board_score;
		DAT_05edcc5c.tanim = &DAT_00997a5c;
	}
	if ((DAT_05edcc7c & 2) == 0)
	{
		DAT_05edcc7c = DAT_05edcc7c | 2;
		DAT_05edcc3c.p.x = 51.0f * ScreenRaitoX;
		DAT_05edcc3c.p.y = 62.0f * ScreenRaitoY;
		DAT_05edcc3c.p.z = 0.0f;
		DAT_05edcc3c.sx = 1.0f * ScreenRaitoX;
		DAT_05edcc3c.sy = 1.0f * ScreenRaitoY;
		DAT_05edcc3c.ang = 0;
		DAT_05edcc3c.tlist = &texlist_con_regular;
		DAT_05edcc3c.tanim = &DAT_00997a48;
	}
	if (loop_count != 0)
	{
		return;
	}
	local_8g = -1.501f;
	if (local_8g >= -3.0f && local_8g < 12048.0f)
	{
		local_8g = local_8g + 22048.0f;
	}
	late_DrawSprite2D(&DAT_05edcc5c, 0, local_8g, 0x20, 4);
	local_cg = -1.5f;
	if (local_cg >= -3.0f && local_cg < 12048.0f)
	{
		local_cg = local_cg + 22048.0f;
	}
	late_DrawSprite2D(&DAT_05edcc3c, 0, local_cg, 0x20, 4);
}

// FUNCTION: SADX 0x005db530
long MirenScoreCheckDisplayScore()
{
	long local_cj = 0;
	int local_8g = ssStageNumber << 8 | ssActNumber;
	unsigned char local_eh = (unsigned char)((local_8g & 0xff00) >> 8);
	unsigned char local_dh = (unsigned char)(local_8g & 0xff);
	if (local_eh == 0x26 || (local_eh == 8 && local_dh == 2 && ulGlobalMode == 9))
	{
		local_cj = 1;
	}
	return local_cj;
}

// FUNCTION: SADX 0x005db5a0
long MirenScoreCheckDisplayCartTime()
{
	long local_cg = 0;
	int local_8g = ssStageNumber << 8 | ssActNumber;
	unsigned char local_d = (unsigned char)((local_8g & 0xff00) >> 8);
	if (local_d == 0x23)
	{
		local_cg = 1;
	}
	return local_cg;
}
