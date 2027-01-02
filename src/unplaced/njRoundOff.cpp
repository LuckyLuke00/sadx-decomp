#include "decls.h"
#include <math.h>

// FUNCTION: SADX 0x0067eea0
Float njRoundOff(Float n)
{
	if (n < 0.0f)
	{
		n = -floor(fabs(n));
	}
	else
	{
		n = floor(fabs(n));
	}
	return n;
}
