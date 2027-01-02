#include "decls.h"

extern "C" double fabs(double param_1);

// FUNCTION: SADX 0x0067f010
Bool njIsParalellPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2)
{
	double var1;
	double var2;
	double var3;
	float var4;

	var1 = pl1->vy * pl2->vy;
	var1 += pl1->vx * pl2->vx;
	var1 += pl1->vz * pl2->vz;
	var2 = njSqrt(pl1->vx * pl1->vx + pl1->vy * pl1->vy + pl1->vz * pl1->vz);
	var3 = njSqrt(pl2->vx * pl2->vx + pl2->vy * pl2->vy + pl2->vz * pl2->vz);
	var4 = var1 / (var2 * var3);
	var4 = fabs(var4);
	if (var4 > 0.975f)
	{
		return 1;
	}
	return 0;
}
