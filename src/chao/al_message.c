#include "decls.h"
extern const unsigned long *pMsgList;
void FUN_0044c4b0(void *);

// FUNCTION: SADX 0x00716310
const unsigned long *AL_LoadMessageTable(char *fileid)
{
	return (const unsigned long *)(pMsgList = (const unsigned long *)(void *)AlMsgStrLoad(fileid));
}

// FUNCTION: SADX 0x00716330
void AL_ReleaseMessageTable()
{
	if (pMsgList)
	{
		FUN_0044c4b0((void *)pMsgList);
		pMsgList = 0;
	}
}

// FUNCTION: SADX 0x00716350
const char *AL_GetMessage(long MessageId)
{
	const char *var1 = 0;
	if (pMsgList != 0)
	{
		var1 = (const char *)pMsgList + *(int *)((char *)pMsgList + MessageId * 4);
	}
	return var1;
}
