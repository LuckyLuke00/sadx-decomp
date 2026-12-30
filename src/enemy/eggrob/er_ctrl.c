#include "decls.h"
long ERobKill();
long ERobKill(void);
struct task *Eggrob_GenerateEggrob(struct erctrlstr *);
extern short ssStageNumber;
extern short ssActNumber;
extern struct task *er_tp;

// FUNCTION: SADX 0x005d1980
void ERobCtrlInitTP()
{
	er_tp = 0;
}

// FUNCTION: SADX 0x005d1990
void ERobCtrlInit()
{
	er_tp = 0;
	if ((((int)(ssStageNumber << 8) | (int)ssActNumber) == 0xa00) ||
		(((((int)(ssStageNumber << 8) | (int)ssActNumber) & 0xff00) != 0x1700) && EV_CheckCansel() == 0))
	{
		texLoadTexturePvmFile("EGGROB", &texlist_eggrob);
	}
}

// FUNCTION: SADX 0x005d1a00
long ERobStart(struct erctrlstr *cmd)
{
	ERobKill();
	if (er_tp != 0) {
		return 0;
	}
	er_tp = Eggrob_GenerateEggrob(cmd);
	if (er_tp == 0) {
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x005d1a40
long ERobKill(void)
{
	if (er_tp == 0)
	{
		return 0;
	}
	else
	{
		FreeTask(er_tp);
	}
	er_tp = 0;
	return 1;
}

// FUNCTION: SADX 0x005d1a80
long ERobByenara()
{
	if (er_tp == 0)
	{
		return 0;
	}
	if (er_tp->twp == 0)
	{
		ERobKill();
		return 0;
	}
	er_tp->twp->btimer = er_tp->twp->btimer | 1;
	return 1;
}

// FUNCTION: SADX 0x005d1ad0
long ERobGetPosition(struct NJS_POINT3 *posp)
{
	if ((er_tp == 0) || (posp == 0)) {
		return 0;
	}
	if (er_tp->twp == 0) {
		ERobKill();
		return 0;
	}
	*posp = er_tp->twp->pos;
	return 1;
}
