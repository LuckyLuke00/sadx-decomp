#include "decls.h"
extern char DAT_009e1668[1];

// GLOBAL: SADX 0x060cb8ac
static struct TEX_PVMTABLE evpvm[1];

static void evmain(int code);

// FUNCTION: SADX 0x00758250
static void evmain(int code)
{
	if (--code)
	{
		return;
	}
	EV_MsgW(0x5a, (char *)&DAT_009e1668);
}

// GLOBAL: SADX 0x02c29870
struct EVTABLE2 __ev009c = {evmain, evpvm};
