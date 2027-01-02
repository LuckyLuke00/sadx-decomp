#include "decls.h"

extern "C" double fabs(double param_1);

// FUNCTION: SADX 0x0067ef60
Bool njIsParalellL2PL(NJS_LINE *l, NJS_PLANE *pl)
{
	double var1;
	double var2;
	double var3;
	float var4;

	var1 = l->vy * pl->vy;
	var1 += l->vx * pl->vx;
	var1 += l->vz * pl->vz;
	var2 = njSqrt(l->vx * l->vx + l->vy * l->vy + l->vz * l->vz);
	var3 = njSqrt(pl->vx * pl->vx + pl->vy * pl->vy + pl->vz * pl->vz);
	var4 = var1 / (var2 * var3);
	var4 = fabs(var4);
	if (var4 < 0.025f)
	{
		return 1;
	}
	return 0;
}
