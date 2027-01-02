#include "decls.h"
#include "ghmath.h"
#include <stdlib.h>
extern struct NJS_MODEL DAT_05a7fd5c;
extern int loop_count;
extern struct NJS_MODEL DAT_05a8005c;
extern struct NJS_MODEL DAT_05a80684;
extern struct CCL_INFO relbox_switch_colli_info[1];
extern void relbox_switch_exec(struct task *task_p);
extern void relbox_switch_draw(struct task *task_p);
extern void relbox_switch_end(struct task *task_p);
extern long CCL_Init(struct task *tp, struct CCL_INFO *info, long nbInfo, unsigned char id);
extern struct task *releasebox_task_p;
extern long set_flag;
extern void (*DAT_0099613c[4])(struct task *);
void FUN_005abd00(struct task *param_1);
void relbox_exec_broken(struct task *param_1);
void relbox_crush_init(struct task *param_1);
void FUN_005ac1a0(struct task *param_1);
struct relbox_crushwk *FUN_005ac400(struct NJS_MODEL *param_1);
int FUN_005ac490(struct NJS_MODEL *param_1);
int FUN_005ac4e0(struct NJS_MESHSET *param_1);
struct relbox_crushwk *relbox_crush_mesh2data(struct NJS_MODEL *param_1, struct NJS_MESHSET *param_2, struct relbox_crushwk *param_3, long *param_4);
void FUN_005ac8b0(struct NJS_POINT3 *param_1);
void FUN_005ac3c0(struct task *param_1);
void relbox_player_hold(unsigned char param_1, struct NJS_POINT3 *param_2);

// FUNCTION: SADX 0x005aba60
long GetReleaseBoxOpenID()
{
	struct taskwk *local_8;

	if (releasebox_task_p != 0)
	{
		local_8 = releasebox_task_p->twp;
		return (signed char)local_8->btimer;
	}
	else
	{
		return -2;
	}
}

// FUNCTION: SADX 0x005aba90
void InitReleaseBox()
{
	releasebox_task_p = 0;
	set_flag = 0;
}

// FUNCTION: SADX 0x005abab0
void ObjectReleaseBox(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	if (UNKNOWN_CONDITION)
	{
		releasebox_task_p = 0;
		return;
	}
	local_8->counter.l = 0;
	local_8->btimer = 0xff;
	CCL_Init(task_p, relbox_colli_info, 5, 4);
	*(int *)((char *)local_8 + 0x30) = (int)CreateChildTask(2, relbox_switch_init, task_p);
	relbox_switch_init((struct task *)*(int *)((char *)local_8 + 0x30));
	if (UNKNOWN_CONDITION)
	{
		local_8->mode = 3;
		*(signed char *)*(int *)((char *)*(int *)((char *)local_8 + 0x30) + 0x20) = 3;
	}
	if (FUN_004c39c0(task_p) == 0)
	{
		releasebox_task_p = task_p;
		releasebox_pos = local_8->pos;
		set_flag = 1;
	}
	task_p->exec = relbox_exec;
	task_p->disp = relbox_draw;
	task_p->dest = relbox_end;
	task_p->exec = relbox_exec;
}

// FUNCTION: SADX 0x005abbb0
struct task *IsReleaseBoxActive()
{
	return releasebox_task_p;
}

// FUNCTION: SADX 0x005abbc0
void relbox_exec(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	if (FUN_004c39c0(task_p) == 0)
	{
		LoopTaskC(task_p);
	}
	DAT_0099613c[local_8->mode](task_p);
	relbox_draw(task_p);
	EntryColliList(local_8);
}

// FUNCTION: SADX 0x005abc20
void relbox_exec_normal(struct task *task_p)
{
	CheckRangeOut(task_p);
}

// FUNCTION: SADX 0x005abc40
void relbox_exec_crush_init(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	local_8->mode++;
	relbox_crush_init(param_1);
	FUN_005ac8b0(&local_8->pos);
	SleepTimer();
	PadReadOffP(0xff);
	*(int *)((char *)local_8 + 0x2c) = 60;
}

// FUNCTION: SADX 0x005abca0
void relbox_exec_crush_loop(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (--*(int *)((char *)local_8 + 0x2c) == 0)
	{
		local_8->mode++;
		FUN_005abd00(param_1);
	}
	relbox_exec_broken(param_1);
}

