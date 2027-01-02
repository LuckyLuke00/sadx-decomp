#include "decls.h"

// GLOBAL: SADX 0x05cda0b8
static signed char GO_colchg;
void ___njColorBlendingMode(int tgt, int mode);
void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs);
static void DisplayLoading();
extern float ScreenRaitoX;
extern float ScreenRaitoY;
extern void ___njColorBlendingMode(int tgt, int mode);
extern void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs);
static void DisplayLoading();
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

// FUNCTION: SADX 0x00598ee0
short FadeIn()
{
	int local_8;

	if (ucWait != 0)
	{
		DisplayLoading();
		ucWait--;
		return -1;
	}
	else if (usMainFadeStatus == 0)
	{
		return -1;
	}
	else if (usFadeLevel > 6)
	{
		FUN_00598fc0(0);
		DisplayLoading();
		usFadeLevel -= 6;
		if (gu32loop_count > 6)
		{
			gu32loop_count = 6;
		}
		for (local_8 = 1; local_8 < gu32loop_count; local_8++)
		{
			if (usFadeLevel >= 6)
			{
				usFadeLevel -= 6;
			}
		}
	}
	else
	{
		FUN_00598fc0(0);
		FUN_00598de0();
	}
	return 0;
}

// FUNCTION: SADX 0x00598fc0
void FUN_00598fc0(unsigned char param_1)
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

