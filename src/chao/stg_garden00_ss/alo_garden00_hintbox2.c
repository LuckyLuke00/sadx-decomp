#include "decls.h"
#include <string.h>
#include "../../ghmath.h"

extern "C" double atan2(double v, double u);
extern struct taskwk *camera_twp;
extern int loop_count;
extern unsigned char seqVars[512];
extern short ssEditorStatus;
extern struct taskwk *playertwp[8];

void AloG00Hintmenu(struct task *tp);
static struct task *hintbox_monitor_set(struct task *task_p, enum monitor_mode mode);

// GLOBAL: SADX 0x0222d428
static struct CCL_INFO hintbox_colli_info[1] = {{0, 0, 0x77, 0, 0, {-2.5f, -1.5f, 0.0f}, 7.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0}};

// FUNCTION: SADX 0x00477c00
inline float FUN_00477c00(float *param_1, float *param_2)
{
	float var1;
	float var2;

	var1 = *param_2 - *param_1;
	var2 = param_2[2] - param_1[2];
	return var1 * var1 + 0.0 + var2 * var2;
}

// FUNCTION: SADX 0x00477c40
static void FUN_00477c40(struct NJS_MODEL *param_1)
{
	if (param_1 != NULL)
	{
		Free(param_1->mats);
		Free(param_1);
	}
}

// FUNCTION: SADX 0x00477c60
static struct NJS_MODEL *FUN_00477c60()
{
	struct NJS_MODEL *var1;
	struct NJS_MODEL *var2;
	struct NJS_MATERIAL *var3;

	var1 = (struct NJS_MODEL *)object_hintbox_body_body[0].model;
	var2 = (struct NJS_MODEL *)MAlloc(sizeof(struct NJS_MODEL));
	var3 = (struct NJS_MATERIAL *)MAlloc(var1->nbMat * sizeof(struct NJS_MATERIAL));
	if (var2 != NULL && var3 != NULL)
	{
		UNKNOWN_COPY_MACRO(var2, var1, struct NJS_MODEL, 1);
		UNKNOWN_COPY_MACRO(var3, var1->mats, struct NJS_MATERIAL, var1->nbMat);
		var2->mats = var3;
		var3[10].diffuse.color = 0xff;
	}
	else
	{
		Free(var2);
		Free(var3);
		var2 = NULL;
	}
	return var2;
}

// FUNCTION: SADX 0x00477cf0
static void FUN_00477cf0(struct task *param_1)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	struct NJS_POINT3 var3;

	var1 = (struct hint_taskwk *)param_1->twp;
	var2 = (struct hint_subwork *)param_1->awp;
	GetPlayerPosition(0, 0, &var3, 0);
	njSubVector(&var3, &var1->pos);
	var2->to_player_ang = (short)(0x4000 - (long)(-(atan2(var3.x, var3.z) * 65536.0) / 6.283184));
}

