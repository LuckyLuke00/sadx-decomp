#include "decls.h"
void FUN_0056dc40(struct MSGC *param_1);
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3);
extern void disp_message_get(struct MSGC *msgc_p, char *message_p);
extern void disp_message_after(struct MSGC *msgc_p);
void FUN_0056dc40(struct MSGC *param_1);
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3);
extern int loop_count;
void FUN_0056dc40(struct MSGC *param_1);
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3);
void *field_message_init(struct HintMessageMemory *data_p, const short *code_p, const void *message_p, enum mesdata_type mes_data_type);
void disp_message_get(struct MSGC *msgc_p, char *message_p);
void disp_message_after(struct MSGC *msgc_p);
void FUN_0056dc40(struct MSGC *param_1);
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3);
extern signed char *mes_status_out_p_now;
extern struct MSGC DAT_05ccde30;
extern long window_open;
void FUN_0056dc40(struct MSGC *param_1);
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3);
extern unsigned char seqVars[512];
void FUN_0056d4a0(long param_1);
extern const struct HintMessageTable *hint_message_tbl;
extern const struct NpcMessageTable *npc_message_tbl;
extern long message_status;
extern long hint_adx_status;
extern long hint_message_break;
extern signed char *mes_status_out_p;
extern long message_time;

// FUNCTION: SADX 0x0056d170
void HintMainMessages(const char * *message)
{
	field_msg_create_man((void (*)(void *))disp_main_message, (void *)message, 0);
}

// FUNCTION: SADX 0x0056d190
void HintMainMessagesTime(const char * *message, long time)
{
	message_time = time;
	field_msg_create_man((void (*)(void *))disp_main_messageTime, (void *)message, 0);
	return;
}

// FUNCTION: SADX 0x0056d1b0
void HintRegistStatusPointer(signed char *status_p)
{
	mes_status_out_p = status_p;
}

// FUNCTION: SADX 0x0056d1c0
void NpcMessageDataInit(const struct NpcMessageTable *table)
{
	npc_message_tbl = table;
	message_status = 0;
	hint_adx_status = 0;
	hint_message_break = 0;
}

// FUNCTION: SADX 0x0056d1f0
void HintMessageDataInit(const struct HintMessageTable *table)
{
	hint_message_tbl = table;
	message_status = 0;
	hint_adx_status = 0;
	hint_message_break = 0;
}

// STUB: SADX 0x0056d220
long HintMessageInit(const long number, struct HintMessageMemory *data_p)
{
	return (long)0;
}

// FUNCTION: SADX 0x0056d3a0
void HintMessageStart(const struct HintMessageMemory *data_p)
{
	long local_8;

	if (data_p->adx_index > -1)
	{
		Serif_Play(data_p->adx_index);
		local_8 = 1;
	}
	else
	{
		local_8 = 0;
	}
	if (data_p->message_p != 0)
	{
		field_msg_create_man((void (*)(void *))disp_message_wait, (void *)data_p->message_p, local_8);
	}
	FUN_0056d4a0(data_p->flag_index);
}

// FUNCTION: SADX 0x0056d400
void NpcMessageStart(const struct NpcMessageMemory *data_p)
{
	if (*(int *)data_p != 0)
	{
		field_msg_create_man((void (*)(void *))disp_npc_message_wait, *(void **)data_p, 0);
	}
	FUN_0056d4a0(*(long *)((char *)data_p + 4));
}

// FUNCTION: SADX 0x0056d440
long HintMessageCheck()
{
	int iVar1;
	iVar1 = Serif_Status();
	if (iVar1 == 5)
	{
		Serif_Stop();
		return message_status;
	}
	if (iVar1 == 0)
	{
		return message_status;
	}
	return 1;
}

// FUNCTION: SADX 0x0056d480
void HintMessageStop()
{
	hint_message_break = 1;
	Serif_Stop();
}

// FUNCTION: SADX 0x0056d4a0
void FUN_0056d4a0(long param_1)
{
	if (param_1 > -1)
	{
		if ((param_1 & 0x4000) != 0)
		{
			seqVars[param_1 & 0xffffbfff] = 1;
		}
		else
		{
			seqVars[param_1] = 0;
		}
	}
}

// STUB: SADX 0x0056d4e0
void *field_message_init(struct HintMessageMemory *data_p, const short *code_p, const void *message_p, enum mesdata_type mes_data_type)
{
	return (void *)0;
}

// STUB: SADX 0x0056d680
int FUN_0056d680(int param_1, int *param_2, int *param_3, int param_4)
{
	return (int)0;
}

