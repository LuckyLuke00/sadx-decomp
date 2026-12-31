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
int FUN_0056d680(int param_1, const short **param_2, const void **param_3, enum mesdata_type param_4);
int FUN_0056d700(const short *param_1);
int FUN_0056d770(const short *param_1);
int FUN_0056d7e0(short param_1);
const short *FUN_0056d800(const short *param_1);
const void *FUN_0056d830(const void *param_1, enum mesdata_type param_2);
void FUN_0056dc00();
void disp_message_draw_wait_button(struct MSGC *msgc_p);
void field_msg_back_fade(struct MSGC *param_1);
void field_msg_wait_message_loop(struct task *task_p);
extern const struct HintMessageTable *DAT_02678598[43][6];

// PLACEHOLDER: UNKNOWN_WAIT_MACRO: likely a macro, since the code is a do-while (0) block that shows a message for some frames, and seven functions repeat it.
#define UNKNOWN_WAIT_MACRO(param_1, param_2) \
	do \
	{ \
		long var1 = param_1; \
		while (var1 != 0 && hint_message_break == 0) \
		{ \
			if (loop_count == 0) \
			{ \
				MSG_Disp(param_2); \
			} \
			TH_Wait(); \
			var1--; \
			score_d_display = -1; \
		} \
	} while (0)

// PLACEHOLDER: UNKNOWN_MESSAGE_CONDITION: the original tests a value that is always 1 here, so its name is unknown.
#define UNKNOWN_MESSAGE_CONDITION 1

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

