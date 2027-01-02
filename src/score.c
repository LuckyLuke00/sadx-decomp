#include "decls.h"
#include <math.h>

// GLOBAL: SADX 0x026014c8
static struct _SC_NUMBERS score_sc;
extern struct NJS_SPRITE sprite_score_cart[4];
void dispScoreBack(float pX, float pY, float sX, float sY);
static void DisplayCalcBoardScoreSB(struct task *tp);
void DisplayCalcLettersHH(struct task *tp);
extern long bWake;
void FUN_0055de60(struct _SC_NUMBERS *param_1);
extern signed char score_display;
long GetPlayerNumber();
void FUN_0055de60(struct _SC_NUMBERS *);
void DisplayCalcEnemyScore(struct task *tp);
extern struct SC_BOSS_TRIAL BossTrialScore[];
void DisplayCalcLettersSC(struct task *tp);
extern float ScreenRaitoX;
extern float ScreenRaitoY;
void DisplayCalcRingScoreSB(struct task *tp);
void DisplayCalcBoardScoreSB(struct task *tp);
int FUN_0055c7f0(int param_1, int param_2);
extern signed char ucFrames;
extern signed char ucMinutes;
extern signed char ucSeconds;
extern long GameTimer;
extern signed char score_u_display;
extern signed char score_d_display;
void FUN_00554d30(void);
void FUN_00554ce0(long param_1);
extern long ulGlobalMode;
extern signed char scNumPlayer;
extern unsigned long ulGlobalTimer;
extern long slComboTimer;
extern long slComboScore;
extern long DAT_05ccca10;
extern short ssNumRing;
extern long slScore;
extern long slEnemyScore;
extern long slTikalCall;
void FUN_00554a50(void);
void FUN_00554c80(void);
extern long slJudge;
void FUN_00554a10();
extern int DAT_05ccdabc;
extern signed char DAT_05ccdac0;
long checkClearMiniGame(long chara, long stage, long level);
int FUN_0055db30(int param_1, int param_2);
void InitTotalRingDisp(struct task *tp);
double FUN_0055af20();
float CalcScoreByTime();
float FUN_0055afd0(void);
int FUN_0055b000(int param_1, int param_2);
void FUN_0055b940(struct task *param_1);
void DisplayTotalRing(struct task *tp);

// FUNCTION: SADX 0x00554a00
void InitScore()
{
	ResetNumRing();
	FUN_00554a10();
}

// FUNCTION: SADX 0x00554a10
void FUN_00554a10()
{
	slJudge = 0;
}

// FUNCTION: SADX 0x00554a20
void InitActionScore()
{
	FUN_00554a50();
	FUN_00554c80();
	FUN_00554a40();
}

// FUNCTION: SADX 0x00554a40
void FUN_00554a40()
{
	slTikalCall = 0;
}

// FUNCTION: SADX 0x00554a50
void FUN_00554a50(void)
{
	slScore = 0;
	slEnemyScore = 0;
}

// FUNCTION: SADX 0x00554a70
void ResetNumRing()
{
	ssNumRing = 0;
}

// FUNCTION: SADX 0x00554a80
unsigned long GetTotalRing()
{
	return DAT_05ccca10;
}

// FUNCTION: SADX 0x00554a90
void SetTotalRing(unsigned long num)
{
	if (num > 0x98967f)
	{
		num = 0x98967f;
	}
	DAT_05ccca10 = num;
}

// FUNCTION: SADX 0x00554ab0
void ResetNumPlayer()
{
	scNumPlayer = 4;
}

// FUNCTION: SADX 0x00554ac0
void SetDefaultNumPlayer(void)
{
	int local_8;
	if (ulGlobalMode == 9)
	{
		local_8 = GetPlayerNumber();
		if (local_8 > 4)
			local_8 -= 1;
		if (local_8 > 1)
			local_8 -= 1;
		scNumPlayer = SaveData[0].charenge[local_8];
	}
}

// FUNCTION: SADX 0x00554b10
void AddNumPlayer(short ssNumber)
{
	if (ssNumber > 0)
	{
		dsPlay_oneshot(0x2e7, 0, 0, 0);
	}
	scNumPlayer += (signed char)ssNumber;
	if (scNumPlayer < 0 && ssNumber > 0)
	{
		scNumPlayer = 0x7f;
	}
	if (GM_CheckMode() == 1)
	{
		CreateElementalTask(8, 6, MomentaryDisplayPlayerNumber);
	}
}

// FUNCTION: SADX 0x00554b80
void MomentaryDisplayPlayerNumber(struct task *tp)
{
	if (tp->awp->work.sl[0]++ > 180)
	{
		FreeTask(tp);
		return;
	}
	else
	{
		score_d_display = 0;
	}
}

// FUNCTION: SADX 0x00554bc0
void AddNumRing(short ssNumber)
{
	short local_10;
	int local_8w;
	int local_cn;
	local_10 = ssNumRing;
	ssNumRing += ssNumber;
	local_8w = local_10 / 100;
	local_cn = ssNumRing / 100;
	if (local_8w < local_cn)
	{
		AddNumPlayer(local_cn - local_8w);
	}
	if (GM_CheckMode() == 1)
	{
		CreateElementalTask(8, 6, MomentaryDisplayRingNumber);
	}
}

// FUNCTION: SADX 0x00554c40
void MomentaryDisplayRingNumber(struct task *tp)
{
	if (tp->awp->work.sl[0]++ > 180)
	{
		FreeTask(tp);
		return;
	}
	else
	{
		score_u_display = 0;
	}
}

// FUNCTION: SADX 0x00554c80
void FUN_00554c80(void)
{
	slComboTimer = 0;
	slComboScore = 0;
}

// FUNCTION: SADX 0x00554ca0
void AddScore(long add)
{
	slScore = slScore + add;
}

// FUNCTION: SADX 0x00554cc0
void AddEnemyScore(long add)
{
	FUN_00554ce0(add);
	slEnemyScore = slEnemyScore + add;
}

// FUNCTION: SADX 0x00554ce0
void FUN_00554ce0(long param_1)
{
	if (slComboTimer > 0)
	{
		param_1 += slComboScore;
		if (param_1 > 0x1f4)
		{
			param_1 = 0x1f4;
		}
		slComboScore = param_1;
	}
	else
	{
		slComboScore = 0;
	}
	FUN_00554d30();
}

// FUNCTION: SADX 0x00554d30
void FUN_00554d30(void)
{
	slComboTimer = 0x78;
}

// FUNCTION: SADX 0x00554d40
short GetNumRing()
{
	return ssNumRing;
}

// FUNCTION: SADX 0x00554d50
void DisplayScore()
{
	if (score_display < 0)
		return;
	if (MirenScoreCheckDisplayCartTime() != 0)
		return;
	if (GetPlayerNumber() == 7)
		return;
	DisplayScoreAction();
	if (GM_CheckMode() == 1)
	{
		score_u_display = -1;
		score_d_display = -1;
	}
	else
	{
		score_d_display = score_display;
		score_u_display = score_d_display;
	}
}

// FUNCTION: SADX 0x00554db0
void DisplayScoreAction()
{
	float local_20;
	float local_1c;
	int local_18;
	float local_14;
	float local_10;
	float local_ci;
	struct NJS_SPRITE *local_8g;

	local_8g = &sprite_score;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_007d21b0(1);
	local_8g->sx = 1.0f * ScreenRaitoX;
	local_8g->sy = 1.0f * ScreenRaitoY;
	if (score_u_display >= 0)
	{
		if (MirenScoreCheckDisplayScore() != 0 && DAT_05cd14e1 == 1)
		{
			MirenScoreDisplayScoreTitle();
		}
		else
		{
			switch ((ssStageNumber << 8 | ssActNumber) >> 8)
			{
			case 0x1a:
			case 0x1b:
			case 0x1c:
			case 0x1d:
			case 0x1e:
			case 0x1f:
			case 0x20:
			case 0x21:
			case 0x22:
			case 0x27:
			case 0x28:
			case 0x29:
			case 0x2a:
				sprRing.p.x = ScreenRaitoX * 51.0f;
				sprRing.p.y = ScreenRaitoY * 58.0f;
				sprRing.sx = 1.0f * ScreenRaitoX;
				sprRing.sy = 1.0f * ScreenRaitoY;
				local_10 = -1.501f;
				if (local_10 >= -3.0f && local_10 < 12048.0f)
				{
					local_10 += 22048.0f;
				}
				late_DrawSprite2D(&sprRing, 0, local_10, 0x20, 4);
				break;
			default:
				local_8g->p.x = ScreenRaitoX * 51.0f;
				local_8g->p.y = ScreenRaitoY * 42.0f;
				local_14 = -1.501f;
				if (local_14 >= -3.0f && local_14 < 12048.0f)
				{
					local_14 += 22048.0f;
				}
				late_DrawSprite2D(local_8g, 0xb, local_14, 0x20, 4);
			}
		}
		local_8g->p.x = ScreenRaitoX * 81.0f;
		local_8g->p.y = ScreenRaitoY * 62.0f;
		if (ssNumRing == 0)
		{
			if (ChkPause() == 0)
			{
				DAT_05ccdabc += 0x400;
			}
			local_ci = njSin(DAT_05ccdabc);
			local_ci = 1.0f - local_ci * local_ci;
		}
		else
		{
			local_ci = 1.0f;
		}
		SetMaterial(1.0f, 1.0f, local_ci, local_ci);
		DisplaySNumbers(local_8g, ssNumRing, 3);
		ResetMaterial();
	}
	___njSetTexture(&texlist_con_regular);
	if (score_d_display >= 0)
	{
		local_8g->p.x = ScreenRaitoX * 51.0f;
		local_8g->p.y = ScreenRaitoY * 406.0f;
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_1c = -1.501f;
			local_18 = GetPlayerNumber() + 0xc;
			if (local_1c >= -3.0f && local_1c < 12048.0f)
			{
				local_1c += 22048.0f;
			}
			late_DrawSprite2D(local_8g, local_18, local_1c, 0x20, 4);
		}
		else
		{
			local_20 = -1.501f;
			if (local_20 >= -3.0f && local_20 < 12048.0f)
			{
				local_20 += 22048.0f;
			}
			late_DrawSprite2D(local_8g, 0x18, local_20, 0x20, 4);
		}
		local_8g->p.x = ScreenRaitoX * 84.0f;
		local_8g->p.y = ScreenRaitoY * 414.0f;
		SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
		DisplaySNumbers(local_8g, scNumPlayer, 2);
		ResetMaterial();
	}
	FUN_007d21b0(1);
}

