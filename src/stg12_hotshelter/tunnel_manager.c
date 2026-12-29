#include "decls.h"
static void Init(struct task *tp);
static void Exec(struct task *tp);
extern short ssStageNumber;
extern short ssActNumber;
extern long tunnel_flag;
extern long clear_flag;

// STUB: SADX 0x008a2ee0
static void Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x008a3100
static void Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->mode = 0;
	var1->wtimer = (ssStageNumber << 8) | ssActNumber;
	tp->exec = Exec;
	tp->dest = Exec;
}

// FUNCTION: SADX 0x008a3130
void InitTunnelManager()
{
	tunnel_flag = 0;
	SetSwitchOnOff(0x10, 0);
	clear_flag = 0;
	CreateElementalTask(2, 3, Init);
}
