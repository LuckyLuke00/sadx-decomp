#include "decls.h"
void BlowingWind(struct task *tp);
extern "C" int rand(void);
float GetFloatMod(float dividend, float divisor);
void StopBlowingWind(struct task *tp);
extern struct task *windtp;

// FUNCTION: SADX 0x005da830
void SetWind(unsigned char str, long *pAngy)
{
	struct task *local_8g;
	int local_cj;
	float local_10;

	if (windtp == 0)
	{
		local_8g = CreateElementalTask(2, 0, BlowingWind);
		if (local_8g == 0)
		{
			return;
		}
		local_8g->dest = StopBlowingWind;
		windtp = local_8g;
		local_cj = rand();
		local_10 = (float)local_cj / 32768.0;
		local_8g->twp->ang.y = (long)(local_10 * 65535.0);
		local_8g->twp->pos.x = -100000.0f;
		local_8g->twp->pos.y = 0.0f;
		local_8g->twp->pos.z = -100000.0f;
	}
	windtp->twp->smode = str;
	if (pAngy != 0)
	{
		windtp->twp->ang.y = *pAngy;
	}
}

// FUNCTION: SADX 0x005da900
void StopWind()
{
	if (windtp != 0)
	{
		DestroyTask(windtp);
		windtp = 0;
	}
}

// FUNCTION: SADX 0x005da930
void StopBlowingWind(struct task *tp)
{
	windtp = 0;
}

// FUNCTION: SADX 0x005da940
void BlowingWind(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (local_8->ang.x == 0 || local_8->ang.x >= 0x10000)
	{
		switch (local_8->smode)
		{
		case 0:
			local_8->scl.x = 0.0f;
			break;
		case 1:
			local_8->scl.x = 0.5f + 0.5f * (float)((float)rand() / 32768.0);
			break;
		case 2:
			local_8->scl.x = 1.0f + (float)((float)rand() / 32768.0);
			break;
		case 3:
			local_8->scl.x = 2.0f + (float)((float)rand() / 32768.0);
			break;
		default:
			local_8->scl.x = 3.0f + 2.0f * (float)((float)rand() / 32768.0);
			break;
		}
		local_8->ang.z = 0x16c - (long)(292.0f * (float)((float)rand() / 32768.0));
	}
	local_8->ang.x += local_8->ang.z;
	local_8->scl.z = local_8->scl.x / (float)(local_8->ang.z / 65536.0);
}

// FUNCTION: SADX 0x005daab0
long GetWindStatus(struct NJS_POINT3 *pos, struct NJS_POINT3 *vec)
{
	struct taskwk *local_cj;
	long local_8g;
	float local_10;
	if (windtp == 0)
	{
		return 0;
	}
	if (vec != 0)
	{
		local_cj = windtp->twp;
		vec->x = pos->x - local_cj->pos.x;
		vec->y = pos->y - local_cj->pos.y;
		vec->z = pos->z - local_cj->pos.z;
		local_8g = (long)(GetFloatMod(njScalor(vec), local_cj->scl.z) * 65536.0);
		local_10 = (njSin(local_8g + local_cj->ang.x) + 1.0) * 0.5;
		if (local_10 > 0.7f)
		{
			local_10 = 0.7f;
		}
		local_10 *= local_cj->scl.x;
		vec->x = njSin(local_cj->ang.y) * local_10;
		vec->y = 0.0f;
		vec->z = njCos(local_cj->ang.y) * local_10;
	}
	return 1;
}
