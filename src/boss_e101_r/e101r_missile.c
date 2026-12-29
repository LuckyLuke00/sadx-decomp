#include "decls.h"
extern int nE101RMissile;

// FUNCTION: SADX 0x0070fbb0
void EnemyE101RMissile_Reset()
{
	nE101RMissile = 0;
}

// FUNCTION: SADX 0x0070fbc0
void EnemyE101RMissile_AllKill()
{
	nE101RMissile = -1;
}
