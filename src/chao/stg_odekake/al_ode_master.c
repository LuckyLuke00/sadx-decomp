#include "decls.h"
extern struct ODE_MENU_MASTER_WORK *pMaster;
void FUN_0047a9f0();
void AL_GBAManagerSleep();
void Free(void *mp);

// STUB: SADX 0x0047aa10
void AL_OdekakeMenuMaster(struct task *tp)
{
}

// FUNCTION: SADX 0x0047aab0
void AL_OdekakeMenuMasterDestructor(struct task *tp)
{
	if (pMaster != 0)
	{
		FUN_0047a9f0();
		Free((void *)pMaster);
		pMaster = 0;
	}
	AL_GBAManagerSleep();
}

// FUNCTION: SADX 0x0047aae0
void AL_OdeMenuSetNextStage(enum OdeMenuStage stage)
{
	if (pMaster != 0)
	{
		pMaster->NextStage = (int)stage;
	}
}

// FUNCTION: SADX 0x0047ab00
void AL_OdeMenuChangeStage()
{
	if (pMaster != 0)
	{
		FUN_0047a9f0();
		pMaster->PreStage = pMaster->CurrStage;
		pMaster->CurrStage = pMaster->NextStage;
		pMaster->mode = 0;
		pMaster->timer = 0;
		pMaster->subtimer = 0;
		pMaster->state = ODE_MENU_STATE_OK;
		pMaster->cursorX = 0;
		pMaster->cursorY = 2;
		pMaster->EndFlag = 0;
		pMaster->mfStageExit = 0;
		pMaster->mpStageWork = 0;
	}
}

// FUNCTION: SADX 0x0047ab80
long AL_OdeMenuGetMode()
{
	if (pMaster)
	{
		return pMaster->mode;
	}
	return -1;
}

// FUNCTION: SADX 0x0047aba0
void AL_OdeMenuSetMode(long mode)
{
	if (pMaster != 0)
	{
		pMaster->mode = (int)mode;
		pMaster->timer = 0;
		pMaster->subtimer = 0;
	}
}

// FUNCTION: SADX 0x0047abd0
long AL_OdeMenuIsEnd()
{
	if (pMaster != 0)
	{
		return pMaster->EndFlag;
	}
	return 0;
}

// FUNCTION: SADX 0x0047abe0
void AL_OdeMenuSetEnd()
{
	if (pMaster)
	{
		pMaster->EndFlag = 1;
	}
}

// FUNCTION: SADX 0x0047ac00
enum OdeMenuState AL_OdeMenuGetState()
{
	if (pMaster != 0)
	{
		return pMaster->state;
	}
	return ODE_MENU_STATE_FAIL;
}

// FUNCTION: SADX 0x0047ac20
void AL_OdeMenuSetStateBusy()
{
	if (pMaster != 0)
	{
		pMaster->state = ODE_MENU_STATE_BUSY;
	}
}

// FUNCTION: SADX 0x0047ac40
void CreateOdekakeMenuMaster()
{
	struct task *var1;

	if (pMaster == 0)
	{
		pMaster = (struct ODE_MENU_MASTER_WORK *)CAlloc(1, 0x38);
		if (pMaster != 0)
		{
			var1 = CreateElementalTask(2, 2, AL_OdekakeMenuMaster);
			pMaster->tp = var1;
			pMaster->cursorY = 2;
			var1->disp = (void (__cdecl *)(struct task *))FUN_007d21b0;
			var1->dest = AL_OdekakeMenuMasterDestructor;
			CreateOdeBG();
			FUN_00441fb0();
		}
	}
}
