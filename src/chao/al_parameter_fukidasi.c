#include "decls.h"
extern struct task *pChaoParamFukidasiTask;

// FUNCTION: SADX 0x0045cac0
void ParamFukidasiDestructor(struct task *tp)
{
	if (pChaoParamFukidasiTask == tp)
	{
		pChaoParamFukidasiTask = 0;
	}
	if (tp->awp != 0)
	{
		syFree(tp->awp);
		tp->awp = 0;
	}
}

// FUNCTION: SADX 0x0045caf0
void AL_CloseParameterFukidasi(struct task *pChaoTask)
{
	if (pChaoParamFukidasiTask != NULL)
	{
		struct OBJ_CONDITION *var1 = (struct OBJ_CONDITION *)pChaoParamFukidasiTask->awp;
		if ((*(int *)((char *)var1 + 0x38) == (int)pChaoTask) || (pChaoTask == NULL))
		{
			var1->scCount = 7;
			pChaoParamFukidasiTask = NULL;
		}
	}
}

// FUNCTION: SADX 0x0045cb20
void AL_CloseParameterFukidasiWait(struct task *pChaoTask)
{
	struct anywk *var1;

	if (pChaoParamFukidasiTask == 0)
	{
		return;
	}
	var1 = pChaoParamFukidasiTask->awp;
	if (*(struct task **)((char *)var1 + 0x38) != pChaoTask)
	{
		return;
	}
	var1->work.ub[0] = 6;
	var1->work.sl[1] = 0;
}

// STUB: SADX 0x0045cd00
void AL_OpenParameterFukidasiDakko(struct task *pChaoTask)
{
}
