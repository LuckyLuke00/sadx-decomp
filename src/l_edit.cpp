#include "decls.h"
extern char *JimakuPanel003[5];
extern char *JimakuPanel004[5];
extern char *JimakuPanel002[5];
extern char *JimakuPanel005[5];
extern char *JimakuPanel006[5];
void DialogJimakuInit();
void DialogJimakuPut(char *str);
extern long Language;
int FUN_00502cd0();
extern int loop_count_count;
extern volatile int gu32loop_count;
extern struct _LIST_DATA *listData;
extern void *DAT_05cc3564;
extern unsigned char DAT_05cc3560;
extern unsigned char DAT_05cc3568;
extern int DAT_05cc356c;
extern unsigned char DAT_05cc3570;
void FUN_00503160();

// GLOBAL: SADX 0x025ddb80
static char *JimakuPanel001[5];

// FUNCTION: SADX 0x00502ac0
void DialogJimakuProcSR(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502b20
void DialogJimakuProcSRC(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel003[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502b90
void DialogJimakuProcSRF(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel004[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502c00
void DialogJimakuProcYN(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel005[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel006[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502c60
void DialogJimakuProcYNS(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel005[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel006[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502f00
int dsVMSLoadGame()
{
	int local_8;
	local_8 = FUN_00502cd0();
	return local_8;
}

// FUNCTION: SADX 0x005030d0
int dsVMSCheckGame()
{
	return 0xf;
}

// FUNCTION: SADX 0x005030e0
int FUN_005030e0()
{
	return 1;
}

// FUNCTION: SADX 0x005030f0
void InitGCMemocaState()
{
	DAT_05cc3560 = 1;
	DAT_05cc3568 = 0;
	DAT_05cc356c = 0;
	DAT_05cc3570 = 0;
	DAT_05cc3564 = NULL;
}

// FUNCTION: SADX 0x00503120
void l_edit_Init()
{
	loop_count_count = 0;
	gu32loop_count = 0;
	if (listData != 0)
	{
		ReleaseLineList();
	}
}

// FUNCTION: SADX 0x00503150
void SaveMissionData()
{
	FUN_00503160();
}
