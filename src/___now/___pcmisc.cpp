#include "decls.h"
#include <stdarg.h>
#include <stdio.h>
extern char DAT_0629c100[256];
extern unsigned char gu8lightfixednumber;

void FUN_00422560(int param_1);

// GLOBAL: SADX 0x05ab1564
static int zcompflag;

// FUNCTION: SADX 0x00404ef0
void ___OutputDebugString(char *str, ...)
{
	va_list var1;
	va_start(var1, str);
	vsprintf(DAT_0629c100, str, var1);
}

// FUNCTION: SADX 0x00404f10
void CalcScreenRaito_SPR2D_CR(struct NJS_SPRITE *spr)
{
	HR_NJS_SPRITE[0] = *spr;
	HR_NJS_SPRITE[0].p.x = HR_NJS_SPRITE[0].p.x * (double)ScreenRaitoX;
	HR_NJS_SPRITE[0].p.y = HR_NJS_SPRITE[0].p.y * (double)ScreenRaitoY;
}

// FUNCTION: SADX 0x00404f50
void FUN_00404f50(struct NJS_SPRITE *param_1)
{
	HR_NJS_SPRITE[0] = *param_1;
	HR_NJS_SPRITE[0].p.x = ScreenRaitoX * 320.0 + (HR_NJS_SPRITE[0].p.x - 320.0);
	HR_NJS_SPRITE[0].p.y = ScreenRaitoY * 240.0 + (HR_NJS_SPRITE[0].p.y - 240.0);
}

// FUNCTION: SADX 0x00404fa0
void ___SAnjDrawPolygon2D(struct NJS_POINT2COL *p, int n, float pri, unsigned long attr)
{
	struct NJS_QUAD_TEXTURE q;
	unsigned long var1 = attr & 0x80000062 | 2;

	if (attr & 0x80000000)
	{
		float var2;
		float var3;
		float var4;
		float var5;
		int var7;

		var2 = p->tex[0].tex.u;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var2 > p->tex[var7].tex.u)
			{
				var2 = p->tex[var7].tex.u;
			}
		}
		var3 = p->tex[0].tex.u;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var3 < p->tex[var7].tex.u)
			{
				var3 = p->tex[var7].tex.u;
			}
		}
		var4 = p->tex[0].tex.v;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var4 > p->tex[var7].tex.v)
			{
				var4 = p->tex[var7].tex.v;
			}
		}
		var5 = p->tex[0].tex.v;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var5 < p->tex[var7].tex.v)
			{
				var5 = p->tex[var7].tex.v;
			}
		}
		q.u1 = var2 / 255.0f;
		q.v1 = var4 / 255.0f;
		q.u2 = var3 / 255.0f;
		q.v2 = var5 / 255.0f;
		var2 = p->p[0].x;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var2 > p->p[var7].x)
			{
				var2 = p->p[var7].x;
			}
		}
		var3 = p->p[0].x;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var3 < p->p[var7].x)
			{
				var3 = p->p[var7].x;
			}
		}
		var4 = p->p[0].y;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var4 > p->p[var7].y)
			{
				var4 = p->p[var7].y;
			}
		}
		var5 = p->p[0].y;
		for (var7 = 1; var7 < 4; var7++)
		{
			if (var5 < p->p[var7].y)
			{
				var5 = p->p[var7].y;
			}
		}
		q.x1 = var2;
		q.y1 = var4;
		q.x2 = var3;
		q.y2 = var5;
		njQuadTextureStart((attr >> 6) & 1);
		njSetQuadTexture(___dsSetTexture(), p->col[0].color);
		njDrawQuadTexture(&q, 1.0f);
		njQuadTextureEnd();
	}
	else
	{
		njDrawTriangle2D(p, n - 2, pri, var1);
	}
}

// FUNCTION: SADX 0x00405350
void npSetZCompareMode(int flag)
{
	zcompflag = flag;
}

// FUNCTION: SADX 0x00405360
void npSetZCompare()
{
	FUN_00422560(zcompflag);
}

// FUNCTION: SADX 0x00405370
long dsSimpleDrawModel(struct NJS_MODEL *model)
{
	njDrawModel(model);
	return 0;
}

// FUNCTION: SADX 0x00405380
void FUN_00405380(int param_1)
{
	gu8lightfixednumber = (unsigned char)param_1;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
void dsSetLight(float param_1, float param_2, float param_3)
{
}
