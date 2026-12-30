#include "decls.h"
void AlMsgFontInit(void);
extern struct AL_ENT_MENU_WORK *pEntranceMenuWork;

// FUNCTION: SADX 0x004728c0
void AL_EntranceMenuManagerDestructor(struct task *tp)
{
	FreeTaskC(tp);
	AlMsgFontExit();
	FUN_0044c4b0((void *)pEntranceMenuWork->pMsgList);
	Free(pEntranceMenuWork);
	pEntranceMenuWork = 0;
}

// FUNCTION: SADX 0x00472900
void AL_EntranceMenuCreate()
{
	struct task *var1;

	if (pEntranceMenuWork == 0)
	{
		var1 = CreateElementalTask(2, 5, AL_EntranceMenuManagerExecutor);
		pEntranceMenuWork = (struct AL_ENT_MENU_WORK *)CAlloc(1, 0x118);
		pEntranceMenuWork->pManager = var1;
		var1->disp = (void (__cdecl *)(struct task *))FUN_007d21b0;
		var1->dest = AL_EntranceMenuManagerDestructor;
		pEntranceMenuWork->GardenCursor = ENT_MENU_GARDEN_SS;
		pEntranceMenuWork->pMsgList = AlMsgStrLoad("ChaoDX_Message_Race");
		AlMsgFontInit();
		AlMsgFontColorSet(0, 0xffffffff);
	}
}
