#include "decls.h"
long Eggrob_MakeXYZHitBuf(struct xyyzzxsdwstr *ans, struct NJS_POINT3 *pos, float rad);
void ___njSetTexture(struct NJS_TEXLIST *texlist);
void Eggrob_RPunchShadow(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
extern struct taskwk *playertwp[8];
extern struct NJS_SPRITE sprite_er_hatena;
void ___njColorBlendingMode(int tgt, int mode);
void ___njSetTexture(struct NJS_TEXLIST *texlist);
void ___njDrawSprite3D(struct NJS_SPRITE *sp, int n, unsigned long atr);
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);
void ___njColorBlendingMode(int tgt, int mode);
void ___njSetTexture(struct NJS_TEXLIST *texlist);
void ___njDrawSprite3D(struct NJS_SPRITE *sp, int n, unsigned long atr);
extern int loop_count;
void DisplayerEggrob_HatenaDisplay(struct task *tp);
extern struct PL_ACTION eggrob_action[];
void FUN_00610af0();
void FUN_006155e0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2);
extern struct mtnjvwk er_mwk;
extern float DAT_05edeec8;
extern long erevrp_flg;
extern long visi_flg;
extern long eyesball_flg;
extern float DAT_05eded6c;
extern struct NJS_TEXLIST texlist_eggrob;
extern long lockon_flg;
extern struct obj object_eggrob_a_er_ra4[1];
extern struct obj object_eggrob_a_er_ra5[1];
extern struct obj object_eggrob_a_er_ra6[1];
extern struct obj object_eggrob_a_er_ra7[1];
extern struct obj object_eggrob_a_j_er_head[1];
extern struct obj object_eggrob_a_chn9_1[1];
extern float tmpfn;
extern short ssStageNumber;
extern short ssActNumber;
extern float damage_rate;
void FUN_00610a30(struct task *param_1);
extern float DAT_05eded84;
extern float DAT_05eded88;
extern float DAT_05eded8c;
extern struct erinflstr erinfl;
extern struct NJS_POINT3 erevrp_tgt;
extern struct NJS_POINT3 DAT_05edecac;

// FUNCTION: SADX 0x00610640
void Eggrob_Infl_BlindToAmy()
{
	erinfl.blindflag = 1;
}

// STUB: SADX 0x00610650
void FUN_00610650(int *param_1)
{
}

// STUB: SADX 0x00610680
struct task *Eggrob_GenerateEggrob(struct erctrlstr *cmd)
{
	return (struct task *)0;
}

// FUNCTION: SADX 0x006109b0
void Eggrob_Init(struct task *tp)
{
	CCL_Init(tp, (struct CCL_INFO *)&eggrob_ci_info, 2, 3);
	tp->dest = Eggrob_Destruct;
	tp->disp = Eggrob_Display;
	if (((ssStageNumber << 8) | ssActNumber) == 0x302)
	{
		createMirrorTask(tp);
	}
	tp->exec = Eggrob;
	damage_rate = 0.0f;
	FUN_00610a30(tp);
	Eggrob_BeamInit();
}

// FUNCTION: SADX 0x00610a30
void FUN_00610a30(struct task *param_1)
{
	struct taskwk *local_8;
	local_8 = param_1->twp;
	if (playertwp[0] == 0)
		return;
	er_mwk.mtnmode = 0;
	er_mwk.plactptr = eggrob_action;
	er_mwk.action = 0x14;
	er_mwk.reqaction = er_mwk.action;
	er_mwk.workp = &DAT_05eded6c;
	local_8->btimer = 0;
	local_8->ang.x = 0;
	local_8->ang.z = 0;
	object_eggrob_a_chn9_1[0].ang[1] = 0;
	object_eggrob_a_j_er_head[0].ang[2] = 0x8000;
	eyesball_flg = 0;
	visi_flg = 0;
	*(unsigned long *)((char *)local_8->cwp->info + 0x34) |= 0x10;
	DAT_05edeec8 = 0.0f;
	FUN_00610af0();
}