// FUNCTION: SADX 0x005abd00
void FUN_005abd00(struct task *param_1)
{
	if (EV_CheckCansel() == 0)
	{
		SetFinishAction();
	}
	if (UNKNOWN_CONDITION)
	{
		if (param_1->ocp != 0)
		{
			SetBroken(param_1);
		}
	}
	dsPlay_oneshot(0x301, 0, 0, 0);
}

// FUNCTION: SADX 0x005abd40
void relbox_exec_broken(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (local_8->counter.ptr != 0)
	{
		FUN_005ac1a0(param_1);
	}
}

// FUNCTION: SADX 0x005abd70
void relbox_draw(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (Uint16)local_8->ang.y);
	}
	if (local_8->mode == 0)
	{
		___dsDrawModel(&DAT_05a8005c);
	}
	else
	{
		if (local_8->counter.l != 0)
		{
			relbox_crush_draw(task_p);
		}
	}
	___dsDrawModel(&DAT_05a80684);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005abe10
void relbox_end(struct task *task_p)
{
	FUN_005ac3c0(task_p);
	releasebox_task_p = 0;
}

// FUNCTION: SADX 0x005abe30
void relbox_switch_init(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	local_8->mode = 0;
	CCL_Init(task_p, relbox_switch_colli_info, 1, 4);
	task_p->disp = relbox_switch_draw;
	task_p->dest = relbox_switch_end;
	task_p->exec = relbox_switch_exec;
}

// FUNCTION: SADX 0x005abe80
void relbox_switch_exec(struct task *task_p)
{
	struct taskwk *local_10;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_8g = task_p->twp;
	if (FUN_004c39c0(task_p) == 0)
	{
		local_ci = task_p->ptp->twp;
		if (local_8g->mode >= 1 || (signed char)(local_ci->btimer = (unsigned char)relbox_switch_test_riding(task_p)) >= 0)
		{
			if (local_8g->mode == 0)
			{
				PadReadOffP(0xff);
				PClearSpeed(playermwp[0], GetPlayerWorkPointer(0));
				PClearSpeed(playermwp[1], GetPlayerWorkPointer(1));
				local_8g->mode = 1;
				dsPlay_oneshot(0xd, 0, 0, 0);
			}
			local_8g->counter.f += -0.25f;
			if (local_8g->counter.f < -3.0f)
			{
				local_8g->counter.f = -3.0f;
				if (local_8g->mode == 1)
				{
					local_10 = task_p->ptp->twp;
					if (local_10->mode < 1)
					{
						local_10->mode = 1;
					}
					local_8g->mode = 2;
					VibShot((signed char)local_10->btimer, 0);
				}
			}
		}
		else
		{
			relbox_player_hold(0, &local_8g->pos);
		}
		local_8g->pos.y = task_p->ptp->twp->pos.y + local_8g->counter.f;
	}
	EntryColliList(local_8g);
	relbox_switch_draw(task_p);
}

// FUNCTION: SADX 0x005ac000
long relbox_switch_test_riding(struct task *task_p)
{
	struct NJS_POINT3 player_pos;
	struct taskwk *local_14;
	int local_10;
	int local_ci;
	struct NJS_POINT3 *local_8g;

	local_14 = task_p->twp;
	local_8g = &local_14->pos;
	local_ci = GetPlayerNumber() == 2;
	for (local_10 = 0; local_10 <= local_ci; local_10++)
	{
		if (GetPlayerPosition((unsigned char)local_10, 0, &player_pos, 0) != 0 && FUN_00477c00(&player_pos.x, &local_8g->x) < 144.0f && local_8g->y + 27.0f < player_pos.y && local_8g->y + 27.0f + 2.6f > player_pos.y)
		{
			return local_10;
		}
	}
	return -1;
}

