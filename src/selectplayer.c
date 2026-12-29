#include "decls.h"
extern short PlayableCharacterNumber;

// GLOBAL: SADX 0x05cda180
static short mode;

// FUNCTION: SADX 0x0059bfd0
short SelectPlayer()
{
	GetSwitchData();
	LoopTask();
	if (FUN_004c39c0(0) != 0)
	{
		GenocideTask();
		return -2;
	}
	return mode;
}

// FUNCTION: SADX 0x0059c000
void SelectPlayerInit()
{
	InitMemory();
	InitTask();
	CreateElementalTask(2, 1, SelectPlayerManager);
	PadReadOff();
	mode = 0;
	PlayableCharacterNumber = 6;
}

// STUB: SADX 0x0059c4e0
void DisplaySelectedCharacter(struct task *tp)
{
}
