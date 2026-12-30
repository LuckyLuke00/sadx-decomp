#include "decls.h"
extern "C" double fabs(double param_1);
extern struct ANIMDATA animdataarray[5];
extern struct OCMDATA ocmdataarray[100];
void ObjectSkydeck_OCM(struct task *tp);
extern struct task *ocmtp;

// STUB: SADX 0x0084c000
void ObjectSkydeck_OCM_Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x0084c050
void ObjectSkydeck_OCM_End(struct task *tp)
{
	if (ocmtp == tp)
	{
		ocmtp = NULL;
	}
}

// STUB: SADX 0x0084c070
void ObjectSkydeck_OCM(struct task *tp)
{
}

// STUB: SADX 0x0084c0a0
struct OCMDATA *OCMregister(struct taskwk *otwp)
{
	return (struct OCMDATA *)0;
}

// STUB: SADX 0x0084c110
long OCMunregister(struct OCMDATA *ocmdata)
{
	return (long)0;
}

// FUNCTION: SADX 0x0084c130
struct OCMDATA *OCMsearchRideobj()
{
    int var1;
    struct OCMDATA *var2;
    var2 = ocmdataarray;
    for (var1 = 0; var1 < 100; var1++)
    {
        if (var2->twp)
        {
            if (var2->flag & 1)
                return var2;
        }
        var2++;
    }
    return NULL;
}

// FUNCTION: SADX 0x0084c3e0
struct OCMDATA *OCMsearchNearobjByTypePosRangeFlagmask(signed char stype, struct NJS_POINT3 *spos, float range, float rangey, signed char sflag, signed char mask)
{
	struct OCMDATA *var1 = ocmdataarray;
	int var2;
	float var3;
	float var4;
	float var5;
	float var6;

	var3 = spos->x;
	var4 = spos->y;
	var5 = spos->z;
	for (var2 = 0; var2 < 0x64; var2++)
	{
		if (var1->twp)
		{
			if (var1->type == stype)
			{
				if ((var1->flag & mask) == (sflag & mask))
				{
					var6 = var1->twp->pos.x - var3;
					var6 = fabs(var6);
					if (var6 < range)
					{
						var6 = var1->twp->pos.z - var5;
						var6 = fabs(var6);
						if (var6 < range)
						{
							var6 = var1->twp->pos.y - var4;
							var6 = fabs(var6);
							if (var6 < rangey)
							{
								return var1;
							}
						}
					}
				}
			}
		}
		var1++;
	}
	return 0;
}

// FUNCTION: SADX 0x0084c4d0
struct OCMDATA *OCMsearchObjByTypeFlagmaskNum(signed char stype, signed char sflag, signed char mask, signed char snum)
{
	struct OCMDATA *var1 = ocmdataarray;
	int var2;

	for (var2 = 0; var2 < 0x64; var2++)
	{
		if (var1->twp)
		{
			if (var1->type == stype)
			{
				if ((var1->flag & mask) == (sflag & mask))
				{
					if (var1->num == snum)
					{
						return var1;
					}
				}
			}
		}
		var1++;
	}
	return 0;
}

// FUNCTION: SADX 0x0084c520
long RegisterAnimCallbackFunc(long (*pfunc)(void *, int, long *), void *phint)
{
	if (pfunc != 0)
	{
		int var1;
		struct ANIMDATA *var2 = animdataarray;
		for (var1 = 0; var1 < 5; var1++)
		{
			if (var2->pfunc == 0)
			{
				var2->pfunc = pfunc;
				var2->timer = 0;
				var2->phint = phint;
				return 1;
			}
			var2++;
		}
	}
	return 0;
}
