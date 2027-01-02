#include "decls.h"

// GLOBAL: SADX 0x05cda0a8
static struct NJS_ARGB black_argb;
void FUN_00422560(int param_1);
void njSetZUpdateMode(long param_1);
void ResetMaterial();
extern char gc_draw_mode;
extern int pause_flg;
void FUN_004a27c0();
extern void gc_ClearScreen();

// FUNCTION: SADX 0x00598b80
void InitSystemTV()
{
	late_init();
	input_init();
}

// FUNCTION: SADX 0x00598ba0
void gc_draw_end()
{
	gc_draw_mode = 0;
	FUN_00422560(3);
	njSetZUpdateMode(1);
	ResetMaterial();
}

// FUNCTION: SADX 0x00598bd0
void Draw_Reset()
{
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	late_execCancel();
	gc_ClearScreen();
	late_suimen_draw_flag = 0;
	screen.w = ScreenRaitoX * 640.0f;
	screen.h = ScreenRaitoY * 480.0f;
	screen.cx = screen.w * 0.5f;
	screen.cy = screen.h * 0.5f;
	njSetScreen(&screen);
	___njSetPerspective(0x31c7);
	perspective_value = 0x31c7;
	local_14 = 0.0f;
	local_10 = 0.0f;
	local_ci = 639.0f;
	local_8g = 479.0f;
	local_ci *= ScreenRaitoX;
	local_8g *= ScreenRaitoY;
	FUN_007d21b0(&local_14);
	___njSetBackColor(0, 0, 0);
	FUN_007d21b0(1);
	FUN_007d21b0(3);
	FUN_007d21b0(0);
	njControl3D(0x36c);
	njSetConstantAttr(-1, 0x2000);
	___njSetConstantMaterial(&black_argb);
	___njClipZ(-1.0f, -3000.0f);
	njPolygonCullingMode(1);
}

// FUNCTION: SADX 0x00598d20
void gc_ClearScreen()
{
	if (gc_draw_mode == 0)
	{
		return;
	}
	FUN_004a27c0();
	___njSetBackColor(0, 0, 0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
	ds_DrawBoxFill2D(0.0f, 0.0f, ScreenRaitoX * 640.0f, ScreenRaitoY * 480.0f, -1.0f, 0xff000000);
	pause_flg = 0;
}