// FUNCTION: SADX 0x005551a0
void DisplaySNumbers(struct NJS_SPRITE *spp, long number, unsigned char fig)
{
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	int local_14;
	int local_10;
	long local_ci;
	int local_8g;

	local_ci = number;
	if (score_display < 0)
	{
		return;
	}
	if (local_ci >= 0x186a0)
	{
		local_ci = 0x1869f;
	}
	local_8g = 1;
	for (local_14 = 0; local_14 < fig; local_14++)
	{
		local_8g *= 0xa;
	}
	local_8g--;
	if (local_ci > local_8g)
	{
		local_ci = local_8g;
	}
	if (fig >= 5)
	{
		local_10 = local_ci / 0x2710;
		local_18 = -1.5f;
		if (local_18 >= -3.0f && local_18 < 12048.0f)
		{
			local_18 += 22048.0f;
		}
		late_DrawSprite2D(spp, local_10, local_18, 0x22, 4);
		spp->p.x = ScreenRaitoX * 16.0f + spp->p.x;
	}
	if (fig >= 4)
	{
		local_10 = local_ci % 0x2710 / 0x3e8;
		local_1c = -1.501f;
		if (local_1c >= -3.0f && local_1c < 12048.0f)
		{
			local_1c += 22048.0f;
		}
		late_DrawSprite2D(spp, local_10, local_1c, 0x22, 4);
		spp->p.x = ScreenRaitoX * 16.0f + spp->p.x;
	}
	if (fig >= 3)
	{
		local_10 = local_ci % 0x3e8 / 0x64;
		local_20 = -1.502f;
		if (local_20 >= -3.0f && local_20 < 12048.0f)
		{
			local_20 += 22048.0f;
		}
		late_DrawSprite2D(spp, local_10, local_20, 0x22, 4);
		spp->p.x = ScreenRaitoX * 16.0f + spp->p.x;
	}
	if (fig >= 2)
	{
		local_10 = local_ci % 0x64 / 0xa;
		local_24 = -1.503f;
		if (local_24 >= -3.0f && local_24 < 12048.0f)
		{
			local_24 += 22048.0f;
		}
		late_DrawSprite2D(spp, local_10, local_24, 0x22, 4);
		spp->p.x = ScreenRaitoX * 16.0f + spp->p.x;
	}
	if (fig >= 1)
	{
		local_10 = local_ci % 0xa;
		local_28 = -1.504f;
		if (local_28 >= -3.0f && local_28 < 12048.0f)
		{
			local_28 += 22048.0f;
		}
		late_DrawSprite2D(spp, local_10, local_28, 0x22, 4);
	}
}

// FUNCTION: SADX 0x00555490
short GetNumPlayer()
{
	return (short)(char)scNumPlayer;
}

// FUNCTION: SADX 0x005554a0
void InitTime()
{
	ulGlobalTimer = 0;
	InitTimer();
}

// FUNCTION: SADX 0x005554c0
void InitTimer(void)
{
	ucFrames = 0;
	ucSeconds = 0;
	ucMinutes = 0;
	if (GetPlayerNumber() == 6)
	{
		ucMinutes = 3;
		ucSeconds = 0;
	}
	GameTimer = 0;
}

// FUNCTION: SADX 0x00555500
void WakeTimer()
{
	bWake = 1;
}

// FUNCTION: SADX 0x00555510
void SleepTimer()
{
	bWake = 0;
}

// FUNCTION: SADX 0x00555520
void AdvanceGlobalTime()
{
	ulGlobalTimer = ulGlobalTimer + loop_const;
}

// FUNCTION: SADX 0x00555540
void AdvanceTime()
{
	int local_8;

	if (bWake != 0)
	{
		if (GetPlayerNumber() == 6)
		{
			ucFrames--;
			if (ucFrames < 0)
			{
				ucFrames = 0x3b;
				ucSeconds--;
				if (ucSeconds < 0)
				{
					ucSeconds = 0x3b;
					ucMinutes--;
					if (ucMinutes < 0)
					{
						ucMinutes = 0;
						ucSeconds = ucMinutes;
						ucFrames = ucSeconds;
					}
				}
			}
			local_8 = ucMinutes * 0x3c + ucSeconds;
			if (local_8 < 0xa && local_8 > 0)
			{
				DAT_05ccdac0--;
				if (DAT_05ccdac0 <= 0)
				{
					dsPlay_timer(0x338, 1, 1, 0, 0x28);
					if (local_8 <= 5)
					{
						DAT_05ccdac0 = 0x3c;
					}
					else
					{
						DAT_05ccdac0 = 0x78;
					}
				}
			}
		}
		else
		{
			ucFrames++;
			if (ucFrames >= 0x3c)
			{
				ucFrames = 0;
				ucSeconds++;
				if (ucSeconds >= 0x3c)
				{
					ucSeconds = 0;
					ucMinutes++;
					if (ucMinutes >= 0x64)
					{
						ucMinutes = 0x63;
						ucSeconds = 0x3b;
						ucFrames = 0x3b;
					}
				}
			}
		}
		if (slComboTimer-- < 0)
		{
			slComboTimer = 0;
		}
	}
	GameTimer++;
}

// FUNCTION: SADX 0x005556f0
unsigned long GetGlobalTime()
{
	return ulGlobalTimer;
}

// FUNCTION: SADX 0x00555700
void DisplayTimer()
{
	if (score_display < 0 || score_u_display < 0)
	{
		return;
	}
	if (GetPlayerNumber() == 7)
	{
		return;
	}
	switch ((ssStageNumber << 8 | ssActNumber) >> 8)
	{
	case 0x24:
	case 0x25:
		break;
	default:
		if (MirenScoreCheckDisplayCartTime() != 0)
		{
			return;
		}
		if (((ssStageNumber << 8 | ssActNumber) & 0xff00) != 0x100 || GetPlayerNumber() != 2)
		{
			if (MirenScoreCheckDisplayScore() != 0 && DAT_05cd14e1 == 1)
			{
				MirenScoreDisplayScore(slScore);
				return;
			}
			DrawTimeSprite(ScreenRaitoX * 99.0f, ScreenRaitoY * 43.0f);
		}
	}
}

