#include "decls.h"
extern unsigned char seqVars[512];

// FUNCTION: SADX 0x006a2130
int chk_transform()
{
	int var1;

	var1 = GetPlayerNumber();
	switch (var1)
	{
		case 0:
			return seqVars[145];
		case 2:
			return seqVars[208];
		case 3:
			return seqVars[268];
		case 5:
			return seqVars[330];
		case 6:
			return seqVars[392];
		case 7:
			return seqVars[457];
	}
	return 0;
}
