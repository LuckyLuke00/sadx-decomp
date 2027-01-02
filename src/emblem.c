#include <math.h>
#include "decls.h"
#include "SteamManager.h"
struct NJS_SPRITE;
struct NJS_ARGB;
struct NJS_TEXLIST;
struct NJS_TEXANIM;
struct _SC_NUMBERS;
struct SAVE_DATA;
extern short ssStageNumber;
extern short ssActNumber;
extern struct NJS_TEXLIST texlist_get_emblem[];
extern void dispGetEmblem(struct task *);
extern void destGetEmblem(struct task *);
extern long NeonuLoadTexture(struct NJS_TEXLIST *);
extern struct task *CreateElementalTask(unsigned short, long, void (*)(struct task *));
extern void ADX_Close();
extern struct task *ADXTaskInit();

extern long ulGlobalMode;
extern int GB_vmsdisable;
extern unsigned char SaveReady;
extern unsigned char gu8flgPlayingMetalSonic;
extern int loop_count;
extern struct taskwk *playertwp[8];
extern struct taskwk *camera_twp;
extern struct SAVE_DATA SaveData[3];
extern struct _SC_NUMBERS emblem_num;

void FUN_0055de60(struct _SC_NUMBERS *);
static void Exec(struct task *);
static void Disp(struct task *);

// FUNCTION: SADX 0x0049e0a0
void GetEmblem(struct SAVE_DATA *psd, long no)
{
	long local_8g = no / 8;
	long local_cg = 1 << (no % 8);

	*((char *)psd + local_8g + 0x240) |= local_cg;
	if (ulGlobalMode == 5 || ulGlobalMode == 10)
	{
		if (GB_vmsdisable == 0)
		{
			SaveReady = 1;
		}
		else
		{
			CreateSaveData();
		}
	}
	CheckEmbleAchievement(psd);
}

// FUNCTION: SADX 0x0049e130
long GetTotalNumberEmblem(struct SAVE_DATA *psd)
{
	int local_14 = 0;
	unsigned char *local_ci = (unsigned char *)psd + 0x240;
	int local_8g;
	unsigned char local_dg;

	for (local_8g = 0x11; local_8g > 0; local_8g--)
	{
		local_dg = *local_ci;
		while (local_dg)
		{
			if (local_dg & 1)
			{
				local_14++;
			}
			local_dg = local_dg >> 1;
		}
		local_ci++;
	}
	return local_14;
}

// FUNCTION: SADX 0x0049e1a0
int FUN_0049e1a0(int param_1)
{
	if (param_1 >= 5)
	{
		param_1--;
	}
	if (param_1 >= 2)
	{
		param_1--;
	}
	return param_1 + 0x6f;
}

// FUNCTION: SADX 0x0049e1d0
long GetEmblemNumberofStageClear(long chara, long stage, long level)
{
	long local_10 = 0;
	long local_8g;
	unsigned short local_cj;

	if (stage == 0)
	{
		local_10 = 100;
		local_10 += level * 5;
	}
	else if (stage <= 14)
	{
		for (local_8g = 0; local_8g < chara + 1; local_8g++)
		{
			if (chara == local_8g)
			{
				local_cj = 0xffff >> (15 - stage);
				local_cj &= em_stage_table[local_8g];
			}
			else
			{
				local_cj = em_stage_table[local_8g];
			}
			while (local_cj)
			{
				if (local_cj & 1)
				{
					local_10++;
				}
				local_cj = local_cj >> 1;
			}
		}
		local_10--;
		local_10 += level * 32;
	}
	else if (stage > 0x22 && stage <= 0x26)
	{
		local_10 = stage + 0x3d;
		local_10 += level * 5;
	}
	else if (stage == 0x27 || stage == 0x28 || stage == 0x29)
	{
		local_10 = 0x6a;
		local_10 += level;
	}
	return local_10;
}

// FUNCTION: SADX 0x0049e2f0
void GetEmblemofEnding(struct SAVE_DATA *psd, long chara)
{
	GetEmblem(psd, FUN_0049e1a0(chara));
}

// FUNCTION: SADX 0x0049e310
long CheckEmblemofEnding(struct SAVE_DATA *psd, long chara)
{
	return FUN_0049d410((int)psd, FUN_0049e1a0(chara));
}

// FUNCTION: SADX 0x0049e330
long CheckEmblemofStageClear(struct SAVE_DATA *psd, long chara, long stage, long level)
{
	if (!gu8flgPlayingMetalSonic)
	{
		return FUN_0049d410((int)psd, GetEmblemNumberofStageClear(chara, stage, level));
	}
	else
	{
		return 1 << FUN_0049f2a0(stage, level) & SaveData[0].M_emblem;
	}
}

