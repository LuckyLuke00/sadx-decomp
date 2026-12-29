#include "decls.h"
extern struct CUSTOM_OBJ panel_model[];
extern struct CUSTOM_OBJ DAT_05a92154;
void FUN_005b6f80(struct task *param_1);
void FUN_005b6820();
void FUN_005b6f80(struct task *param_1);
void FUN_005b6a60(struct task *param_1);
void FUN_005b6940();
void FUN_005b6f80(struct task *param_1);
extern float DAT_05edbfd4;
extern float DAT_05edbfd8;
extern float DAT_05edbfdc;
void FUN_005b69e0();
void FUN_005b6f80(struct task *param_1);
extern long RandomRingNum;
extern struct ITEM_MANAGER manager_data;
extern float explosion_r;
void itemBoxManager(struct task *tp);
extern struct OBJECT_ITEMBOX_AIR_DATA *itembox_air_data;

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

// STUB: SADX 0x005b6290
void *FUN_005b6290()
{
	return (void *)0;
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

// STUB: SADX 0x005b6360
void itemDraw(struct obj *obj)
{
}

// STUB: SADX 0x005b64a0
void itembox_airCollisitonBefore(struct task *tp)
{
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

// STUB: SADX 0x005b67b0
void itemBoxManager(struct task *tp)
{
}

// STUB: SADX 0x005b6820
void FUN_005b6820(void)
{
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

// STUB: SADX 0x005b69e0
void FUN_005b69e0()
{
}

// STUB: SADX 0x005b6a60
void FUN_005b6a60(struct task *param_1)
{
}

// STUB: SADX 0x005b6f50
void ItemBox_Explosion(struct NJS_POINT3 *pos)
{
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
		_vec.x = pos->x - DAT_05edbfd4;
		_vec.y = pos->y - DAT_05edbfd8;
		_vec.z = pos->z - DAT_05edbfdc;
		if (njScalor(&_vec) < explosion_r)
			return 1;
	}
	return 0;
}

// STUB: SADX 0x005b7060
void itemDisp_itembox(struct task *tp)
{
}
