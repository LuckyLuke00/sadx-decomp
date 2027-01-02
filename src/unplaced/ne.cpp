#include "decls.h"
#include "../advertise.h"
extern Uint8 DAT_05ab8350[];
extern Uint8 DAT_05ab96e8[];
extern Uint8 DAT_05ac5708[];
extern Uint8 DAT_05acd598[];
extern int _st_d3d_windowed_;
extern Uint32 DAT_01c6eb84[9];
extern unsigned int _st_d3d_width_;
extern unsigned int _st_d3d_height_;

// FUNCTION: SADX 0x00422df0
void neExitLibrary(void)
{
	gdFsFinish();
	syRtcFinish();
	pdExitPeripheral();
	njExitSystem();
	FUN_007d21b0();
	syHwFinish();
	stHWFinish();
}

// FUNCTION: SADX 0x00422e20
void _neExecServer(void)
{
	_gjExecServer();
}

// FUNCTION: SADX 0x00422e30
void _neDoneRender(void)
{
	_gjDoneRender();
}

// FUNCTION: SADX 0x00422e40
void _neSwapBuffers(void)
{
	_gjSwapBuffers();
}

// FUNCTION: SADX 0x00422e50
void _neRenderClear(void)
{
	_gjRenderClear();
}

// FUNCTION: SADX 0x00422e60
void _neBeforeRender(void)
{
	_gjBeforeRender();
}

// FUNCTION: SADX 0x00422e70
void _neWaitVsync(void)
{
	_gjWaitVsync();
}

// FUNCTION: SADX 0x00422e80
void neInitLibrary(const struct NES_LIB_PARAM *param_1)
{
	const char *var1[4];
	int var2;
	void *var3;
	void *var4;
	Sint32 var5;

	var1[0] = param_1->Company;
	var1[1] = param_1->AppName;
	var1[2] = param_1->DVDRoot;
	var1[3] = param_1->BUPRoot;
	DAT_01c6eb84[0] = param_1->PolyBuff_QUAD;
	DAT_01c6eb84[1] = param_1->PolyBuff_CS;
	DAT_01c6eb84[2] = param_1->PolyBuff_CS_N;
	DAT_01c6eb84[3] = param_1->PolyBuff_CS_UVN;
	DAT_01c6eb84[4] = param_1->PolyBuff_CS_UVN_N;
	DAT_01c6eb84[5] = param_1->PolyBuff_CS_D8;
	DAT_01c6eb84[6] = param_1->PolyBuff_CS_N_D8;
	DAT_01c6eb84[7] = param_1->PolyBuff_CS_UVN_D8;
	DAT_01c6eb84[8] = param_1->PolyBuff_CS_UVN_N_D8;
	_st_d3d_windowed_ = param_1->Windowed;
	_st_d3d_width_ = param_1->Width;
	_st_d3d_height_ = param_1->Height;
	if (param_1->ZSearchMode == 1)
	{
		_stSetDepthHigh();
	}
	stQueryInit((char **)var1);
	stHWInit();
	FUN_007d21b0(0);
	njSetTextureMemorySize(0);
	syHwInit();
	FUN_007d21b0(0, 0);
	njInitSystem(param_1->GraphMode, param_1->Frame, param_1->Count);
	FUN_007d21b0();
	pdInitPeripheral(0, DAT_05acd598, DAT_05ab96e8);
	syRtcInit();
	var3 = (void *)(((Uint32)DAT_05ab8350 & ~31) + 32);
	var4 = (void *)(((Uint32)DAT_05ac5708 & ~31) + 32);
	for (var2 = 8; var2 > 0; var2--)
	{
		var5 = gdFsInit(8, var3, 712, var4);
		if (var5 == -23 || var5 == -33)
		{
			neExitLibrary();
			FUN_007d21b0();
		}
		else if (var5 == 0)
		{
			break;
		}
	}
	if (var2 == 0)
	{
		neExitLibrary();
		FUN_007d21b0();
	}
	_nj_scr_aspect_x_ = 1.0f;
	_nj_scr_aspect_y_ = (Float)_st_d3d_viewport_.Height / (Float)_st_d3d_viewport_.Width;
	FUN_004229d0();
}