// FUNCTION: SADX 0x00477d70
static long hintbox_test_range(struct task *task_p, float range)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	struct NJS_POINT3 player_pos;
	struct taskwk *var3;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	GetPlayerPosition(0, 0, &player_pos, 0);
	if (FUN_00477c00(&player_pos.x, &var1->pos.x) > range * range)
	{
		return 0;
	}
	FUN_00477cf0(task_p);
	if (UNKNOWN_ABS_MACRO((short)(var2->to_player_ang - var2->set_ang_y)) > 0x1555)
	{
		return 0;
	}
	var3 = playertwp[0];
	if (var3 != NULL)
	{
		if ((var3->flag & 3) == 0)
		{
			return 0;
		}
		if (var3->mode > 2 && (var3->flag & 0x800) == 0)
		{
			return 0;
		}
		if (GetPlayerNumber() == 0 && (var3->flag & 0x200) != 0)
		{
			return 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x00477e70
static long hintbox_turn(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	long var3;
	long var4;
	long var5;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	var5 = 0;
	var4 = var2->turn_speed;
	var3 = (short)(var2->to_player_ang - var1->ang.y);
	if (UNKNOWN_ABS_MACRO(var3) < 0xe38)
	{
		var5 = 1;
	}
	var4 += (var3 - var4 * 15.0f) / 105.0f;
	if (var5 && UNKNOWN_ABS_MACRO(var4) < 0xb6)
	{
		var4 = 0;
	}
	var1->ang.y += var4;
	var2->turn_speed = var4;
	return var5;
}

// FUNCTION: SADX 0x00477ef0
static long FUN_00477ef0(struct task *param_1)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	long var3;
	long var4;
	long var5;

	var1 = (struct hint_taskwk *)param_1->twp;
	var2 = (struct hint_subwork *)param_1->awp;
	var5 = 0;
	var4 = var2->turn_speed;
	var3 = (short)(var2->set_ang_y - var1->ang.y);
	var4 += (var3 - var4 * 15.0f) / 105.0f;
	if (UNKNOWN_ABS_MACRO(var3) < 0xe38 && UNKNOWN_ABS_MACRO(var4) < 0xb6)
	{
		var4 = 0;
		var5 = 1;
	}
	var1->ang.y += var4;
	var2->turn_speed = var4;
	return var5;
}

// FUNCTION: SADX 0x00477f70
static void hintbox_draw(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	struct NJS_ARGB argb;
	float var3;
	struct NJS_BGRA *var4;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	if (loop_count != 0 || !dsCheckView(var1->pos.x + hintbox_colli_info[0].center.x, var1->pos.y + hintbox_colli_info[0].center.y, var1->pos.z + hintbox_colli_info[0].center.z, hintbox_colli_info[0].a))
	{
		return;
	}
	SetRegularTexture();
	SaveControl3D();
	OffControl3D(0x200);
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(0, (unsigned short)var1->ang.y);
	}
	if (var2->model_p != NULL)
	{
		var4 = &var2->model_p->mats[10].diffuse.argb;
		argb.r = var4->a / 255.0;
		argb.g = var4->r / 255.0;
		argb.b = var4->g / 255.0;
		argb.a = var4->b / 255.0;
		njControl3D(0x10);
		___njSetConstantMaterial(&argb);
		late_DrawModelClipMesh((struct NJS_MODEL *)object_hintbox_body_body2[0].model, 0, 1.0f);
		ResetMaterial();
		LoadControl3D();
		SaveControl3D();
		late_DrawModelClipMesh(var2->model_p, 0, 1.0f);
	}
	var3 = var2->shadow_height;
	FUN_0067d830(0, 0.0f, var3, 0.0f);
	var3 = 1.5 / (1.0 - var3 * 0.03f);
	FUN_0067d2d0(0, var3, var3, var3 * 0.8f);
	late_DrawShadowModel(model_shadow, var3);
	njPopMatrix(1);
	LoadControl3D();
}

// FUNCTION: SADX 0x00478180
static void hintbox_end(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	FUN_00477c40(var2->model_p);
	InputHookDelete(task_p);
	Free(var1->data_p);
}

// FUNCTION: SADX 0x004781b0
static void hintbox_monitor_exec(struct task *montask_p)
{
	// GLOBAL: SADX 0x0098af20
	static const float color_tbl[2] = {0.0f, 1.0f};
	// GLOBAL: SADX 0x0095f120
	static const unsigned char set_color_tbl[2] = {0, 0xb2};
	struct monitor_taskwk *var1;
	union NJS_COLOR *var2;
	enum monitor_mode var3;

	if (loop_count != 0)
	{
		return;
	}
	var1 = (struct monitor_taskwk *)montask_p->awp;
	var2 = &(*var1->model_pp)->mats[10].diffuse;
	var3 = var1->mode;
	if (var1->frame == 0)
	{
		unsigned char var4 = set_color_tbl[var3];
		var1->color = color_tbl[var3];
		var2->color = var4 << 24 | var4 << 16 | var4 << 8 | 0xff;
	}
	else
	{
		unsigned char var5;

		var1->frame--;
		var1->color += var3 == ENUM_MONITOR_MODE_OFF ? -1.0f / 6.0f : 1.0f / 6.0f;
		var5 = (unsigned char)(var1->color * 178.0);
		var2->color = var5 << 24 | var5 << 16 | var5 << 8 | 0xff;
	}
}

// FUNCTION: SADX 0x00478270
static struct task *hintbox_monitor_set(struct task *task_p, enum monitor_mode mode)
{
	struct hint_subwork *var1;
	struct hint_taskwk *var2;
	struct task *var3;
	struct monitor_taskwk *var4;

