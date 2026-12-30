#include "decls.h"
extern struct NJS_SPRITE sprite_score_cart[4];
void dispScoreBack(float pX, float pY, float sX, float sY);
struct SCORE_TIME {
	unsigned long min;
	unsigned long sec;
	unsigned long point;
	float h;
	float v;
};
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
extern struct _SC_NUMBERS score_sc;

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

// STUB: SADX 0x005551a0
void DisplaySNumbers(struct NJS_SPRITE *spp, long number, unsigned char fig)
{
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

// STUB: SADX 0x00555540
void AdvanceTime()
{
}

// FUNCTION: SADX 0x005556f0
unsigned long GetGlobalTime()
{
	return ulGlobalTimer;
}

// STUB: SADX 0x00555700
void DisplayTimer()
{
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

// STUB: SADX 0x005561c0
void late_DisplayTotalScore(struct task *tp)
{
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

// STUB: SADX 0x00559b60
long checkClearMiniGame(long chara, long stage, long level)
{
	return (int)0;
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

// STUB: SADX 0x0055b000
int FUN_0055b000(int param_1, char param_2)
{
	return (int)0;
}

// STUB: SADX 0x0055b0b0
void DisplayCalcLetters(struct task *tp)
{
}

// FUNCTION: SADX 0x0055b450
void DisplayCalcTime(struct task *tp)
{
	DisplayCalcLetters(tp);
	DrawSNumbersTime(ScreenRaitoX * 320.0 + -32.0, ScreenRaitoY * 240.0 + -144.0);
}

// STUB: SADX 0x0055b4b0
void DrawSNumbersTime(float h, float v)
{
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

// STUB: SADX 0x0055c7f0
int FUN_0055c7f0(int param_1, int param_2)
{
	return (int)0;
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

// STUB: SADX 0x0055db30
int FUN_0055db30(int param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x0055dbd0
void InitTotalRingDisp(struct task *tp)
{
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
