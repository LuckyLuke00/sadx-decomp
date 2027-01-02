#include "decls.h"
#include <stdlib.h>
static void Dead_ItemBox(struct task *tp);
extern struct ITEM_INFOMATION item_info[9];
extern unsigned long item_kind;
void ef_random_ring(struct taskwk *twp);
extern struct NJS_POINT3 DAT_009c610c;
extern struct CCL_INFO itembox_colli_info0[1];
static void Draw(struct task *tp);
extern struct NJS_MODEL DAT_05a85e0c;
extern char inWaterSw;
extern short DAT_00997a70[];
extern struct NJS_MODEL DAT_05a851bc;
extern struct NJS_MODEL DAT_05a852d4;
extern struct NJS_MODEL DAT_05a859e8;

static void Normal(struct task *tp);
void ObjectItemBox(struct task *tp);

// FUNCTION: SADX 0x005dd600
void PutItem_ItemBox(struct NJS_POINT3 *putpos, long putItem)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(2, 3, ObjectItemBox);
	local_8g = local_cg->twp;
	local_8g->pos = *putpos;
	local_8g->scl.x = (float)putItem;
	local_cg->dest = Dead_ItemBox;
	local_cg->disp = Draw;
	CCL_Init(local_cg, itembox_colli_info0, 2, 2);
	FUN_005b47c0(local_8g);
	local_8g->scl.z = 0.0f;
	local_cg->mwp = (struct motionwk *)CAlloc(1, 0x23c);
}

// FUNCTION: SADX 0x005dd6a0
void ObjectItemBoxInWater(struct task *tp)
{
	inWaterSw = 1;
	ObjectItemBox(tp);
	inWaterSw = 0;
}

