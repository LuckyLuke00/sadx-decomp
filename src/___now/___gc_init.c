#include "decls.h"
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

// STUB: SADX 0x00598bd0
void Draw_Reset()
{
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
