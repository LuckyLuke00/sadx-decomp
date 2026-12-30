#include "decls.h"
void SeqSetFlag(long no);
extern unsigned char seqVars[512];

// FUNCTION: SADX 0x006aa660
void SetPositionK_WhenHeGetCraw(struct task *tp)
{
	SetPositionP(0, 1350.0, 0.0, -256.0);
	FreeTask(tp);
}

// FUNCTION: SADX 0x006aa690
void initSetPositionK_WhenHeGetCraw(struct task *tp)
{
	tp->exec = SetPositionK_WhenHeGetCraw;
}

// FUNCTION: SADX 0x006aa6a0
void initKnucklesMR02()
{
	SeqSetFlag(0x111);
	SeqSetTime(0);
	if (seqVars[298] == 1 && seqVars[299] == 0)
	{
		CreateElementalTask(0, 2, initSetPositionK_WhenHeGetCraw);
	}
}
