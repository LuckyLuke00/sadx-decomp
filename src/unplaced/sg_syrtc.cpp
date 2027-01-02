#include "decls.h"
#include <time.h>

// FUNCTION: SADX 0x00430fc0
Sint32 syRtcGetDate(SYS_RTC_DATE *date)
{
	__time64_t var1;
	struct tm *var2;

	if (date != NULL)
	{
		_time64(&var1);
		var2 = _localtime64(&var1);
		if (var2 != NULL)
		{
			date->year = (short)(var2->tm_year + 0x76c);
			date->month = (char)(var2->tm_mon + 1);
			date->day = (char)var2->tm_mday;
			date->hour = (char)var2->tm_hour;
			date->minute = (char)var2->tm_min;
			date->second = (char)var2->tm_sec;
			date->dayofweek = (char)var2->tm_wday;
			date->ageofmoon = 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x00431030
void syRtcDateToCount(const SYS_RTC_DATE *date, Uint32 *count)
{
	struct tm var1;

	if (date != 0 && count != 0)
	{
		var1.tm_year = date->year - 0x76c;
		var1.tm_mon = date->month - 1;
		var1.tm_mday = date->day;
		var1.tm_hour = date->hour;
		var1.tm_min = date->minute;
		var1.tm_sec = date->second;
		var1.tm_wday = date->dayofweek;
		*count = _mktime64(&var1);
	}
}

// FUNCTION: SADX 0x004310b0
Sint32 syRtcInit(void)
{
	njEntryWaitVSyncFunc((void (__cdecl *)(void))FUN_007d21b0);
	return 0;
}

// FUNCTION: SADX 0x004310c0
void syRtcFinish(void)
{
	njDeleteWaitVSyncFunc((void (__cdecl *)(void))FUN_007d21b0);
}
