#include "decls.h"
extern unsigned char seqVars[512];

// FUNCTION: SADX 0x00688fd0
long SeqCheck()
{
	switch (GetPlayerCharacterName(0))
	{
	case 0:
		if (EV_CheckCansel() != 0)
			return 1;
		return seqVars[128];
	case 2:
		return seqVars[192];
	case 3:
	case 5:
	case 6:
	case 7:
		return 1;
	}
	return 0;
}

// STUB: SADX 0x00689210
void ObjectSSBarricade(struct task *tp)
{
}
