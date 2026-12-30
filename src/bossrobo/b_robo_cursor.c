#include "decls.h"

// GLOBAL: SADX 0x0286d288
static struct NJS_POINT3COL locursor[1];

static void disp(struct task *pTask);
static void _exec(struct task *pTask);
extern struct taskwk *playertwp[8];
extern int loop_count;
extern int nGlobalMode;
extern struct NJS_POINT3 posCursor;

// FUNCTION: SADX 0x006e1790
void RoboLockOnCursor_GetPos(struct NJS_POINT3 *pPos)
{
	pPos->x = posCursor.x;
	pPos->y = posCursor.y;
	pPos->z = posCursor.z;
}

// FUNCTION: SADX 0x006e17b0
void RoboLockOnCursor_OnShot()
{
	nGlobalMode = 2;
}

// FUNCTION: SADX 0x006e17c0
void RoboLockOnCursor_Off()
{
	nGlobalMode = 1;
}

// FUNCTION: SADX 0x006e17d0
static void disp(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	if (loop_count == 0)
	{
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		njPushMatrix(NULL);
		njTranslateV(NULL, (struct NJS_POINT3 *)&posCursor.x);
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		FUN_0067d2d0((float *)0, var1->scl.x, var1->scl.x, var1->scl.x);
		late_DrawLine3D(&locursor[0], 6, 0, 1);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x006e1880
static void _exec(struct task *pTask)
{
}

// FUNCTION: SADX 0x006e1a80
void RoboLockOnCursor()
{
	struct task *var1 = CreateElementalTask(2, 4, _exec);
	if (var1 != 0)
	{
		struct taskwk *var2 = playertwp[0];
		posCursor.x = var2->pos.x;
		nGlobalMode = 0;
		posCursor.y = var2->pos.y;
		posCursor.z = var2->pos.z;
		var1->disp = disp;
	}
}
