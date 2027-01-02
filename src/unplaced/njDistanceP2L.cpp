#include "decls.h"

// FUNCTION: SADX 0x0067e260
Float njDistanceP2L(NJS_POINT3 *p, NJS_LINE *l, NJS_POINT3 *cp)
{
	float var1;

	var1 = ((p->x - l->px) * l->vx + (p->y - l->py) * l->vy + (p->z - l->pz) * l->vz) / (l->vx * l->vx + l->vy * l->vy + l->vz * l->vz);
	if (cp != NULL)
	{
		cp->x = var1 * l->vx + l->px;
		cp->y = var1 * l->vy + l->py;
		cp->z = var1 * l->vz + l->pz;
		var1 = (p->x - cp->x) * (p->x - cp->x) + (p->y - cp->y) * (p->y - cp->y) + (p->z - cp->z) * (p->z - cp->z);
	}
	else
	{
		var1 = (p->x - (var1 * l->vx + l->px)) * (p->x - (var1 * l->vx + l->px)) + (p->y - (var1 * l->vy + l->py)) * (p->y - (var1 * l->vy + l->py)) + (p->z - (var1 * l->vz + l->pz)) * (p->z - (var1 * l->vz + l->pz));
	}
	if (var1 < 0.025f)
	{
		return 0.0f;
	}
	return njSqrt(var1);
}
