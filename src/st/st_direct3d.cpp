#include "decls.h"
extern char DAT_05ab4804;
extern void stVSRelease(struct _sSTVERTEXSTREAM *param_1);
void FUN_00426740(void);
void FUN_00426820(void);
extern unsigned long _nj_control_3d_flag_;
extern int _st_d3d_flag_;
struct _sSTVERTEXSTREAM;
extern char DAT_05ab46c0[64];
extern int _st_d3d_vertexbuff_num_;
extern void (*DAT_01c774e0[19])(int);
extern int _st_d3d_quad_color_;

// STUB: SADX 0x0041a6c0
void stDirect3DInit(void)
{
}

// STUB: SADX 0x00426520
void stFinishVertex(void)
{
}

// FUNCTION: SADX 0x00426570
void stSetQuadColor(unsigned long param_1)
{
	_st_d3d_quad_color_ = param_1;
}

// FUNCTION: SADX 0x00426580
void FUN_00426580(int param_1)
{
	int var2;

	while ((var2 = *(int *)param_1, (var2 & 0xffff) != 0xff))
	{
		if ((var2 & 0x8000) == 0)
		{
			_st_d3d_vertexbuff_num_ = 0;
		}
		DAT_01c774e0[(*(int *)param_1 & 0xff) - 0x20](param_1);
		param_1 += *(short *)(param_1 + 2) * 4 + 4;
	}
}

#pragma optimize("", off)
// STUB: SADX 0x00426740
void FUN_00426740(void)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00426980
void FUN_00426980(void)
{
	char *pcVar1;

	pcVar1 = (char *)&DAT_05ab46c0;
	do
	{
		stVSRelease((struct _sSTVERTEXSTREAM *)pcVar1);
		pcVar1 += 0x24;
	} while (pcVar1 != &DAT_05ab4804);
	return;
}

// STUB: SADX 0x004269a0
void FUN_004269a0(void)
{
}

// STUB: SADX 0x00426ec0
void stChunkDrawVlistD8(long *param_1)
{
}

// STUB: SADX 0x00427210
void _stSetChunkMaterialD(unsigned long *param_1)
{
}

// STUB: SADX 0x00427230
void _stSetChunkMaterialA(unsigned long *param_1)
{
}

// STUB: SADX 0x00427250
void _stSetChunkMaterialDA(unsigned long *param_1)
{
}

// STUB: SADX 0x00427270
void _stSetChunkMaterialS(unsigned long *param_1)
{
}

// STUB: SADX 0x00427290
void _stSetChunkMaterialDS(unsigned long *param_1)
{
}

// STUB: SADX 0x004272b0
void _stSetChunkMaterialAS(unsigned long *param_1)
{
}

// STUB: SADX 0x004272d0
void _stSetChunkMaterialDAS(unsigned long *param_1)
{
}

// STUB: SADX 0x004272f0
void FUN_004272f0(void)
{
}

// FUNCTION: SADX 0x004273a0
void stDrawModel(long *param_1, short *param_2)
{
	stPreCalcMatrix();
	if (param_1 != 0)
	{
		FUN_00426580((int)param_1);
		int var1 = _nj_control_3d_flag_;
		if ((var1 & 0x10) != 0)
		{
			FUN_00426740();
			_st_d3d_flag_ = _st_d3d_flag_ | 0x200;
		}
		else if ((var1 & 0x20) != 0)
		{
			FUN_00426820();
			_st_d3d_flag_ = _st_d3d_flag_ | 0x200;
		}
		else
		{
			_st_d3d_flag_ = _st_d3d_flag_ & 0xfffffdff;
		}
	}
	if (param_2 != 0)
	{
		stDrawPlist(param_2);
	}
}
