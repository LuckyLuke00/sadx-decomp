#include "decls.h"
extern int lig_curGjPaletteNo___;
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern unsigned long LSPAL_0[10][512];
static __inline void lig_flashPalette(int no);
void lig_calcPalette(int no);
void FUN_00598720(int param_1);
void FUN_00405380(int param_1);
void FUN_00598740(int);

// STUB: SADX 0x00597ce0
void lig_setLight(struct NJS_POINT3 *v, float r, float g, float b, float spe, float dif, float amb)
{
}

// STUB: SADX 0x00597ea0
void dsScaleLight(float a)
{
}

// STUB: SADX 0x00597f10
void dsReScaleLight()
{
}

// STUB: SADX 0x00597f60
void lig_setLight4gjpalNo(int c)
{
}

// FUNCTION: SADX 0x00597f90
void FUN_00597f90()
{
	lig_calcPalette(0);
	lig_calcPalette(2);
	lig_calcPalette(4);
	lig_calcPalette(6);
	FUN_00405380(0);
}

// FUNCTION: SADX 0x00597fd0
void lig_resetGjPaletteNo(int no)
{
	FUN_00598720((no & 0x7f) >> 1);
}

// FUNCTION: SADX 0x00598720
void FUN_00598720(int param_1)
{
	lig_curGjPaletteNo___ = param_1;
	FUN_00405380((unsigned short)param_1);
}

// STUB: SADX 0x00598740
void FUN_00598740(int param_1)
{
}

// FUNCTION: SADX 0x00598890
static __inline void lig_flashPalette(int no)
{
	int local_8g;
	int local_cg;

	local_8g = no & 0x7f;
	local_cg = lig_curGjPaletteNo___;
	if (local_8g == 0 || local_8g == 2 || local_8g == 4 || local_8g == 6)
	{
		lig_calcPalette(no);
		UNKNOWN_PALETTE_MACRO(local_cg);
	}
}

// FUNCTION: SADX 0x005988f0
void FUN_005988f0()
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1)
	{
		FUN_00598740(local_8);
	}
}

// STUB: SADX 0x00598920
void lig_fillOffsetPalette(int no, unsigned long spe, int num)
{
}

// FUNCTION: SADX 0x005989a0
void lig_cpyPalette(int dstNo, int srcNo)
{
	memcpy(LSPAL_0[dstNo], LSPAL_0[srcNo], 0x800);
	lig_flashPalette(dstNo);
}

// STUB: SADX 0x005989e0
void lig_supplementPalette(int no, int src1, int src2, float fmix1)
{
}

// FUNCTION: SADX 0x00598b00
void lig_convHalfBrightPalette(int no, float rate)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 256; local_8g++)
	{
		local_cg = LSPAL_0[no][local_8g * 2];
		LSPAL_0[no][local_8g * 2] = ((unsigned int)local_cg >> 1) & 0x7f7f7f | 0xff000000;
		LSPAL_0[no][local_8g * 2 + 1] = 0xff000000;
	}
}
