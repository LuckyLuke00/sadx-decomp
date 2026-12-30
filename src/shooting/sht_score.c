#include "decls.h"
void SetTornadeLifeGauge(int xpos, int ypos, int max);
extern float TornadeHP;
extern float DAT_060ce448;
extern float fHitRate;
void ScoreInit();
void ScoreDisp(struct task *tp);
extern struct NJS_SPRITE score_spr;
extern float ScreenRaitoX;
extern float ScreenRaitoY;
extern long slScore;
extern float HitNum;
extern long ShtScore;
extern int ScoreRate;
extern int ScoreTime;

// GLOBAL: SADX 0x03710ecc
static struct _SC_NUMBERS score_sc;

// FUNCTION: SADX 0x007eae60
void ScoreInit()
{
	TornadeHP = 5.0f;
	ShtScore = 0;
	SetTornadeLifeGauge(0x120, 0x1a4, 5);
	int var1 = (ssStageNumber << 8) | (int)ssActNumber;
	ScoreTime = 0;
	ScoreRate = 1;
	if ((var1 & 0xff00) == 0x2400)
	{
		DAT_060ce448 = 91.0f;
	}
	else
	{
		DAT_060ce448 = 176.0f;
	}
	slScore = 0;
	HitNum = 0.0f;
	fHitRate = 0.0f;
	score_sc.pos.x = ScreenRaitoX * 139.0f;
	score_sc.pos.y = ScreenRaitoY * 48.0f;
	score_sc.scl = ScreenRaitoX;
}

// FUNCTION: SADX 0x007eaf20
void ScoreDisp(struct task *tp)
{
	struct NJS_SPRITE spr;

	score_u_display = 0xff;
	___njColorBlendingMode(0, 0xa);
	___njColorBlendingMode(1, 6);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	spr = score_spr;
	CalcScreenRaito_SPR2D_CR(&spr);
	HR_NJS_SPRITE[0].sx = ScreenRaitoX;
	HR_NJS_SPRITE[0].sy = ScreenRaitoY;
	late_DrawSprite2D(HR_NJS_SPRITE, 0, 22047.0f, 0x22, 4);
	FUN_0055de60(&score_sc);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
}

// FUNCTION: SADX 0x007eaff0
void ShtScoreAdd(int Score, struct taskwk *twp)
{
	struct task *var1 = twp->cwp->hit_cwp->mytask;
	if (var1->exec == Tama1)
	{
		ShtScore += Score * ScoreRate;
		ScoreRate++;
		if (ScoreRate > 10)
		{
			ScoreRate = 10;
		}
		ScoreTime = 0x3c;
	}
	if (ShtScore >= 99999)
	{
		ShtScore = 99999;
	}
	slScore = ShtScore;
}

// FUNCTION: SADX 0x007eb060
void HitNumAdd(void)
{
	HitNum += 1.0;
}

// FUNCTION: SADX 0x007eb080
void ShtBossScoreAdd(int time)
{
	if (time < 0x708)
	{
		ShtScore += 0x7d0;
		slScore = ShtScore;
		return;
	}
	if (time < 0xe10)
	{
		ShtScore += 0x3e8;
		slScore = ShtScore;
		return;
	}
	if (time < 0x1518)
	{
		ShtScore += 0x1f4;
		slScore = ShtScore;
	}
}

// FUNCTION: SADX 0x007eb0e0
void ShtScoreTask(struct task *tp)
{
	switch (tp->twp->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = ScoreDisp;
		ScoreInit();
		tp->twp->mode = 1;
		break;
	case 1:
		ScoreTime--;
		if (ScoreTime <= 0)
		{
			ScoreTime = 0;
			ScoreRate = 1;
		}
		score_sc.value = ShtScore;
		tornade_life_f = TornadeHP;
		ScoreDisp(tp);
		fHitRate = HitNum / DAT_060ce448 * 100.0;
		break;
	case 2:
		ScoreDisp(tp);
		njPrintC(0x10000f, "GAME OVER");
		break;
	}
}