// FUNCTION: SADX 0x0049e390
void GetEmblemofStageClear(struct SAVE_DATA *psd, long chara, long stage, long level)
{
	int local_10;
	int local_ci;
	int local_8g;

	if (gu8flgPlayingMetalSonic == 0)
	{
		GetEmblem(psd, GetEmblemNumberofStageClear(chara, stage, level));
	}
	else
	{
		SaveData[0].M_emblem |= 1 << FUN_0049f2a0(stage, level);
		local_8g = 0;
		for (local_ci = 1; local_ci <= 10; local_ci++)
		{
			for (local_10 = 0; local_10 <= 2; local_10++)
			{
				if ((1 << FUN_0049f2a0(local_ci, local_10) & SaveData[0].M_emblem) != 0)
				{
					local_8g++;
				}
			}
		}
		if (local_8g >= 30)
		{
			STEAM::StatsAchievementsManager::FUN_00418a40()->FUN_00419040(13);
		}
	}
}

// FUNCTION: SADX 0x0049e470
void ObjectEmblem(struct task *tp)
{
 signed char local_9;
 struct taskwk *local_8g=tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (0 != CheckEditMode())
	{
		local_8g->counter.ptr = object_o_emblm_emblm;
		local_8g->ang.y += local_8g->ang.x;
		dispEmblem(tp);
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110007, "> POSITION");
			njPrintC(0x110008, "> POSITION");
			njPrintC(0x110009, "> POSITION");
			njPrintC(0x110010, "> ROT RATE");
			njPrintC(0x110011, ">");
			njPrintC(0x110012, ">");
			njPrintC(0x110013, "> ID (0-3):");
			if (local_8g->scl.x >= 3.0f)
			{
				njPrintC(0x1d0013, "3");
			}
			else if (2.0f <= local_8g->scl.x)
			{
				njPrintC(0x1d0013, "2");
			}
			else if (local_8g->scl.x >= 1.0f)
			{
				njPrintC(0x1d0013, "1");
			}
			else
			{
				njPrintC(0x1d0013, "0");
			}
			njPrintC(0x110014, ">");
			njPrintC(0x110015, ">");
		}
		return;
	}

 switch(local_8g->mode)
 {
 case 0:
  switch(((ssStageNumber<<8)|ssActNumber)>>8)
  {
  default: local_8g->value.l=0x76; break;
  case 0x1d:
  case 0x1e:
  case 0x1f: local_8g->value.l=0x7a; break;
  case 0x21:
  case 0x22: local_8g->value.l=0x7e; break;
  }
  if(local_8g->scl.x>=3.0) local_8g->value.l+=3;
  else if(local_8g->scl.x>=2.0) local_8g->value.l+=2;
  else if(local_8g->scl.x>=1.0) local_8g->value.l++;
  if(FUN_0049d410((int)SaveData,local_8g->value.l)) local_8g->mode=2;
  else local_8g->mode=1;
  local_8g->counter.ptr=object_o_emblm_emblm;
  tp->disp=dispEmblem;
  tp->dest=FUN_0049e8b0;
  CCL_Init(tp,(struct CCL_INFO *)cci_emblem,1,6);
  SET_COLLI_RANGE(local_8g->cwp,5.0f);
  break;
 case 1:
  if((local_8g->cwp->flag&1) && local_8g->cwp->hit_cwp->id==0)
  {
   local_9=local_8g->cwp->hit_cwp->mytask->twp->counter.b[0];
   VibShot(local_9,4);
   GetEmblem(SaveData,local_8g->value.l);
   local_8g->mode=2;
   FUN_0049e8d0(&local_8g->pos);
  }
  local_8g->ang.y+=local_8g->ang.x;
  dispEmblem(tp);
  EntryColliList(local_8g);
  break;
 case 2: DeadOut(tp); break;
 }
}

// FUNCTION: SADX 0x0049e830
void dispEmblem(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;

	if (loop_count)
	{
		return;
	}
	___njSetTexture(&texlist_emblem);
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y)
	{
		njRotateY(0, (Uint16)local_8->ang.y);
	}
	late_DrawObjectMesh((struct obj *)local_8->counter.ptr, 0);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0049e8b0
void FUN_0049e8b0(struct task *param_1)
{
	FreeTask(param_1);
}

// FUNCTION: SADX 0x0049e8d0
struct task *FUN_0049e8d0(struct NJS_POINT3 *param_1)
{
	struct task *local_8 = CreateElementalTask(2, 3, ObjectGetEmblem);