	var1 = (struct hint_subwork *)task_p->awp;
	var2 = (struct hint_taskwk *)task_p->twp;
	var3 = var2->montask_p;
	if (var1->model_p == NULL)
	{
		return NULL;
	}
	if (var3 != NULL)
	{
		var4 = (struct monitor_taskwk *)var3->awp;
		if (var4->mode != mode)
		{
			var4->mode = mode;
			var4->frame = (long)(6.0 - var4->frame);
		}
		return var3;
	}
	var3 = CreateChildTask(0, hintbox_monitor_exec, task_p);
	if (var3 != NULL)
	{
		var4 = (struct monitor_taskwk *)CAlloc(1, sizeof(struct monitor_taskwk));
		if (var4 != NULL)
		{
			var3->awp = (struct anywk *)var4;
			var4->mode = mode;
			var4->color = mode == ENUM_MONITOR_MODE_OFF ? 0xff : 0;
			var4->model_pp = &var1->model_p;
			var4->frame = 6;
			return var3;
		}
		DestroyTask(var3);
	}
	{
		unsigned char var5 = mode == ENUM_MONITOR_MODE_OFF ? 0 : 0xff;

		var1->model_p->mats[10].diffuse.color = var5 << 24 | var5 << 16 | var5 << 8 | 0xff;
	}
	return NULL;
}

// FUNCTION: SADX 0x00478350
static struct task *FUN_00478350(struct task *param_1)
{
	return hintbox_monitor_set(param_1, ENUM_MONITOR_MODE_OFF);
}

// FUNCTION: SADX 0x00478360
static struct task *FUN_00478360(struct task *param_1)
{
	return hintbox_monitor_set(param_1, ENUM_MONITOR_MODE_ON);
}

// FUNCTION: SADX 0x00478370
static void hintbox_camera_set(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct camtaskwk *var2;
	struct NJS_POINT3 local_14;
	struct NJS_POINT3 local_24;
	float var3;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct camtaskwk *)camera_twp;
	CameraSetEventCameraFunc(CameraRuinWaka1, 1, 2);
	GetPlayerPosition(0, 0, &local_14, 0);
	var3 = var1->cam_dist;
	local_24.x = local_14.x - var1->pos.x;
	local_24.z = local_14.z - var1->pos.z;
	if (var3 < 0.1f)
	{
		var3 = 80.0f;
	}
	local_24.y = 0.0f;
	ghUnitVector(&local_24, &local_24);
	local_24.x *= var3;
	local_24.z *= var3;
	local_24.y = var1->cam_height;
	local_14.x = var1->pos.x + local_24.x;
	local_14.y = var1->pos.y + local_24.y;
	local_14.z = var1->pos.z + local_24.z;
	var2->camera_pos = local_14;
	var2->lookat_pos = var1->pos;
}

// FUNCTION: SADX 0x00478480
static void hintbox_edit_print()
{
	njPrintC(0x110013, "<-CAM Dist(def. 80.0)");
	njPrintC(0x110014, "<-CAM Hight");
	njPrintC(0x110015, "<-Message ID");
}

// FUNCTION: SADX 0x004784c0
static long hintbox_getwork(struct task *task_p)
{
	struct hint_subwork *var1;
	struct HintMessageMemory *var2;
	struct NJS_MODEL *var3;

	var1 = (struct hint_subwork *)CAlloc(1, sizeof(struct hint_subwork));
	var2 = (struct HintMessageMemory *)MAlloc(sizeof(struct HintMessageMemory));
	var3 = FUN_00477c60();
	if (var1 != NULL && var2 != NULL && var3 != NULL)
	{
		task_p->awp = (struct anywk *)var1;
		((struct hint_taskwk *)task_p->twp)->data_p = var2;
		var1->model_p = var3;
		return 1;
	}
	Free(var1);
	Free(var2);
	FUN_00477c40(var3);
	return 0;
}

// FUNCTION: SADX 0x00478530
static void hintbox_exec_wait(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	if (hintbox_test_range(task_p, var2->range))
	{
		var1->mode = 1;
		var1->montask_p = FUN_00478360(task_p);
		if (!EV_CheckCansel())
		{
			SetLookingPointP(0, &var1->pos);
			dsPlay_oneshot(0xe, 0, 0, 0);
		}
		InputHookSet(task_p, &var1->pos, 0, &var1->hook_status, 0, 25.0f);
	}
}

// FUNCTION: SADX 0x004785b0
static void hintbox_exec_turn_back(struct task *task_p)
{
	if (FUN_00477ef0(task_p))
	{
		((struct hint_taskwk *)task_p->twp)->mode = 0;
	}
	hintbox_exec_wait(task_p);
}

// FUNCTION: SADX 0x004785e0
static void hintbox_exec_turn(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	if (!hintbox_test_range(task_p, var2->range + 10.0))
	{
		var1->mode = 4;
		var1->montask_p = FUN_00478350(task_p);
		if (!EV_CheckCansel())
		{
			CancelLookingAtP(0);
		}
		InputHookDelete(task_p);
	}
	else
	{
		hintbox_turn(task_p);
		if (var1->hook_status)
		{
			SleepTimer();
			var1->mode++;
		}
	}
}

