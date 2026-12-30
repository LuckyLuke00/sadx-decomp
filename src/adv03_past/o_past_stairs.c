#include "decls.h"
extern struct taskwk *camera_twp;
extern struct obj **___ADV03_OBJECTS;
void FUN_007d21b0(...);

// FUNCTION: SADX 0x006c0800
void PyramidStairsDisplayer(struct task *tp)
{
	struct taskwk *var1;
	float var2;
	var1 = tp->twp;
	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	var2 = njSqrt((var1->pos.x - camera_twp->pos.x) * (var1->pos.x - camera_twp->pos.x) + (var1->pos.y - camera_twp->pos.y) * (var1->pos.y - camera_twp->pos.y) + (var1->pos.z - camera_twp->pos.z) * (var1->pos.z - camera_twp->pos.z));
	if (var2 < 400.0)
	{
		late_DrawObjectClipEx((struct obj *)(*(void **)((char *)___ADV03_OBJECTS + 0x54)), 1, 1.0);
		njPopMatrix(1);
	}
	else
	{
		late_DrawObjectClipEx((struct obj *)(*(void **)((char *)___ADV03_OBJECTS + 0x58)), 1, 1.0);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x006c08d0
void BigStairsDisplayer(struct task *tp)
{
	struct taskwk *var1;
	float var2;
	var1 = tp->twp;
	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	var2 = njSqrt((var1->pos.x - camera_twp->pos.x) * (var1->pos.x - camera_twp->pos.x) + (var1->pos.y - camera_twp->pos.y) * (var1->pos.y - camera_twp->pos.y) + (var1->pos.z - camera_twp->pos.z) * (var1->pos.z - camera_twp->pos.z));
	if (var2 < 400.0f)
	{
		late_DrawObjectClipEx(*(struct obj **)((char *)___ADV03_OBJECTS + 0x50), 1, 1.0f);
	}
	else
	{
		late_DrawObjectClipEx(*(struct obj **)((char *)___ADV03_OBJECTS + 0x4c), 1, 1.0f);
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x006c09a0
void ObjectPastPyramidStairs(struct task *tp)
{
	if (tp->twp->mode == 0)
	{
		tp->disp = PyramidStairsDisplayer;
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->twp->mode = 1;
	}
	PyramidStairsDisplayer(tp);
}

// FUNCTION: SADX 0x006c09d0
void ObjectPastBigStairs(struct task *tp)
{
	if (tp->twp->mode == 0)
	{
		tp->disp = BigStairsDisplayer;
		tp->dest = (void (*)(struct task *))FUN_007d21b0;
		tp->twp->mode = 1;
	}
	BigStairsDisplayer(tp);
}
