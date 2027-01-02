#include "decls.h"

// GLOBAL: SADX 0x03a0ca38
static struct CCL_INFO object_c_info[4];

static void Draw_Yasi012(struct task *tp, struct obj *yasi, int yasiNo);

// FUNCTION: SADX 0x007ffe70
void Draw3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrixEx();
		njTranslateEx(&var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)(short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		late_DrawObjectClipEx(&object_seaobj_yashi04_yashi04[0], 1, 1.0f);
		njPopMatrixEx();
	}
}

// FUNCTION: SADX 0x007fff00
static void Draw_Yasi012(struct task *tp, struct obj *yasi, int yasiNo)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2;
	struct obj *var3;

	if (!yasi || !yasi->child || !yasi->child->sibling)
	{
		return;
	}
	if (loop_count == 0)
	{
		var2 = yasi->child;
		var3 = yasi->child->sibling;
		SetObjectTexture();
		njPushMatrixEx();
		njTranslateEx(&var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawModelClip(yasi->model, 1.0f);
		if (yasi->sibling)
		{
			late_DrawObjectClipEx(yasi->sibling, 1, 1.0f);
		}
		njPushMatrixEx();
		njTranslateEx((struct NJS_POINT3 *)var3->pos);
		UNKNOWN_ROTATE_Y_MACRO(NULL, -var1->ang.y);
		UNKNOWN_ROTATE_Y_MACRO(NULL, camera_twp->ang.y);
		UNKNOWN_ROTATE_X_MACRO(NULL, camera_twp->ang.x);
		late_DrawModelClip(var3->model, 0, 1.0f);
		njPopMatrixEx();
		njPushMatrixEx();
		njTranslateEx((struct NJS_POINT3 *)var2->pos);
		UNKNOWN_ROTATE_Y_MACRO(NULL, -var1->ang.y);
		UNKNOWN_ROTATE_Y_MACRO(NULL, camera_twp->ang.y);
		UNKNOWN_ROTATE_X_MACRO(NULL, camera_twp->ang.x);
		if (yasiNo == 0)
		{
			njRotateY(NULL, 0x4000);
		}
		late_DrawModelClip(var2->model, 0, 1.0f);
		njPopMatrixEx();
		njPopMatrixEx();
	}
}

// FUNCTION: SADX 0x008000d0
static void Draw0(struct task *tp)
{
	Draw_Yasi012(tp, object_seaobj_yashi00_yashi00, 0);
}

// FUNCTION: SADX 0x008000f0
static void Draw1(struct task *tp)
{
	Draw_Yasi012(tp, object_seaobj_yashi01_yashi01, 1);
}

// FUNCTION: SADX 0x00800110
static void Draw2(struct task *tp)
{
	Draw_Yasi012(tp, object_seaobj_yashi02_yashi02, 2);
}

// FUNCTION: SADX 0x00800130
void ObjectBeachYasi3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			if (FUN_004c39c0(tp) == 0)
			{
				CCL_Init(tp, &object_c_info[3], 1, 4);
			}
			tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
			tp->disp = Draw3;
			var1->mode = 1;
			break;
		case 1:
			if (FUN_004c39c0(tp) == 0)
			{
				EntryColliList(var1);
				ObjectSetupInput(var1, NULL);
			}
			Draw3(tp);
			break;
		case 2:
			DeadOut(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x008001c0
void ObjectBeachYasi0(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			if (FUN_004c39c0(tp) == 0)
			{
				CCL_Init(tp, &object_c_info[0], 1, 4);
			}
			tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
			tp->disp = Draw0;
			var1->mode = 1;
			break;
		case 1:
			if (FUN_004c39c0(tp) == 0)
			{
				EntryColliList(var1);
				ObjectSetupInput(var1, NULL);
			}
			Draw_Yasi012(tp, object_seaobj_yashi00_yashi00, 0);
			break;
		case 2:
			DeadOut(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x00800260
void ObjectBeachYasi1(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			if (FUN_004c39c0(tp) == 0)
			{
				CCL_Init(tp, &object_c_info[1], 1, 4);
			}
			tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
			tp->disp = Draw1;
			var1->mode = 1;
			break;
		case 1:
			if (FUN_004c39c0(tp) == 0)
			{
				EntryColliList(var1);
				ObjectSetupInput(var1, NULL);
			}
			Draw_Yasi012(tp, object_seaobj_yashi01_yashi01, 1);
			break;
		case 2:
			DeadOut(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x00800300
void ObjectBeachYasi2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			if (FUN_004c39c0(tp) == 0)
			{
				CCL_Init(tp, &object_c_info[2], 1, 4);
			}
			tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
			tp->disp = Draw2;
			var1->mode = 1;
			break;
		case 1:
			if (FUN_004c39c0(tp) == 0)
			{
				EntryColliList(var1);
				ObjectSetupInput(var1, NULL);
			}
			Draw_Yasi012(tp, object_seaobj_yashi02_yashi02, 2);
			break;
		case 2:
			DeadOut(tp);
			break;
		}
	}
}