// FUNCTION: SADX 0x00478650
static void hintbox_exec_turn_wait(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	struct HintMessageMemory *var3;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	if (hintbox_turn(task_p))
	{
		HintRegistStatusPointer(&var1->mes_status);
		var3 = (struct HintMessageMemory *)MAlloc(sizeof(struct HintMessageMemory));
		if (var3 != NULL && HintMessageInit((long)var1->hint_index, var3))
		{
			Free(var1->data_p);
			var1->data_p = var3;
		}
		else
		{
			Free(var3);
		}
		var2->menu_p = CreateChildTask(2, AloG00Hintmenu, task_p);
		hintbox_camera_set(task_p);
		var1->mode++;
	}
}

// FUNCTION: SADX 0x004786d0
static void hintbox_exec_message(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	hintbox_turn(task_p);
	if (AloG00HintmenuOver(var2->menu_p))
	{
		FreeTask(var2->menu_p);
		var2->menu_p = NULL;
		var1->mode = 0;
		var1->montask_p = FUN_00478350(task_p);
		if (!EV_CheckCansel())
		{
			CancelLookingAtP(0);
		}
		InputHookDelete(task_p);
		hintbox_exec_wait(task_p);
		WakeTimer();
		CameraReleaseEventCamera();
	}
}

// FUNCTION: SADX 0x00478750
static void hintbox_exec(struct task *task_p)
{
	// GLOBAL: SADX 0x0095f15c
	static void (*const exec_func[5])(struct task *) = {hintbox_exec_wait, hintbox_exec_turn, hintbox_exec_turn_wait, hintbox_exec_message, hintbox_exec_turn_back};
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	float var3;

	var1 = (struct hint_taskwk *)task_p->twp;
	var2 = (struct hint_subwork *)task_p->awp;
	if (FUN_004c39c0(task_p))
	{
		hintbox_edit_print();
		var2->colli_height = GetShadowPos(var1->pos.x, var2->trans_y, var1->pos.z, &var1->ang);
	}
	if (EV_CheckCansel() && seqVars[483] == 0)
	{
		return;
	}
	if (loop_count == 0)
	{
		exec_func[var1->mode](task_p);
		var2->fuwa_ang += 0x2d8;
		var3 = njSin(var2->fuwa_ang);
		njCos(var2->fuwa_ang);
		var1->pos.y = var3 * 1.5 + var2->trans_y;
		var2->shadow_height = var2->colli_height - var1->pos.y + 0.3f;
		hintbox_draw(task_p);
	}
	EntryColliList((struct taskwk *)var1);
	LoopTaskC(task_p);
}

// FUNCTION: SADX 0x00478820
void AloG00Hintbox2(struct task *task_p)
{
	struct hint_taskwk *var1;
	struct hint_subwork *var2;
	struct playerwk *var3;

	var1 = (struct hint_taskwk *)task_p->twp;
	if (ssEditorStatus != 0)
	{
		struct NJS_POINT3 sphere_pos;

		sphere_pos.x = var1->pos.x + hintbox_colli_info[0].center.x;
		sphere_pos.y = var1->pos.y + hintbox_colli_info[0].center.y;
		sphere_pos.z = var1->pos.z + hintbox_colli_info[0].center.z;
		DispSphere(&sphere_pos, hintbox_colli_info[0].a);
		hintbox_edit_print();
	}
	else
	{
		struct HintMessageMemory tmp_data_p;

		if (HintMessageInit((long)var1->hint_index, &tmp_data_p) && hintbox_getwork(task_p))
		{
			*var1->data_p = tmp_data_p;
			var1->mode = 0;
			var2 = (struct hint_subwork *)task_p->awp;
			var2->set_ang_y = var1->ang.y;
			var2->trans_y = var1->pos.y;
			var2->colli_height = GetShadowPos(var1->pos.x, var2->trans_y, var1->pos.z, &var1->ang);
			var3 = GetPlayerWorkPointer(0);
			var2->range = (var3 ? var3->p.rad : 0.0f) + 15.0;
			CCL_Init(task_p, hintbox_colli_info, 1, 4);
			task_p->exec = hintbox_exec;
			task_p->disp = hintbox_draw;
			task_p->dest = hintbox_end;
		}
		else
		{
			DestroyTask(task_p);
		}
	}
}