// FUNCTION: SADX 0x0056d700
int FUN_0056d700(short *param_1)
{
	int local_8;

	do
	{
		local_8 = (short)*param_1;
		if ((local_8 & 0x4000) != 0)
		{
			if (EV_CheckExec(local_8 & 0xffffbfff) != 0)
			{
				return 1;
			}
		}
		else
		{
			if (EV_CheckExec(local_8) == 0)
			{
				return 1;
			}
		}
		param_1++;
	}
	while ((short)*param_1 >= 0);
	return 0;
}

// FUNCTION: SADX 0x0056d770
int FUN_0056d770(short *param_1)
{
	int local_8;
	do
	{
		local_8 = *param_1;
		if (local_8 & 0x4000)
		{
			if (seqVars[local_8 & 0xffffbfff])
			{
				return 1;
			}
		}
		else
		{
			if (!seqVars[local_8])
			{
				return 1;
			}
		}
		param_1++;
	} while (*param_1 >= 0);
	return 0;
}

// FUNCTION: SADX 0x0056d7e0
int FUN_0056d7e0(short param_1)
{
	int local_8;
	local_8 = 1 << GetPlayerNumber();
	return (int)param_1 & local_8;
}

// FUNCTION: SADX 0x0056d800
short * FUN_0056d800(short *param_1)
{
	while (*param_1 != -1)
	{
		if (*param_1 == -2)
		{
			return param_1;
		}
		param_1 = param_1 + 1;
	}
	return 0;
}

// STUB: SADX 0x0056d830
int * FUN_0056d830(int *param_1, int param_2)
{
	return (int *)0;
}

// STUB: SADX 0x0056d8b0
void disp_message_wait(const struct HintMessageString *message_p)
{
}

// STUB: SADX 0x0056d970
void disp_message_get(struct MSGC *msgc_p, char *message_p)
{
}

// STUB: SADX 0x0056da30
void field_msg_front_fade(struct MSGC *msgc_p, long time, long rate)
{
}

// FUNCTION: SADX 0x0056daf0
void field_msg_back_fade(struct MSGC *msgc_p, long time, long rate)
{
	msgc_p->bc.argb.a = 0;
	msgc_p->fc.argb.a = 0;
	FUN_0056db40(msgc_p, 0xa, 0xc);
	msgc_p->bc.argb.a = 0x80;
	field_msg_front_fade(msgc_p, 0xa, 0x18);
	msgc_p->fc.argb.a = 0xff;
}

// FUNCTION: SADX 0x0056dc00
void FUN_0056dc00()
{
	message_status = 1;
	PauseDisable();
}

// FUNCTION: SADX 0x0056dc20
void disp_message_after(struct MSGC *msgc_p)
{
	if (window_open != 0)
	{
		FUN_0056dc40(msgc_p);
	}
	PauseEnable();
}

// STUB: SADX 0x0056dc40
void FUN_0056dc40(struct MSGC *param_1)
{
}

// STUB: SADX 0x0056dcc0
void disp_message_draw_wait_button(struct MSGC *msgc_p)
{
}

// STUB: SADX 0x0056e0d0
void disp_main_message(char * *message)
{
}

// STUB: SADX 0x0056e170
void disp_main_messageTime(char * *message)
{
}

// STUB: SADX 0x0056e210
void field_msg_create_man(void (*thread_func)(void *), void *arg_p, long adx_use)
{
}

// FUNCTION: SADX 0x0056e2b0
void field_msg_wait_message_loop(struct task *task_p)
{
	struct anywk *local_8g;
	struct thread *local_cg;

	local_8g = task_p->awp;
	if ((local_8g->work.ul[3] != 0) && (loop_count == 0))
	{
		hint_message_break = 0;
		local_cg = TH_Create(local_8g->work.ptr[1], local_8g->work.ptr[2], 0);
		TH_SetDest(local_cg, field_msg_thread_end);
		DestroyTask(task_p);
	}
	if (message_status == 0)
	{
		if (local_8g->work.ptr[0] != 0)
		{
			mes_status_out_p_now = (signed char *)local_8g->work.ptr[0];
		}
		hint_adx_status = (int)local_8g->work.ptr[4];
		message_status = 1;
		local_8g->work.ul[3] = 1;
	}
}

// FUNCTION: SADX 0x0056e360
void field_msg_thread_end()
{
	if (window_open != 0)
	{
		NH_MSG_Close(&DAT_05ccde30);
		window_open = 0;
	}
	message_status = 0;
	if (mes_status_out_p_now != 0)
	{
		*(char *)mes_status_out_p_now = 0;
		mes_status_out_p_now = 0;
	}
}
