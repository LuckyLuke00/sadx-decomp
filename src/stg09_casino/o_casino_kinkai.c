#include "decls.h"

// GLOBAL: SADX 0x048099b0
static struct TEXUVINFO2 texuv2info[1];

extern long KinkaiNum;
extern struct taskwk *pkinkaitwp;

// FUNCTION: SADX 0x0086caa0
void ObjectCasinoKinkaiEnd(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	FUN_008895d0(tp);
	if (pkinkaitwp == var1)
	{
		pkinkaitwp = NULL;
	}
	FUN_007d21b0(&texuv2info, 2);
}

// FUNCTION: SADX 0x0086cc20
int GetKinkaiNum()
{
	if (pkinkaitwp != NULL)
	{
		if (KinkaiNum < 0 || KinkaiNum > 9999)
		{
			return 9999;
		}
		return KinkaiNum;
	}
	return 0;
}

// FUNCTION: SADX 0x0086cc40
long SetKinkaiNum(int num)
{
	if (pkinkaitwp != 0)
	{
		KinkaiNum = num;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0086d1e0
void ObjectCasinoKinkai(struct task *tp)
{
	if (CheckRangeOutWithR(tp, 360010.0f) == 0)
	{
		ObjectCasinoKinkaiInit(tp);
	}
}
