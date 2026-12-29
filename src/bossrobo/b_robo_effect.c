#include "decls.h"
extern void *NbRobo;
extern char DAT_0286c84c[0x10];
extern float DAT_0286c85c;
extern struct WIDELINE_TEXDATA wline_thunder[];
extern struct GHSPRITE_ANIM_TABLE animtable_spark[1];
extern struct WIDELINE_TEXDATA wline_segment;
extern int DAT_0286c4bc[4];
extern const float DAT_009c1798[2];

// GLOBAL: SADX 0x0286c430
static struct CRUSHLIGHT_DATA cl_data;

void exec_Emission(struct task *pTask);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
void *MAlloc(unsigned int size);
void exec_ElectSegment(struct task *pTask);
void disp_Emission(struct task *pTask);
extern struct NJS_TEXLIST texlist_erobo;
struct GHSPRITE_INIT_INFO {
};
void FUN_006dd200(void *param_1);
extern struct task *pTask_HandSpark;
void FreeTask(struct task *tp);
void disp_ElectSegment(struct task *pTask);
extern int loop_count;
extern struct task *pTask_Emission;

// STUB: SADX 0x006dc8e0
int EffDeathExplosion(struct NJS_POINT3 *pPos)
{
	return (int)0;
}

// FUNCTION: SADX 0x006dc950
void EffCrushlight(struct NJS_POINT3 *pPos, float fLength, long angSpd)
{
	if (fLength > 0.0f)
	{
		cl_data.fLength = fLength;
		cl_data.angMaxSpd = angSpd;
		CreateCrushLight(pPos, &cl_data);
	}
}

// STUB: SADX 0x006dcaa0
void EffLightning(struct NJS_POINT3 *pPos, float fRange)
{
}

// STUB: SADX 0x006dcb90
void EffBomb(struct NJS_POINT3 *pPos, float fRange, float fScale)
{
}

// FUNCTION: SADX 0x006dcc80
void EffEmission_SetMode(enum EMISSION_MODE nMode)
{
	if (pTask_Emission != NULL)
	{
		pTask_Emission->awp->work.sl[3] = nMode;
	}
}

// FUNCTION: SADX 0x006dcca0
void disp_Emission(struct task *pTask)
{
	struct anywk *var1;

	var1 = pTask->awp;
	if (loop_count == 0 && *(float *)((char *)var1 + 0x10) != 0.0f)
	{
		float *var2;

		SaveControl3D();
		njControl3D(0x10);
		SetMaterial(*(float *)((char *)var1 + 0x10), 1.0f, 1.0f, 1.0f);
		var2 = (float *)0;
		njPushMatrix((NJS_MATRIX *)var2);
		njTranslateV((NJS_MATRIX *)var2, (struct NJS_POINT3 *)(var1->work.sl[1]));
		___njSetTexture(&texlist_erobo);
		late_DrawObjectClipEx((struct obj *)var1->work.ptr[0], 1, 1.0f);
		njPopMatrix(1);
		LoadControl3D();
		ResetMaterial();
	}
}

// STUB: SADX 0x006dcd30
void exec_Emission(struct task *pTask)
{
}

// FUNCTION: SADX 0x006dce00
void FUN_006dce00(struct NJS_POINT3 *param_1)
{
	if (pTask_Emission == 0)
	{
		struct task *var1;
		struct anywk *var2;
		var1 = CreateElementalTask(2, 4, exec_Emission);
		if (var1 != 0)
		{
			pTask_Emission = var1;
			var2 = (struct anywk *)MAlloc(0x14);
			var1->awp = var2;
			*(int *)var2 = (int)((char *)NbRobo + 0xf50);
			*(int *)((char *)var2 + 4) = (int)param_1;
			*(float *)((char *)var2 + 0x10) = 0.0f;
			*(int *)((char *)var2 + 8) = 0;
			*(int *)((char *)var2 + 0xc) = 0;
			var1->disp = disp_Emission;
		}
	}
}

// FUNCTION: SADX 0x006dce70
void disp_ElectSegment(struct task *pTask)
{
	struct anywk *var1;

	var1 = pTask->awp;
	if (loop_count == 0)
	{
		wline_segment.index = DAT_0286c4bc[*(int *)((char *)var1 + 0x18) * 2];
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 0xa);
		DrawWideLineTex2((struct NJS_POINT3 *)var1, (struct NJS_POINT3 *)((char *)var1 + 0xc), DAT_009c1798, &wline_segment);
	}
}

