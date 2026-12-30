#include "decls.h"
void NH_MSG_Close(struct MSGC *msgc);
void drawmessage(struct ALERT_TASK_WORK *wk);
extern char *AlertMsgBuf;

// STUB: SADX 0x0059c810
void AlertWindowTask(struct task *tp)
{
}

// STUB: SADX 0x0059ca00
void drawmessage(struct ALERT_TASK_WORK *wk)
{
}

// STUB: SADX 0x0059cc00
struct task *OpenAlertWindow(int level, struct ALERT_PARAM *Param)
{
	return (struct task *)0;
}

// FUNCTION: SADX 0x0059cdb0
void AlertWindowDestructor(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	if (*(int *)((char *)local_8 + 0x54) != 0)
	{
		NH_MSG_Close((struct MSGC *)((char *)local_8 + 0x2c));
		if (AlertMsgBuf != 0)
		{
			syFree(AlertMsgBuf);
			AlertMsgBuf = 0;
		}
	}
}

// FUNCTION: SADX 0x0059ce00
long CloseAlertWindow(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	if (*(unsigned char *)local_8 == 1)
	{
		*(char *)local_8 = 2;
		if (*(int *)((char *)local_8 + 0x54) != 0)
		{
			NH_MSG_Close((struct MSGC *)((char *)local_8 + 0x2c));
			if (AlertMsgBuf != 0)
			{
				syFree(AlertMsgBuf);
				AlertMsgBuf = 0;
			}
		}
		return 1;
	}
	else
	{
		return 0;
	}
}
