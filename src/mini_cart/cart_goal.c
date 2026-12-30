#include "decls.h"
extern long CartGoalFlag;
extern long CartEndScoreFlag;

// FUNCTION: SADX 0x007e44c0
void EndCartScore()
{
	CartEndScoreFlag = 1;
}

// FUNCTION: SADX 0x007e4ac0
void InitCartGoal()
{
	CameraSetCollisionCameraFunc((void (__cdecl *)(_OBJ_CAMERAPARAM *))FUN_005b5aa0, 0, 0);
	CartGoalFlag = 1;
	CreateElementalTask(2, 3, endCheckSeq);
}
