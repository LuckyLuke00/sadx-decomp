#include "decls.h"
extern struct CUSTOM_OBJ panel_model[];
extern struct CUSTOM_OBJ DAT_05a92154;
void FUN_005b6f80(struct task *param_1);
void FUN_005b6820();
void FUN_005b6f80(struct task *param_1);
void FUN_005b6a60(struct task *param_1);
void FUN_005b6940();
void FUN_005b6f80(struct task *param_1);
extern struct NJS_POINT3 DAT_05edbfd4;
void FUN_005b69e0();
void FUN_005b6f80(struct task *param_1);
extern long RandomRingNum;
extern struct ITEM_MANAGER manager_data;
extern float explosion_r;
void itemBoxManager(struct task *tp);
extern struct OBJECT_ITEMBOX_AIR_DATA *itembox_air_data;
extern struct NJS_TEXANIM DAT_00996d98;
extern struct NJS_TEXANIM DAT_00996db0;
extern int DAT_0263ef70[];
extern struct NJS_TEXLIST DAT_05a79098;

// FUNCTION: SADX 0x005b5df0
void PutItem_ItemBoxAir(struct NJS_POINT3 *putpos, long putItem)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(0xf, 3, ObjectItemboxAir);
	local_8g = local_cg->twp;
	local_8g->pos = *putpos;
	local_8g->scl.x = (float)putItem;
}

// FUNCTION: SADX 0x005b5e40
void ObjectItemboxAir(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	itembox_air_data = (struct OBJECT_ITEMBOX_AIR_DATA *)tp->awp->work.ul[0];
	if (itembox_air_data != 0)
	{
		if ((int)local_8->scl.x < 0)
		{
			local_8->scl.x = 8.0f;
		}
		else if ((int)local_8->scl.x >= 9)
		{
			local_8->scl.x = 0.0f;
		}
		if (local_8->mode != 0)
		{
			itembox_air_data->item = (unsigned int)local_8->scl.x;
		}
	}
	if (FUN_004c39c0(tp) != 0)
	{
		if (local_8->mode == 0)
		{
			local_8->mode++;
			tp->awp->work.ul[0] = (unsigned long)FUN_005b6290();
			tp->dest = savepointExit;
			tp->disp = itembox_airDisplay;
		}
		itembox_air_data = (struct OBJECT_ITEMBOX_AIR_DATA *)tp->awp->work.ul[0];
		itembox_airDisplay(tp);
		itemDisp_itembox(tp);
		return;
	}
	switch (local_8->mode)
	{
	case 0:
		local_8->mode = 1;
		tp->awp->work.ul[0] = (unsigned long)FUN_005b6290();
		if (tp->mwp != 0)
		{
			Free(tp->mwp);
		}
		tp->mwp = (struct motionwk *)CAlloc(1, 0x23c);
		itembox_air_data = (struct OBJECT_ITEMBOX_AIR_DATA *)tp->awp->work.ul[0];
		tp->dest = savepointExit;
		tp->disp = itembox_airDisplay;
		CCL_Init(tp, cci_itembox_air, 1, 2);
		itembox_air_data->scale = 1.0f;
		if (((ssStageNumber << 8 | ssActNumber) & 0xff00) != 0x2300 && tp->ocp != 0)
		{
			SetNoRevive(tp);
		}
		return;
	case 1:
		itembox_airDisplay(tp);
		itembox_airCollisitonBefore(tp);
		FUN_005b6680((int)tp);
		return;
	case 2:
		itembox_airDisplay(tp);
		FUN_005b66a0((int)tp);
		return;
	case 3:
		itembox_airDisplay(tp);
		return;
	}
	if (tp->ocp != 0)
	{
		DeadOut(tp);
		return;
	}
	FreeTask(tp);
}