// FUNCTION: SADX 0x00599030
short FadeOut()
{
	int local_8;

	if (ucWait != 0)
	{
		ucWait--;
	}
	else
	{
		DisplayLoading();
		if (usMainFadeStatus == 0)
		{
			FUN_00598fc0(0xff);
			___njSetBackColor(0xff000000, 0xff000000, 0xff000000);
			return -1;
		}
		else if (usFadeLevel != 0xff)
		{
			if (usFadeLevel < 0xf9)
			{
				usFadeLevel += 6;
				if (gu32loop_count > 6)
				{
					gu32loop_count = 6;
				}
				for (local_8 = 1; local_8 < gu32loop_count; local_8++)
				{
					if (usFadeLevel < 0xff)
					{
						usFadeLevel += 6;
					}
				}
			}
			else
			{
				usFadeLevel = 0xff;
			}
		}
		else
		{
			FUN_00598de0();
		}
	}
	return 0;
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

// FUNCTION: SADX 0x00599190
short GameOver(long sel)
{
	float local_20;
	float local_1c;
	int local_18;
	float local_14;
	float local_10;
	int local_ci;
	int local_8g;

	if (ucWait == 0)
	{
		DisplayGameOver(sel);
	}
	else if (usMainFadeStatus == 0)
	{
		ADX_Close();
		switch (DAT_05b42a90)
		{
		case 0:
			texLoadTexturePvmFile("GAMEOVER", &texlist_gameover);
			break;
		case 5:
			texLoadTexturePvmFile("GAMEOVER_I", &texlist_gameover);
			break;
		case 4:
			texLoadTexturePvmFile("GAMEOVER_G", &texlist_gameover);
			break;
		case 2:
			texLoadTexturePvmFile("GAMEOVER_F", &texlist_gameover);
			break;
		case 3:
			texLoadTexturePvmFile("GAMEOVER_S", &texlist_gameover);
			break;
		default:
			texLoadTexturePvmFile("GAMEOVER_E", &texlist_gameover);
		}
		___njSetBackColor(0xff000000, 0xff000000, 0xff000000);
		ucWait = 0;
		DisplayGameOver(sel);
	}
	else if (usFadeLevel < 0xf9)
	{
		usFadeLevel += 6;
		if (gu32loop_count > 6)
		{
			gu32loop_count = 6;
		}
		for (local_8g = 1; local_8g < gu32loop_count; local_8g++)
		{
			if (usFadeLevel < 0xff)
			{
				usFadeLevel += 6;
			}
		}
		if (usFadeLevel > 0xff)
		{
			usFadeLevel = 0xff;
		}
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		local_14 = ScreenRaitoX * 640.0f;
		local_10 = ScreenRaitoY * 480.0f;
		local_ci = (unsigned char)usFadeLevel << 0x18;
		late_DrawBoxFill2D(0.0f, 0.0f, local_14, local_10, 22047.9f, local_ci, 4);
	}
	else
	{
		usFadeLevel = 0xff;
		FUN_00598de0();
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		local_20 = ScreenRaitoX * 640.0f;
		local_1c = ScreenRaitoY * 480.0f;
		local_18 = (unsigned char)usFadeLevel << 0x18;
		late_DrawBoxFill2D(0.0f, 0.0f, local_20, local_1c, 22047.9f, local_18, 4);
		return -1;
	}
	return 0;
}

// FUNCTION: SADX 0x00599440
void DisplayGameOver(long sel)
{
	union NJS_COLOR fade;
	float local_8g;

	local_8g = GO_colchg;
	GO_colchg = GO_colchg + 4 & 0xfc;
	if (local_8g < 0.0f)
	{
		local_8g = -local_8g;
	}
	local_8g /= 128.0f;
	fade.argb.a = (signed char)usFadeLevel;
	ghInitPvrTexture();
	ghDefaultBlendingMode();
	ghSetPvrTexBaseColor(-1);
	___njSetTexture(&texlist_gameover);
	ghDrawPvrTextureWH(0, 0.0f, 0.0f, 10.0f, ScreenRaitoX * 640.0f, ScreenRaitoY * 480.0f);
	ghSetPvrTexMaterial(-1);
	ghDrawPvrTextureS(1, ScreenRaitoX * 192.0f, ScreenRaitoY * 160.0f, 1.04f, ScreenRaitoX, ScreenRaitoY);
	if (sel == 0)
	{
		fade.argb.b = (unsigned char)(0.0f + local_8g * 255.0f);
		fade.argb.g = 0;
		fade.argb.r = (unsigned char)(255.0f - local_8g * 255.0f);
	}
	else
	{
		fade.argb.b = 0xff;
		fade.argb.g = 0;
		fade.argb.r = 0;
	}
	ghSetPvrTexMaterial(fade.color);
	ghDrawPvrTextureS(4, ScreenRaitoX * 160.0f, ScreenRaitoY * 352.0f, 2.0f, ScreenRaitoX, ScreenRaitoY);
	if (sel == 1)
	{
		fade.argb.b = (unsigned char)(0.0f + local_8g * 255.0f);
		fade.argb.g = 0;
		fade.argb.r = (unsigned char)(255.0f - local_8g * 255.0f);
	}
	else
	{
		fade.argb.b = 0xff;
		fade.argb.g = 0;
		fade.argb.r = 0;
	}
	ghSetPvrTexMaterial(fade.color);
	ghDrawPvrTextureS(4, ScreenRaitoX * 352.0f, ScreenRaitoY * 352.0f, 2.0f, ScreenRaitoX, ScreenRaitoY);
	ghSetPvrTexMaterial(-1);
	ghDrawPvrTextureS(3, ScreenRaitoX * 160.0f, ScreenRaitoY * 352.0f, 1.1f, ScreenRaitoX, ScreenRaitoY);
	ghDrawPvrTextureS(3, ScreenRaitoX * 352.0f, ScreenRaitoY * 352.0f, 1.1f, ScreenRaitoX, ScreenRaitoY);
	fade.argb.b = 0;
	fade.argb.g = (unsigned char)(local_8g * 83.0f + 152.0f);
	fade.argb.r = (unsigned char)(local_8g * 19.0f + 236.0f);
	ghSetPvrTexMaterial(fade.color);
	ghDrawPvrTextureS(2, (float)(sel * 192.0f + 160.0f) * ScreenRaitoX, ScreenRaitoY * 352.0f, 1.05f, ScreenRaitoX, ScreenRaitoY);
	ghSetPvrTexMaterial(-1);
	ghDrawPvrTextureS(5, ScreenRaitoX * 160.0f, ScreenRaitoY * 368.0f, 1.0f, ScreenRaitoX * 0.5f, ScreenRaitoY * 0.5f);
	ghSetPvrTexMaterial(-1);
	ghDrawPvrTextureS(6, ScreenRaitoX * 352.0f, ScreenRaitoY * 368.0f, 1.0f, ScreenRaitoX * 0.5f, ScreenRaitoY * 0.5f);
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

// PLACEHOLDER: UNKNOWN_ARGB_INLINE: likely an inline function, since the blue byte is loaded first and the alpha byte last, as the compiler does for the arguments of an inlined call.
static __inline unsigned long UNKNOWN_ARGB_INLINE(unsigned char param_1, unsigned char param_2, unsigned char param_3, unsigned char param_4)
{
	return param_1 << 0x18 | param_2 << 0x10 | param_3 << 8 | param_4;
}

// FUNCTION: SADX 0x005999e0
void ColorOffset()
{
	float local_10;
	float local_ci;
	int local_8g;

	if (coloroffset.argb.a != 0)
	{
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		local_10 = ScreenRaitoX * 640.0f;
		local_ci = ScreenRaitoY * 480.0f;
		local_8g = UNKNOWN_ARGB_INLINE(coloroffset.argb.a, coloroffset.argb.r, coloroffset.argb.g, coloroffset.argb.b);
		late_DrawBoxFill2D(0.0f, 0.0f, local_10, local_ci, 22046.99f, local_8g, 1);
	}
}
