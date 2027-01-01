#include "decls.h"
#include <string.h>
#include "ghmath.h"

extern "C" double atan2(double v, double u);
extern struct taskwk *camera_twp;
extern int loop_count;
extern unsigned char seqVars[512];
extern short ssEditorStatus;
extern short ssStageNumber;
extern short ssActNumber;
extern struct taskwk *playertwp[8];
static long hintbox_getwork(struct task *task_p);
static void FUN_0055e510(struct NJS_MODEL *param_1);
static struct NJS_MODEL *FUN_0055e540(void);
static void hintbox_end(struct task *task_p);
void HintMessageStart(const struct HintMessageMemory *data_p);
static struct task *hintbox_monitor_set(struct task *task_p, enum monitor_mode mode);
static long hintbox_test_range(struct task *task_p, float range);
static long hintbox_turn(struct task *task_p);
static struct task *FUN_0055f110(struct task *param_1);
static struct task *FUN_0055f390(struct task *param_1);
static void FUN_0055ea20(struct task *param_1);
static long FUN_0055eaf0(struct task *param_1);
static void FUN_0055f3b0(struct task *param_1);
static void FUN_0055f4f0(void);
static void hintbox_exec(struct task *task_p);
static void hintbox_draw(struct task *task_p);
static void hintbox_exec_wait(struct task *task_p);
static void hintbox_exec_turn(struct task *task_p);
static void hintbox_exec_turn_wait(struct task *task_p);
static void hintbox_exec_message(struct task *task_p);
static void hintbox_exec_turn_back(struct task *task_p);
static void hintbox_monitor_exec(struct task *montask_p);

// PLACEHOLDER: UNKNOWN_HINTBOX_CONDITION: the original tests a value that is always 0 here, so its name is unknown.
#define UNKNOWN_HINTBOX_CONDITION 0

// PLACEHOLDER: UNKNOWN_ADD_POINT_MACRO: likely a macro, since the code is a do-while (0) block that adds x, y and z one by one.
#define UNKNOWN_ADD_POINT_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1)->x = (param_2)->x + (param_3)->x; \
		(param_1)->y = (param_2)->y + (param_3)->y; \
		(param_1)->z = (param_2)->z + (param_3)->z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_SUB_POINT_MACRO: likely a macro, since the code is a do-while (0) block that subtracts x, y and z one by one.
#define UNKNOWN_SUB_POINT_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1)->x = (param_2)->x - (param_3)->x; \
		(param_1)->y = (param_2)->y - (param_3)->y; \
		(param_1)->z = (param_2)->z - (param_3)->z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_SCALE_POINT_MACRO: likely a macro, since the code is a do-while (0) block that scales x, y and z one by one.
