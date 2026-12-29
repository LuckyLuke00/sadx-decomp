#include "decls.h"
static void FDisp(struct task *tp);

#pragma optimize("", off)

// GLOBAL: SADX 0x05b33048
static struct task *gpTask;

#pragma optimize("", off)
// STUB: SADX 0x00474760
static void FDisp(struct task *tp)
{
}
#pragma optimize("", on)
#pragma optimize("", on)

// FUNCTION: SADX 0x00474820
void FExec(struct task *tp)
{
	AlMsgTelopExec((struct SAlMsgTelop *)tp->awp->work.ptr[0]);
	FDisp(tp);
}

// STUB: SADX 0x00474840
struct task *MessageBarCreate(struct task *parent_tp)
{
	return (struct task *)0;
}

// FUNCTION: SADX 0x00474930
void MessageBarClear()
{
	AlMsgTelopClear((struct SAlMsgTelop *)gpTask->awp->work.ptr[0]);
}

// STUB: SADX 0x00474950
void MessageBarAdd(signed char MsgId)
{
}