// FUNCTION: SADX 0x00610af0
void FUN_00610af0()
{
	erinfl.blindflag = 0;
	DAT_05eded84 = 0.0f;
	DAT_05eded88 = 0.0f;
	DAT_05eded8c = 0.0f;
}

// FUNCTION: SADX 0x00610b20
void Eggrob_Destruct(struct task *tp)
{
	Eggrob_ResetStatus(tp->twp);
}

// FUNCTION: SADX 0x00610b40
void Eggrob_ResetStatus(struct taskwk *twp)
{
	twp->btimer = 0;
	twp->value.f = 1.0f;
	*(unsigned long *)((char *)twp->cwp->info + 0x34) |= 0x10;
	lockon_flg = 0;
	object_eggrob_a_chn9_1[0].ang[1] = 0;
	object_eggrob_a_j_er_head[0].ang[2] = 0x8000;
	object_eggrob_a_er_ra4[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra5[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra6[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra7[0].evalflags &= 0xfffffff7;
}

// FUNCTION: SADX 0x00612b50
void FUN_00612b50(short param_1, float param_2)
{
	er_mwk.reqaction = param_1;
	tmpfn = param_2;
	er_mwk.start_frame = param_2;
}

// STUB: SADX 0x00612b80
int FUN_00612b80(float param_1)
{
	return (int)0;
}

// STUB: SADX 0x00612c20
void Eggrob_CheckColli(struct task *tp)
{
}

// STUB: SADX 0x00612ec0
long Eggrob_MakeXYZHitBuf(struct xyyzzxsdwstr *ans, struct NJS_POINT3 *pos, float rad)
{
	return (long)0;
}

// STUB: SADX 0x00613130
long Eggrob_FindAmy(struct task *tp)
{
	return (long)0;
}

// STUB: SADX 0x00613350
void Eggrob_EyesBall(struct task *tp)
{
}

// STUB: SADX 0x00613680
float FUN_00613680(float *param_1)
{
	return (float)0;
}

// STUB: SADX 0x00613710
void Eggrob_Display(struct task *tp)
{
}

// STUB: SADX 0x00613a80
void Eggrob_BeamInit()
{
}

// STUB: SADX 0x006145a0
float FUN_006145a0(struct NJS_POINT3 *param_1, const struct NJS_POINT3 *param_2)
{
	return (float)0;
}

// STUB: SADX 0x00614db0
long Eggrob_RPunchInit(struct task *tp)
{
	return (long)0;
}

// STUB: SADX 0x00615570
void FUN_00615570()
{
}

// STUB: SADX 0x006155e0
void FUN_006155e0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2)
{
}

// FUNCTION: SADX 0x00615a00
void Eggrob_RPunchCollision(struct NJS_POINT3 *chkpos, float rad)
{
	struct xyyzzxsdwstr clbuf;
	if (Eggrob_MakeXYZHitBuf(&clbuf, chkpos, rad) == 0)
	{
		return;
	}
	if (clbuf.hit[0].findflag == 1 && chkpos->x - clbuf.hit[0].onpos < rad)
	{
		chkpos->x = clbuf.hit[0].onpos + rad;
	}
	if (clbuf.hit[1].findflag == 1 && clbuf.hit[1].onpos - chkpos->x < rad)
	{
		chkpos->x = clbuf.hit[1].onpos - rad;
	}
	if (clbuf.hit[4].findflag == 1 && chkpos->z - clbuf.hit[4].onpos < rad)
	{
		chkpos->z = clbuf.hit[4].onpos + rad;
	}
	if (clbuf.hit[5].findflag == 1 && clbuf.hit[5].onpos - chkpos->z < rad)
	{
		chkpos->z = clbuf.hit[5].onpos - rad;
	}
	if (clbuf.hit[2].findflag == 1 && chkpos->y - clbuf.hit[2].onpos < rad)
	{
		chkpos->y = clbuf.hit[2].onpos + rad;
	}
	if (clbuf.hit[3].findflag == 1 && clbuf.hit[3].onpos - chkpos->y < rad)
	{
		chkpos->y = clbuf.hit[3].onpos - rad;
	}
}

// STUB: SADX 0x00615f90
void Eggrob_RPunchShadow(struct task *tp)
{
}

// FUNCTION: SADX 0x006160a0
void DisplayerEggrob_FindDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	njPushMatrix(0);
	FUN_0067d830(0, local_8->pos.x, local_8->pos.y + 9.0f, local_8->pos.z);
	___njSetTexture(&texlist_eggrob);
	___njDrawSprite3D(&sprite_er_hirame, (unsigned long)local_8->counter.w[0], 0x30);
	njPopMatrix(1);
}

// STUB: SADX 0x00616150
void Eggrob_FindDisplay(struct task *tp)
{
}

// FUNCTION: SADX 0x00616210
void DisplayerEggrob_HatenaDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	njPushMatrix(0);
	FUN_0067d830(0, local_8->pos.x, (float)(local_8->pos.y + 8.0), local_8->pos.z);
	___njSetTexture(&texlist_eggrob);
	___njDrawSprite3D(&sprite_er_hatena, (unsigned long)local_8->counter.w[0], 0x30);
	njPopMatrix(1);
}