#define UNKNOWN_SCALE_POINT_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->x *= (param_2); \
		(param_1)->y *= (param_2); \
		(param_1)->z *= (param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_COPY_MACRO: likely a macro, since the code tests two constants to choose between copies that count in units of 4, 2 or 1 bytes, and keeps the unused result as a ?: does.
#define UNKNOWN_COPY_MACRO(param_1, param_2, param_3, param_4) \
	(sizeof(param_3) % 4 == 0 ? memcpy((param_1), (param_2), (param_4) * (sizeof(param_3) / 4) << 2) : \
	sizeof(param_3) % 2 == 0 ? memcpy((param_1), (param_2), (param_4) * (sizeof(param_3) / 2) << 1) : \
	memcpy((param_1), (param_2), (param_4) * sizeof(param_3)))

// GLOBAL: SADX 0x02601c18
static struct CCL_INFO hintbox_colli_info[1] = {{0, 0, 0x77, 0, 0, {-2.5f, -1.5f, 0.0f}, 7.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0}};

// FUNCTION: SADX 0x0055e2c0
void ObjectHintbox(struct task *task_p)
{
	struct hint_taskwk *local_8g = (struct hint_taskwk *)task_p->twp;
	if (UNKNOWN_HINTBOX_CONDITION)
	{
		return;
	}
	if (ssEditorStatus)
	{
		struct NJS_POINT3 local_18;
		UNKNOWN_ADD_POINT_MACRO(&local_18, &hintbox_colli_info[0].center, &local_8g->pos);
		DispSphere(&local_18, hintbox_colli_info[0].a);
		FUN_0055f4f0();
		return;
	}
	else
	{
		struct HintMessageMemory local_24;
		if (HintMessageInit((long)local_8g->hint_index, &local_24) && hintbox_getwork(task_p))
		{
			struct hint_subwork *local_28;
			struct playerwk *local_2cg;
			*local_8g->data_p = local_24;
			local_8g->mode = 0;
			local_28 = (struct hint_subwork *)task_p->awp;
			local_28->set_ang_y = local_8g->ang.y;
			local_28->trans_y = local_8g->pos.y;
			local_28->colli_height = GetShadowPos(local_8g->pos.x, local_28->trans_y, local_8g->pos.z, &local_8g->ang);
			local_2cg = GetPlayerWorkPointer(0);
			local_28->range = (local_2cg ? local_2cg->p.rad : 0.0f) + 15.0;
			CCL_Init(task_p, hintbox_colli_info, 1, 4);
			task_p->exec = hintbox_exec;
			task_p->disp = hintbox_draw;
			task_p->dest = hintbox_end;
			return;
		}
	}
	DestroyTask(task_p);
}

// FUNCTION: SADX 0x0055e470
static long hintbox_getwork(struct task *task_p)
{
	struct hint_subwork *local_10m = (struct hint_subwork *)CAlloc(1, 0x24);
	struct HintMessageMemory *local_8g = (struct HintMessageMemory *)MAlloc(sizeof(struct HintMessageMemory));
	struct NJS_MODEL *local_cj = FUN_0055e540();
	if (local_10m != 0 && local_8g != 0 && local_cj != 0)
	{
		struct hint_taskwk *local_14 = (struct hint_taskwk *)task_p->twp;
		task_p->awp = (struct anywk *)local_10m;
		local_14->data_p = local_8g;
		local_10m->model_p = local_cj;
		return 1;
	}
	Free(local_10m);
	Free(local_8g);
	FUN_0055e510(local_cj);
	return 0;
}

// FUNCTION: SADX 0x0055e510
static void FUN_0055e510(struct NJS_MODEL *param_1)
{
	if (param_1 != NULL)
	{
		Free(param_1->mats);
		Free(param_1);
	}
}

// FUNCTION: SADX 0x0055e540
static struct NJS_MODEL *FUN_0055e540(void)
{
	struct NJS_MODEL *local_10 = (struct NJS_MODEL *)object_hintbox_body_body[0].model;
	struct NJS_MODEL *local_cj = (struct NJS_MODEL *)MAlloc(sizeof(struct NJS_MODEL));
	struct NJS_MATERIAL *local_8g = (struct NJS_MATERIAL *)MAlloc(local_10->nbMat * sizeof(struct NJS_MATERIAL));
	if (local_cj != 0 && local_8g != 0)
	{
		UNKNOWN_COPY_MACRO(local_cj, local_10, struct NJS_MODEL, 1);
		UNKNOWN_COPY_MACRO(local_8g, local_10->mats, struct NJS_MATERIAL, local_10->nbMat);
		local_cj->mats = local_8g;
		local_8g[10].diffuse.color = 0xff000000;
	}
	else
	{
		Free(local_cj);
		Free(local_8g);
		local_cj = 0;
	}
	return local_cj;
}

// FUNCTION: SADX 0x0055e6b0
static void hintbox_exec(struct task *task_p)
{
	struct hint_taskwk *local_cg = (struct hint_taskwk *)task_p->twp;
	struct hint_subwork *local_8g = (struct hint_subwork *)task_p->awp;
	// GLOBAL: SADX 0x0098af0c
	static void (*const exec_func[5])(struct task *) = {hintbox_exec_wait, hintbox_exec_turn, hintbox_exec_turn_wait, hintbox_exec_message, hintbox_exec_turn_back};
	switch ((ssStageNumber << 8 | ssActNumber) >> 8)
	{
	case 0x27:
		UNKNOWN_NO_CODE();
	case 0x28:
		UNKNOWN_NO_CODE();
	case 0x29:
		break;
	default:
		if (CheckRangeOut(task_p))
		{
			return;
		}
	}
	if (FUN_004c39c0(task_p))
	{
		FUN_0055f4f0();
		local_8g->colli_height = GetShadowPos(local_cg->pos.x, local_8g->trans_y, local_cg->pos.z, &local_cg->ang);
	}
	if (!EV_CheckCansel() || seqVars[483])
	{
		if (loop_count == 0)
		{
			float local_14;
			float local_10;
			exec_func[local_cg->mode](task_p);
			local_8g->fuwa_ang += 0x2d8;
			local_14 = njSin(local_8g->fuwa_ang);
			local_10 = njCos(local_8g->fuwa_ang);
			local_cg->pos.y = local_14 * 1.5 + local_8g->trans_y;
			local_8g->shadow_height = local_8g->colli_height - local_cg->pos.y + 0.3f;
			hintbox_draw(task_p);
		}
		EntryColliList((struct taskwk *)local_cg);
		LoopTaskC(task_p);
	}
}

// FUNCTION: SADX 0x0055e820
static void hintbox_exec_wait(struct task *task_p)
{
	struct hint_taskwk *local_cg;
	struct hint_subwork *local_8g;
	local_cg = (struct hint_taskwk *)task_p->twp;
	local_8g = (struct hint_subwork *)task_p->awp;
	if (hintbox_test_range(task_p, local_8g->range) != 0)
	{
		local_cg->mode = 1;
		local_cg->montask_p = FUN_0055f390(task_p);
		if (EV_CheckCansel() == 0)
		{
			SetLookingPointP(0, &local_cg->pos);
			dsPlay_oneshot(0xe, 0, 0, 0);
		}
		InputHookSet(task_p, &local_cg->pos, 0, &local_cg->hook_status, 0, 25.0);
	}
}

// FUNCTION: SADX 0x0055e8c0
static long hintbox_test_range(struct task *task_p, float range)
{
	struct hint_taskwk *local_cj = (struct hint_taskwk *)task_p->twp;
	struct hint_subwork *local_8g = (struct hint_subwork *)task_p->awp;
	struct NJS_POINT3 local_1ci;
	struct taskwk *local_20;
	GetPlayerPosition(0, 0, &local_1ci, 0);
	if (FUN_00477c00(&local_1ci.x, &local_cj->pos.x) > range * range)
	{
		return 0;
	}
	FUN_0055ea20(task_p);
	if (UNKNOWN_ABS_MACRO((short)(local_8g->to_player_ang - local_8g->set_ang_y)) > 0x1555)
	{
		return 0;
	}
	if (local_1ci.y - local_cj->pos.y > range)
	{
		return 0;
	}
	if (local_8g->colli_height - 5.0 > local_1ci.y)
	{
		return 0;
	}
	local_20 = playertwp[0];
	if (local_20 != 0)
	{
		if ((local_20->flag & 3) == 0)
		{
			return 0;
		}
		if (local_20->mode > 2 && (local_20->flag & 0x800) == 0)
		{
			return 0;
		}
		if (GetPlayerNumber() == 0 && (local_20->flag & 0x200) != 0)
		{
			return 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x0055ea20
static void FUN_0055ea20(struct task *param_1)
{
	struct hint_taskwk *local_1c = (struct hint_taskwk *)param_1->twp;
	struct hint_subwork *local_18 = (struct hint_subwork *)param_1->awp;
	struct NJS_POINT3 local_14;
	GetPlayerPosition(0, 0, &local_14, 0);
	njSubVector(&local_14, &local_1c->pos);
	local_18->to_player_ang = (short)((long)(atan2(local_14.x, local_14.z) * 65536.0 / 6.283184) + 0x4000);
}

// FUNCTION: SADX 0x0055eab0
static void hintbox_exec_turn_back(struct task *task_p)
{
	struct hint_taskwk *local_8;
	if (FUN_0055eaf0(task_p) != 0)
	{
		local_8 = (struct hint_taskwk *)task_p->twp;
		local_8->mode = 0;
	}
	hintbox_exec_wait(task_p);
}

// FUNCTION: SADX 0x0055eaf0
static long FUN_0055eaf0(struct task *param_1)
{
	struct hint_taskwk *local_10m = (struct hint_taskwk *)param_1->twp;
	struct hint_subwork *local_cj = (struct hint_subwork *)param_1->awp;
	long local_14 = 0;
	long local_8g = local_cj->turn_speed;
	long local_18g = (short)(local_cj->set_ang_y - local_10m->ang.y);
	local_8g += (local_18g - (long)(local_8g * 15.0)) / 105;
	if (UNKNOWN_ABS_MACRO(local_18g) < 0xe38 && UNKNOWN_ABS_MACRO(local_8g) < 0xb6)
	{
		local_8g = 0;
		local_14 = 1;
	}
	local_10m->ang.y += local_8g;
	local_cj->turn_speed = local_8g;
	return local_14;
}

// FUNCTION: SADX 0x0055ebc0
static void hintbox_exec_turn(struct task *task_p)
{
	struct hint_taskwk *local_cg = (struct hint_taskwk *)task_p->twp;
	struct hint_subwork *local_8g = (struct hint_subwork *)task_p->awp;
	if (!hintbox_test_range(task_p, local_8g->range + 10.0))
	{
		local_cg->mode = 4;
		local_cg->montask_p = FUN_0055f110(task_p);
		if (!EV_CheckCansel())
		{
			CancelLookingAtP(0);
		}
		InputHookDelete(task_p);
	}
	else
	{
		hintbox_turn(task_p);
		if (local_cg->hook_status)
		{
			SleepTimer();
			local_cg->mode++;
		}
	}
}

// FUNCTION: SADX 0x0055ec70
static long hintbox_turn(struct task *task_p)
{
	struct hint_taskwk *local_10m = (struct hint_taskwk *)task_p->twp;
	struct hint_subwork *local_cj = (struct hint_subwork *)task_p->awp;
	long local_14 = 0;
	long local_8g = local_cj->turn_speed;
	long local_18g = (short)(local_cj->to_player_ang - local_10m->ang.y);
	if (UNKNOWN_ABS_MACRO(local_18g) < 0xe38)
	{
		local_14 = 1;
	}
	local_8g += (local_18g - (long)(local_8g * 15.0)) / 105;
	if (local_14 && UNKNOWN_ABS_MACRO(local_8g) < 0xb6)
	{
		local_8g = 0;
	}
	local_10m->ang.y += local_8g;
	local_cj->turn_speed = local_8g;
	return local_14;
}

// FUNCTION: SADX 0x0055ed40
static void hintbox_exec_turn_wait(struct task *task_p)
{
	struct hint_taskwk *local_8 = (struct hint_taskwk *)task_p->twp;
	if (hintbox_turn(task_p))
	{
		struct HintMessageMemory *local_c;
		HintRegistStatusPointer(&local_8->mes_status);
		local_c = (struct HintMessageMemory *)MAlloc(sizeof(struct HintMessageMemory));
		if (local_c != 0 && HintMessageInit((long)local_8->hint_index, local_c))
		{
			Free(local_8->data_p);
			local_8->data_p = local_c;
		}
		else
		{
			Free(local_c);
		}
		HintMessageStart(local_8->data_p);
		FUN_0055f3b0(task_p);
		local_8->mode++;
	}
}

// FUNCTION: SADX 0x0055ee00
static void hintbox_exec_message(struct task *task_p)
{
	struct hint_taskwk *local_8;
	local_8 = (struct hint_taskwk *)task_p->twp;
	hintbox_turn(task_p);
	if (local_8->mes_status == 0)
	{
		local_8->mode = 0;
		local_8->montask_p = FUN_0055f110(task_p);
		if (EV_CheckCansel() == 0)
		{
			CancelLookingAtP(0);
		}
		InputHookDelete(task_p);
		hintbox_exec_wait(task_p);
		WakeTimer();
		CameraReleaseEventCamera();
	}
}

// FUNCTION: SADX 0x0055ee80
static void hintbox_draw(struct task *task_p)
{
	struct hint_taskwk *local_cj = (struct hint_taskwk *)task_p->twp;
	struct hint_subwork *local_8g = (struct hint_subwork *)task_p->awp;
	if (loop_count != 0 || !dsCheckView(local_cj->pos.x + hintbox_colli_info[0].center.x, local_cj->pos.y + hintbox_colli_info[0].center.y, local_cj->pos.z + hintbox_colli_info[0].center.z, hintbox_colli_info[0].a))
	{
		return;
	}
	SetRegularTexture();
	SaveControl3D();
	OffControl3D(0x200);
	njPushMatrix(0);
	njTranslateV(0, &local_cj->pos);
	if (local_cj->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_cj->ang.y);
	}
	if (local_8g->model_p != 0)
	{
		struct NJS_BGRA *local_10;
		struct NJS_ARGB local_24;
		late_DrawModelClipMesh(local_8g->model_p, 0, 1.0f);
		local_10 = &local_8g->model_p->mats[10].diffuse.argb;
		local_24.r = local_10->r / 255.0;
		local_24.g = local_10->g / 255.0;
		local_24.b = local_10->b / 255.0;
		local_24.a = local_10->a / 255.0;
		njControl3D(0x10);
		___njSetConstantMaterial(&local_24);
		{
			struct obj *local_28 = object_hintbox_body_body2;
			late_DrawModelClipMesh((struct NJS_MODEL *)local_28->model, 0, 1.0f);
		}
		ResetMaterial();
	}
	{
		float local_30s;
		float local_2c;
		local_30s = local_8g->shadow_height;
		FUN_0067d830(0, 0.0f, local_30s, 0.0f);
		OffControl3D(0x10);
		local_2c = 1.5 / (1.0 - local_30s * 0.03f);
		FUN_0067d2d0(0, local_2c, local_2c, local_2c * 0.8f);
		late_DrawShadowModel(model_shadow, local_2c);
	}
	njPopMatrix(1);
	LoadControl3D();
}

// FUNCTION: SADX 0x0055f0c0
static void hintbox_end(struct task *task_p)
{
	struct hint_taskwk *local_cg;
	struct hint_subwork *local_8g;
	local_cg = (struct hint_taskwk *)task_p->twp;
	local_8g = (struct hint_subwork *)task_p->awp;
	FUN_0055e510(local_8g->model_p);
	InputHookDelete(task_p);
	Free(local_cg->data_p);
}

// FUNCTION: SADX 0x0055f110
static struct task *FUN_0055f110(struct task *param_1)
{
	return hintbox_monitor_set(param_1, ENUM_MONITOR_MODE_OFF);
}

// FUNCTION: SADX 0x0055f130
static struct task *hintbox_monitor_set(struct task *task_p, enum monitor_mode mode)
{
	struct hint_subwork *local_cj = (struct hint_subwork *)task_p->awp;
	struct hint_taskwk *local_10m = (struct hint_taskwk *)task_p->twp;
	struct task *local_8g = local_10m->montask_p;
	if (local_cj->model_p == 0)
	{
		return 0;
	}
	if (local_8g != 0)
	{
		struct monitor_taskwk *local_14 = (struct monitor_taskwk *)local_8g->awp;
		if (local_14->mode != mode)
		{
			local_14->mode = mode;
			local_14->frame = (long)(6.0 - local_14->frame);
		}
		return local_8g;
	}
	local_8g = CreateChildTask(0, hintbox_monitor_exec, task_p);
	if (local_8g != 0)
	{
		struct monitor_taskwk *local_18 = (struct monitor_taskwk *)CAlloc(1, sizeof(struct monitor_taskwk));
		if (local_18 != 0)
		{
			local_8g->awp = (struct anywk *)local_18;
			local_18->mode = mode;
			local_18->color = mode == ENUM_MONITOR_MODE_OFF ? 255.0f : 0.0f;
			local_18->model_pp = &local_cj->model_p;
			local_18->frame = 6;
			return local_8g;
		}
		else
		{
			DestroyTask(local_8g);
		}
	}
	{
		unsigned char local_1d = mode == ENUM_MONITOR_MODE_OFF ? 0 : 0xff;
		union NJS_COLOR *local_1cy = &local_cj->model_p->mats[10].diffuse;
		local_1cy->color = 0xff000000 | local_1d << 16 | local_1d << 8 | local_1d;
	}
	return 0;
}

// FUNCTION: SADX 0x0055f280
static void hintbox_monitor_exec(struct task *montask_p)
{
	static const float color_tbl[2] = {0.0f, 1.0f};
	static const unsigned char set_color_tbl[2] = {0, 0xb2};
	if (loop_count == 0)
	{
		struct monitor_taskwk *local_10 = (struct monitor_taskwk *)montask_p->awp;
		union NJS_COLOR *local_cn = &(*local_10->model_pp)->mats[10].diffuse;
		enum monitor_mode local_8w = local_10->mode;
		if (local_10->frame == 0)
		{
			unsigned char local_11 = set_color_tbl[local_8w];
			local_10->color = color_tbl[local_8w];
			local_cn->color = 0xff000000 | local_11 << 16 | local_11 << 8 | local_11;
		}
		else
		{
			unsigned char local_12;
			local_10->frame--;
			local_10->color += local_8w == ENUM_MONITOR_MODE_OFF ? -1.0f / 6.0f : 1.0f / 6.0f;
			local_12 = (unsigned char)(local_10->color * 178.0);
			local_cn->color = 0xff000000 | local_12 << 16 | local_12 << 8 | local_12;
		}
	}
}

// FUNCTION: SADX 0x0055f390
static struct task *FUN_0055f390(struct task *param_1)
{
	return hintbox_monitor_set(param_1, ENUM_MONITOR_MODE_ON);
}

// FUNCTION: SADX 0x0055f3b0
static void FUN_0055f3b0(struct task *param_1)
{
	struct camtaskwk *local_1ci = (struct camtaskwk *)camera_twp;
	struct hint_taskwk *local_8g = (struct hint_taskwk *)param_1->twp;
	struct NJS_POINT3 local_18;
	struct NJS_POINT3 local_28;
	float local_2cg;
	CameraSetEventCameraFunc(CameraRuinWaka1, 1, 2);
	GetPlayerPosition(0, 0, &local_18, 0);
	local_2cg = local_8g->cam_dist;
	UNKNOWN_SUB_POINT_MACRO(&local_28, &local_18, &local_8g->pos);
	if (local_2cg < 0.1f)
	{
		local_2cg = 80.0f;
	}
	local_28.y = 0.0f;
	ghUnitVector(&local_28, &local_28);
	UNKNOWN_SCALE_POINT_MACRO(&local_28, local_2cg);
	local_28.y = local_8g->cam_height;
	UNKNOWN_ADD_POINT_MACRO(&local_18, &local_28, &local_8g->pos);
	local_1ci->camera_pos = local_18;
	local_1ci->lookat_pos = local_8g->pos;
}

// FUNCTION: SADX 0x0055f4f0
static void FUN_0055f4f0(void)
{
	njPrintC(0x110013, "<-CAM Dist(def. 80.0)");
	njPrintC(0x110014, "<-CAM Hight");
	njPrintC(0x110015, "<-Message ID");
}
