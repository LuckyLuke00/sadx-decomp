#include "decls.h"
#include <stdlib.h>
void Wa_new(struct task *tp);
void dispWa_new(struct task *tp);

// FUNCTION: SADX 0x0061e7f0
void FlickyEff_Particle_New(struct NJS_POINT3 *trans, int colormode, int onthefloor)
{
	long local_1c;
	struct taskwk *local_18;
	long local_14;
	struct task *local_10;
	long local_ci;
	int local_8g;

	local_ci = (long)((float)(rand() / 32768.0) * 10922.0f + -5461.0f);
	for (local_8g = 0; local_8g < 0xe; local_8g++)
	{
		local_10 = CreateElementalTask(2, 6, Particle_new);
		if (local_10 != 0)
		{
			local_18 = local_10->twp;
			local_14 = (long)((float)(rand() / 32768.0) * 65536.0);
			local_1c = (long)((float)(rand() / 32768.0) * 65536.0);
			local_18->counter.f = 0.0f;
			UNKNOWN_VECTOR_COPY_MACRO(local_18->pos, *trans);
			local_18->mode = (signed char)colormode;
			if (local_8g < 7)
			{
				local_18->timer.w[1] = (short)((float)(rand() / 32768.0) * 5.0f + 0.0f);
				local_18->timer.w[0] = 0;
				UNKNOWN_VECTOR_POLAR_MACRO(local_18->scl, local_14, local_1c, 1.5f);
			}
			else
			{
				local_18->timer.w[1] = 0xa;
				local_18->timer.w[0] = 1;
				UNKNOWN_VECTOR_POLAR_MACRO(local_18->scl, local_ci, local_1c, 3.0f);
			}
			if (onthefloor != 0 && local_18->scl.y < 0.0f)
			{
				local_18->scl.y = -local_18->scl.y;
			}
			local_10->disp = dispParticle_new;
		}
	}
}

// FUNCTION: SADX 0x0061ea50
void FUN_0061ea50(struct NJS_POINT3 *param_1, unsigned short param_2)
{
	struct taskwk *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(2, 6, Wa_new);
	if (local_8g != 0)
	{
		local_cg = local_8g->twp;
		UNKNOWN_VECTOR_COPY_MACRO(local_cg->pos, *param_1);
		local_cg->timer.w[0] = 0;
		local_cg->mode = 0;
		local_cg->smode = (signed char)param_2;
		local_cg->counter.f = 0.0f;
		local_cg->timer.w[1] = 0;
		local_8g->disp = dispWa_new;
	}
}

// FUNCTION: SADX 0x0061eae0
void Particle_new(struct task *tp)
{
	struct taskwk *local_18;
	struct NJS_POINT3 local_14;

	local_18 = tp->twp;
	if (local_18->timer.w[1]-- > 0)
	{
		return;
	}
	if ((local_18->counter.f += 0.03f) >= 1.0f)
	{
		FreeTask(tp);
		return;
	}
	local_18->scl.y -= 0.02f;
	UNKNOWN_VECTOR_SET_MACRO(local_14, local_18->scl.x * 0.2f, local_18->scl.y * 0.2f, local_18->scl.z * 0.2f);
	UNKNOWN_VECTOR_SUB_MACRO(local_18->scl, local_14);
	UNKNOWN_VECTOR_ADD_MACRO(local_18->pos, local_18->scl);
	dispParticle_new(tp);
}

// FUNCTION: SADX 0x0061ec20
void dispParticle_new(struct task *tp)
{
	NJS_SPRITE *local_34k;
	float local_30m;
	struct NJS_ARGB argb;
	struct taskwk *local_1ch;

	local_1ch = tp->twp;
	if (loop_count == 0)
	{
		local_30m = 1.0f - local_1ch->counter.f * 1.5f;
		if (local_30m < 0.0f)
		{
			local_30m = 0.0f;
		}
		argb = getARGB(local_1ch->mode, 1.0f - local_1ch->counter.f, local_30m);
		switch (local_1ch->timer.w[0])
		{
		case 0:
			local_34k = &sprite_particle_tama;
			break;
		default:
			local_34k = &sprite_particle_ehen;
			break;
		}
		___njSetConstantMaterial(&argb);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 0xa);
		njPushMatrix(0);
		njTranslateV(0, &local_1ch->pos);
		___njDrawSprite3D(local_34k, 0, 0x32);
		njPopMatrix(1);
		argb.a = argb.r = argb.g = argb.b = 0.0f;
		___njSetConstantMaterial(&argb);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
}

// FUNCTION: SADX 0x0061ed90
void Wa_new(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->timer.w[1]++;
	switch (local_8->mode)
	{
		case 0:
			local_8->counter.f += 0.02f;
			if (local_8->counter.f > 0.5f)
			{
				local_8->mode = 1;
			}
			break;
		case 1:
			local_8->timer.w[0]++;
			if (local_8->timer.w[0] > 3)
			{
				local_8->timer.w[0] = 3;
			}
			local_8->counter.f += 0.015f;
			if (local_8->counter.f >= 1.0f)
			{
				FreeTask(tp);
				return;
			}
			break;
	}
	dispWa_new(tp);
}

// FUNCTION: SADX 0x0061ee70
void dispWa_new(struct task *tp)
{
	struct taskwk *local_30g;
	struct NJS_ARGB argb;
	float local_2c;
	local_30g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	local_2c = 1.0 - local_30g->counter.f * 1.7999999523162842;
	if (local_2c < -0.800000011920929)
	{
		local_2c = -0.800000011920929;
	}
	argb = getARGB(local_30g->smode, 1.0 - local_30g->counter.f, local_2c);
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	njPushMatrix(0);
	njTranslateV(0, &local_30g->pos);
	___njDrawSprite3D(&sprite_particle_waka, local_30g->timer.w[0], 0x32);
	njPopMatrix(1);
	argb.b = 0.0;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = argb.r;
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x0061efd0
struct NJS_ARGB getARGB(int colormode, float alpha, float rate_color)
{
	struct NJS_ARGB local_18;

	local_18.a = alpha;
	switch (colormode)
	{
		case 0:
			local_18.r = 1.0f;
			local_18.b = rate_color;
			local_18.g = rate_color;
			break;
		case 1:
			local_18.r = rate_color;
			local_18.b = rate_color;
			local_18.g = 1.0f;
			break;
		case 2:
			local_18.r = rate_color;
			local_18.b = 1.0f;
			local_18.g = rate_color;
			break;
		case 3:
			local_18.r = 1.0f;
			local_18.b = 1.0f;
			local_18.g = 1.0f;
			break;
		case 4:
			local_18.r = 1.0f;
			local_18.b = rate_color;
			local_18.g = 1.0f;
			break;
		case 5:
			local_18.r = 1.0f;
			local_18.b = 1.0f;
			local_18.g = rate_color;
			break;
		case 6:
			local_18.r = rate_color;
			local_18.b = 1.0f;
			local_18.g = 1.0f;
			break;
		default:
			local_18.r = 0.5f;
			local_18.b = 0.7f;
			local_18.g = 1.0f;
			break;
	}
	return local_18;
}