// FUNCTION: SADX 0x006dcec0
void exec_ElectSegment(struct task *pTask)
{
	struct anywk *var1 = pTask->awp;

	if (loop_count != 0)
	{
		return;
	}
	var1->work.ul[6]++;
	if (var1->work.ul[6] >= 8)
	{
		FreeTask(pTask);
	}
	else
	{
		disp_ElectSegment(pTask);
	}
}

// STUB: SADX 0x006dcef0
void EffElectSegment(struct NJS_POINT3 *pPos, float fRadius)
{
}

// FUNCTION: SADX 0x006dd0b0
void FUN_006dd0b0(int param_1)
{
	if (pTask_HandSpark != 0)
	{
		int *var1 = (int *)pTask_HandSpark->awp;
		*var1 = param_1;
	}
}

// FUNCTION: SADX 0x006dd0d0
void EffHandSpark_SetPos(struct NJS_POINT3 *pPosRL)
{
	if (pTask_HandSpark != 0)
	{
		struct anywk *var1 = pTask_HandSpark->awp;
		*(int *)((char *)var1 + 0x48) = (int)pPosRL;
	}
}

#pragma optimize("", off)
// STUB: SADX 0x006dd0f0
void disp_HandSpark(struct task *pTask)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x006dd160
void exec_HandSpark(struct task *pTask)
{
	struct anywk *var1 = pTask->awp;
	ghSpriteExec((struct GHSPRITE *)((char *)var1 + 4));
	switch (*(int *)var1)
	{
	case 1:
		{
			float var2 = *(float *)((char *)var1 + 0x4c) + 0.04f;
			*(float *)((char *)var1 + 0x4c) = var2;
			if (var2 >= 1.0f)
			{
				*(float *)((char *)var1 + 0x4c) = 1.0f;
				disp_HandSpark(pTask);
				return;
			}
		}
		break;
	case 2:
		{
			float var2 = *(float *)((char *)var1 + 0x4c) - 0.02f;
			*(float *)((char *)var1 + 0x4c) = var2;
			if (var2 <= 0.0f)
			{
				*(float *)((char *)var1 + 0x4c) = 0.0f;
				*(int *)var1 = 0;
				disp_HandSpark(pTask);
				return;
			}
		}
		break;
	}
	disp_HandSpark(pTask);
}

#pragma optimize("", off)
// STUB: SADX 0x006dd200
void FUN_006dd200(void *param_1)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x006dd280
void EffHandSpark_Init()
{
	if (pTask_HandSpark == 0)
	{
		struct task *var1;
		void *var2;
		ghSpriteAnimTableInit(&texlist_erobo, (struct GHSPRITE_ANIM_TABLE *)&animtable_HandSpark, 0);
		var1 = CreateElementalTask(2, 4, exec_HandSpark);
		if (var1 != 0)
		{
			pTask_HandSpark = var1;
			var2 = MAlloc(0x50);
			var1->awp = (struct anywk *)var2;
			FUN_006dd200((char *)var2 + 4);
			*(float *)((char *)var2 + 0x4c) = 0.0f;
			*(int *)var2 = 0;
			*(int *)((char *)var2 + 0x48) = 0;
			var1->disp = disp_HandSpark;
		}
	}
}

// FUNCTION: SADX 0x006dd4e0
void EffSpark(struct GHSPRITE *spr, struct NJS_POINT3 *pPos, float fScale, int flag)
{
	DAT_0286c85c = fScale;
	ghSpriteInit(spr, pPos, (struct GHSPRITE_INIT_INFO *)DAT_0286c84c, flag);
}

// FUNCTION: SADX 0x006dd500
void EffAll_Init(struct task *pTask)
{
	FUN_006dce00(&pTask->twp->pos);
	EffHandSpark_Init();
	wline_thunder[1].pColor[1].argb.a = 0xff;
	wline_thunder[1].pColor[0].argb.a = 0xff;
	wline_thunder[0].pColor[1].argb.a = 0xff;
	wline_thunder[0].pColor[0].argb.a = 0xff;
	ghSpriteAnimTableInit(&texlist_erobo, &animtable_spark[0], 0);
}

// FUNCTION: SADX 0x006dd540
void EffAll_Exit()
{
	if (pTask_Emission != 0)
	{
		FreeTask(pTask_Emission);
		pTask_Emission = 0;
	}
	if (pTask_HandSpark != 0)
	{
		FreeTask(pTask_HandSpark);
		pTask_HandSpark = 0;
	}
}
