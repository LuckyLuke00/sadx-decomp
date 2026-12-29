#include "decls.h"
extern struct CHAO_MENU_MANAGER_WORK *pChaoMenuManager;
extern enum EMenuStatus MenuStatus;

// FUNCTION: SADX 0x00712650
void ChaoSelectMenuManagerDestructor(struct task *tp)
{
	if (pChaoMenuManager)
	{
		Free((void *)pChaoMenuManager);
		pChaoMenuManager = 0;
	}
}

// FUNCTION: SADX 0x00712670
void FUN_00712670(enum EMenuStatus param_1)
{
	MenuStatus = param_1;
}

// FUNCTION: SADX 0x00712680
enum EMenuStatus AL_GetChaoSelectMenuStatus()
{
	return MenuStatus;
}

// FUNCTION: SADX 0x00712690
long AL_ChaoMenuIsEnd()
{
	if (pChaoMenuManager != 0)
	{
		return pChaoMenuManager->IsEnd;
	}
	return 0;
}

// FUNCTION: SADX 0x007126a0
void FUN_007126a0()
{
	if (pChaoMenuManager != 0)
	{
		pChaoMenuManager->IsEnd = 1;
	}
}

// FUNCTION: SADX 0x007126c0
void AL_ChaoMenuSetBusy()
{
	if (pChaoMenuManager != 0)
	{
		pChaoMenuManager->IsBusy = 1;
	}
}

// FUNCTION: SADX 0x007126e0
void FUN_007126e0()
{
	if (pChaoMenuManager != 0)
	{
		pChaoMenuManager->IsBusy = 0;
	}
}

// FUNCTION: SADX 0x00712700
int FUN_00712700()
{
	if (pChaoMenuManager != 0)
	{
		return pChaoMenuManager->IsBusy;
	}
	return 0;
}

// FUNCTION: SADX 0x00712710
long AL_ChaoSelectMenuIsFocusedModoru()
{
	if ((pChaoMenuManager->cursor.y >= 2) && (pChaoMenuManager->cursor.x < 4))
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x00712730
long AL_ChaoSelectMenuIsFocusedKettei()
{
	if ((pChaoMenuManager->cursor.y >= 2) && (pChaoMenuManager->cursor.x >= 4))
	{
		return 1;
	}
	return 0;
}
