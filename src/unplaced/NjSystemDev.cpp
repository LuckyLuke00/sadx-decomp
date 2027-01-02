#include "decls.h"
#include "../advertise.h"
void stHWSetVSync(int param_1);

extern int DAT_00956a14[2];
extern int DAT_00956a1c[12];

// FUNCTION: SADX 0x004224d0
void njColorBlendingMode(Int param_1, Int param_2)
{
	if (param_2 == 0)
	{
		g_pRenderDevice->SetRenderState(8, 5);
		g_pRenderDevice->SetRenderState(9, 4);
	}
	else if (param_2 == 1)
	{
		g_pRenderDevice->SetRenderState(8, 4);
		g_pRenderDevice->SetRenderState(9, 5);
	}
	else
	{
		g_pRenderDevice->SetRenderState(DAT_00956a14[param_1], DAT_00956a1c[param_2]);
	}
}

// FUNCTION: SADX 0x00422540
void gjGXSetBlendMode(long param_1)
{
	g_pRenderDevice->SetRenderState(7, param_1);
}

// FUNCTION: SADX 0x00422590
void njSetZUpdateMode(long param_1)
{
	g_pRenderDevice->SetRenderState(5, param_1);
}

// FUNCTION: SADX 0x004225b0
void njSetWaitVsyncCount(Int param_1)
{
	stHWSetVSync(param_1);
}

// FUNCTION: SADX 0x004225c0
void njPolygonCullingMode(Int param_1)
{
	switch (param_1)
	{
	case 0:
		g_pRenderDevice->SetRenderState(2, 0);
		break;
	case 2:
		g_pRenderDevice->SetRenderState(2, 2);
		break;
	case 3:
		g_pRenderDevice->SetRenderState(2, 2);
		break;
	}
}