	if (local_8)
	{
		local_8->twp->mode = 0;
		local_8->twp->pos.x = param_1->x;
		local_8->twp->pos.y = param_1->y;
		local_8->twp->pos.z = param_1->z;
		if (playertwp[0]->flag & 1)
		{
			PadReadOff();
		}
		return local_8;
	}
	return 0;
}

// FUNCTION: SADX 0x0049e950
void ObjectGetEmblem(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;

	local_8->ang.x = 0;
	local_8->ang.z = 0;
	local_8->mode = 0;
	local_8->counter.f = 0.0f;
	local_8->wtimer = 0;
	local_8->value.l = 0;
	local_8->timer.f = 0.0f;
	local_8->scl.x = 1.0f;
	if (playertwp[0]->flag & 1)
	{
		PadReadOff();
	}
	emblem_num.pos.x = ScreenRaitoX * 320.0;
	emblem_num.pos.y = ScreenRaitoY * 370.0;
	emblem_num.scl = ScreenRaitoX * 2.5;
	tp->exec = Exec;
	tp->disp = Disp;
}

// FUNCTION: SADX 0x0049ea10
static void Exec(struct task *tp)
{
	struct taskwk *local_8g = tp->twp;
	float local_10m;
	float local_cj;
	float local_18;
	float local_14;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (playertwp[0]->flag & 1)
	{
		PadReadOff();
	}
	switch (local_8g->mode)
	{
	case 0:
		local_8g->mode = 1;
		local_8g->wtimer = 0;
		local_8g->value.l = GetTotalNumberEmblem(SaveData);
		dsPlay_oneshot(12, 0, 0, 0);
		break;
	case 1:
		local_8g->wtimer++;
		if (local_8g->wtimer > 0x2d)
		{
			local_8g->wtimer = 0;
			local_8g->mode = 2;
		}
		local_10m = camera_twp->pos.x - local_8g->pos.x;
		local_cj = camera_twp->pos.z - local_8g->pos.z;
		local_8g->ang.y = (long)(atan2((double)local_10m, (double)local_cj) * 65536.0 / 6.283184);
		emblem_num.value = local_8g->value.l;
		FUN_0055de60(&emblem_num);
		break;
	case 2:
		local_8g->wtimer++;
		if (local_8g->wtimer == 12)
		{
			local_8g->wtimer = 0;
			emblem_num.color = -1;
		}
		else if (local_8g->wtimer == 6)
		{
			emblem_num.color = 0x3fffffff;
		}
		FUN_0055de60(&emblem_num);
		local_8g->counter.f -= 0.02f;
		if (local_8g->counter.f <= -1.0)
		{
			local_8g->counter.f = -1.0f;
			local_8g->mode = 3;
			if (isCheckGGApper_Emblem())
			{
				InitGGMessage();
			}
			else
			{
				PadReadOn();
				FreeTask(tp);
			}
		}
		else
		{
			local_18 = camera_twp->pos.x - local_8g->pos.x;
			local_14 = camera_twp->pos.z - local_8g->pos.z;
			local_8g->ang.y = (long)(atan2((double)local_18, (double)local_14) * 65536.0 / 6.283184);
			local_8g->scl.x += 0.08f;
		}
		break;
	case 3:
		if (!isGGMessageEnable())
		{
			PadReadOn();
			FreeTask(tp);
		}
		break;
	}
	Disp(tp);
}

// FUNCTION: SADX 0x0049ec90
static void Disp(struct task *tp)
{
	struct taskwk *local_cg = tp->twp;
	float local_8g = local_cg->scl.x;

	___njSetTexture(&texlist_emblem);
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	SetMaterial(local_cg->counter.f, 0.0f, 0.0f, 0.0f);
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	if (local_cg->ang.y)
	{
		njRotateY(0, (Uint16)local_cg->ang.y);
	}
	FUN_0067d2d0(0, local_8g, local_8g, local_8g);
	late_DrawObjectMesh(object_o_emblm_emblm, 0);
	njPopMatrix(1);
	ResetMaterial();
	LoadConstantAttr();
}

// FUNCTION: SADX 0x0049ed70
struct task *InitGetEmblem()
{
	struct task *local_8;

	if (gu8flgPlayingMetalSonic)
	{
		return 0;
	}
	local_8 = CreateElementalTask(2, 6, dispGetEmblem);
	if (local_8)
	{
		ADX_Close();
		NeonuLoadTexture(texlist_get_emblem);
		ADXTaskInit();
		local_8->twp->wtimer = 0;
		*((char *)local_8->twp) = 0;
		local_8->twp->pos.x = 320.0f;
		local_8->twp->pos.y = 256.0f;
		*(void **)((char *)local_8 + 0x18) = destGetEmblem;
		return local_8;
	}
	return 0;
}

