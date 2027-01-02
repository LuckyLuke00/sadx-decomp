#include "decls.h"

// DIFF: code: four products have their two operands or their place in the sum the other way round.
// FUNCTION: SADX 0x0067e9a0
Float njDistancePL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2, NJS_LINE *l)
{
	NJS_POINT3 var1;

	if (njIsParalellPL2PL(pl1, pl2))
	{
		var1.x = pl1->px;
		var1.y = pl1->py;
		var1.z = pl1->pz;
		if (l != NULL)
		{
			l->px = 0.0f;
			l->py = 0.0f;
			l->pz = 0.0f;
			l->vx = 0.0f;
			l->vy = 0.0f;
			l->vz = 0.0f;
		}
		return njDistanceP2PL(&var1, pl2, NULL);
	}
	if (l != NULL)
	{
		float var2;
		float var3;
		float var4;
		float var5;
		float var6;
		float var7;
		float var8;

		l->vx = pl1->vy * pl2->vz - pl1->vz * pl2->vy;
		l->vy = pl1->vz * pl2->vx - pl1->vx * pl2->vz;
		l->vz = pl1->vx * pl2->vy - pl1->vy * pl2->vx;
		var2 = pl1->px * pl1->vx + pl1->py * pl1->vy + pl1->pz * pl1->vz;
		var3 = pl2->px * pl2->vx + pl2->py * pl2->vy + pl2->pz * pl2->vz;
		var4 = pl2->px * l->vx + pl2->py * l->vy + pl2->pz * l->vz;
		var5 = 1.0f / (pl1->vx * pl2->vy * l->vz + pl1->vy * pl2->vz * l->vx + pl1->vz * l->vy * pl2->vx - pl1->vz * pl2->vy * l->vx - pl1->vy * pl2->vx * l->vz - pl1->vx * l->vy * pl2->vz);
		var7 = pl1->vx * var3 * l->vz + var2 * l->vx * pl2->vz + pl1->vz * var4 * pl2->vx - pl1->vz * var3 * l->vx - var2 * pl2->vx * l->vz - pl1->vx * var4 * pl2->vz;
		var8 = pl1->vx * pl2->vy * var4 + pl1->vy * var3 * l->vx + var2 * l->vy * pl2->vx - var2 * pl2->vy * l->vx - pl1->vy * pl2->vx * var4 - pl1->vx * l->vy * var3;
		var6 = var2 * pl2->vy * l->vz + pl1->vy * pl2->vz * var4 + pl1->vz * l->vy * var3 - pl1->vz * pl2->vy * var4 - pl1->vy * var3 * l->vz - var2 * l->vy * pl2->vz;
		l->px = var6 * var5;
		l->py = var7 * var5;
		l->pz = var8 * var5;
	}
	return 0.0f;
}