// FUNCTION: SADX 0x005dd6c0
void ObjectItemBox(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (local_8->mode == 0 || local_8->mode == 2 || local_8->mode == 1)
	{
		if (inWaterSw != 0)
		{
			tp->disp = DrawInWater;
		}
		else
		{
			tp->disp = Draw;
		}
	}
	else if (local_8->mode == 3 || local_8->mode == 4)
	{
		tp->disp = Draw_Break;
	}
	if ((int)local_8->scl.x < 0)
	{
		local_8->scl.x = 8.0f;
	}
	else if ((int)local_8->scl.x >= 9)
	{
		local_8->scl.x = 0.0f;
	}
	item_kind = (unsigned long)local_8->scl.x;
	switch (local_8->mode)
	{
	case 0:
		if (tp->ocp != 0)
		{
			SetNoRevive(tp);
		}
		tp->dest = Dead_ItemBox;
		tp->disp = Draw;
		CCL_Init(tp, itembox_colli_info0, 2, 2);
		FUN_005b47c0(local_8);
		local_8->scl.z = 0.0f;
		tp->mwp = (struct motionwk *)CAlloc(1, 0x23c);
		if ((ssStageNumber << 8 | ssActNumber) == 0x302)
		{
			createMirrorTask(tp);
		}
		if (CheckBroken(tp) != 0)
		{
			local_8->mode = 3;
		}
		break;
	case 1:
		FUN_005dd9a0(local_8);
		break;
	case 2:
		Normal(tp);
		break;
	case 3:
		FUN_005ddbf0(tp);
		break;
	case 4:
	case 5:
		EntryColliList(local_8);
		break;
	case 6:
		Dead_ItemBox(tp);
	default:
		local_8->mode = 0;
	}
	if (local_8->mode == 0 || local_8->mode == 2 || local_8->mode == 1)
	{
		if (inWaterSw != 0)
		{
			DrawInWater(tp);
		}
		else
		{
			Draw(tp);
		}
	}
	else if (local_8->mode == 3 || local_8->mode == 4)
	{
		Draw_Break(tp);
	}
	if (CheckRangeOut(tp) != 0)
	{
		local_8->mode = local_8->mode;
	}
	if (local_8->mode == 2)
	{
		EntryIslandForP(local_8->pos.x, local_8->pos.y, local_8->pos.z, 3.0f);
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005dd9e0
static void Normal(struct task *tp)
{
	struct taskwk *local_cg;
	struct colliwk *local_8g;

	local_cg = tp->twp;
	local_8g = local_cg->cwp->hit_cwp;
	if (CheckEditMode() == 0)
	{
		if (playertwp[0] == 0)
			return;
		if ((local_cg->cwp->flag & 1) != 0)
		{
			if (local_8g->id == 0 || local_8g->id == 1)
			{
				if (local_cg->cwp->my_num == 1)
				{
					local_cg->mode = 3;
					if (local_cg->cwp->hit_cwp->mytask == GetPlayerTaskPointer(0) && (playertwp[0]->flag & 1) == 0)
						SetVelocityP(0, 0.0f, 2.0f, 0.0f);
					else if (local_cg->cwp->hit_cwp->mytask == GetPlayerTaskPointer(1) && (playertwp[0]->flag & 1) == 0)
						SetVelocityP(1, 0.0f, 2.0f, 0.0f);
				}
				if ((local_cg->flag & 4) != 0)
					local_cg->mode = 3;
				if (local_cg->mode == 3 && item_info[item_kind].effect_func != 0)
				{
					if (local_cg->cwp->hit_cwp->mytask == GetPlayerTaskPointer(0)
						|| GetPlayerNumber() == 6
						|| GetPlayerNumber() == 7
						|| GetPlayerNumber() == 0
						|| (GetPlayerCharacterName(1) == 2 && GetPlayerCharacterName(0) == 0)
						|| (GetPlayerCharacterName(0) == 2 && GetPlayerCharacterName(1) != 0))
					{
						item_info[item_kind].effect_func(local_cg);
						EntryItemBoxPanel(item_kind);
					}
				}
			}
		}
		EntryColliList(local_cg);
		local_cg->scl.y += 3.0;
	}
}

// FUNCTION: SADX 0x005ddbf0
void FUN_005ddbf0(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (param_1->ocp != 0)
	{
		if (CheckBroken(param_1) != 0)
		{
			local_8->mode = local_8->mode;
		}
		else
		{
			SetBroken(param_1);
			FUN_005de120(local_8);
		}
	}
	else
	{
		FUN_005de120(local_8);
	}
	E102KillCursor(param_1);
	FreeColliWork(local_8);
	CCL_Init(param_1, itembox_colli_info1, 2, 4);
	local_8->mode = 4;
}

// FUNCTION: SADX 0x005ddc80
static void Draw(struct task *tp)
{
	struct NJS_MODEL *local_14;
	struct NJS_MATERIAL *local_10;
	float local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (gu8flgPlayingMetalSonic == 0)
	{
		item_info[6].texture_id = levelup_texture[GetPlayerNumber()];
	}
	else
	{
		item_info[6].texture_id = 0x62;
	}
	if (dsCheckViewV(&local_8g->pos, 20.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8g->pos);
	if (local_8g->mode != 2)
	{
		local_ci = local_8g->scl.z / 5.0f;
		FUN_0067d2d0(0, local_ci, local_ci, local_ci);
	}
	local_14 = (struct NJS_MODEL *)late_alloca(0x2c);
	local_10 = (struct NJS_MATERIAL *)late_alloca(0x14);
	if (local_14 != 0 && local_10 != 0)
	{
		njPushMatrixEx();
		FUN_0067d830(0, 0.0f, 7.5f, 0.0f);
		UNKNOWN_ROTATE_Y_MACRO(0, (int)(local_8g->scl.y * 65536.0 / 360.0));
		*local_14 = DAT_05a851bc;
		*local_10 = *DAT_05a851bc.mats;
		local_14->mats = local_10;
		item_kind = (unsigned long)tp->twp->scl.x;
		local_14->mats->attr_texId = item_info[item_kind].texture_id;
		___dsDrawModel(local_14);
		njPopMatrixEx();
		late_DrawModel(&DAT_05a85e0c, 5);
		late_DrawModel(&DAT_05a859e8, 5);
		late_DrawModel(&DAT_05a852d4, 5);
	}
	njPopMatrixEx();
}

// FUNCTION: SADX 0x005ddea0
void DrawInWater(struct task *tp)
{
	float local_14;
	struct NJS_MODEL *local_10;
	struct NJS_MATERIAL *local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (gu8flgPlayingMetalSonic == 0)
	{
		item_info[6].texture_id = levelup_texture[GetPlayerNumber()];
	}
	else
	{
		item_info[6].texture_id = 0x62;
	}
	if (dsCheckViewV(&local_8g->pos, 20.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrixEx();
	local_10 = (struct NJS_MODEL *)late_alloca(0x2c);
	local_ci = (struct NJS_MATERIAL *)late_alloca(0x14);
	if (local_10 != 0 && local_ci != 0)
	{
		njTranslateEx(&local_8g->pos);
		if (local_8g->mode != 2)
		{
			local_14 = local_8g->scl.z / 5.0f;
			FUN_0067d2d0(0, local_14, local_14, local_14);
		}
		njPushMatrixEx();
		FUN_0067d830(0, 0.0f, 7.5f, 0.0f);
		UNKNOWN_ROTATE_Y_MACRO(0, (int)(local_8g->scl.y * 65536.0 / 360.0));
		*local_10 = DAT_05a851bc;
		*local_ci = *DAT_05a851bc.mats;
		local_10->mats = local_ci;
		item_kind = (unsigned long)tp->twp->scl.x;
		local_10->mats->attr_texId = item_info[item_kind].texture_id;
		___dsDrawModel(local_10);
		njPopMatrixEx();
		late_z_ofs___ = -17952.0f;
		late_DrawModel(&DAT_05a85e0c, 5);
		late_DrawModel(&DAT_05a859e8, 5);
		late_DrawModel(&DAT_05a852d4, 5);
		late_z_ofs___ = 0.0f;
	}
	njPopMatrixEx();
}

// FUNCTION: SADX 0x005de0d0
void Draw_Break(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	___dsDrawModel(&DAT_05a85e0c);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005de120
void FUN_005de120(struct taskwk *param_1)
{
	struct NJS_POINT3 local_14;

	local_14 = param_1->pos;
	local_14.y += 5.0f;
	CreateSnow(&local_14, &DAT_009c610c, 1.0f);
}

// FUNCTION: SADX 0x005de180
static void Dead_ItemBox(struct task *tp)
{
	if (tp->ocp && 0 < tp->ocp->scUserFlag)
	{
		if (CheckBroken(tp) || 3 == tp->twp->mode || 4 == tp->twp->mode)
		{
			RecCondObj[GetPlayerNumber()][tp->ocp->scUserFlag - 1] = 4;
		}
	}
}

// FUNCTION: SADX 0x005de1f0
void ef_speed(struct taskwk *twp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp->hit_cwp;
	GetSpeedUpP(*(unsigned char *)((char *)local_8->mytask->twp + 8));
	UNKNOWN_ONESHOT_MACRO(0x51b);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de260
void ef_5ring(struct taskwk *twp)
{
	AddNumRing(5);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de2a0
void ef_10ring(struct taskwk *twp)
{
	AddNumRing(0xa);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de2e0
void ef_random_ring(struct taskwk *twp)
{
	RandomRingNum = DAT_00997a70[(int)((float)(rand() / 32768.0) * 6.0f)];
	AddNumRing((unsigned short)RandomRingNum);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de360
void ef_1up(struct taskwk *twp)
{
	AddNumPlayer(1);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de3a0
void ef_muteki(struct taskwk *twp)
{
	GetInvincibleBodyP(0);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de3e0
void ef_baria(struct taskwk *twp)
{
	GetBarrierP(0);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}

// FUNCTION: SADX 0x005de420
void ef_explosion(struct taskwk *twp)
{
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
	ItemBox_Explosion(&twp->pos);
}

// FUNCTION: SADX 0x005de470
void ef_th_baria(struct taskwk *twp)
{
	GetThunderBarrierP(0);
	UNKNOWN_ONESHOT_MACRO(0x51a);
	dsPlay_oneshot(0xb, 0, 0, 0);
}
