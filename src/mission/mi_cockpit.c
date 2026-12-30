#include "decls.h"
extern struct NJS_SPRITE sprite_signal;
extern struct NJS_TEXLIST texlist_mis_p;
extern struct NJS_TEXLIST texlist_timeover;
void late_ReleaseTexture(struct NJS_TEXLIST *tl);
extern int DAT_05b372e4;
extern long perspective_value;
extern struct NJS_TEXLIST texlist_mis_c;
extern enum enumClearStatus gClearStatusMode;

// FUNCTION: SADX 0x00497340
int IsDisplayMiClearStatus()
{
	return gClearStatusMode == 2;
}

// FUNCTION: SADX 0x00497350
void DispMiClearStatusOn()
{
	if (gClearStatusMode == 0)
	{
		gClearStatusMode = (enumClearStatus)1;
	}
}

// FUNCTION: SADX 0x00497370
long GetMiClearStatus()
{
	return gClearStatusMode != 0;
}

// FUNCTION: SADX 0x00497380
void ReleaseMiClearStatus()
{
	int var1;
	var1 = DAT_05b372e4;
	perspective_value = var1;
	___njSetPerspective(var1);
	ReleaseMiMessage();
	late_ReleaseTexture(&texlist_mis_c);
	gClearStatusMode = (enumClearStatus)0;
}

// FUNCTION: SADX 0x00498030
void DrawSprite_Signal(unsigned char index, float x, float y, float scale, float alpha)
{
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_007d21b0(0);
	___njSetTexture(sprite_signal.tlist);
	sprite_signal.sx = scale;
	sprite_signal.sy = scale;
	sprite_signal.p.x = x;
	sprite_signal.p.y = y;
	SetMaterial(alpha, 1.0f, 1.0f, 1.0f);
	late_DrawSprite2D((struct NJS_SPRITE *)&sprite_signal.p.x, index, 22046.998f, 0x22, 4);
	ResetMaterial();
}

// FUNCTION: SADX 0x004980c0
void DestructorMissionTimeOver(struct task *tp)
{
	late_ReleaseTexture(&texlist_timeover);
}

// FUNCTION: SADX 0x004982c0
void DestructorMissionSignal(struct task *tp)
{
	late_ReleaseTexture(&texlist_mis_p);
}