// FUNCTION: SADX 0x005ac0e0
void relbox_switch_draw(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	ds_DrawModelClip(&DAT_05a7fd5c, 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005ac130
void relbox_switch_end(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->ptp->twp;
	*(int *)((char *)local_8 + 0x30) = 0;
}

// FUNCTION: SADX 0x005ac150
void relbox_crush_init(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	local_8->counter.ptr = FUN_005ac400(&DAT_05a8005c);
	local_8->timer.f = 255.0f;
	local_8->smode = 1;
	local_8->wtimer = 120;
}

// FUNCTION: SADX 0x005ac1a0
void FUN_005ac1a0(struct task *param_1)
{
	int local_10;
	struct taskwk *local_ci;
	struct relbox_crushwk *local_8g;

	local_ci = param_1->twp;
	local_8g = (struct relbox_crushwk *)local_ci->counter.ptr;
	if (local_ci->smode == 1)
	{
		local_10 = local_8g->parts_num;
		do
		{
			njAddVector(&local_8g->pos, &local_8g->spd);
			local_8g->spd.y -= 0.021777777f;
			local_8g->ang.x += local_8g->ang_spd;
			local_8g++;
		} while (--local_10 != 0);
		local_ci->timer.f -= 1.0583333f;
		if ((short)--local_ci->wtimer == 0)
		{
			local_ci->smode = 2;
			FUN_005ac3c0(param_1);
		}
	}
}

// FUNCTION: SADX 0x005ac270
void relbox_crush_draw(struct task *task_p)
{
	int local_38g;
	union NJS_COLOR local_34l[3];
	int local_24;
	int local_20;
	struct taskwk *local_1c;
	struct relbox_crushwk *local_18;
	struct NJS_POINT3COL p3col;

	local_1c = task_p->twp;
	local_18 = (struct relbox_crushwk *)local_1c->counter.ptr;
	local_24 = local_18->parts_num;
	local_20 = -1;
	for (local_38g = 0; local_38g < 3; local_38g++)
	{
		local_34l[local_38g].argb.a = (unsigned char)local_1c->timer.f;
		local_34l[local_38g].argb.b = 0xff;
		local_34l[local_38g].argb.g = 0xff;
		local_34l[local_38g].argb.r = 0xff;
	}
	p3col.col = local_34l;
	p3col.num = 3;
	do
	{
		if (local_20 != local_18->tex_num)
		{
			local_20 = local_18->tex_num;
			___njSetTextureNum(local_20);
		}
		njPushMatrix(0);
		njTranslateV(0, &local_18->pos);
		njRotateXYZ(0, local_18->ang.x, local_18->ang.y, local_18->ang.z);
		p3col.tex = local_18->tex_uv;
		p3col.p = local_18->vert;
		___njDrawTriangle3D(&p3col, 3, 0x80000060);
		njPopMatrix(1);
		local_18++;
	} while (--local_24 != 0);
}

// FUNCTION: SADX 0x005ac3c0
void FUN_005ac3c0(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (local_8->counter.l != 0)
	{
		Free(local_8->counter.ptr);
		local_8->counter.l = 0;
	}
}

// FUNCTION: SADX 0x005ac400
struct relbox_crushwk *FUN_005ac400(struct NJS_MODEL *param_1)
{
	int local_1c;
	struct NJS_MODEL *local_18;
	struct NJS_MESHSET *local_14;
	struct relbox_crushwk *local_10;
	struct relbox_crushwk *local_ci;
	long local_8g;

	local_8g = FUN_005ac490(param_1);
	local_ci = 0;
	local_10 = (struct relbox_crushwk *)MAlloc(local_8g * sizeof(struct relbox_crushwk));
	if (local_10 != 0)
	{
		local_18 = &DAT_05a8005c;
		local_1c = local_18->nbMeshset;
		local_14 = local_18->meshsets;
		local_ci = local_10;
		do
		{
			local_10 = relbox_crush_mesh2data(local_18, local_14, local_10, &local_8g);
			local_14++;
		} while (--local_1c != 0);
	}
	return local_ci;
}

// FUNCTION: SADX 0x005ac490
int FUN_005ac490(struct NJS_MODEL *param_1)
{
	int local_10;
	int local_cj;
	struct NJS_MESHSET *local_8g;

	local_8g = param_1->meshsets;
	local_cj = 0;
	local_10 = param_1->nbMeshset;
	do
	{
		local_cj += FUN_005ac4e0(local_8g);
		local_8g++;
	} while (--local_10 != 0);
	return local_cj;
}

// FUNCTION: SADX 0x005ac4e0
int FUN_005ac4e0(struct NJS_MESHSET *param_1)
{
	int local_14;
	int local_10;
	short *local_ci;
	int local_8g;

	local_10 = 0;
	local_8g = param_1->nbMesh;
	local_ci = param_1->meshes;
	do
	{
		local_14 = (*local_ci & 0x3fff) - 2;
		local_10 += local_14;
		local_ci += local_14 + 3;
	} while (--local_8g != 0);
	return local_10;
}

// FUNCTION: SADX 0x005ac540
struct relbox_crushwk *relbox_crush_mesh2data(struct NJS_MODEL *param_1, struct NJS_MESHSET *param_2, struct relbox_crushwk *param_3, long *param_4)
{
	float local_3c;
	long local_38i;
	int local_34m;
	struct NJS_POINT3 *local_30g;
	int local_2c;
	struct NJS_POINT3 local_28g;
	int local_18;
	int local_14;
	int local_10;
	short *local_ci;
	union NJS_COLOR *local_8g;

	local_10 = param_2->nbMesh;
	local_ci = param_2->meshes;
	local_8g = param_2->vertuv;
	local_14 = param_1->mats[param_2->type_matId & 0x3fff].attr_texId & 0x1fffffff;
	do
	{
		local_18 = (*local_ci & 0x3fff) - 2;
		local_ci++;
		do
		{
			local_30g = param_3->vert;
			local_28g.x = 0.0f;
			local_28g.y = 0.0f;
			local_28g.z = 0.0f;
			for (local_2c = 0; local_2c < 3; local_2c++)
			{
				local_34m = local_ci[local_2c];
				UNKNOWN_VECTOR_COPY_MACRO(local_30g[local_2c], param_1->points[local_34m]);
				njAddVector(&local_28g, &local_30g[local_2c]);
			}
			UNKNOWN_VECTOR_MULTIPLE_MACRO(param_3->pos, local_28g, 0.33333334f);
			local_3c = (float)(rand() / 32768.0) * 0.005f + 0.005f;
			local_38i = (long)((float)(rand() / 32768.0) * 364.0f + 182.0f);
			UNKNOWN_VECTOR_MULTIPLE_MACRO(param_3->spd, local_28g, local_3c);
			param_3->ang_spd = local_38i;
			local_2c = 3;
			do
			{
				njSubVector(local_30g, &param_3->pos);
				local_30g++;
			} while (--local_2c != 0);
			param_3->ang.z = 0;
			param_3->ang.y = 0;
			param_3->ang.x = 0;
			param_3->tex_uv = local_8g;
			param_3->tex_num = local_14;
			param_3->parts_num = *param_4;
			(*param_4)--;
			param_3++;
			local_ci++;
			local_8g++;
		} while (--local_18 != 0);
		local_ci += 2;
	} while (--local_10 != 0);
	return param_3;
}

// FUNCTION: SADX 0x005ac7d0
void relbox_player_hold(unsigned char param_1, struct NJS_POINT3 *param_2)
{
	struct NJS_POINT3 local_30i;
	struct Angle3 local_24;
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	GetPlayerPosition(param_1, 0, &local_30i, &local_24.x);
	local_ci = local_30i.x - param_2->x;
	local_14 = local_30i.z - param_2->z;
	if (local_ci * local_ci + local_14 * local_14 > 144.0f || param_2->y + 27.0f > local_30i.y || param_2->y + 27.0f + 30.0f < local_30i.y)
	{
		PadReadOnP(param_1);
		return;
	}
	PadReadOffP(param_1);
	local_10 = njSin(local_24.y);
	local_8g = njCos(local_24.y);
}

// FUNCTION: SADX 0x005ac8b0
void FUN_005ac8b0(struct NJS_POINT3 *param_1)
{
	float local_14;
	float local_10;
	int local_ci;
	long local_8g;

	local_ci = 3;
	local_8g = 0;
	do
	{
		local_14 = njSin(local_8g);
		local_10 = njCos(local_8g);
		local_8g += 0x5555;
		CreateAnimal(0, local_14 * 8.5f + param_1->x, param_1->y + 1.5f, local_10 * 8.5f + param_1->z);
	} while (--local_ci != 0);
}
