#include "decls.h"
extern int DAT_009c2d58[];

class TGameGearPauseTask
{
	static unsigned long Pause;

public:
	static void FUN_00908fb0();
};

// GLOBAL: SADX 0x060ee558
unsigned long TGameGearPauseTask::Pause;

// FUNCTION: SADX 0x00908fb0
void TGameGearPauseTask::FUN_00908fb0()
{
	Pause ^= 1;
}

// FUNCTION: SADX 0x009090a0
int __stdcall FUN_009090a0(int param_1)
{
	return DAT_009c2d58[param_1];
}
