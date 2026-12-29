#include "decls.h"

// GLOBAL: SADX 0x02684a9c
struct NJS_TEXLIST texlist_expoly;

// GLOBAL: SADX 0x02684ad4
static struct NJS_MODEL model_expoly;

extern int DAT_05b9d838;
void late_DrawModel(struct NJS_MODEL *mdl, int flgs);

// STUB: SADX 0x00610120
void SphericalExplosionInit()
{
}

// STUB: SADX 0x006103c0
void SphericalExplosionUV(long v0)
{
}

// STUB: SADX 0x00610480
void SphericalExplosionPos(float rate)
{
}

// FUNCTION: SADX 0x006105b0
void SphericalExplosionAlpha(float a)
{
	if (a < 0.0)
	{
		a = 0.0;
	}
	else
	{
		if (a > 1.0)
		{
			a = 1.0;
		}
	}
	model_expoly.mats->diffuse.argb.a = (unsigned char)(a * 255.0);
}

// FUNCTION: SADX 0x00610620
void SphericalExplosionDraw()
{
	if (DAT_05b9d838 != 0)
	{
		return;
	}
	late_DrawModel(&model_expoly, 1);
}
