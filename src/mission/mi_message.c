#include "decls.h"
extern void ReleaseMiMessage();
void ReleaseMiMessage();
void NH_MSG_Close(struct MSGC *msgc);
void MSG_ReleaseTexture2();
void MSG_Close(struct MSGC *msgc);
void MSG_Disp(struct MSGC *msgc);
extern struct stcMiMessage *pMiMsg;

// FUNCTION: SADX 0x00498b00
unsigned short GetMiMsgMode()
{
	if (pMiMsg == 0)
	{
		return 5;
	}
	return pMiMsg->u16Mode;
}

// STUB: SADX 0x00498b20
void ChangeMiMessageNo(unsigned short u16MsgNo)
{
}

// FUNCTION: SADX 0x00498b80
void ReleaseMiMessage()
{
	if (pMiMsg)
	{
		if ((int)pMiMsg->pBuf != 0)
		{
			NH_MSG_Close((struct MSGC *)((char *)pMiMsg + 8));
			MSG_ReleaseTexture2();
			syFree(pMiMsg->pBuf);
		}
		else
		{
			MSG_Close((struct MSGC *)((char *)pMiMsg + 8));
			MSG_ReleaseTexture2();
		}
		MSG_Disp(0);
		syFree(pMiMsg);
		pMiMsg = 0;
	}
}

// STUB: SADX 0x00498be0
void SetMiMessage_Main(unsigned short u16MsgNo, unsigned short u16MsgFrame)
{
}
