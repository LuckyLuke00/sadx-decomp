#include "decls.h"
struct DialogPrmType;
enum DiaTypeEnum;
void OpenDialog(struct DialogPrmType *, int);
extern struct DialogPrmType DAT_009919e0[31];
extern long Language;
extern char *JimakuPanel029[5];

// GLOBAL: SADX 0x026313ac
static char *JimakuPanel001[5];

// FUNCTION: SADX 0x005a3f60
void DialogJimakuProcDel(struct DDlgType *ddltype)
{
	DrawFileDelDlgSub(ddltype);
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel029[Language]);
		break;
	}
	return;
}

// FUNCTION: SADX 0x005a3fc0
void AdvaOpenDialog(enum DiaTypeEnum dialog_type)
{
	OpenDialog(&DAT_009919e0[dialog_type], 0);
	return;
}

// FUNCTION: SADX 0x005a3fe0
void AdvaOpenDialogCsrLet(enum DiaTypeEnum dialog_type, signed char csr, signed char *csrp)
{
	OpenDialogCsrLet(&DAT_009919e0[dialog_type], csr, csrp);
}

// FUNCTION: SADX 0x005a4010
void AdvaOpenDialogQuick(enum DiaTypeEnum dialog_type, signed char csr, signed char *csrp)
{
	OpenDialogQuick(&DAT_009919e0[dialog_type], csr, csrp);
	return;
}
