#include "decls.h"
#include <stdlib.h>
long syRtcGetDate(SYS_RTC_DATE *date);
void syRtcDateToCount(const SYS_RTC_DATE *date, unsigned long *count);
void FUN_00436aa0(int param_1, int param_2);
void FUN_00436b70(int param_1);
extern Uint32 _sg_pad_port_tbl_[4];
struct DAT_05ada448_0
{
	Uint32 field_0x0;
	struct PDS_VIBPARAM field_0x4;
	Uint32 field_0xc;
	int field_0x10;
	int field_0x14;
};

// GLOBAL: SADX 0x05ada448
static struct DAT_05ada448_0 DAT_05ada448[4];

// FUNCTION: SADX 0x004351c0
void _pdVibMxServer(void)
{
	int var1;
	Uint32 var2;
	SYS_RTC_DATE var3;
	Uint32 var4;
	struct DAT_05ada448_0 *var5;

	var5 = DAT_05ada448;
	for (var1 = 0; var1 != 4; var1++)
	{
		if (var5->field_0x0 == 1 || var5->field_0x0 == 2)
		{
			syRtcGetDate(&var3);
			syRtcDateToCount(&var3, &var4);
			if (var5->field_0xc <= var4)
			{
				var5->field_0x0 = 3;
			}
		}
		if (var5->field_0x0 == 1)
		{
			var2 = abs(var5->field_0x4.power) * 1428;
			if (var2 > 10000)
			{
				var2 = 10000;
			}
			FUN_00436aa0(var1, var2);
			var5->field_0x14++;
		}
		if (var5->field_0x0 == 3)
		{
			FUN_00436b70(var1);
			var5->field_0x0 = 0;
		}
		var5++;
	}
}

// FUNCTION: SADX 0x00435270
void _pdVibMxInit(void)
{
	int var1;
	struct DAT_05ada448_0 *var5;

	var5 = DAT_05ada448;
	for (var1 = 0; var1 != 4; var1++)
	{
		var5->field_0x0 = 0;
		var5++;
	}
	njEntryWaitVSyncFunc(_pdVibMxServer);
}

// FUNCTION: SADX 0x004352a0
void _pdVibMxFinish(void)
{
	njDeleteWaitVSyncFunc(_pdVibMxServer);
}

// PLACEHOLDER: UNKNOWN_PORT_INLINE: the two functions below hold the same search, in which the pointer never moves; its original name is unknown.
static __inline Uint32 UNKNOWN_PORT_INLINE(Uint32 port)
{
	Uint32 var1;
	Uint32 *var2;

	var2 = _sg_pad_port_tbl_;
	for (var1 = 0; var1 != 4; var1++)
	{
		if (*var2 == port)
		{
			return var1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004352b0
Sint32 pdVibMxStart(Uint32 port, const PDS_VIBPARAM *param)
{
	Uint32 var1;
	SYS_RTC_DATE var2;
	Uint32 var3;
	struct DAT_05ada448_0 *var4;

	var1 = UNKNOWN_PORT_INLINE(port);
	if (param != NULL && var1 < 4)
	{
		var4 = &DAT_05ada448[var1];
		if (var4->field_0x0 < 1)
		{
			syRtcGetDate(&var2);
			syRtcDateToCount(&var2, &var3);
			if (param->flag & 1)
			{
				var4->field_0xc = var3 + 100;
			}
			else
			{
				var4->field_0xc = var3 + 1;
			}
			var4->field_0x0 = 1;
			var4->field_0x4 = *param;
			var4->field_0x14 = 0;
		}
		else
		{
			return -1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00435370
Sint32 pdVibMxStop(Uint32 port)
{
	struct DAT_05ada448_0 *var1;

	var1 = &DAT_05ada448[UNKNOWN_PORT_INLINE(port)];
	if (var1->field_0x0 < 3)
	{
		var1->field_0x0 = 3;
		return 0;
	}
	return -1;
}
