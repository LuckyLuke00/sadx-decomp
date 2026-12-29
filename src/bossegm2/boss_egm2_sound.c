#include "decls.h"
extern unsigned char tentou_count;
extern const int egm2_adx[5];
extern int DAT_060b9a18;
extern signed char weak_se_timer;

// FUNCTION: SADX 0x006c5830
void Egm2SoundInit()
{
	DAT_060b9a18 = 0;
	weak_se_timer = 0;
}

// FUNCTION: SADX 0x006c5840
void Egm2WeakSESet()
{
	weak_se_timer = 0x3c;
}

// FUNCTION: SADX 0x006c5850
void Egm2WeakSeExe()
{
	if (DAT_060b9a18 != 0)
	{
		weak_se_timer--;
		if (weak_se_timer > 0)
			return;
		dsStop_num(0x1de);
		DAT_060b9a18 = 0;
	}
	else
	{
		if (weak_se_timer <= 0)
			return;
		dsPlay_iloop(0x1de, 0, 3, 0);
		DAT_060b9a18 = 1;
	}
}

// FUNCTION: SADX 0x006c58b0
void Egm2MessageSet(unsigned char no)
{
	if (no < 5)
		Serif_Play(egm2_adx[no]);
}

// STUB: SADX 0x006c58d0
void Egm2Tikal_1_Set(int cflg)
{
}

// STUB: SADX 0x006c5990
void Egm2Tikal_2_Set(int cflg)
{
}

// FUNCTION: SADX 0x006c5a10
void Egm2TikalEnd()
{
	TikalBossKill();
}

// FUNCTION: SADX 0x006c5a20
void Egm2TentouCounterSet()
{
	tentou_count++;
}
