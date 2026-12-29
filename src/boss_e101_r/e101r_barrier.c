#include "decls.h"
extern int DAT_060c4aac;
extern void *NbE101R;
extern float DAT_060c4ab0;
extern int loop_count;
extern struct NJS_TEXLIST _texlist_e101r;
extern struct obj *pObjBarrier;

// GLOBAL: SADX 0x060c4aa8
static int nMode;

// FUNCTION: SADX 0x0070ee40
void E101R_BarrierInit()
{
	nMode = 0;
	DAT_060c4ab0 = 0.0f;
	DAT_060c4aac = 0;
	pObjBarrier = (struct obj *)((char *)NbE101R + 0xa19c);
}

// FUNCTION: SADX 0x0070ee70
void E101R_BarrierExit()
{
	pObjBarrier = 0;
}

// FUNCTION: SADX 0x0070ee80
void E101R_BarrierSetMode(int mode)
{
	nMode = mode;
}

// STUB: SADX 0x0070ee90
void E101R_BarrierExec()
{
}

// FUNCTION: SADX 0x0070ef40
void E101R_BarrierDisp()
{
	if (DAT_060c4ab0 == 0.0f)
	{
		return;
	}
	if (loop_count == 0 && pObjBarrier != 0)
	{
		njControl3D(0x14);
		njSetConstantAttr(0x3ffffff, 0x86000000);
		SetMaterial(DAT_060c4ab0 * 0.5, 1.0f, 1.0f, 1.0f);
		___njSetTexture(&_texlist_e101r);
		late_DrawObject((struct obj *)pObjBarrier, 4);
	}
	ResetMaterial();
}
