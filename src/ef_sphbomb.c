#include "decls.h"

// GLOBAL: SADX 0x05eddbb8
static union NJS_COLOR uv_expoly[144];

// GLOBAL: SADX 0x05eddb78
static float expoly_CosSin[16];

// GLOBAL: SADX 0x02684a9c
struct NJS_TEXLIST texlist_expoly;

// GLOBAL: SADX 0x02684ad4
static struct NJS_MODEL model_expoly;

extern int loop_count;
extern int DAT_05edeb28;
void late_DrawModel(struct NJS_MODEL *mdl, int flgs);

// FUNCTION: SADX 0x00610120
void SphericalExplosionInit()
{
	int local_48;
	short local_44;
	short local_40;
	int local_3cl;
	int local_38i;
	float local_34m;
	float local_30g;
	float local_2c;
	float local_28g;
	float local_24g;
	float local_20r;
	float *local_1cm;
	int local_18;
	long local_14;
	float *local_10;
	long local_ci;
	float *local_8g;

	if (DAT_05edeb28 == 0)
	{
		DAT_05edeb28 = 1;
		local_8g = expoly_CosSin;
		for (local_ci = 0; local_ci < 0x10000; local_ci += 0x2000)
		{
			*local_8g = njCos(local_ci);
			local_8g++;
			*local_8g = njSin(local_ci);
			local_8g++;
		}
		local_10 = &points_expoly->x;
		for (local_14 = 0; local_14 < 0x8000; local_14 += 0x1000)
		{
			local_1cm = expoly_CosSin;
			local_2c = njSin(local_14);
			local_28g = njCos(local_14);
			local_34m = njSin(local_14 + 0x1000);
			local_20r = njCos(local_14 + 0x1000);
			for (local_18 = 0; local_18 < 0x10000; local_18 += 0x2000)
			{
				local_24g = *local_1cm;
				local_1cm++;
				local_30g = *local_1cm;
				local_1cm++;
				*local_10 = local_2c * local_24g;
				local_10++;
				*local_10 = local_28g;
				local_10++;
				*local_10 = local_2c * local_30g;
				local_10++;
				*local_10 = local_34m * local_24g;
				local_10++;
				*local_10 = local_20r;
				local_10++;
				*local_10 = local_34m * local_30g;
				local_10++;
			}
		}
		local_40 = 0;
		local_38i = (long)meshes_expoly;
		for (local_3cl = 0; local_3cl < 8; local_3cl++)
		{
			local_44 = local_40;
			*(short *)local_38i = 0x12;
			local_38i += 2;
			for (local_48 = 0; local_48 < 8; local_48++)
			{
				*(short *)local_38i = local_40;
				local_38i += 2;
				local_40++;
				*(short *)local_38i = local_40;
				local_38i += 2;
				local_40++;
			}
			*(short *)local_38i = local_44;
			local_38i += 2;
			local_44++;
			*(short *)local_38i = local_44;
			local_38i += 2;
			local_44++;
		}
		SphericalExplosionUV(0);
	}
}

// FUNCTION: SADX 0x006103c0
void SphericalExplosionUV(long v0)
{
	int local_18;
	short local_14;
	int local_10;
	short local_ci;
	int local_8g;

	local_8g = (long)uv_expoly;
	local_ci = (short)v0;
	for (local_10 = 0; local_10 < 8; local_10++)
	{
		local_14 = 0;
		for (local_18 = 0; local_18 < 9; local_18++)
		{
			*(short *)local_8g = local_14;
			local_8g += 2;
			*(short *)local_8g = local_ci;
			local_8g += 2;
			*(short *)local_8g = local_14;
			local_8g += 2;
			*(short *)local_8g = local_ci + 0x3f;
			local_8g += 2;
			local_14 += 0x40;
			local_ci += 0x40;
		}
	}
}

// FUNCTION: SADX 0x00610480
void SphericalExplosionPos(float rate)
{
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float *local_14;
	int local_10;
	long local_ci;
	float *local_8g;

	local_8g = &points_expoly->x;
	for (local_ci = 0; local_ci < 0x8000; local_ci += 0x1000)
	{
		local_14 = expoly_CosSin;
		local_24 = njSin(local_ci);
		local_20 = njCos(local_ci);
		local_2cg = njSin(local_ci + 0x1000);
		local_18 = njCos(local_ci + 0x1000);
		local_24 = (local_24 - local_2cg) * rate + local_2cg;
		local_20 = (local_20 - local_18) * rate + local_18;
		for (local_10 = 0; local_10 < 0x10000; local_10 += 0x2000)
		{
			local_1c = *local_14;
			local_14++;
			local_28 = *local_14;
			local_14++;
			*local_8g = local_24 * local_1c;
			local_8g++;
			*local_8g = local_20;
			local_8g++;
			*local_8g = local_24 * local_28;
			local_8g++;
			local_8g += 3;
		}
	}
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
	if (loop_count != 0)
	{
		return;
	}
	late_DrawModel(&model_expoly, 1);
}