// FUNCTION: SADX 0x005b60c0
void itembox_airDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (dsCheckViewV(&local_8->pos, 20.0f) == 0)
	{
		return;
	}
	itembox_air_data = (struct OBJECT_ITEMBOX_AIR_DATA *)tp->awp->work.ptr[0];
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	SetRegularTexture();
	if (local_8->mode == 1 || local_8->mode == 0)
	{
		FUN_0067d2d0(0, itembox_air_data->timer, itembox_air_data->timer, itembox_air_data->timer);
		DrawCustomObject_wz((struct obj *)&DAT_05a92154, &panel_model[0]);
	}
	else
	{
		FUN_0067d2d0(0, itembox_air_data->scale, itembox_air_data->scale, itembox_air_data->scale);
		SaveConstantAttr();
		OnConstantAttr(0, 0x100000);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		SetMaterial(-(itembox_air_data->scale - 1.0) * 0.25, 0.0, 0.0, 0.0);
		DrawCustomObject_wz((struct obj *)&DAT_05a92154, &panel_model[0]);
		ResetMaterial();
		LoadConstantAttr();
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b6290
void *FUN_005b6290()
{
	unsigned int local_10;
	void *local_ci;
	void *local_8g;

	local_8g = MAlloc(0x20);
	local_ci = local_8g;
	for (local_10 = 0; local_10 < 0x20; local_10++)
	{
		*(signed char *)((char *)local_ci + local_10) = 0;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005b62e0
void sphereDraw(struct obj *obj)
{
	struct NJS_ARGB argb;

	SaveControl3D();
	njControl3D(0x20);
	argb.b = -(itembox_air_data->scale - 1.0) * 0.25;
	argb.g = argb.b;
	argb.r = argb.g;
	___njSetConstantMaterial(&argb);
	late_DrawObject(obj, 4);
	LoadControl3D();
}

// FUNCTION: SADX 0x005b6360
void itemDraw(struct obj *obj)
{
	struct NJS_MODEL *local_cg;
	struct NJS_MATERIAL *local_8g;

	if (loop_count == 0)
	{
		local_cg = (struct NJS_MODEL *)late_alloca(0x2c);
		local_8g = (struct NJS_MATERIAL *)late_alloca(0x14);
		if (local_cg == 0 || local_8g == 0)
		{
			return;
		}
		*local_cg = *obj->model;
		*local_8g = *obj->model->mats;
		local_cg->mats = local_8g;
		if (gu8flgPlayingMetalSonic == 0)
		{
			item_info[6].texture_id = levelup_texture[GetPlayerNumber()];
		}
		else
		{
			item_info[6].texture_id = 0x62;
		}
		local_cg->mats->attr_texId = item_info[itembox_air_data->item].texture_id;
		njTranslateEx((struct NJS_POINT3 *)obj->pos);
		if (obj->ang[2] != 0)
		{
			njRotateZ(0, (unsigned short)obj->ang[2]);
		}
		if (obj->ang[0] != 0)
		{
			njRotateX(0, (unsigned short)obj->ang[0]);
		}
		if (itembox_air_data->panel_ang != 0)
		{
			njRotateY(0, (unsigned short)itembox_air_data->panel_ang);
		}
		___dsDrawModel(local_cg);
	}
}

// FUNCTION: SADX 0x005b64a0
void itembox_airCollisitonBefore(struct task *tp)
{
	struct NJS_POINT3 _pos;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	itembox_air_data->timer += 0.05f;
	if (itembox_air_data->timer > 1.0f)
	{
		itembox_air_data->timer = 1.0f;
	}
	else
	{
		return;
	}
	if ((local_8g->cwp->flag & 1) != 0 && (local_8g->cwp->hit_cwp->id == 0 || local_8g->cwp->hit_cwp->id == 1))
	{
		local_8g->mode = 2;
		_pos = local_8g->pos;
		_pos.y += 15.0f;
		CreateSnow(&_pos, &DAT_009c610c, 1.2f);
		if (item_info[itembox_air_data->item].effect_func != 0 && (local_8g->cwp->hit_cwp->mytask == GetPlayerTaskPointer(0) || GetPlayerNumber() == 6 || GetPlayerNumber() == 7 || GetPlayerNumber() == 0 || (GetPlayerCharacterName(1) == 2 && GetPlayerCharacterName(0) == 0) || (GetPlayerCharacterName(0) == 2 && GetPlayerCharacterName(1) != 0)))
		{
			item_info[itembox_air_data->item].effect_func(local_8g);
			EntryItemBoxPanel(itembox_air_data->item);
		}
		E102KillCursor(tp);
		FreeColliWork(local_8g);
		CCL_Init(tp, (struct CCL_INFO *)panel_model, 1, 4);
		return;
	}
	EntryColliList(local_8g);
}

// FUNCTION: SADX 0x005b6680
void FUN_005b6680(int param_1)
{
	itembox_air_data->panel_ang += 0x222;
}

// FUNCTION: SADX 0x005b66a0
void FUN_005b66a0(int param_1)
{
	itembox_air_data->scale = itembox_air_data->scale + 0.20000000298023224;
	if (itembox_air_data->scale >= 5.0)
	{
		itembox_air_data->scale = 5.0f;
		*(char *)(*(int *)(param_1 + 0x20)) = 4;
	}
}

// FUNCTION: SADX 0x005b66f0
void InitItemBoxManager()
{
	struct task *local_8;

	local_8 = CreateElementalTask(2, 3, itemBoxManager);
	local_8->disp = FUN_005b6a60;
	local_8->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
	manager_data.current_list = 0;
	manager_data.mode = 0;
	explosion_r = -1.0f;
}

// FUNCTION: SADX 0x005b6740
void EntryItemBoxPanel(long panel)
{
	manager_data.itemdata[manager_data.current_list].item_list = panel;
	manager_data.itemdata[manager_data.current_list].item_pos = -60.0f;
	manager_data.itemdata[manager_data.current_list].scale = 2.0f;
	manager_data.itemdata[manager_data.current_list].random_ring = RandomRingNum;
	manager_data.current_list = manager_data.current_list + 1;
	manager_data.mode = 1;
}

// FUNCTION: SADX 0x005b67b0
void itemBoxManager(struct task *tp)
{
	switch (manager_data.mode)
	{
		break;
	case 1:
		FUN_005b6820();
		FUN_005b6a60(tp);
		break;
	case 2:
		FUN_005b6940();
		FUN_005b6a60(tp);
		break;
	case 3:
		FUN_005b69e0();
		FUN_005b6a60(tp);
	}
	FUN_005b6f80(tp);
}

// FUNCTION: SADX 0x005b6820
void FUN_005b6820()
{
	float local_10;
	int local_ci;
	int local_8g;

	local_8g = 0;
	for (local_ci = 0; local_ci < manager_data.current_list; local_ci++)
	{
		manager_data.itemdata[local_ci].item_pos += 30.0f;
		local_10 = (manager_data.current_list - 1) * 80.0f / 2.0f + 320.0f - local_ci * 80.0f;
		if (manager_data.itemdata[local_ci].item_pos >= local_10)
		{
			manager_data.itemdata[local_ci].item_pos = local_10;
			local_8g++;
		}
		manager_data.itemdata[local_ci].scale += 0.2f;
		if (manager_data.itemdata[local_ci].scale > 2.0f)
		{
			manager_data.itemdata[local_ci].scale = 2.0f;
		}
	}
	if (local_8g == manager_data.current_list)
	{
		manager_data.mode = 2;
		manager_data.counter = 0;
	}
}

// FUNCTION: SADX 0x005b6940
void FUN_005b6940()
{
	int local_8;
	for (local_8 = 0; local_8 < manager_data.current_list; local_8++)
	{
		manager_data.itemdata[local_8].scale += 0.20000000298023224;
		if (manager_data.itemdata[local_8].scale > 2.0)
			manager_data.itemdata[local_8].scale = 2.0;
	}
	manager_data.counter++;
	if (manager_data.counter > 0x3c)
	{
		manager_data.counter = 0x3c;
		manager_data.mode = 3;
	}
}

// FUNCTION: SADX 0x005b69e0
void FUN_005b69e0()
{
	int local_8;

	for (local_8 = 0; local_8 < manager_data.current_list; local_8++)
	{
		manager_data.itemdata[local_8].scale = 2.0f * manager_data.counter * 0.016666668f;
	}
	if (--manager_data.counter == 0)
	{
		manager_data.current_list = 0;
		manager_data.mode = 0;
	}
}

// FUNCTION: SADX 0x005b6a60
void FUN_005b6a60(struct task *param_1)
{
	int local_8;

	for (local_8 = 0; local_8 < manager_data.current_list; local_8++)
	{
		FUN_005b6ad0(manager_data.itemdata[local_8].item_list, manager_data.itemdata[local_8].item_pos, manager_data.itemdata[local_8].scale, manager_data.itemdata[local_8].random_ring);
	}
}

// FUNCTION: SADX 0x005b6ad0
void FUN_005b6ad0(int param_1, float param_2, float param_3, int param_4)
{
	float local_64;
	float local_60;
	float local_5cm;
	float local_58g;
	float local_54m;
	struct NJS_TEXANIM *local_50p;
	struct NJS_SPRITE local_4cu;
	struct NJS_TEXANIM *local_2ch;
	struct NJS_SPRITE local_28r;

	local_2ch = (struct NJS_TEXANIM *)late_alloca(0x14);
	if (param_1 == 4)
	{
		switch (param_4)
		{
		case 5:
			param_1 = 2;
			break;
		case 0xa:
			param_1 = 3;
		}
	}
	if (local_2ch == 0)
	{
		return;
	}
	*local_2ch = DAT_00996db0;
	if (gu8flgPlayingMetalSonic == 0)
	{
		item_info[6].texture_id = levelup_texture[GetPlayerNumber()];
	}
	else
	{
		item_info[6].texture_id = 0x62;
	}
	local_2ch->texid = (short)item_info[param_1].texture_id;
	local_28r.tlist = &DAT_05a79098;
	local_28r.tanim = local_2ch;
	local_28r.sx = param_3 * ScreenRaitoX;
	local_28r.sy = param_3 * ScreenRaitoY;
	local_28r.ang = 0;
	local_28r.p.x = param_2 * ScreenRaitoX;
	local_28r.p.y = ScreenRaitoY * 370.0f;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	if (ulGlobalMode == 0xa && GetMiClearStatus() != 0)
	{
		return;
	}
	local_54m = -1.002f;
	if (local_54m >= -3.0f && local_54m < 12048.0f)
	{
		local_54m += 22048.0f;
	}
	late_DrawSprite2D(&local_28r, 0, local_54m, 0x22, 4);
	if (param_1 == 4)
	{
		local_50p = (struct NJS_TEXANIM *)late_alloca(0x14);
		if (local_50p == 0)
		{
			ResetMaterial();
			return;
		}
		*local_50p = DAT_00996d98;
		local_4cu.p.x = (float)(param_2 - 1.0f) * ScreenRaitoX;
		local_4cu.p.y = ScreenRaitoY * 372.0f;
		local_4cu.sx = param_3 * ScreenRaitoX;
		local_4cu.sy = param_3 * ScreenRaitoY;
		local_4cu.ang = 0;
		local_4cu.tlist = &DAT_05a79098;
		local_4cu.tanim = local_50p;
		switch (param_4)
		{
		case 0x28:
			local_50p->u1 = 0;
			local_50p->v1 = 0;
			local_50p->u2 = 0x7f;
			local_50p->v2 = 0x7f;
			local_58g = -1.002f;
			if (local_58g >= -3.0f && local_58g < 12048.0f)
			{
				local_58g += 22048.0f;
			}
			late_DrawSprite2D(&local_4cu, 0, local_58g, 0x22, 4);
			break;
		case 0x14:
			local_50p->u1 = 0;
			local_50p->v1 = 0x80;
			local_50p->u2 = 0x7f;
			local_50p->v2 = 0xff;
			local_5cm = -1.002f;
			if (local_5cm >= -3.0f && local_5cm < 12048.0f)
			{
				local_5cm += 22048.0f;
			}
			late_DrawSprite2D(&local_4cu, 0, local_5cm, 0x22, 4);
			break;
		case 0xf:
			local_50p->u1 = 0x80;
			local_50p->v1 = 0;
			local_50p->u2 = 0xff;
			local_50p->v2 = 0x7f;
			local_60 = -1.002f;
			if (local_60 >= -3.0f && local_60 < 12048.0f)
			{
				local_60 += 22048.0f;
			}
			late_DrawSprite2D(&local_4cu, 0, local_60, 0x22, 4);
			break;
		default:
			local_50p->u1 = 0x80;
			local_50p->v1 = 0x80;
			local_50p->u2 = 0xff;
			local_50p->v2 = 0xff;
			local_64 = -1.002f;
			if (local_64 >= -3.0f && local_64 < 12048.0f)
			{
				local_64 += 22048.0f;
			}
			late_DrawSprite2D(&local_4cu, 0, local_64, 0x22, 4);
		}
	}
	ResetMaterial();
}

// FUNCTION: SADX 0x005b6f50
void ItemBox_Explosion(struct NJS_POINT3 *pos)
{
	DAT_05edbfd4 = *pos;
	explosion_r = 10.0f;
}

// FUNCTION: SADX 0x005b6f80
void FUN_005b6f80(struct task *param_1)
{
	if (explosion_r >= 0.0f)
	{
		explosion_r = explosion_r + 10.0;
		if (explosion_r > 500.0)
		{
			explosion_r = -1.0f;
		}
	}
}

// FUNCTION: SADX 0x005b6fd0
long CheckItemExplosion(struct NJS_POINT3 *pos)
{
	struct NJS_POINT3 _vec;
	if (explosion_r >= 0.0)
	{
		_vec.x = pos->x - DAT_05edbfd4.x;
		_vec.y = pos->y - DAT_05edbfd4.y;
		_vec.z = pos->z - DAT_05edbfd4.z;
		if (njScalor(&_vec) < explosion_r)
			return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005b7060
void itemDisp_itembox(struct task *tp)
{
	unsigned int local_8;

	local_8 = (int)tp->twp->scl.x;
	if ((int)local_8 < 0)
	{
		return;
	}
	else if (local_8 >= 9)
	{
		return;
	}
	njPrintC(0x110013, "-> ITEM NUMBER ");
	njPrintC(0x140014, (char *)DAT_0263ef70[local_8]);
}
