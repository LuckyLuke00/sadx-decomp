#include "decls.h"
extern long Language;
extern long OdekakeInitPosFlag;
int FUN_0043ef70();
void FUN_007d21b0(...);
extern struct NJS_TEXLIST texlist_al_odekake_menu;
extern struct taskwk *playertwp[8];
extern long gLoadingAnotherGarden;

// FUNCTION: SADX 0x0047a770
void _al_odekake_epilog()
{
	___OutputDebugString("ChaoStgOdekake Epilog\n");
	FUN_007d21b0();
	AlgKinderAdExit();
	PauseEnable();
}

// FUNCTION: SADX 0x0047a790
void AL_OdekakeStageExecutor(struct task *tp)
{
	struct taskwk *var1;

	var1 = playertwp[0];
	var1->pos.x = 0.0f;
	var1->pos.y = 100.0f;
	var1->pos.z = 0.0f;
	PauseDisable();
	if (gLoadingAnotherGarden != 0)
	{
		___OutputDebugString("another: loading done.\n");
		if (AL_CheckSaveDataCrc2(AL_GetAnotherGardenInfo()) != 0)
		{
			___OutputDebugString("another: crc ok.\n");
			AL_SetAnotherGardenLoaded();
			gLoadingAnotherGarden = 0;
		}
	}
}

// FUNCTION: SADX 0x0047a7f0
void AL_OdekakeStageDestructor(struct task *tp)
{
	FUN_004b6520((int)&texlist_al_odekake_menu);
	BGM_Stop();
	Serif_Stop();
	AlMsgSelectExit();
	AlMsgWarnExit();
	AlMsgFontExit();
	AL_ReleaseMessageTable();
	AL_ReleaseTex(1);
}

// FUNCTION: SADX 0x0047a830
void CameraFunc(struct _OBJ_CAMERAPARAM *pParam)
{
	if (*(int *)((char *)pParam + 0x20) == 0)
	{
		*(float *)((char *)camcont_wp + 0xc) = 0.0f;
		*(float *)((char *)camcont_wp + 0x10) = 0.0f;
		*(float *)((char *)camcont_wp + 0x14) = 0.0f;
		*(float *)((char *)camcont_wp + 0x18) = 0.0f;
		*(float *)((char *)camcont_wp + 0x1c) = 0.0f;
		*(float *)((char *)camcont_wp + 0x20) = -1.0f;
		*(int *)((char *)camcont_wp + 0x24) = 0;
		*(int *)((char *)camcont_wp + 0x28) = 0;
		SetViewAngle(0x31c7);
	}
}

// FUNCTION: SADX 0x0047a8a0
void FUN_0047a8a0()
{
	CameraSetCollisionCameraFunc(CameraFunc, 1, 2);
}

// FUNCTION: SADX 0x0047a8c0
void AL_OdekakeStage(struct task *tp)
{
	BGM_Stop();
	AL_LoadTex("AL_TEX_COMMON", &texlist_al_tex_common, 1);
	AL_LoadTex("AL_OBJECT", &texlist_al_object, 1);
	if (Language != 0)
	{
		AL_LoadTex("AL_TEX_ODEKAKE_MENU_EN", &texlist_al_odekake_menu, 1);
	}
	else
	{
		AL_LoadTex("AL_TEX_ODEKAKE_MENU_JP", &texlist_al_odekake_menu, 1);
	}
	FUN_004b6460(&texlist_al_odekake_menu, "odekake_menu");
	ADXTaskInit();
	BGM_Play(0x72);
	ALW_Create();
	tp->exec = AL_OdekakeStageExecutor;
	tp->disp = (void (__cdecl *)(struct task *))FUN_007d21b0;
	tp->dest = AL_OdekakeStageDestructor;
	tp->twp->btimer = 0x10;
	AL_PlayerDisable();
	AL_LoadMessageTable("ChaoDX_Message_Odekake");
	AlMsgFontInit();
	AlMsgFontColorSet(0, -1);
	AlMsgWarnInit();
	AlMsgSelectInit();
	ALCAM_CreateCameraManager();
	ALCAM_ClearCameraWork();
	FUN_0047a8a0();
	CreateOdekakeMenuMaster();
	OdekakeInitPosFlag = 1;
	gLoadingAnotherGarden = FUN_0043ef70();
	AL_SetChaoMenuTexInfo(&texlist_al_odekake_menu, 6, 5, -1);
}

// FUNCTION: SADX 0x0047a9c0
void _al_odekake_prolog()
{
	___OutputDebugString("ChaoStgOdekake Prolog\n");
	CreateElementalTask(2, 3, AL_OdekakeStage);
	AlgKinderAdInit();
	FUN_007d21b0();
}
