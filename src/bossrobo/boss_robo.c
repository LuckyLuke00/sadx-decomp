#include "decls.h"
extern void (*___epilogfunc)();
void _boss_robo_epilog();
void changerroboinit();
extern struct task *pTask_stock;
extern int *_ROBO_B_END;

// FUNCTION: SADX 0x006d68a0
void _boss_robo_epilog()
{
	changerroboend();
	if (_ROBO_B_END != 0)
	{
		syFree(_ROBO_B_END);
		_ROBO_B_END = 0;
	}
}

// FUNCTION: SADX 0x006d69a0
void Robo_GetPosHand(enum HAND_NUM nNum, struct NJS_POINT3 *pPos)
{
	float *var1 = (float *)pTask_stock->awp;
	pPos->x = var1[nNum * 3 + 0x33];
	pPos->y = var1[nNum * 3 + 0xd0 / 4];
	pPos->z = var1[nNum * 3 + 0xd4 / 4];
}

// STUB: SADX 0x006d69e0
void Robo_SetPosHand(enum HAND_NUM nNum, struct NJS_POINT3 *pPos)
{
}

// FUNCTION: SADX 0x006d6a20
long Robo_GetAngle()
{
	char *var1 = (char *)pTask_stock;
	char *var2 = (char *)*(long *)(var1 + 0x20);
	return *(long *)(var2 + 0x18);
}

// FUNCTION: SADX 0x006d85f0
void FUN_006d85f0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct NJS_POINT3 local_14;
	int var2;

	local_14.x = var1->pos.x;
	local_14.y = var1->pos.y;
	local_14.z = var1->pos.z;
	local_14.y += 10.0f;
	for (var2 = 8; var2 != 0; var2--)
	{
		EffSmoke(&local_14, 1.0f);
	}
}

// FUNCTION: SADX 0x006d8e50
void _boss_robo_prolog()
{
	_ROBO_B_END = (int *)syMalloc(0x49c00);
	changerroboinit();
	___epilogfunc = _boss_robo_epilog;
}

// STUB: SADX 0x006d8f40
void SetRobo()
{
}
