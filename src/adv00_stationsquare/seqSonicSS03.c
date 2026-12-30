#include "decls.h"
extern struct SEQUENCE *pCurSequence;
extern unsigned char seqVars[512];
void initSetPositionS_WhenHeGetShoes(struct task *tp);

// FUNCTION: SADX 0x00680e80
void SetPositionS_WhenHeGetShoes(struct task *tp)
{
	SetPositionP(0, 504.0, -93.0, 803.0);
	FreeTask(tp);
}

// FUNCTION: SADX 0x00680eb0
void initSetPositionS_WhenHeGetShoes(struct task *tp)
{
	tp->exec = SetPositionS_WhenHeGetShoes;
}

// FUNCTION: SADX 0x00680ec0
void initSonicSS03()
{
	if (pCurSequence->seqno == 0)
	{
		SeqSetTime(1);
	}
	else if (pCurSequence->seqno >= 3)
	{
		SeqSetTime(2);
	}
	if (seqVars[131] == 1 && seqVars[132] == 0 && seqVars[141] == 1)
	{
		CreateElementalTask(0, 2, initSetPositionS_WhenHeGetShoes);
	}
}
