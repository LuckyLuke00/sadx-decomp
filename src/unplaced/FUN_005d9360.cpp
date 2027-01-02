#include "decls.h"

extern struct NJS_TEXANIM DAT_02675a58;

// FUNCTION: SADX 0x005d9360
void FUN_005d9360(struct CUSTUM_PRINT_NUMBER *param_1, long param_2, int param_3)
{
	float local_4cg;
	float local_48;
	float local_44;
	float local_40;
	float local_3ch;
	int local_38x;
	int local_34g;
	struct NJS_SPRITE local_30h;
	long local_ci;
	int local_8g;

	local_ci = param_2;
	if (loop_count != 0)
	{
		return;
	}
	___njSetTexture(&texlist_numbers);
	local_30h.tlist = &texlist_numbers;
	local_30h.tanim = &DAT_02675a58;
	local_30h.sx = param_1->scale_x;
	local_30h.sy = param_1->scale_y;
	local_30h.ang = 0;
	local_30h.p.x = param_1->loc_x;
	local_30h.p.y = param_1->loc_y;
	if (local_ci >= 0x186a0)
	{
		local_ci = 0x1869f;
	}
	if (local_ci <= 0)
	{
		local_ci = 0;
	}
	local_8g = 0xa;
	for (local_38x = 0; local_38x < param_3; local_38x++)
	{
		local_8g *= 0xa;
	}
	local_8g--;
	if (local_ci > local_8g)
	{
		local_ci = local_8g;
	}
	if (param_3 >= 5)
	{
		local_34g = local_ci / 0x2710;
		local_3ch = -1.5f;
		if (local_3ch >= -3.0f && local_3ch < 12048.0f)
		{
			local_3ch += 22048.0f;
		}
		late_DrawSprite2D(&local_30h, local_34g, local_3ch, 0x20, 4);
		local_30h.p.x += param_1->add_x;
		local_30h.p.y += param_1->add_y;
	}
	if (param_3 >= 4)
	{
		local_34g = local_ci % 0x2710 / 0x3e8;
		local_40 = -1.501f;
		if (local_40 >= -3.0f && local_40 < 12048.0f)
		{
			local_40 += 22048.0f;
		}
		late_DrawSprite2D(&local_30h, local_34g, local_40, 0x20, 4);
		local_30h.p.x += param_1->add_x;
		local_30h.p.y += param_1->add_y;
	}
	if (param_3 >= 3)
	{
		local_34g = local_ci % 0x3e8 / 0x64;
		local_44 = -1.502f;
		if (local_44 >= -3.0f && local_44 < 12048.0f)
		{
			local_44 += 22048.0f;
		}
		late_DrawSprite2D(&local_30h, local_34g, local_44, 0x20, 4);
		local_30h.p.x += param_1->add_x;
		local_30h.p.y += param_1->add_y;
	}
	if (param_3 >= 2)
	{
		local_34g = local_ci % 0x64 / 0xa;
		local_48 = -1.503f;
		if (local_48 >= -3.0f && local_48 < 12048.0f)
		{
			local_48 += 22048.0f;
		}
		late_DrawSprite2D(&local_30h, local_34g, local_48, 0x20, 4);
		local_30h.p.x += param_1->add_x;
		local_30h.p.y += param_1->add_y;
	}
	if (param_3 >= 1)
	{
		local_34g = local_ci % 0xa;
		local_4cg = -1.504f;
		if (local_4cg >= -3.0f && local_4cg < 12048.0f)
		{
			local_4cg += 22048.0f;
		}
		late_DrawSprite2D(&local_30h, local_34g, local_4cg, 0x20, 4);
	}
}

// FUNCTION: SADX 0x005d96c0
void FUN_005d96c0(struct CUSTUM_PRINT_NUMBER *param_1, int param_2, int param_3)
{
	float local_44;
	struct NJS_SPRITE local_40;
	struct CUSTUM_PRINT_NUMBER local_20g;

	if (loop_count != 0)
	{
		return;
	}
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	local_20g = *param_1;
	FUN_005d9360(&local_20g, param_2, 2);
	local_20g.loc_x = param_1->add_x * 2.0f + local_20g.loc_x;
	___njSetTexture(&texlist_numbers);
	local_40.tlist = &texlist_numbers;
	local_40.tanim = &DAT_02675a58;
	local_40.sx = local_20g.scale_x;
	local_40.sy = local_20g.scale_y;
	local_40.ang = 0;
	local_40.p.x = local_20g.loc_x;
	local_40.p.y = local_20g.loc_y;
	local_44 = -1.5f;
	if (local_44 >= -3.0f && local_44 < 12048.0f)
	{
		local_44 += 22048.0f;
	}
	late_DrawSprite2D(&local_40, 0xa, local_44, 0x20, 4);
	local_20g.loc_x += param_1->add_x;
	FUN_005d9360(&local_20g, param_3, 2);
	ResetMaterial();
}
