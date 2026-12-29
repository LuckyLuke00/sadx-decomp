#include "decls.h"
extern float now_dist;
extern float max_dist;

// GLOBAL: SADX 0x043ac2ec
static struct CCL_INFO object_c_info[1];

extern const char DAT_00a21cf8[];
extern struct taskwk *camera_twp;
extern unsigned char ruin_m_flag;
extern struct obj object_mirror_mirrorbox_1_mirrorbox_1[1];
extern struct NJS_MODEL model_mirror_hikari_hikari_hikari[1];
extern int loop_count;
void HitMirror(struct task *tp);
extern unsigned char other_flag;
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);

// STUB: SADX 0x0084f940
void HitMirror(struct task *tp)
{
}

// FUNCTION: SADX 0x0084fa30
void DrawMirror(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (loop_count == 0)
	{
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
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
		SetObjectTexture();
		___dsDrawObject((struct obj *)&object_mirror_mirrorbox_1_mirrorbox_1);
		if (ruin_m_flag == 1)
		{
			if (-camera_twp->ang.z != 0)
			{
				njRotateZ(NULL, (unsigned short)(-(short)(short)camera_twp->ang.z));
			}
			if (-camera_twp->ang.x != 0)
			{
				njRotateX(NULL, (unsigned short)(-(short)(short)camera_twp->ang.x));
			}
		}
		late_DrawModelClip((struct NJS_MODEL *)&model_mirror_hikari_hikari_hikari, 0, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x0084fb20
void DrawMrSnake(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	SetObjectTexture();
	njPushMatrix(0);
	FUN_0067d830(0, var1->pos.x, var1->pos.y, var1->pos.z);
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	ds_DrawModelClip(model_lwobj_snake02_snake02, 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0084ff90
void ChangeFogDensity(float dist, float density_speed, struct task *tp)
{
	if (dist > now_dist)
	{
		now_dist = now_dist + density_speed;
	}
	else
	{
		now_dist = now_dist - density_speed;
	}
	if (now_dist > max_dist)
	{
		now_dist = max_dist;
	}
	gFog.Col = 0xff000000;
	gFog.f32StartZ = 8.0f;
	gFog.f32EndZ = 210.0 - now_dist;
	___njFogEnable();
}

// STUB: SADX 0x00850010
void FogEnd(struct task *tp)
{
}

// FUNCTION: SADX 0x008502d0
void DrawFogHasira(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	SetObjectTexture();
	if (var1->scl.y == (float)other_flag)
	{
		___njFogDisable();
	}
	else
	{
		___njFogEnable();
	}
	njPushMatrix(0);
	FUN_0067d830(0, var1->pos.x, var1->pos.y, var1->pos.z);
	if (var1->ang.z)
	{
		njRotateZ(0, (unsigned short)var1->ang.z);
	}
	if (var1->ang.x)
	{
		njRotateX(0, (Uint16)var1->ang.x);
	}
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	ds_DrawModelClip(model_l02_lightway_h_lightway_h, 1.0f);
	njPopMatrix(1);
	___njFogEnable();
}

// STUB: SADX 0x00850850
void ObjectRuinBigMirror(struct task *tp)
{
}

// FUNCTION: SADX 0x00850b90
void ObjectRuinFogHasira(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	switch (var1->mode)
	{
	case 0:
		var1->mode = 1;
		CCL_Init(tp, &object_c_info[0], 1, 4);
		tp->disp = DrawFogHasira;
		break;
	case 1:
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110014, DAT_00a21cf8);
		}
		DrawFogHasira(tp);
		EntryColliList(var1);
		break;
	}
}