// FUNCTION: SADX 0x00555800
void DrawTimeSprite(float x, float y)
{
	float local_7c;
	float local_78k;
	float local_74t;
	float local_70m;
	float local_6cj;
	float local_68k;
	float local_64v;
	float local_60m;
	float local_5c;
	float local_58p;
	float local_54i;
	float local_50k;
	float local_4cq;
	float local_48;
	float local_44;
	float local_40;
	float local_3cv;
	float local_38l;
	float local_34u;
	unsigned long local_30k;
	short local_2ck;
	struct NJS_SPRITE sprite;

	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_007d21b0(0);
	___njSetTexture(&texlist_score);
	sprite.tlist = &texlist_score;
	sprite.tanim = anim_score;
	sprite.sx = 1.0f * ScreenRaitoX;
	sprite.sy = 1.0f * ScreenRaitoY;
	sprite.p.x = x;
	sprite.p.y = y;
	if (ucMinutes < 0x63 || ucSeconds < 0x3b || ucFrames < 0x3b)
	{
		local_38l = 1.0f;
		local_34u = 1.0f;
		if (GetPlayerNumber() == 6 && ucMinutes < 1 && ucSeconds < 0x1e)
		{
			local_3cv = njSin((long)(ucFrames * 6.0f * 65536.0 / 360.0));
			local_34u = fabs(local_3cv);
			if (ucSeconds < 0xf)
			{
				local_38l = local_34u;
				local_34u = 0.0f;
			}
			else
			{
				local_38l = 1.0f;
			}
		}
		SetMaterial(1.0f, 1.0f, local_38l, local_34u);
		local_2ck = ucMinutes / 0xa;
		local_40 = -1.501f;
		if (local_40 >= -3.0f && local_40 < 12048.0f)
		{
			local_40 += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_40, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = ucMinutes % 0xa;
		local_44 = -1.501f;
		if (local_44 >= -3.0f && local_44 < 12048.0f)
		{
			local_44 += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_44, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_48 = -1.501f;
		if (local_48 >= -3.0f && local_48 < 12048.0f)
		{
			local_48 += 22048.0f;
		}
		late_DrawSprite2D(&sprite, 0xa, local_48, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = ucSeconds / 0xa;
		local_4cq = -1.501f;
		if (local_4cq >= -3.0f && local_4cq < 12048.0f)
		{
			local_4cq += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_4cq, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = ucSeconds % 0xa;
		local_50k = -1.501f;
		if (local_50k >= -3.0f && local_50k < 12048.0f)
		{
			local_50k += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_50k, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_54i = -1.501f;
		if (local_54i >= -3.0f && local_54i < 12048.0f)
		{
			local_54i += 22048.0f;
		}
		late_DrawSprite2D(&sprite, 0xa, local_54i, 0x22, 4);
		local_30k = (unsigned long)(ucFrames * 100.0f / 60.0f);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = (short)local_30k / 0xa;
		local_58p = -1.501f;
		if (local_58p >= -3.0f && local_58p < 12048.0f)
		{
			local_58p += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_58p, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = (short)local_30k % 0xa;
		local_5c = -1.501f;
		if (local_5c >= -3.0f && local_5c < 12048.0f)
		{
			local_5c += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_5c, 0x22, 4);
	}
	else
	{
		SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
		local_2ck = 9;
		local_60m = -1.501f;
		if (local_60m >= -3.0f && local_60m < 12048.0f)
		{
			local_60m += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_60m, 0x20, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_64v = -1.501f;
		if (local_64v >= -3.0f && local_64v < 12048.0f)
		{
			local_64v += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_64v, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_68k = -1.501f;
		if (local_68k >= -3.0f && local_68k < 12048.0f)
		{
			local_68k += 22048.0f;
		}
		late_DrawSprite2D(&sprite, 0xa, local_68k, 0x20, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = 5;
		local_6cj = -1.501f;
		if (local_6cj >= -3.0f && local_6cj < 12048.0f)
		{
			local_6cj += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_6cj, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_2ck = 9;
		local_70m = -1.501f;
		if (local_70m >= -3.0f && local_70m < 12048.0f)
		{
			local_70m += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_70m, 0x20, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_74t = -1.501f;
		if (local_74t >= -3.0f && local_74t < 12048.0f)
		{
			local_74t += 22048.0f;
		}
		late_DrawSprite2D(&sprite, 0xa, local_74t, 0x20, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_78k = -1.501f;
		if (local_78k >= -3.0f && local_78k < 12048.0f)
		{
			local_78k += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_78k, 0x22, 4);
		sprite.p.x = ScreenRaitoX * 16.0f + sprite.p.x;
		local_7c = -1.501f;
		if (local_7c >= -3.0f && local_7c < 12048.0f)
		{
			local_7c += 22048.0f;
		}
		late_DrawSprite2D(&sprite, local_2ck, local_7c, 0x20, 4);
	}
	FUN_007d21b0(1);
}

// FUNCTION: SADX 0x00556070
void GetTime(unsigned char *minutes, unsigned char *second)
{
	*second = ucSeconds;
	*minutes = ucMinutes;
}

// FUNCTION: SADX 0x00556090
void SetTime(unsigned char minutes, unsigned char second)
{
	ucSeconds = second;
	ucMinutes = minutes;
	ucFrames = 0;
}

// FUNCTION: SADX 0x005560b0
void SetTimeFrame(unsigned char minutes, unsigned char second, unsigned char frame)
{
	ucSeconds = second;
	ucMinutes = minutes;
	ucFrames = frame;
}

// FUNCTION: SADX 0x005560d0
void GetTimeFrame(unsigned char *minutes, unsigned char *second, unsigned char *frames)
{
	*second = ucSeconds;
	*minutes = ucMinutes;
	*frames = ucFrames;
}

// FUNCTION: SADX 0x00556100
void AddTime(int sec)
{
	sec = (char)ucSeconds + sec;
	while (sec >= 0x3c)
	{
		sec -= 0x3c;
		ucMinutes++;
		if ((char)ucMinutes >= 0x64)
		{
			ucMinutes = 0x63;
			sec = 0x3b;
		}
	}
	ucSeconds = (char)sec;
}

// FUNCTION: SADX 0x00556160
int CheckTimeOver(void)
{
	int local_8;
	if (((char)ucFrames == 0) && ((char)ucSeconds == 0) && ((char)ucMinutes == 0))
	{
		local_8 = 1;
	}
	else
	{
		local_8 = 0;
	}
	return local_8;
}

// FUNCTION: SADX 0x005561a0
void CalcTotalScore(struct task *tp)
{
	late_DisplayTotalScore(tp);
}

// FUNCTION: SADX 0x005561c0
void late_DisplayTotalScore(struct task *tp)
{
	unsigned short local_8;

	if (tp == 0)
	{
		return;
	}
	if (tp->twp == 0)
	{
		return;
	}
	___njSetPerspective(0x31c7);
	local_8 = ssStageNumber << 8 | ssActNumber;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	switch (local_8)
	{
	case 0:
		CalcTotalScoreHH(tp);
		break;
	case 0x2400:
	case 0x2500:
		CalcTotalScoreSC(tp);
		break;
	case 0x2300:
	case 0x2301:
	case 0x2302:
	case 0x2303:
	case 0x2304:
	case 0x2305:
		CalcTotalScoreTC(tp);
		break;
	case 0x2600:
		CalcTotalScoreSB(tp);
		break;
	case 0x802:
		if (ulGlobalMode == 9 && DAT_05cd14e1 == 1)
		{
			CalcTotalScoreSB(tp);
		}
		else
		{
			CalcTotalScoreNA(tp);
		}
		break;
	case 0xf00:
	case 0x1000:
	case 0x1100:
	case 0x1200:
	case 0x1201:
	case 0x1300:
	case 0x1400:
	case 0x1500:
	case 0x1600:
	case 0x1700:
	case 0x1800:
	case 0x1900:
		if (ulGlobalMode == 9)
		{
			CalcTotalScoreBT(tp);
		}
		else
		{
			CalcTotalScoreNA(tp);
		}
		break;
	default:
		CalcTotalScoreNA(tp);
	}
	___njSetPerspective(perspective_value);
}

// FUNCTION: SADX 0x005579a0
void dispScoreBack(float pX, float pY, float sX, float sY)
{
	float local_74;
	float local_70;
	float local_6c;
	float local_68h;
	float local_64g;
	float local_60w;
	float local_5cp;
	float local_58u;
	float local_54q;
	float local_50t;
	float local_4c;
	struct NJS_ARGB argb;
	float local_38x;
	struct NJS_SPRITE spr;
	float local_10l;
	float local_ci;
	float local_8g;

	if (loop_count != 0)
	{
		return;
	}
	pX = pX - 320.0f + ScreenRaitoX * 320.0f;
	pY = pY - 240.0f + ScreenRaitoY * 240.0f;
	local_10l = (sX + 1.0f) * 16.0f;
	local_ci = (sY + 1.0f) * 16.0f;
	local_50t = pX - local_10l;
	local_4c = pX + local_10l;
	local_8g = pY - local_ci;
	local_38x = pY + local_ci;
	local_10l = sX * 4.0f;
	local_ci = sY * 4.0f;
	argb.a = -1.0f;
	argb.b = 1.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	spr.p.x = pX;
	spr.p.y = pY;
	spr.p.z = 0.0f;
	spr.sx = local_10l;
	spr.sy = local_ci;
	spr.ang = 0;
	spr.tlist = &texlist_score_back;
	spr.tanim = anim_score_back;
	local_54q = -1.5f;
	if (local_54q >= -3.0f && local_54q < 12048.0f)
	{
		local_54q += 22048.0f;
	}
	late_DrawSprite2D(&spr, 0, local_54q, 0x21, 4);
	spr.p.x = local_4c;
	spr.p.y = local_38x;
	spr.sx = 1.0f;
	spr.sy = 1.0f;
	local_58u = -1.5f;
	if (local_58u >= -3.0f && local_58u < 12048.0f)
	{
		local_58u += 22048.0f;
	}
	late_DrawSprite2D(&spr, 1, local_58u, 0x21, 4);
	spr.p.x = local_50t;
	spr.ang = 0x4000;
	local_5cp = -1.5f;
	if (local_5cp >= -3.0f && local_5cp < 12048.0f)
	{
		local_5cp += 22048.0f;
	}
	late_DrawSprite2D(&spr, 1, local_5cp, 0x21, 4);
	spr.p.y = local_8g;
	spr.ang = 0x8000;
	local_60w = -1.5f;
	if (local_60w >= -3.0f && local_60w < 12048.0f)
	{
		local_60w += 22048.0f;
	}
	late_DrawSprite2D(&spr, 1, local_60w, 0x21, 4);
	spr.p.x = local_4c;
	spr.ang = 0xc000;
	local_64g = -1.5f;
	if (local_64g >= -3.0f && local_64g < 12048.0f)
	{
		local_64g += 22048.0f;
	}
	late_DrawSprite2D(&spr, 1, local_64g, 0x21, 4);
	spr.p.x = pX;
	spr.p.y = local_38x;
	spr.sx = sX;
	spr.ang = 0;
	local_68h = -1.5f;
	if (local_68h >= -3.0f && local_68h < 12048.0f)
	{
		local_68h += 22048.0f;
	}
	late_DrawSprite2D(&spr, 2, local_68h, 0x21, 4);
	spr.p.x = local_50t;
	spr.p.y = pY;
	spr.sx = sY;
	spr.ang = 0x4000;
	local_6c = -1.5f;
	if (local_6c >= -3.0f && local_6c < 12048.0f)
	{
		local_6c += 22048.0f;
	}
	late_DrawSprite2D(&spr, 2, local_6c, 0x21, 4);
	spr.p.x = pX;
	spr.p.y = local_8g;
	spr.sx = sX;
	spr.ang = 0x8000;
	local_70 = -1.5f;
	if (local_70 >= -3.0f && local_70 < 12048.0f)
	{
		local_70 += 22048.0f;
	}
	late_DrawSprite2D(&spr, 2, local_70, 0x21, 4);
	spr.p.x = local_4c;
	spr.p.y = pY;
	spr.sx = sY;
	spr.ang = 0xc000;
	local_74 = -1.5f;
	if (local_74 >= -3.0f && local_74 < 12048.0f)
	{
		local_74 += 22048.0f;
	}
	late_DrawSprite2D(&spr, 2, local_74, 0x21, 4);
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = argb.r;
	___njSetConstantMaterial(&argb);
}

// FUNCTION: SADX 0x00557f30
void drawSNumbersTime(struct SCORE_TIME score_time)
{
	float local_10;
	float local_c;
	local_c = score_time.h;
	local_10 = score_sc_time.scl * 16.0f;
	score_sc_time.max = 99;
	score_sc_time.value = score_time.min;
	score_sc_time.pos.x = local_c;
	score_sc_time.pos.y = score_time.v;
	FUN_0055de60(&score_sc_time);
	local_c = local_10 * 2.0f + local_c;
	score_sc_time.type |= 0x20;
	score_sc_time.max = 9;
	score_sc_time.pos.x = local_c;
	FUN_0055de60(&score_sc_time);
	local_c = local_c + local_10;
	score_sc_time.type |= 0x40;
	score_sc_time.type &= ~0x20;
	score_sc_time.max = 0x3b;
	score_sc_time.value = score_time.sec;
	score_sc_time.pos.x = local_c;
	FUN_0055de60(&score_sc_time);
	local_c = local_10 * 2.0f + local_c;
	score_sc_time.type |= 0x20;
	score_sc_time.max = 9;
	score_sc_time.pos.x = local_c;
	FUN_0055de60(&score_sc_time);
	local_c = local_c + local_10;
	score_sc_time.type &= ~0x20;
	score_sc_time.max = 99;
	score_sc_time.value = score_time.point;
	score_sc_time.pos.x = local_c;
	FUN_0055de60(&score_sc_time);
	score_sc_time.type &= ~0x40;
}

// FUNCTION: SADX 0x00559050
void displayResult(struct task *tp)
{
	float local_48m;
	float local_44h;
	float local_40m;
	float local_3c;
	struct NJS_ARGB argb;
	unsigned long local_24k;
	long local_20g;
	long local_1cp;
	long local_18o;
	long local_14s;
	int local_10l;
	int local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (local_8g->ang.z <= 0x13)
	{
		local_8g->ang.z++;
		return;
	}
	switch (local_8g->btimer)
	{
	case 0:
		local_1cp = GetPlayerNumber();
		local_18o = (ssStageNumber << 8 | ssActNumber) >> 8;
		local_10l = 0;
		if (local_8g->pos.x > 0.0f)
		{
			local_10l = 1;
		}
		switch (local_18o)
		{
		case 0:
		case 0x23:
		case 0x24:
		case 0x25:
		case 0x26:
			local_ci = 1;
			break;
		default:
			local_ci = 2;
		}
		switch (local_ci)
		{
		default:
			if (CheckEmblemofStageClear(SaveData, local_1cp, local_18o, local_ci) == 0)
			{
				break;
			}
			local_ci--;
		case 1:
			if (CheckEmblemofStageClear(SaveData, local_1cp, local_18o, local_ci) == 0)
			{
				break;
			}
			local_ci--;
		case 0:
			if (CheckEmblemofStageClear(SaveData, local_1cp, local_18o, local_ci) != 0)
			{
				local_ci--;
			}
		}
		local_8g->counter.l = local_ci;
		if (local_ci < 0)
		{
			local_8g->btimer = 4;
			local_8g->wtimer = 0;
			local_ci = 0;
		}
		else
		{
			local_8g->btimer = 1;
			local_8g->wtimer = 0;
			InitDisplayResult();
			local_10l = 0;
		}
		switch (local_18o)
		{
		case 0:
		case 0x23:
		case 0x24:
		case 0x25:
		case 0x26:
			local_14s = checkClearMiniGame(local_1cp, local_18o, local_ci);
			break;
		default:
			local_14s = FUN_00559980(local_1cp, local_18o, local_ci);
		}
		if (local_18o != 0x24 && local_18o != 0x23 && local_18o != 0)
		{
			if (local_10l == 1)
			{
				switch (local_1cp)
				{
				case 0:
					if (gu8flgPlayingMetalSonic != 0)
					{
						Serif_Play(0x7fc);
					}
					else
					{
						dsPlay_oneshot(0x5d9, 0, 0, 0);
					}
					break;
				case 2:
					dsPlay_oneshot(0x5b4, 0, 0, 0);
					break;
				case 3:
					dsPlay_oneshot(0x5a7, 0, 0, 0);
					break;
				case 5:
					dsPlay_oneshot(0x570, 0, 0, 0);
					break;
				case 7:
					dsPlay_oneshot(0x57c, 0, 0, 0);
				}
			}
			else if (local_8g->btimer == 4 || local_14s == 1)
			{
				switch (local_1cp)
				{
				case 0:
					if (gu8flgPlayingMetalSonic != 0)
					{
						Serif_Play(0x7fc);
					}
					else
					{
						dsPlay_oneshot(0x5db, 0, 0, 0);
					}
					break;
				case 2:
					dsPlay_oneshot(0x5b6, 0, 0, 0);
					break;
				case 3:
					dsPlay_oneshot(0x5a9, 0, 0, 0);
					break;
				case 5:
					dsPlay_oneshot(0x56f, 0, 0, 0);
					break;
				case 7:
					dsPlay_oneshot(0x57e, 0, 0, 0);
				}
			}
			else
			{
				switch (local_1cp)
				{
				case 0:
					if (gu8flgPlayingMetalSonic != 0)
					{
						Serif_Play(0x7fc);
					}
					else
					{
						dsPlay_oneshot(0x5d8, 0, 0, 0);
					}
					break;
				case 2:
					dsPlay_oneshot(0x5b3, 0, 0, 0);
					break;
				case 3:
					dsPlay_oneshot(0x5a6, 0, 0, 0);
					break;
				case 5:
					dsPlay_oneshot(0x56d, 0, 0, 0);
					break;
					break;
				case 7:
					dsPlay_oneshot(0x57b, 0, 0, 0);
				}
			}
		}
		if (local_14s == 1 && local_ci >= 0)
		{
			GetEmblemofStageClear(SaveData, local_1cp, local_18o, local_ci);
		}
		local_8g->timer.l = local_14s;
		local_8g->wtimer = 0;
		return;
	case 1:
		local_20g = local_8g->timer.l;
		switch ((ssStageNumber << 8 | ssActNumber) >> 8)
		{
		case 0:
		case 0x23:
		case 0x24:
		case 0x25:
		case 0x26:
			local_8g->wtimer = 0x96;
			break;
		default:
			dispScoreBack(320.0f, 240.0f, ScreenRaitoX * 10.0f, ScreenRaitoY * 7.0f);
			local_24k = local_8g->counter.l;
			argb.a = -0.5f;
			argb.b = 1.0f;
			argb.g = argb.b;
			argb.r = argb.g;
			___njSetConstantMaterial(&argb);
			___njColorBlendingMode(0, 8);
			___njColorBlendingMode(1, 6);
			CalcScreenRaito_SPR2D_CR(sprite_score_result);
			HR_NJS_SPRITE[0].sx *= ScreenRaitoX;
			HR_NJS_SPRITE[0].sy *= ScreenRaitoY;
			local_3c = -1.01f;
			if (local_3c >= -3.0f && local_3c < 12048.0f)
			{
				local_3c += 22048.0f;
			}
			late_DrawSprite2D(HR_NJS_SPRITE, 0, local_3c, 0x21, 4);
			CalcScreenRaito_SPR2D_CR(&sprite_score_result[1]);
			HR_NJS_SPRITE[0].sx *= ScreenRaitoX;
			HR_NJS_SPRITE[0].sy *= ScreenRaitoY;
			local_40m = -1.01f;
			if (local_40m >= -3.0f && local_40m < 12048.0f)
			{
				local_40m += 22048.0f;
			}
			late_DrawSprite2D(HR_NJS_SPRITE, local_24k + 1, local_40m, 0x21, 4);
			if (Language == 0)
			{
				CalcScreenRaito_SPR2D_CR(&sprite_score_result[2]);
				HR_NJS_SPRITE[0].sx *= ScreenRaitoX;
				HR_NJS_SPRITE[0].sy *= ScreenRaitoY;
				local_44h = -1.01f;
				if (local_44h >= -3.0f && local_44h < 12048.0f)
				{
					local_44h += 22048.0f;
				}
				late_DrawSprite2D(HR_NJS_SPRITE, local_20g + 4, local_44h, 0x21, 4);
			}
			else
			{
				CalcScreenRaito_SPR2D_CR(&sprite_score_result[3]);
				HR_NJS_SPRITE[0].sx *= ScreenRaitoX;
				HR_NJS_SPRITE[0].sy *= ScreenRaitoY;
				local_48m = -1.01f;
				if (local_48m >= -3.0f && local_48m < 12048.0f)
				{
					local_48m += 22048.0f;
				}
				late_DrawSprite2D(HR_NJS_SPRITE, local_20g + 4, local_48m, 0x21, 4);
			}
			ResetMaterial();
		}
		if (++local_8g->wtimer > 150.0f)
		{
			switch (local_20g)
			{
			default:
				local_8g->btimer = 5;
				break;
			case 1:
				local_8g->btimer = 2;
				local_8g->wtimer = 0;
				ADX_Close();
				InitGetEmblem();
				ADXTaskInit();
				if (isCheckGGApper_Emblem() != 0)
				{
					InitGGMessage();
				}
			}
		}
		return;
	case 2:
		if (++local_8g->wtimer > 30.0f && isGGMessageEnable() == 0)
		{
			local_8g->btimer = 3;
			local_8g->wtimer = 0;
		}
		return;
	case 3:
		if (++local_8g->wtimer > 90.0f)
		{
			local_8g->btimer = 5;
			local_8g->wtimer = 0;
		}
		return;
	case 5:
		local_8g->mode = 0x13;
		local_8g->counter.l = 2;
		return;
	case 4:
		if (++local_8g->wtimer > 0x78)
		{
			local_8g->btimer = 5;
			local_8g->wtimer = 0;
		}
		return;
	}
	local_8g->mode = 0x14;
}

// FUNCTION: SADX 0x00559b60
long checkClearMiniGame(long chara, long stage, long level)
{
	long local_cg;
	long local_8g;

	switch (stage)
	{
	case 8:
		if (ulGlobalMode != 9)
		{
			break;
		}
	case 0x26:
		return FUN_0055c7f0(chara, level);
		break;
	case 0x23:
		return FUN_0055db30(chara, level);
	}
	switch (level)
	{
	case 0:
		switch (stage)
		{
		case 0:
			local_8g = 0xbb8;
			break;
		case 0x24:
			local_8g = 0x1f40;
			break;
		case 0x25:
			local_8g = 0x4e20;
			break;
		default:
			local_8g = 0x2328;
		}
		break;
	case 1:
		local_8g = 0;
		break;
	default:
		local_8g = 0xf423f;
	}
	if (local_8g <= slScore)
	{
		local_cg = 1;
	}
	else
	{
		local_cg = 0;
	}
	return local_cg;
}

// FUNCTION: SADX 0x00559c40
void DisplayCalcLettersHH(struct task *tp)
{
	struct NJS_ARGB argb;
	argb.a = -0.5f;
	argb.b = 1.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = 0.0f;
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	dispScoreBack(320.0f, 224.0f, 15.0f, 3.0f);
	dispScoreBack(320.0f, 336.0f, 15.0f, 0.0f);
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	HR_NJS_SPRITE[0] = sprite_score_mole[0];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_1c = -1.0099999904632568;
		if (local_1c >= -3.0 && local_1c < 12048.0)
		{
			local_1c = local_1c + 22048.0;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 0, local_1c, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_mole[1];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_20 = -1.0099999904632568;
		if (local_20 >= -3.0 && local_20 < 12048.0)
		{
			local_20 = local_20 + 22048.0;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 1, local_20, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_mole[2];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_24 = -1.0099999904632568;
		if (local_24 >= -3.0 && local_24 < 12048.0)
		{
			local_24 = local_24 + 22048.0;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 2, local_24, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_mole[3];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_28 = -1.0099999904632568;
		if (local_28 >= -3.0 && local_28 < 12048.0)
		{
			local_28 = local_28 + 22048.0;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 3, local_28, 0x21, 4);
	}
}

// FUNCTION: SADX 0x00559fa0
void DisplayCalcSonicScoreHH(struct task *tp)
{
	DisplayCalcLettersHH(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.x;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + -64.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055a030
void DisplayCalcSuperSonicScoreHH(struct task *tp)
{
	DisplayCalcSonicScoreHH(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.y;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + -16.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055a0c0
void DisplayCalcEggManScoreHH(struct task *tp)
{
	DisplayCalcSuperSonicScoreHH(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.z;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0f;
	score_sc.pos.y = ScreenRaitoY * 240.0f + 32.0f;
	score_sc.color = 0xffff0000;
	FUN_0055de60(&score_sc);
	score_sc.color = 0xffffffff;
}

// FUNCTION: SADX 0x0055a160
void FUN_0055a160(struct task *param_1)
{
	DisplayCalcEggManScoreHH(param_1);
	score_sc.max = 1000000;
	{
		score_sc.value = (unsigned int)param_1->twp->timer.f;
	}
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0f;
	score_sc.pos.y = ScreenRaitoY * 240.0f + 96.0f;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055a1f0
void CalcTotalScoreNA(struct task *tp)
{
	// GLOBAL: SADX 0x05ccdac4
	static int e102_time_chk_loop_chk;
	short local_3cj;
	int local_38g;
	struct CLEAR_TIME *local_34l;
	int local_30j;
	int local_2cg;
	int local_28;
	int local_24;
	struct SAVE_DATA *local_20;
	struct CLEAR_TIME *local_1c;
	int local_18;
	int local_14;
	int local_10;
	struct taskwk *local_ci;
	int local_8g;

	local_ci = tp->twp;
	if ((per[0]->on & 0x60e) != 0 && local_ci->counter.l > 10 && local_ci->mode > 2 && local_ci->mode < 12)
	{
		if (local_ci->mode == 10)
		{
			if (local_ci->counter.l < 170)
			{
				if (ulGlobalMode == 10)
				{
					local_ci->counter.l = 5;
					local_ci->mode = 19;
					local_ci->ang.z = 20;
				}
				else
				{
					local_ci->counter.l = 10;
					local_ci->timer.f += local_ci->value.f;
					local_ci->value.f = 0.0f;
					local_ci->mode = 12;
				}
			}
		}
		else
		{
			local_ci->counter.l = 180;
			local_ci->timer.f += local_ci->value.f;
			local_ci->value.f = 0.0f;
			local_ci->mode = 10;
		}
	}
	switch (local_ci->mode)
	{
	case 0:
		InitTotalRingDisp(tp);
		local_ci->counter.l = 180;
		local_ci->scl.x = FUN_0055af20();
		local_8g = (ssStageNumber << 8 | ssActNumber) >> 8;
		if (local_8g > 14 && local_8g <= 25)
		{
			local_ci->scl.x += 1000.0;
		}
		switch (GetPlayerNumber())
		{
		case 7:
			local_ci->scl.y = Big_Sakana_Weight + 500.0;
			break;
		case 0:
			switch (local_8g)
			{
			case 1:
			case 2:
			case 7:
			case 8:
			case 9:
			case 10:
				if (CheckEmblemofStageClear(SaveData, 0, local_8g, 2) == 0)
				{
					AddTime(10);
				}
			}
			local_ci->scl.y = CalcScoreByTime();
			break;
		case 2:
			switch (local_8g)
			{
			case 2:
			case 8:
			case 9:
				if (CheckEmblemofStageClear(SaveData, 2, local_8g, 2) == 0)
				{
					AddTime(10);
				}
			}
			local_ci->scl.y = CalcScoreByTime();
			break;
		default:
			local_ci->scl.y = CalcScoreByTime();
		}
		local_ci->scl.z = FUN_0055afd0();
		local_ci->value.f = local_ci->scl.x + local_ci->scl.y + local_ci->scl.z + slScore;
		slScore = (unsigned int)local_ci->value.f;
		local_ci->timer.f = 0.0f;
		local_ci->mode = ulGlobalMode == 10 ? 11 : 1;
		ADX_Close();
		if (Language == 0)
		{
			texLoadTexturePvmFile("SCORE_ACT", &texlist_score_act);
			texLoadTexturePvmFile("SCORE_RESULT", &texlist_score_result);
		}
		else
		{
			texLoadTexturePvmFile("SCORE_ACT_E", &texlist_score_act);
			texLoadTexturePvmFile("SCORE_RESULT_E", &texlist_score_result);
		}
		texLoadTexturePvmFile("SCORE_BACK", &texlist_score_back);
		ADXTaskInit();
		break;
	case 1:
		if (local_ci->counter.l-- <= 0)
		{
			if (GetPlayerNumber() == 2 && GetMRaceResult() != 1)
			{
				local_8g = ssStageNumber << 8 | ssActNumber;
				local_10 = local_8g & 0xff;
				local_8g = local_8g >> 8;
				late_ReleaseTexture(&texlist_score_back);
				late_ReleaseTexture(&texlist_score_act);
				late_ReleaseTexture(&texlist_score_result);
				SetChangeGameMode(5);
				FreeTask(tp);
				return;
			}
			else
			{
				if (GetPlayerNumber() == 6 && e102_time_add_tp_cnt > 0)
				{
					e102_time_chk_loop_chk--;
					if (e102_time_chk_loop_chk > 0)
					{
						local_ci->counter.l = 0;
						return;
					}
					e102_time_add_tp_cnt = 0;
				}
				local_ci->mode = 2;
				local_ci->counter.l = 60;
			}
		}
		else
		{
			if (GetPlayerNumber() == 6)
			{
				e102_time_chk_loop_chk = 600;
			}
		}
		break;
	case 2:
		local_ci->mode = 3;
		if (gu8flgPlayingMetalSonic != 0)
		{
			local_8g = ((ssStageNumber << 8 | ssActNumber) >> 8) - 1;
			local_18 = SaveData[0].M_bestScore[local_8g];
			if (local_18 < slScore)
			{
				local_ci->pos.x = 1.0f;
				SaveData[0].M_bestScore[local_8g] = slScore;
			}
			else
			{
				local_ci->pos.x = 0.0f;
			}
			local_1c = &SaveData[0].M_bestTime[local_8g];
			local_18 = local_1c->m * 60 * 60 + local_1c->s * 60 + local_1c->f;
			local_14 = ucMinutes * 60 * 60 + ucSeconds * 60 + ucFrames;
			if (local_18 > local_14)
			{
				local_1c->m = ucMinutes;
				local_1c->s = ucSeconds;
				local_1c->f = ucFrames;
			}
			local_18 = SaveData[0].M_bestRing[local_8g];
			if (local_18 < ssNumRing)
			{
				SaveData[0].M_bestRing[local_8g] = ssNumRing;
			}
			break;
		}
		local_8g = (ssStageNumber << 8 | ssActNumber) >> 8;
		if (local_8g != 0 && local_8g <= 14)
		{
			local_20 = SaveData;
			local_28 = GetPlayerNumber();
			local_24 = FUN_0055b000(local_28, local_8g);
			local_2cg = local_20->bestScore[local_24];
			if (local_2cg < slScore)
			{
				local_ci->pos.x = 1.0f;
				local_20->bestScore[local_24] = slScore;
			}
			else
			{
				local_ci->pos.x = 0.0f;
			}
			if (local_28 != 7)
			{
				local_34l = &local_20->bestTime[local_24];
				local_38g = local_34l->m * 60 * 60 + local_34l->s * 60 + local_34l->f;
				local_30j = ucMinutes * 60 * 60 + ucSeconds * 60 + ucFrames;
				if (local_28 == 6)
				{
					if (local_38g < local_30j)
					{
						local_34l->m = ucMinutes;
						local_34l->s = ucSeconds;
						local_34l->f = ucFrames;
					}
				}
				else if (local_38g > local_30j)
				{
					local_34l->m = ucMinutes;
					local_34l->s = ucSeconds;
					local_34l->f = ucFrames;
				}
			}
			local_3cj = local_20->bestRing[local_24];
			if (local_3cj < ssNumRing)
			{
				local_20->bestRing[local_24] = ssNumRing;
			}
		}
		break;
	case 3:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 4;
			local_ci->counter.l = 20;
			dsPlay_oneshot(5, 0, 0, 0);
		}
		DisplayCalcLetters(tp);
		break;
	case 4:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 5;
			local_ci->counter.l = 20;
			dsPlay_oneshot(5, 0, 0, 0);
		}
		DisplayCalcTime(tp);
		break;
	case 5:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 6;
			local_ci->counter.l = 20;
			dsPlay_oneshot(5, 0, 0, 0);
		}
		FUN_0055b680(tp);
		break;
	case 6:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 7;
			local_ci->counter.l = 20;
			dsPlay_oneshot(5, 0, 0, 0);
		}
		DisplayCalcEnemyScore(tp);
		break;
	case 7:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 8;
			local_ci->counter.l = 20;
			dsPlay_oneshot(5, 0, 0, 0);
		}
		if (GetPlayerNumber() == 7)
		{
			DisplayCalcTimeScore(tp);
		}
		else
		{
			DisplayCalcTimeScore(tp);
		}
		break;
	case 8:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 9;
			local_ci->counter.l = 60;
			local_ci->timer.f = 0.0f;
		}
		DisplayCalcRingScore(tp);
		break;
	case 9:
		if (local_ci->value.f > 0.0)
		{
			do
			{
				if (local_ci->scl.x != 0.0f)
				{
					if (local_ci->scl.x < 46.0)
					{
						local_ci->timer.f += local_ci->scl.x;
						local_ci->value.f -= local_ci->scl.x;
						local_ci->scl.x = 0.0f;
						break;
					}
					else
					{
						local_ci->timer.f += 46.0;
						local_ci->value.f -= 46.0;
						local_ci->scl.x -= 46.0;
					}
				}
				else if (local_ci->scl.y != 0.0f)
				{
					if (local_ci->scl.y < 83.0)
					{
						local_ci->timer.f += local_ci->scl.y;
						local_ci->value.f -= local_ci->scl.y;
						local_ci->scl.y = 0.0f;
						break;
					}
					else
					{
						local_ci->timer.f += 83.0;
						local_ci->value.f -= 83.0;
						local_ci->scl.y -= 83.0;
					}
				}
				else if (local_ci->scl.z != 0.0f)
				{
					if (local_ci->scl.z < 7.0)
					{
						local_ci->timer.f += local_ci->scl.z;
						local_ci->value.f -= local_ci->scl.z;
						local_ci->scl.z = 0.0f;
						break;
					}
					else
					{
						local_ci->timer.f += 7.0;
						local_ci->value.f -= 7.0;
						local_ci->scl.z -= 7.0;
					}
				}
				else
				{
					local_ci->counter.l = 180;
					local_ci->mode = 10;
					local_ci->timer.f += local_ci->value.f;
					local_ci->value.f = 0.0f;
					break;
				}
			} while ((per[0]->on & 0x60e) != 0);
			if ((local_ci->counter.l & 7) == 0)
			{
				dsPlay_oneshot(4, 0, 0, 0);
			}
		}
		else if (local_ci->counter.l-- <= 0)
		{
			local_ci->counter.l = 180;
			local_ci->mode = 10;
		}
		FUN_0055b940(tp);
		break;
	case 10:
		if (local_ci->counter.l < 120)
		{
			if (local_ci->ang.y > 0.0)
			{
				do
				{
					if (local_ci->ang.y < 7.0)
					{
						local_ci->ang.x += local_ci->ang.y;
						local_ci->ang.y = 0;
						break;
					}
					else
					{
						local_ci->ang.x += 7;
						local_ci->ang.y -= 7;
					}
				} while ((per[0]->on & 0x60e) != 0);
			}
			else if (local_ci->counter.l-- <= 0)
			{
				if (ulGlobalMode == 10)
				{
					local_ci->counter.l = 5;
					local_ci->mode = 19;
					local_ci->ang.z = 20;
				}
				else
				{
					local_ci->counter.l = 60;
					local_ci->mode = 12;
				}
			}
		}
		else
		{
			local_ci->counter.l--;
		}
		DisplayTotalRing(tp);
		break;
	case 12:
		local_8g = (ssStageNumber << 8 | ssActNumber) >> 8;
		if (local_8g > 14 && local_8g <= 25)
		{
			local_ci->mode = 19;
		}
		else
		{
			displayResult(tp);
		}
		break;
	case 19:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->mode = 20;
		}
		break;
	case 20:
		SetChangeGameMode(1);
		late_ReleaseTexture(&texlist_score_back);
		late_ReleaseTexture(&texlist_score_act);
		late_ReleaseTexture(&texlist_score_result);
		ResetNumRing();
		FreeTask(tp);
		break;
	case 11:
		if (local_ci->counter.l-- <= 0)
		{
			local_ci->counter.l = 180;
			local_ci->mode = 10;
		}
	}
}

// FUNCTION: SADX 0x0055af20
double FUN_0055af20()
{
	return slEnemyScore;
}

// FUNCTION: SADX 0x0055af30
float CalcScoreByTime()
{
	float local_8g;
	float local_cj;
	int local_10g;
	local_8g = 5000.0f;
	if (GetPlayerNumber() == 6)
	{
		if ((int)(signed char)ucMinutes < 3)
		{
			local_10g = (int)(signed char)ucMinutes * 0x3c + (int)(signed char)ucSeconds;
			local_8g = (float)local_10g * 25.0;
		}
	}
	else
	{
		local_cj = (float)((int)(signed char)ucMinutes * 0x3c + (int)(signed char)ucSeconds) * 10.0;
		if ((int)(signed char)ucMinutes != 0)
		{
			local_8g = local_8g - local_cj;
			if (local_8g < 0.0)
			{
				local_8g = 0.0f;
			}
		}
	}
	return local_8g;
}

// FUNCTION: SADX 0x0055afd0
float FUN_0055afd0(void)
{
	int local_8g;
	float local_cg;
	local_8g = ssNumRing;
	local_cg = local_8g * 10.0;
	return local_cg;
}

// FUNCTION: SADX 0x0055b000
int FUN_0055b000(int param_1, int param_2)
{
	unsigned short local_10;
	int local_ci;
	int local_8g;

	local_ci = 0;
	for (local_8g = 0; local_8g < param_1 + 1; local_8g++)
	{
		if (param_1 == local_8g)
		{
			local_10 = 0xffff >> 0xf - param_2;
			local_10 &= sc_stage_table[local_8g];
		}
		else
		{
			local_10 = sc_stage_table[local_8g];
		}
		while (local_10 != 0)
		{
			if ((local_10 & 1) != 0)
			{
				local_ci++;
			}
			local_10 = local_10 >> 1;
		}
	}
	local_ci--;
	return local_ci;
}

// FUNCTION: SADX 0x0055b0b0
void DisplayCalcLetters(struct task *tp)
{
	float local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	struct NJS_ARGB argb;

	argb.a = -0.5f;
	argb.b = 1.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = 0.0f;
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	dispScoreBack(320.0f, 128.0f, 15.0f, 1.5f);
	dispScoreBack(320.0f, 272.0f, 15.0f, 3.0f);
	dispScoreBack(320.0f, 384.0f, 15.0f, 0.0f);
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_00404f50(sprite_score_act);
	local_1c = -1.01f;
	if (local_1c >= -3.0f && local_1c < 12048.0f)
	{
		local_1c += 22048.0f;
	}
	late_DrawSprite2D(HR_NJS_SPRITE, 0, local_1c, 0x21, 4);
	FUN_00404f50(&sprite_score_act[1]);
	local_20 = -1.01f;
	if (local_20 >= -3.0f && local_20 < 12048.0f)
	{
		local_20 += 22048.0f;
	}
	late_DrawSprite2D(HR_NJS_SPRITE, 1, local_20, 0x21, 4);
	FUN_00404f50(&sprite_score_act[2]);
	local_24 = -1.01f;
	if (local_24 >= -3.0f && local_24 < 12048.0f)
	{
		local_24 += 22048.0f;
	}
	late_DrawSprite2D(HR_NJS_SPRITE, 2, local_24, 0x21, 4);
	if (GetPlayerNumber() == 7)
	{
		FUN_00404f50(&sprite_score_act[6]);
		local_28 = -1.01f;
		if (local_28 >= -3.0f && local_28 < 12048.0f)
		{
			local_28 += 22048.0f;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 6, local_28, 0x21, 4);
	}
	else
	{
		FUN_00404f50(&sprite_score_act[3]);
		local_2cg = -1.01f;
		if (local_2cg >= -3.0f && local_2cg < 12048.0f)
		{
			local_2cg += 22048.0f;
		}
		late_DrawSprite2D(HR_NJS_SPRITE, 3, local_2cg, 0x21, 4);
	}
	FUN_00404f50(&sprite_score_act[4]);
	local_30j = -1.01f;
	if (local_30j >= -3.0f && local_30j < 12048.0f)
	{
		local_30j += 22048.0f;
	}
	late_DrawSprite2D(HR_NJS_SPRITE, 4, local_30j, 0x21, 4);
	FUN_00404f50(&sprite_score_act[5]);
	local_34l = -1.01f;
	if (local_34l >= -3.0f && local_34l < 12048.0f)
	{
		local_34l += 22048.0f;
	}
	late_DrawSprite2D(HR_NJS_SPRITE, 5, local_34l, 0x21, 4);
}

// FUNCTION: SADX 0x0055b450
void DisplayCalcTime(struct task *tp)
{
	DisplayCalcLetters(tp);
	DrawSNumbersTime(ScreenRaitoX * 320.0 + -32.0, ScreenRaitoY * 240.0 + -144.0);
}

// FUNCTION: SADX 0x0055b4b0
void DrawSNumbersTime(float h, float v)
{
	float local_8;

	local_8 = score_sc_time.scl * 16.0f;
	score_sc_time.max = 0x63;
	score_sc_time.value = ucMinutes;
	score_sc_time.pos.x = h;
	score_sc_time.pos.y = v;
	FUN_0055de60(&score_sc_time);
	h = local_8 * 2.0f + h;
	score_sc_time.type |= 0x20;
	score_sc_time.max = 9;
	score_sc_time.pos.x = h;
	FUN_0055de60(&score_sc_time);
	h += local_8;
	score_sc_time.type |= 0x40;
	score_sc_time.type &= ~0x20;
	score_sc_time.max = 0x3b;
	score_sc_time.value = ucSeconds;
	score_sc_time.pos.x = h;
	FUN_0055de60(&score_sc_time);
	h = local_8 * 2.0f + h;
	score_sc_time.type |= 0x20;
	score_sc_time.max = 9;
	score_sc_time.pos.x = h;
	FUN_0055de60(&score_sc_time);
	h += local_8;
	score_sc_time.type &= ~0x20;
	score_sc_time.max = 0x63;
	if (ucMinutes < 0x63 || ucSeconds < 0x3b || ucFrames < 0x3b)
	{
		score_sc_time.value = (unsigned long)(ucFrames * 100.0f / 60.0f);
	}
	else
	{
		score_sc_time.value = 0x63;
	}
	score_sc_time.pos.x = h;
	FUN_0055de60(&score_sc_time);
	score_sc_time.type &= ~0x40;
}

// FUNCTION: SADX 0x0055b680
void FUN_0055b680(struct task *param_1)
{
	DisplayCalcTime(param_1);
	score_sc.max = 1000000;
	score_sc.value = (int)ssNumRing;
	score_sc.pos.x = 320.0f;
	score_sc.pos.y = 156.0f;
	score_sc.pos.x = score_sc.pos.x - 320.0 + ScreenRaitoX * 320.0;
	score_sc.pos.y = score_sc.pos.y - 240.0 + ScreenRaitoY * 240.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055b710
void DisplayCalcEnemyScore(struct task *tp)
{
	FUN_0055b680(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.x;
	score_sc.pos.x = 320.0f;
	score_sc.pos.y = 228.0f;
	score_sc.pos.x = score_sc.pos.x - 320.0 + ScreenRaitoX * 320.0;
	score_sc.pos.y = score_sc.pos.y - 240.0 + ScreenRaitoY * 240.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055b7c0
void DisplayCalcTimeScore(struct task *tp)
{
	DisplayCalcEnemyScore(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.y;
	score_sc.pos.x = 320.0f;
	score_sc.pos.y = 274.0f;
	score_sc.pos.x = score_sc.pos.x - 320.0 + ScreenRaitoX * 320.0;
	score_sc.pos.y = score_sc.pos.y - 240.0 + ScreenRaitoY * 240.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055b870
void DisplayCalcRingScore(struct task *tp)
{
	if (GetPlayerNumber() == 7)
		DisplayCalcTimeScore(tp);
	else
		DisplayCalcTimeScore(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.z;
	score_sc.pos.x = 320.0f;
	score_sc.pos.y = 320.0f;
	score_sc.pos.x = score_sc.pos.x - 320.0 + ScreenRaitoX * 320.0;
	score_sc.pos.y = score_sc.pos.y - 240.0 + ScreenRaitoY * 240.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055b940
void FUN_0055b940(struct task *param_1)
{
	DisplayCalcRingScore(param_1);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)param_1->twp->timer.f;
	score_sc.pos.x = 320.0f;
	score_sc.pos.y = 384.0f;
	score_sc.pos.x = score_sc.pos.x - 320.0 + ScreenRaitoX * 320.0;
	score_sc.pos.y = score_sc.pos.y - 240.0 + ScreenRaitoY * 240.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055c250
void DisplayCalcLettersSB(struct task *tp)
{
	struct NJS_ARGB argb;
	float local_1ci;
	float local_28;
	float local_24;
	float local_20;
	argb.a = -0.5f;
	argb.b = 1.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = 0.0f;
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	dispScoreBack(320.0f, 224.0f, 15.0f, 3.0f);
	dispScoreBack(320.0f, 336.0f, 15.0f, 0.0f);
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	HR_NJS_SPRITE[0] = sprite_score_board[0];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	local_1ci = -1.0099999904632568;
	if (local_1ci >= -3.0 && local_1ci < 12048.0)
		local_1ci = local_1ci + 22048.0;
	late_DrawSprite2D(HR_NJS_SPRITE, 0, local_1ci, 0x21, 4);
	HR_NJS_SPRITE[0] = sprite_score_board[1];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	local_20 = -1.0099999904632568;
	if (local_20 >= -3.0 && local_20 < 12048.0)
		local_20 = local_20 + 22048.0;
	late_DrawSprite2D(HR_NJS_SPRITE, 1, local_20, 0x21, 4);
	HR_NJS_SPRITE[0] = sprite_score_board[2];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	local_24 = -1.0099999904632568;
	if (local_24 >= -3.0 && local_24 < 12048.0)
		local_24 = local_24 + 22048.0;
	late_DrawSprite2D(HR_NJS_SPRITE, 2, local_24, 0x21, 4);
	HR_NJS_SPRITE[0] = sprite_score_board[3];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	local_28 = -1.0099999904632568;
	if (local_28 >= -3.0 && local_28 < 12048.0)
		local_28 = local_28 + 22048.0;
	late_DrawSprite2D(HR_NJS_SPRITE, 3, local_28, 0x21, 4);
}

// FUNCTION: SADX 0x0055c5b0
static void DisplayCalcBoardScoreSB(struct task *tp)
{
	DisplayCalcLettersSB(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.x;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + -64.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055c640
void DisplayCalcTimeScoreSB(struct task *tp)
{
	DisplayCalcBoardScoreSB(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.y;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + -16.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055c6d0
void DisplayCalcRingScoreSB(struct task *tp)
{
	DisplayCalcTimeScoreSB(tp);
	score_sc.max = 1000000;
	score_sc.value = (unsigned int)tp->twp->scl.z;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + 32.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055c760
void FUN_0055c760(struct task *param_1)
{
	DisplayCalcRingScoreSB(param_1);
	score_sc.max = 1000000;
	{
		score_sc.value = (unsigned int)param_1->twp->timer.f;
	}
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0f;
	score_sc.pos.y = ScreenRaitoY * 240.0f + 96.0f;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055c7f0
int FUN_0055c7f0(int param_1, int param_2)
{
	int local_8;

	local_8 = 0;
	switch (param_1)
	{
	case 0:
	case 2:
		switch (param_2)
		{
		case 0:
			if (slScore >= 0x2710)
			{
				local_8 = 1;
			}
			break;
		case 1:
			local_8 = 1;
		}
	}
	return local_8;
}

// STUB: SADX 0x0055cd10
void DisplayCalcLettersSC(struct task *tp)
{
}

// FUNCTION: SADX 0x0055cee0
void DisplayCalcEnemyScoreSC(struct task *tp)
{
	DisplayCalcLettersSC(tp);
	score_sc.max = 0x1869f;
	score_sc.value = (unsigned int)tp->twp->scl.x;
	score_sc.pos.x = ScreenRaitoX * 320.0f + 32.0f;
	score_sc.pos.y = ScreenRaitoY * 240.0f + -48.0f;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055cf70
void FUN_0055cf70(struct task *param_1)
{
	struct taskwk *local_8;
	local_8 = param_1->twp;
	DisplayCalcEnemyScoreSC(param_1);
	score_sc.max = 0x64;
	score_sc.value = (unsigned int)local_8->scl.y;
	score_sc.pos.x = ScreenRaitoY * 240.0 + 144.0;
	score_sc.pos.y = ScreenRaitoY * 240.0 + 32.0;
	FUN_0055de60(&score_sc);
}

// FUNCTION: SADX 0x0055d510
void DisplayCalcLettersTC(struct task *tp)
{
	struct NJS_ARGB argb;
	argb.a = -0.5f;
	argb.b = 1.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = 0.0f;
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	dispScoreBack(320.0f, 224.0f, 15.0f, 3.0f);
	dispScoreBack(320.0f, 336.0f, 15.0f, 0.0f);
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	HR_NJS_SPRITE[0] = sprite_score_cart[0];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_1c = -1.0099999904632568;
		if (local_1c >= -3.0f && local_1c < 12048.0f)
			local_1c = local_1c + 22048.0f;
		late_DrawSprite2D(HR_NJS_SPRITE, 0, local_1c, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_cart[1];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_20 = -1.0099999904632568;
		if (local_20 >= -3.0f && local_20 < 12048.0f)
			local_20 = local_20 + 22048.0f;
		late_DrawSprite2D(HR_NJS_SPRITE, 1, local_20, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_cart[2];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_24 = -1.0099999904632568;
		if (local_24 >= -3.0f && local_24 < 12048.0f)
			local_24 = local_24 + 22048.0f;
		late_DrawSprite2D(HR_NJS_SPRITE, 2, local_24, 0x21, 4);
	}
	HR_NJS_SPRITE[0] = sprite_score_cart[3];
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x - 320.0 + ScreenRaitoX * 320.0;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y - 240.0 + ScreenRaitoY * 240.0;
	{
		float local_28 = -1.0099999904632568;
		if (local_28 >= -3.0f && local_28 < 12048.0f)
			local_28 = local_28 + 22048.0f;
		late_DrawSprite2D(HR_NJS_SPRITE, 3, local_28, 0x21, 4);
	}
}

// FUNCTION: SADX 0x0055db30
int FUN_0055db30(int param_1, int param_2)
{
	struct CartDispTime local_10;
	int local_ci;
	int local_8g;

	local_8g = 0;
	switch (param_1)
	{
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		switch (param_2)
		{
		case 0:
			local_10 = CartDataGetTotalTime();
			local_ci = local_10.sec100 + (local_10.min * 60 + local_10.sec) * 100;
			if (local_ci <= 60000)
			{
				local_8g = 1;
			}
			break;
		case 1:
			local_8g = 1;
		}
	}
	return local_8g;
}

// FUNCTION: SADX 0x0055dbd0
void InitTotalRingDisp(struct task *tp)
{
	struct taskwk *local_cg;
	unsigned long local_8g;

	local_cg = tp->twp;
	local_cg->ang.x = GetTotalRing();
	local_cg->ang.y = ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x900 ? 0 : ssNumRing;
	local_8g = local_cg->ang.x + local_cg->ang.y;
	if (local_8g > 9999999)
	{
		local_8g = 9999999;
		local_cg->ang.y = 9999999 - local_cg->ang.x;
	}
	SetTotalRing(local_8g);
}

// FUNCTION: SADX 0x0055dc70
void DisplayTotalRing(struct task *tp)
{
	float local_38g;
	unsigned int local_34l;
	float local_30j;
	unsigned char local_29j;
	struct NJS_SPRITE spr;

	local_29j = 1;
	local_34l = tp->twp->ang.x + tp->twp->ang.y;
	while (local_34l >= 0xa)
	{
		local_34l = local_34l / 0xa;
		local_29j++;
	}
	local_30j = local_29j + 6;
	dispScoreBack(320.0f, 228.0f, local_30j, 1.0f);
	___njSetTexture(&texlist_score_back);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	spr.p.x = 0.0f + ScreenRaitoX * 320.0f - local_30j * 16.0f / 2.0f - 16.0f;
	spr.p.y = ScreenRaitoY * 240.0f + -12.0f;
	spr.p.z = 0.0f;
	spr.sx = 1.0f;
	spr.sy = 1.0f;
	spr.ang = 0;
	spr.tlist = &texlist_score_back;
	spr.tanim = anim_score_back;
	local_38g = -1.5f;
	if (local_38g >= -3.0f && local_38g < 12048.0f)
	{
		local_38g += 22048.0f;
	}
	late_DrawSprite2D(&spr, 3, local_38g, 0x21, 4);
	score_sc.value = tp->twp->ang.x;
	score_sc.pos.x = 0.0f + ScreenRaitoX * 320.0f + local_30j * 16.0f / 2.0f - 16.0f;
	score_sc.pos.y = ScreenRaitoY * 240.0f + -12.0f;
	score_sc.max = 9999999;
	score_sc.attr = 0x40;
	FUN_0055de60(&score_sc);
	score_sc.max = 1000000;
	score_sc.attr = 0x80;
}

// FUNCTION: SADX 0x0055de60
void FUN_0055de60(struct _SC_NUMBERS *param_1)
{
	float local_4cg;
	int local_48;
	unsigned int local_44;
	float local_40;
	float local_3cl;
	float local_38i;
	float local_34m;
	unsigned int local_30g;
	unsigned long local_2c;
	unsigned long local_28g;
	float local_24g;
	int local_20r;
	float local_1cm;
	unsigned long local_18;
	int local_14;
	int local_10;
	float local_ci;
	float *local_8g;

	local_14 = param_1->type;
	local_10 = param_1->attr;
	local_8g = &sprite_score.p.x;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	local_18 = param_1->value;
	if ((local_14 & 8) != 0)
	{
		local_28g = param_1->max;
		if (local_18 > local_28g)
		{
			local_18 = local_28g;
		}
	}
	local_20r = 1;
	if ((local_14 & 8) != 0)
	{
		local_2c = param_1->max;
	}
	else
	{
		local_2c = param_1->value;
	}
	while ((int)local_2c >= 0xa)
	{
		local_2c = (int)local_2c / 0xa;
		local_20r++;
	}
	if (ScreenRaitoX > 1.0f)
	{
		local_14 |= 1;
	}
	if ((local_14 & 1) != 0)
	{
		local_8g[4] = param_1->scl;
		local_8g[3] = local_8g[4];
	}
	else
	{
		local_8g[4] = 1.0f;
		local_8g[3] = 1.0f;
	}
	if (local_8g[3] > 1.0f)
	{
		FUN_007d21b0(1);
	}
	else
	{
		FUN_007d21b0(0);
	}
	if ((local_10 & 7) == 0)
	{
		local_ci = -1.5f;
	}
	else
	{
		local_ci = ((local_10 & 7) - 1) * -0.29999998f + -0.001f;
	}
	if ((local_10 & 0x10) != 0)
	{
		local_1cm = 0.0f;
	}
	else if ((local_10 & 0x20) != 0)
	{
		local_1cm = local_8g[4] * -16.0f;
	}
	else
	{
		local_1cm = local_8g[4] * -8.0f;
	}
	if ((local_10 & 0x80) != 0)
	{
		local_24g = local_8g[3] * 16.0f * (float)(local_20r - 1);
	}
	else if ((local_10 & 0x40) != 0)
	{
		local_24g = local_8g[3] * 16.0f;
	}
	else
	{
		local_24g = local_8g[3] * 16.0f * (float)(local_20r - 1) * 0.5f;
	}
	local_30g = param_1->color;
	local_38i = (int)(local_30g & 0xff) / 255.0f;
	local_30g = local_30g >> 8;
	local_3cl = (int)(local_30g & 0xff) / 255.0f;
	local_30g = local_30g >> 8;
	local_40 = (int)(local_30g & 0xff) / 255.0f;
	local_30g = local_30g >> 8;
	local_34m = (int)(local_30g & 0xff) / 255.0f;
	SetMaterial(local_34m, local_40, local_3cl, local_38i);
	local_48 = 1;
	*local_8g = param_1->pos.x + local_24g;
	for (local_8g[1] = param_1->pos.y + local_1cm; local_20r > 0; local_20r--)
	{
		if ((local_14 & 0x20) != 0)
		{
			local_44 = 0xa;
		}
		else
		{
			local_44 = local_18 % 0xa;
			local_18 = local_18 / 0xa;
		}
		if (local_48 == 1)
		{
			local_4cg = local_ci;
			if (local_4cg >= -3.0f && local_4cg < 12048.0f)
			{
				local_4cg += 22048.0f;
			}
			late_DrawSprite2D((struct NJS_SPRITE *)local_8g, local_44, local_4cg, 0x22, 4);
		}
		if ((local_14 & 0x40) != 0 || local_18 != 0)
		{
			local_48 = 1;
		}
		else
		{
			local_48 = 0;
		}
		*local_8g -= local_8g[3] * 16.0f;
	}
	ResetMaterial();
	FUN_007d21b0(1);
}

// FUNCTION: SADX 0x0055e200
void InitBossTrialScore()
{
	int local_8;
	for (local_8 = 0; local_8 < 5; local_8++)
	{
		BossTrialScore[local_8].min = 0;
		BossTrialScore[local_8].sec = 0;
		BossTrialScore[local_8].frm = 0;
	}
}
