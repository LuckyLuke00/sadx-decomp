#include "decls.h"
extern unsigned short Big_Fish_Flag;
extern long Big_Fishing_Timer;

// STUB: SADX 0x009058b0
void FUN_009058b0(struct task *param_1)
{
}

// FUNCTION: SADX 0x00906150
void FUN_00906150(void)
{
	Big_Fishing_Timer += 1;
	if (Big_Fish_Flag & 0x20)
	{
		Big_Fishing_Timer += 1;
	}
}

// STUB: SADX 0x00906170
void motionSakana(struct task *tp)
{
}

// STUB: SADX 0x00906200
void FUN_00906200(struct task *param_1)
{
}

// STUB: SADX 0x00906290
void FUN_00906290(struct task *param_1)
{
}

// FUNCTION: SADX 0x00906cc0
void sakana00(struct task *tp)
{
	SakanaGenerater(tp);
}