// FUNCTION: SADX 0x0049ee00
void dispGetEmblem(struct task *tp)
{
	struct NJS_SPRITE spr;
	struct NJS_ARGB argb;
	struct taskwk *local_2ci = tp->twp;
	float local_44i;
	float local_40k;
	float local_48;
	float local_4cg;
	if (0 > score_display)
	{
		return;
	}
	if (0 != EV_CheckCansel())
	{
		FreeTask(tp);
		return;
	}
	switch (local_2ci->mode)
	{
	case 0:
		if (local_2ci->wtimer++ <= 40)
		{
			return;
		}
		local_2ci->scl.x = 1.0f;
		local_2ci->scl.y = 1.0f;
		local_2ci->scl.z = 1.0f;
		local_2ci->mode = 1;
		local_2ci->wtimer = 30;
		PadReadOff();
		dsPlay_oneshot(12, 0, 0, 0);
		local_2ci->value.l = GetTotalNumberEmblem(SaveData);
		emblem_sc.value = local_2ci->value.l - 1;
		emblem_sc.pos.x = ScreenRaitoX * 272.0f;
		emblem_sc.pos.y = 336.0f * ScreenRaitoY;
		emblem_sc.scl = 2.0f * ScreenRaitoX;
		if (emblem_sc.value > 9)
		{
			emblem_sc.pos.x = ScreenRaitoX * 272.0f + 8.0;
		}
		if (emblem_sc.value > 99)
		{
			emblem_sc.pos.x = ScreenRaitoX * 272.0f + 16.0f;
		}
		break;
	case 1:
		if (--local_2ci->wtimer <= 0)
		{
			local_2ci->mode = 2;
			local_2ci->wtimer = 120;
			emblem_sc.value = local_2ci->value.l;
			if (emblem_sc.value > 9)
			{
				emblem_sc.pos.x = ScreenRaitoX * 272.0f + 8.0;
			}
			if (emblem_sc.value > 99)
			{
				emblem_sc.pos.x = ScreenRaitoX * 272.0f + 16.0f;
			}
		}
		break;
	case 2:
		if (--local_2ci->wtimer <= 0)
		{
			local_2ci->mode = 3;
		}
		if (local_2ci->wtimer % 30 < 15)
		{
			emblem_sc.color = -1;
		}
		else
		{
			emblem_sc.color = 0x3fffffff;
		}
		break;
	case 3:
		local_2ci->scl.z = local_2ci->scl.z - 0.025f;
		if (local_2ci->scl.z <= 0.0 || EV_CheckCansel())
		{
			PadReadOn();
			FreeTask(tp);
			return;
		}
		break;
	}
	if (!loop_count)
	{
		spr.tlist = texlist_get_emblem;
		spr.tanim = anim_get_emblem;
		spr.sx = local_2ci->scl.x * ScreenRaitoX;
		spr.sy = local_2ci->scl.y * ScreenRaitoY;
		spr.p.x = local_2ci->pos.x * ScreenRaitoX;
		spr.p.y = local_2ci->pos.y * ScreenRaitoY;
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		___njSetTexture(texlist_get_emblem);
		local_44i = ScreenRaitoX * 640.0f;
		local_40k = 480.0f * ScreenRaitoY;
		late_DrawBoxFill2D(0.0f, 0.0f, local_44i, local_40k, 22047.998f, 0xbb080808, 1);
		argb.a = local_2ci->scl.z;
		argb.r = argb.g = argb.b = 1.0f;
		___njSetConstantMaterial(&argb);
		local_48 = -0.001f;
		if (local_48 >= -3.0f)
		{
			if (local_48 < 12048.0f)
			{
				local_48 += 22048.0f;
			}
		}
		late_DrawSprite2D(&spr, 0, local_48, 0x22, 4);
		local_4cg = -0.001f;
		if (-3.0f <= local_4cg)
		{
			if (local_4cg < 12048.0f)
			{
				local_4cg += 22048.0f;
			}
		}
		late_DrawSprite2D(&spr, 1, local_4cg, 0x22, 4);
		ResetMaterial();
		emblem_sc.color = ((unsigned long)(local_2ci->scl.z * 255.0) << 24 | 0x00ffffff) & emblem_sc.color;
		FUN_0055de60(&emblem_sc);
	}
}

// FUNCTION: SADX 0x0049f280
void destGetEmblem(struct task *tp)
{
	late_ReleaseTexture(texlist_get_emblem);
}

// FUNCTION: SADX 0x0049f2a0
unsigned char FUN_0049f2a0(int param_1, int param_2)
{
	unsigned char local_5 = (param_1 - 1) * 3 + param_2;
	return local_5;
}
