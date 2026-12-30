#include "decls.h"
extern unsigned char seqVars[512];

// FUNCTION: SADX 0x006b9680
int GetSandSwitchOnOff()
{
	int iVar1 = GetPlayerCharacterName(0);
	int iVar2 = MRSandSwitchSeqVarID[iVar1];
	if (iVar2 >= 0)
		return seqVars[iVar2];
	return 0;
}