// STUB: SADX 0x006162c0
void Eggrob_HatenaDisplay(struct task *tp)
{
}

// STUB: SADX 0x00616350
void Eggrob_ShindohaWave(struct task *tp)
{
}

// STUB: SADX 0x00616560
void DisplayerEggrob_ShindohaWave(struct task *tp)
{
}

// STUB: SADX 0x00616650
long EggrobForEvent0_RP_Set(struct NJS_POINT3 *tgt)
{
	return (int)0;
}

// FUNCTION: SADX 0x006166a0
void EggrobForEvent0(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	CCL_Init(tp, (struct CCL_INFO *)&eggrob_ci_info, 2, 2);
	SetEventWork(local_8);
	PInitialize(local_8->counter.b[0], tp);
	texLoadTexturePvmFile("EGGROB", &texlist_eggrob);
	local_8->scl.z = 0.0f;
	local_8->scl.y = 0.0f;
	local_8->scl.x = 0.0f;
	damage_rate = 0.0f;
	er_mwk.mtnmode = 0;
	er_mwk.plactptr = eggrob_action;
	er_mwk.action = 0x14;
	er_mwk.reqaction = er_mwk.action;
	er_mwk.workp = &DAT_05eded6c;
	object_eggrob_a_chn9_1[0].ang[1] = 0;
	object_eggrob_a_j_er_head[0].ang[2] = 0x8000;
	eyesball_flg = 0;
	visi_flg = 0;
	*(unsigned long *)((char *)local_8->cwp->info + 0x34) |= 0x10;
	DAT_05edeec8 = 0.0f;
	local_8->timer.l = 0xb4;
	local_8->mode = 5;
	Eggrob_BeamInit();
	erevrp_flg = 0;
	tp->dest = EggrobForEvent0_Destruct;
	tp->exec = EggrobForEvent0_Exe;
}

// FUNCTION: SADX 0x006167d0
void EggrobForEvent0_Destruct(struct task *tp)
{
	object_eggrob_a_chn9_1[0].ang[1] = 0;
	object_eggrob_a_j_er_head[0].ang[2] = 0x8000;
	object_eggrob_a_er_ra4[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra5[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra6[0].evalflags &= 0xfffffff7;
	object_eggrob_a_er_ra7[0].evalflags &= 0xfffffff7;
	PDestruct(tp->twp->counter.b[0]);
}

// FUNCTION: SADX 0x00616f90
void EggrobForEvent0_RP_0(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	lockon_flg = 1;
	DAT_05edecac = erevrp_tgt;
	CreateElementalTask(2, 6, Eggrob_LockOnCursor);
	local_8->timer.l = 0xb4;
	er_mwk.reqaction = 9;
	local_8->mode = 0x12;
	PSetMotion(&er_mwk);
	local_8->value.f = 1.0f;
	Eggrob_Display(tp);
	Shadow(local_8, 1.8f);
	tp->exec = EggrobForEvent0_RP_1;
}

// STUB: SADX 0x00617040
void EggrobForEvent0_RP_1(struct task *tp)
{
}
