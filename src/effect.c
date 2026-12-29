#include "decls.h"
void ___njColorBlendingMode(int tgt, int mode);
void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs);
void FUN_00598fc0(char param_1);
static void DisplayLoading();
extern float ScreenRaitoX;
extern float ScreenRaitoY;
extern void ___njColorBlendingMode(int tgt, int mode);
extern void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs);
static void DisplayLoading();
extern void FUN_00598fc0(char param_1);
extern union NJS_COLOR coloroffset;
extern struct NJS_TEXLIST texlist_gameover;
extern unsigned char ucWait;
extern unsigned short usFadeLevel;
void FUN_00598dd0();
void FUN_005999c0(union NJS_COLOR *param_1);

// FUNCTION: SADX 0x00598df0
void InitFadeIn()
{
	FUN_00598dd0();
	ucWait = 5;
	usFadeLevel = 0x123;
	DisplayLoading();
}

// FUNCTION: SADX 0x00598e20
static void DisplayLoading()
{
	unsigned char local_5i;
	float local_cj;
	int local_14;
	float local_10;
	if (usFadeLevel < 0xff)
	{
		local_14 = usFadeLevel;
	}
	else
	{
		local_14 = 0xff;
	}
	local_5i = (unsigned char)local_14;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_00422560(7);
	local_10 = ScreenRaitoX * 640.0f;
	local_cj = ScreenRaitoY * 480.0f;
	late_DrawBoxFill2D(0.0f, 0.0f, local_10, local_cj, 22048.0f, (unsigned long)local_5i << 0x18, 1);
	FUN_00422560(1);
}

// STUB: SADX 0x00598ee0
short FadeIn()
{
	return (short)0;
}

// FUNCTION: SADX 0x00598fc0
void FUN_00598fc0(char param_1)
{
	union NJS_COLOR local_8;
	local_8.argb.a = (unsigned char)param_1;
	local_8.argb.r = 0;
	local_8.argb.g = 0;
	local_8.argb.b = 0;
	SetOffsetColor(&local_8);
}

// FUNCTION: SADX 0x00598ff0
void InitFadeOut()
{
	union NJS_COLOR local_8;
	FUN_00598dd0();
	ucWait = 1;
	FUN_005999c0(&local_8);
	usFadeLevel = local_8.argb.a;
	DisplayLoading();
}

// STUB: SADX 0x00599030
short FadeOut()
{
	return (short)0;
}

// FUNCTION: SADX 0x00599140
void InitGameOver()
{
	FUN_00598dd0();
	usFadeLevel = 0;
	ucWait = 1;
}

// FUNCTION: SADX 0x00599160
void EndGameOver()
{
	late_ReleaseTexture(&texlist_gameover);
	usFadeLevel = 0xff;
	ucWait = 0;
}

// STUB: SADX 0x00599190
short GameOver(long sel)
{
	return (short)0;
}

// FUNCTION: SADX 0x005999b0
void SetOffsetColor(union NJS_COLOR *color)
{
	coloroffset = *color;
}

// FUNCTION: SADX 0x005999c0
void FUN_005999c0(union NJS_COLOR *param_1)
{
	if (param_1 != 0)
	{
		*param_1 = coloroffset;
	}
}

// STUB: SADX 0x005999e0
void ColorOffset()
{
}
