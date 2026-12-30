#include "decls.h"
extern struct SAlJoyInputData gAlJoyInputData[4];
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern struct CHAO_MENU_TEX_INFO ChaoMenuTexInfo;

// FUNCTION: SADX 0x00711c20
void AL_JoyInputStart()
{
	struct task *var1;
	var1 = CreateElementalTask(0, 2, (void (__cdecl *)(struct task *))FUN_007d21b0);
	var1->awp = (struct anywk *)CAlloc(1, 4);
	memset(gAlJoyInputData, 0, sizeof(gAlJoyInputData));
}

// FUNCTION: SADX 0x00711c50
void AL_SetChaoMenuTexInfo(struct NJS_TEXLIST *pTexlist, unsigned long WindowTexNum, unsigned long ParamTexNum, unsigned long PortTexNum)
{
	ChaoMenuTexInfo.pTexlist = (struct NJS_TEXLIST *)pTexlist;
	ChaoMenuTexInfo.WindowTexNum = WindowTexNum;
	ChaoMenuTexInfo.ParamTexNum = ParamTexNum;
	ChaoMenuTexInfo.PortTexNum = PortTexNum;
}
