#include "decls.h"
void FUN_007d21b0(...);
extern long AL_GBAManagerIsExist(int PortNum, int ItemNum);
extern long AL_GBAManagerIsSelected(int PortNum, int ItemNum);
void AL_ClearSaveInfo(struct chao_save_info *pInfo);
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
void FUN_00441c20(int param_1, int param_2);
struct chao_save_info;
void FUN_004419d0(void *param_1);
extern struct GBA_MANAGER_WORK *pGBAManager;

// FUNCTION: SADX 0x004419b0
void AL_GBAManagerKill()
{
	if (pGBAManager)
	{
		struct task *var1 = pGBAManager->tp;
		if (var1)
		{
			DestroyTask(var1);
		}
	}
}

#pragma optimize("", off)
// STUB: SADX 0x004419d0
void FUN_004419d0(void *param_1)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00441a00
void AL_ClearSaveInfo(struct chao_save_info *pInfo)
{
	memset(pInfo, 0, 0x800);
	FUN_004419d0(pInfo);
}

// STUB: SADX 0x00441a20
void AL_GBAManagerClearPortData(int PortNum)
{
}

// STUB: SADX 0x00441a80
void FUN_00441a80(void)
{
}

// FUNCTION: SADX 0x00441be0
long AL_GBAManagerIsExist(int PortNum, int ItemNum)
{
	if (pGBAManager != NULL)
	{
		return pGBAManager->PortInfo[PortNum].ExistFlag[ItemNum];
	}
	return 0;
}

// FUNCTION: SADX 0x00441c00
long AL_GBAManagerIsSelected(int PortNum, int ItemNum)
{
	if (pGBAManager != NULL)
	{
		return pGBAManager->PortInfo[PortNum].ToridasuFlag[ItemNum];
	}
	return 0;
}

// FUNCTION: SADX 0x00441c20
void FUN_00441c20(int param_1, int param_2)
{
	struct GBA_MANAGER_WORK *var1;

	var1 = pGBAManager;
	if (var1 != 0)
	{
		if (AL_GBAManagerIsExist(param_1, param_2) != 0)
		{
			if (AL_GBAManagerIsSelected(param_1, param_2) != 0)
			{
				var1->PortInfo[param_1].ToridasuFlag[param_2] = 0;
			}
			else
			{
				var1->PortInfo[param_1].ToridasuFlag[param_2] = 1;
			}
		}
	}
}

// FUNCTION: SADX 0x00441f60
struct CHAO_PARAM_GC *AL_GBAManagerGetPortParam(long PortNum)
{
	if (pGBAManager == NULL)
	{
		return NULL;
	}
	return &pGBAManager->PortInfo[PortNum].data.param;
}

// FUNCTION: SADX 0x00441f80
void AL_GBAManagerDestructor(struct task *tp)
{
	___OutputDebugString("\nGBAManagerDestruct\n\n");
	if (pGBAManager)
	{
		Free(pGBAManager);
		pGBAManager = 0;
	}
	FUN_007d21b0(tp);
}

// FUNCTION: SADX 0x00441ff0
void AL_GBAManagerSleep()
{
	if (pGBAManager)
	{
		pGBAManager->mode = MD_GBAMAN_SLEEP;
	}
}

// FUNCTION: SADX 0x00442000
long AL_GBAManagerIsBusy()
{
	if (pGBAManager != 0)
	{
		return pGBAManager->IsBusy;
	}
	return 1;
}

// FUNCTION: SADX 0x00442020
enum GBAPortKind AL_GBAManagerGetPortKind(int PortNum)
{
	if (pGBAManager != 0)
		return (enum GBAPortKind)pGBAManager->PortInfo[PortNum].kind;
	return (enum GBAPortKind)0;
}

// STUB: SADX 0x00442040
void AL_GBAManagerSetOdekakeChaoParam(struct CHAO_PARAM_GC *pParam)
{
}

// FUNCTION: SADX 0x00442060
void AL_GBAManagerClearChaoParam()
{
	struct GBA_MANAGER_WORK *var1 = pGBAManager;
	if (var1 != NULL)
	{
		var1->IsOdekake = 0;
		var1->pChaoParam = NULL;
	}
}

// FUNCTION: SADX 0x00442080
long AL_GBAManagerIsOdekake()
{
	if (pGBAManager)
	{
		return pGBAManager->IsOdekake;
	}
	return 0;
}

// FUNCTION: SADX 0x00442090
struct CHAO_PARAM_GC *AL_GBAManagerGetChaoParam()
{
	if (pGBAManager)
	{
		return pGBAManager->pChaoParam;
	}
	return NULL;
}

// FUNCTION: SADX 0x004420a0
int FUN_004420a0()
{
	return -1;
}

// FUNCTION: SADX 0x004420b0
char FUN_004420b0()
{
	return '\xf0';
}

// FUNCTION: SADX 0x004420c0
void AL_GBAManagerCreate()
{
	struct task *var1;

	if (pGBAManager == 0)
	{
		pGBAManager = (struct GBA_MANAGER_WORK *)CAlloc(1, sizeof(struct GBA_MANAGER_WORK));
		if (pGBAManager != 0)
		{
			var1 = CreateElementalTask(2, 8, AL_GBAManagerExecutor);
			pGBAManager->tp = var1;
			var1->dest = AL_GBAManagerDestructor;
			FUN_007d21b0();
		}
		___OutputDebugString("\nGBAManagerCreate\n\n");
	}
}

// FUNCTION: SADX 0x00442120
long AL_ToridasuCountSelectedChao()
{
	long var1;
	int var2;

	var1 = 0;
	for (var2 = 1; var2 < 4; var2++)
	{
		var1 += (long)AL_GBAManagerIsSelected(var2, 1) != 0;
		var1 += (long)AL_GBAManagerIsSelected(var2, 0) != 0;
	}
	return var1;
}
