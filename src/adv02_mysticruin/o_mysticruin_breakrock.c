#include "decls.h"
extern unsigned char seqVars[512];

// FUNCTION: SADX 0x006aded0
int GetBreakRockState()
{
	int var1 = GetPlayerCharacterName(0);

	switch (var1)
	{
	case 0:
		return seqVars[150];
	case 2:
		return seqVars[213];
	case 3:
		return seqVars[273];
	case 6:
		return seqVars[402];
	case 7:
		return seqVars[460];
	}
	return 0;
}
