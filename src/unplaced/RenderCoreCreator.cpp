#include "decls.h"
#include "../advertise.h"

namespace Magic
{
namespace RenderCore
{
bool InitRenderCore(RenderDevice *param_1);
}
}

// FUNCTION: SADX 0x00922530
void FUN_00922530(void)
{
	if (DAT_062992fc != NULL)
	{
		DAT_062992fc->FUN_00920b60();
		DAT_062992fc = NULL;
	}
}

// DIFF: code: the only caller is still a stub, so the compiler passes the argument in another way.
// FUNCTION: SADX 0x00922550
bool Magic::RenderCore::InitRenderCore(RenderDevice *param_1)
{
	if (DAT_062992fc == NULL)
	{
		DAT_062992fc = param_1;
		param_1->FUN_00920eb0();
		return true;
	}
	return false;
}
