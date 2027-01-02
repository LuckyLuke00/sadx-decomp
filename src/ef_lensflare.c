#include "decls.h"
#include "___now/___draw.h"
extern struct NJS_SPRITE sprite_lensflare;
void FUN_005b5aa0(...);
static void LensFlareExecutor(struct task *tp);
void LensFlareExecutor(struct task *tp);

// FUNCTION: SADX 0x005e00f0
void EffectLensFlare(struct task *tp)
{
	struct NJS_SPRITE *local_8;
	local_8 = &sprite_lensflare;
	tp->exec = LensFlareExecutor;
	tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
}

// PLACEHOLDER: UNKNOWN_DRAW_SPRITE_INLINE: likely an inline function, since the texture number and the depth lie below the bytes that the call of ___njUnitVector reserves in DrawLensFlare.
static __inline void UNKNOWN_DRAW_SPRITE_INLINE(NJS_SPRITE *param_1, int param_2, float param_3, unsigned long param_4, int param_5)
{
	if (param_3 >= -3.0f && param_3 < 12048.0f)
	{
		param_3 += 22048.0f;
	}
	late_DrawSprite2D(param_1, param_2, param_3, param_4, param_5);
}

// FUNCTION: SADX 0x005e0120
void DrawLensFlare(struct NJS_POINT3 *pos)
{
	float local_90o;
	float local_8co;
	struct lens_info *local_88j;
	float local_84i;
	float local_80p;
	NJS_MATRIX local_7c;
	struct NJS_POINT3 local_3cj;
	struct NJS_POINT3 local_30i;
	struct NJS_POINT2 lpos2;
	struct taskwk *local_1cm;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_1cm = camera_twp;
	if (loop_count != 0)
	{
		return;
	}
	local_30i.x = pos->x - local_1cm->pos.x;
	local_30i.y = pos->y - local_1cm->pos.y;
	local_30i.z = pos->z - local_1cm->pos.z;
	___njUnitVector(&local_30i);
	local_3cj.x = 0.0f;
	local_3cj.y = 0.0f;
	local_3cj.z = -1.0f;
	njUnitMatrix(&local_7c);
	if (local_1cm->ang.y != 0)
	{
		njRotateY(&local_7c, (unsigned short)local_1cm->ang.y);
	}
	if (local_1cm->ang.x != 0)
	{
		njRotateX(&local_7c, (unsigned short)local_1cm->ang.x);
	}
	njCalcVector(&local_7c, &local_3cj, &local_18);
	local_8g = njInnerProduct(&local_18, &local_30i);
	if (local_8g > 0.0f)
	{
		___njSetTexture(&texlist_lensflare);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 0xa);
		___njFogDisable();
		njProjectScreen(0, pos, &lpos2);
		if (local_8g > 0.99f)
		{
			local_8co = (local_8g - 0.98f) * 50.0f;
			local_8co *= local_8co;
			SetMaterial(local_8co * 0.9f, 1.0f, 1.0f, 1.0f);
			sprite_lensflare.p.x = lpos2.x;
			sprite_lensflare.p.y = lpos2.y;
			sprite_lensflare.sx = local_8co * 20.0f;
			sprite_lensflare.sy = local_8co * 20.0f;
			UNKNOWN_DRAW_SPRITE_INLINE(&sprite_lensflare, 7, -1.0f, 0x22, 4);
		}
		if (local_8g > 0.6f)
		{
			local_8g = (local_8g - 0.6f) * 3.0f;
		}
		else
		{
			local_8g = 0.0f;
		}
		local_8g = local_8g * local_8g * (local_8g * local_8g);
		local_84i = 320.0f - lpos2.x;
		local_80p = 240.0f - lpos2.y;
		SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
		sprite_lensflare.p.x = lpos2.x;
		sprite_lensflare.p.y = lpos2.y;
		sprite_lensflare.sx = 1.0f;
		sprite_lensflare.sy = 1.0f;
		UNKNOWN_DRAW_SPRITE_INLINE(&sprite_lensflare, 0, -1.01f, 0x22, 4);
		local_88j = lens;
		while (local_88j->tex_num != -1)
		{
			local_90o = (1.0f - (1.0f - local_8g) * local_88j->scale_add) * local_88j->scale;
			if (local_90o < 0.0f)
			{
				local_90o = 0.0f;
			}
			SetMaterial(local_8g * local_88j->alpha, 1.0f, 1.0f, 1.0f);
			sprite_lensflare.p.x = local_84i * local_88j->pos + lpos2.x;
			sprite_lensflare.p.y = local_80p * local_88j->pos + lpos2.y;
			sprite_lensflare.sx = local_90o;
			sprite_lensflare.sy = local_90o;
			UNKNOWN_DRAW_SPRITE_INLINE(&sprite_lensflare, local_88j->tex_num, local_88j->depth, 0x22, 4);
			local_88j++;
		}
	}
	___njFogEnable();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
	sprite_lensflare.p.x = 0.0f;
	sprite_lensflare.p.y = 0.0f;
	sprite_lensflare.sx = 1.0f;
	sprite_lensflare.sy = 1.0f;
}

// FUNCTION: SADX 0x005e0600
void LensFlareExecutor(struct task *tp)
{
	DrawLensFlare(&tp->twp->pos);
}

// FUNCTION: SADX 0x005e0620
void CreateLensFlare(struct NJS_POINT3 *pos)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(2, 4, EffectLensFlare);
	if (local_cg != NULL) {
		local_8g = local_cg->twp;
		local_8g->pos = *pos;
	}
}