// FUNCTION: SADX 0x0056d220
long HintMessageInit(const long number, struct HintMessageMemory *data_p)
{
	const struct HintMessageTable *local_8w;
	const short *local_10;
	const void *local_cn;
	local_8w = DAT_02678598[((ssStageNumber << 8 | ssActNumber) & 0xff00) >> 8][Language] ? DAT_02678598[((ssStageNumber << 8 | ssActNumber) & 0xff00) >> 8][Language] : hint_message_tbl;
	if (local_8w != 0)
	{
		local_10 = local_8w[number].code;
		local_cn = local_8w[number].message;
		data_p->adx_index = -1;
		data_p->flag_index = -1;
		data_p->message_p = 0;
		local_cn = field_message_init(data_p, local_10, local_cn, ENUM_MESDATA_HINT);
		if (local_cn != 0)
		{
			data_p->message_p = local_cn != (const void *)-1 ? (const struct HintMessageString *)local_cn : 0;
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0056d310
long NpcMessageInit(const long number, struct NpcMessageMemory *data_p)
{
	const short *local_18;
	const void *local_8s;
	struct HintMessageMemory temp_data;
	if (npc_message_tbl != 0)
	{
		local_18 = npc_message_tbl[number].code;
		local_8s = npc_message_tbl[number].message;
		temp_data.adx_index = -1;
		temp_data.flag_index = -1;
		temp_data.message_p = 0;
		data_p->message_p = (const char **)field_message_init(&temp_data, local_18, local_8s, ENUM_MESDATA_NPC);
		data_p->flag_index = temp_data.flag_index;
		if (data_p->message_p != 0)
		{
			if (data_p->message_p == (const char **)-1)
			{
				data_p->message_p = 0;
			}
			return 1;
		}
	}
	return 0;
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

// FUNCTION: SADX 0x0056d4e0
void *field_message_init(struct HintMessageMemory *data_p, const short *code_p, const void *message_p, enum mesdata_type mes_data_type)
{
	int local_8g;
	int local_cg;
	if (code_p != 0)
	{
		while (*code_p != -2 && *code_p != -1)
		{
			switch (*code_p)
			{
			case -4:
				code_p++;
				data_p->adx_index = *code_p;
				break;
			case -6:
				code_p++;
				local_8g = FUN_0056d700(code_p);
				if (FUN_0056d680(local_8g, &code_p, &message_p, mes_data_type) == 0)
				{
					return 0;
				}
				break;
			case -7:
				code_p++;
				local_cg = FUN_0056d770(code_p);
				if (FUN_0056d680(local_cg, &code_p, &message_p, mes_data_type) == 0)
				{
					return 0;
				}
				break;
			case -5:
				code_p++;
				if (FUN_0056d7e0(*code_p) == 0)
				{
					code_p++;
					code_p = FUN_0056d800(code_p);
					if (code_p != 0)
					{
						message_p = FUN_0056d830(message_p, mes_data_type);
					}
					else
					{
						return 0;
					}
				}
				break;
			case -3:
				code_p++;
				data_p->flag_index = *code_p;
				break;
			default:
				return 0;
			}
			code_p++;
		}
	}
	return message_p != 0 ? (void *)message_p : (void *)-1;
}

// FUNCTION: SADX 0x0056d680
int FUN_0056d680(int param_1, const short **param_2, const void **param_3, enum mesdata_type param_4)
{
	if (param_1 == 0)
	{
		(*param_2)++;
		*param_2 = FUN_0056d800(*param_2);
		if (*param_2 != 0)
		{
			*param_3 = FUN_0056d830(*param_3, param_4);
		}
		else
		{
			return 0;
		}
	}
	else
	{
		while (*++*param_2 >= 0)
		{
		}
		(*param_2)--;
	}
	return 1;
}

// FUNCTION: SADX 0x0056d700
int FUN_0056d700(const short *param_1)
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
int FUN_0056d770(const short *param_1)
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
const short *FUN_0056d800(const short *param_1)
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

// FUNCTION: SADX 0x0056d830
const void *FUN_0056d830(const void *param_1, enum mesdata_type param_2)
{
	const struct HintMessageString *local_8g;
	const char **local_cg;
	if (param_1 != 0)
	{
		switch (param_2)
		{
		case ENUM_MESDATA_HINT:
			local_8g = (const struct HintMessageString *)param_1;
			while ((++local_8g)->message != 0)
			{
			}
			local_8g++;
			return local_8g;
		case ENUM_MESDATA_NPC:
			local_cg = (const char **)param_1;
			while (*++local_cg != 0)
			{
			}
			local_cg++;
			return local_cg;
		default:
			return 0;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0056d8b0
void disp_message_wait(const struct HintMessageString *message_p)
{
	const char *local_8;
	FUN_0056dc00();
	while ((local_8 = message_p->message) != 0 && hint_message_break == 0)
	{
		disp_message_get(&DAT_05ccde30, (char *)local_8);
		if (message_p->wait != 0)
		{
			UNKNOWN_WAIT_MACRO(message_p->wait, &DAT_05ccde30);
		}
		else
		{
			disp_message_draw_wait_button(&DAT_05ccde30);
		}
		message_p++;
	}
	disp_message_after(&DAT_05ccde30);
}

// FUNCTION: SADX 0x0056d970
void disp_message_get(struct MSGC *msgc_p, char *message_p)
{
	if (window_open == 0)
	{
		NH_MSG_OpenMain(msgc_p);
		if (hint_adx_status != 0)
		{
			msgc_p->kind = 1;
		}
		MSG_Puts(msgc_p, message_p);
		MSG_LoadTexture(msgc_p);
		if (UNKNOWN_MESSAGE_CONDITION)
		{
			field_msg_back_fade(msgc_p);
			window_open = 1;
		}
	}
	else
	{
		field_msg_front_fade(msgc_p, 7, -32);
		MSG_Cls(msgc_p);
		MSG_Puts(msgc_p, message_p);
		MSG_LoadTexture(msgc_p);
		if (UNKNOWN_MESSAGE_CONDITION)
		{
			field_msg_front_fade(msgc_p, 7, 32);
		}
	}
}

// FUNCTION: SADX 0x0056da30
void field_msg_front_fade(struct MSGC *msgc_p, long time, long rate)
{
	long local_8;
	for (local_8 = time; local_8 != 0; local_8--)
	{
		msgc_p->fc.argb.a = msgc_p->fc.argb.a + rate < 0 ? 0 : (msgc_p->fc.argb.a + rate > 255 ? 255 : msgc_p->fc.argb.a + rate);
		UNKNOWN_WAIT_MACRO(1, msgc_p);
	}
}

// FUNCTION: SADX 0x0056daf0
void field_msg_back_fade(struct MSGC *param_1)
{
	param_1->bc.argb.a = 0;
	param_1->fc.argb.a = 0;
	FUN_0056db40(param_1, 0xa, 0xc);
	param_1->bc.argb.a = 0x80;
	field_msg_front_fade(param_1, 0xa, 0x18);
	param_1->fc.argb.a = 0xff;
}

// FUNCTION: SADX 0x0056db40
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3)
{
	long local_8;
	for (local_8 = param_2; local_8 != 0; local_8--)
	{
		param_1->bc.argb.a = param_1->bc.argb.a + param_3 < 0 ? 0 : (param_1->bc.argb.a + param_3 > 255 ? 255 : param_1->bc.argb.a + param_3);
		UNKNOWN_WAIT_MACRO(1, param_1);
	}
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

// FUNCTION: SADX 0x0056dc40
void FUN_0056dc40(struct MSGC *param_1)
{
	field_msg_front_fade(param_1, 10, -24);
	param_1->fc.argb.a = 0;
	FUN_0056db40(param_1, 10, -12);
	param_1->bc.argb.a = 0;
	UNKNOWN_WAIT_MACRO(2, param_1);
}

// FUNCTION: SADX 0x0056dcc0
void disp_message_draw_wait_button(struct MSGC *msgc_p)
{
	do
	{
		UNKNOWN_WAIT_MACRO(1, msgc_p);
	} while ((per[0]->press & (hold_button | jump_button)) == 0 && hint_message_break == 0);
}

// FUNCTION: SADX 0x0056e0d0
void disp_main_message(char * *message)
{
	char **local_8g;
	char *local_cg;
	local_8g = message;
	FUN_0056dc00();
	while ((local_cg = *local_8g++) != 0 && hint_message_break == 0)
	{
		disp_message_get(&DAT_05ccde30, local_cg);
		UNKNOWN_WAIT_MACRO(60, &DAT_05ccde30);
	}
	disp_message_after(&DAT_05ccde30);
}

// FUNCTION: SADX 0x0056e170
void disp_main_messageTime(char * *message)
{
	char **local_8g;
	char *local_cg;
	local_8g = message;
	FUN_0056dc00();
	while ((local_cg = *local_8g++) != 0 && hint_message_break == 0)
	{
		disp_message_get(&DAT_05ccde30, local_cg);
		UNKNOWN_WAIT_MACRO(message_time, &DAT_05ccde30);
	}
	disp_message_after(&DAT_05ccde30);
}

// FUNCTION: SADX 0x0056e210
void field_msg_create_man(void (*thread_func)(void *), void *arg_p, long adx_use)
{
	struct task *local_8w;
	struct anywk *local_cn;
	signed char *local_10;
	local_8w = CreateElementalTask(0, 6, field_msg_wait_message_loop);
	HintMessageStop();
	if (local_8w != 0)
	{
		local_cn = (struct anywk *)CAlloc(1, 20);
		if (local_cn != 0)
		{
			local_10 = mes_status_out_p;
			if (local_10 != 0)
			{
				local_cn->work.ptr[0] = local_10;
				*local_10 = 1;
				mes_status_out_p = 0;
			}
			local_cn->work.ptr[1] = (void *)thread_func;
			local_cn->work.ptr[2] = arg_p;
			local_cn->work.sl[4] = adx_use;
			local_8w->awp = local_cn;
		}
		else
		{
			DestroyTask(local_8w);
		}
	}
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
