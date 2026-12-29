#include "decls.h"
extern const struct TaskInfo *DAT_0099226c;
extern struct obj DAT_022b1df4;
extern struct taskwk *DAT_05b42a7c;
extern short DAT_05b9d724;
extern short DAT_05b9d744;
extern int DAT_05b9d838;
extern struct NJS_TEXLIST DAT_05eda240;
struct FUN_005a51f0_0
{
	unsigned char field_0x0;
	unsigned char field_0x1;
	unsigned char field_0x2;
	struct NJS_TEXLIST *field_0x4;
	struct obj *field_0x8;
};
void FUN_005a51f0(struct task *param_1);
void FUN_005a5260(struct task *param_1);
void FUN_005a5360(struct task *param_1);

// FUNCTION: SADX 0x005a51d0
void Bg_AL_Race(struct task *task_p)
{
	MirenInitTask(task_p, (const struct TaskInfo *)&DAT_0099226c, 0);
}

// FUNCTION: SADX 0x005a51f0
void FUN_005a51f0(struct task *param_1)
{
	struct FUN_005a51f0_0 *local_cg = (struct FUN_005a51f0_0 *)param_1->mwp;
	unsigned int local_8g = DAT_05b9d724 << 8 | DAT_05b9d744;
	local_cg->field_0x0 = (unsigned char)((local_8g & 0xff00) >> 8);
	local_cg->field_0x1 = (unsigned char)(local_8g & 0xff);
	local_cg->field_0x2 = 0;
	local_cg->field_0x4 = 0;
	local_cg->field_0x8 = 0;
	FUN_005a5260(param_1);
}

// FUNCTION: SADX 0x005a5260
void FUN_005a5260(struct task *param_1)
{
	struct FUN_005a51f0_0 *local_10 = (struct FUN_005a51f0_0 *)param_1->mwp;
	unsigned int local_8g = DAT_05b9d724 << 8 | DAT_05b9d744;
	unsigned char local_9;
	struct NJS_TEXLIST *local_14t;
	if ((local_8g & 0xff00) >> 8 != local_10->field_0x0)
	{
		FreeTask(param_1);
		return;
	}
	local_9 = (unsigned char)(local_8g & 0xff);
	switch (local_10->field_0x2)
	{
	case 0:
		if (local_9 != local_10->field_0x1)
		{
			local_10->field_0x1 = local_9;
		}
		if (local_10->field_0x4 == 0)
		{
			local_14t = &DAT_05eda240;
			local_10->field_0x4 = local_14t;
			texLoadTexturePvmFile("BG_AL_RACE02", local_14t);
		}
		local_10->field_0x8 = &DAT_022b1df4;
		local_10->field_0x2 = 1;
	case 1:
		if (local_9 != local_10->field_0x1)
		{
			local_10->field_0x1 = local_9;
			local_10->field_0x2 = 0;
		}
		break;
	default:
		FreeTask(param_1);
		break;
	}
	FUN_005a5360(param_1);
}

// FUNCTION: SADX 0x005a5360
void FUN_005a5360(struct task *param_1)
{
	struct FUN_005a51f0_0 *local_10 = (struct FUN_005a51f0_0 *)param_1->mwp;
	struct NJS_TEXLIST *local_14o = local_10->field_0x4;
	struct obj *local_cz = local_10->field_0x8;
	struct NJS_POINT3 *local_8r = &DAT_05b42a7c->pos;
	struct NJS_POINT3 local_24u;
	local_24u.x = local_8r->x;
	local_24u.y = local_8r->y - 140.0;
	local_24u.z = local_8r->z;
	___njFogDisable();
	if (DAT_05b9d838 == 0 && local_14o != 0 && local_cz != 0 && local_10->field_0x1 == 1)
	{
		SaveControl3D();
		OffControl3D(0x40);
		njPushMatrix(0);
		njTranslateV(0, &local_24u);
		FUN_005723e0(2.0f);
		___njSetTexture(local_14o);
		___dsDrawObject(local_cz);
		njPopMatrix(1);
		LoadControl3D();
	}
}
