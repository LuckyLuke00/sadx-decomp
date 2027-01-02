#include "decls.h"

// FUNCTION: SADX 0x0067e160
Float njDistanceL2PL(NJS_LINE *l, NJS_PLANE *pl, NJS_POINT3 *cp)
{
	NJS_POINT3 var1;

	if (njIsParalellL2PL(l, pl))
	{
		var1.x = l->px;
		var1.y = l->py;
		var1.z = l->pz;
		return njDistanceP2PL(&var1, pl, cp);
	}
	if (cp != NULL)
	{
		NJS_VECTOR *var22 = (NJS_VECTOR *)&l->vx;
		NJS_POINT3 *var24 = (NJS_POINT3 *)&pl->px;
		float var2;
		float var3;

		var2 = -(var24->x * pl->vx + var24->y * pl->vy + var24->z * pl->vz);
		var2 = l->px * pl->vx + l->py * pl->vy + l->pz * pl->vz + var2;
		var3 = (double)(var22->x * pl->vx) + var22->y * pl->vy + var22->z * pl->vz;
		var2 = -var2 / var3;
		cp->x = var2 * var22->x + l->px;
		cp->y = var2 * var22->y + l->py;
		cp->z = var2 * var22->z + l->pz;
	}
	return 0.0f;
}
