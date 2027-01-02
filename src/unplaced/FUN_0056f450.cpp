#include "decls.h"

// FUNCTION: SADX 0x0056f450
unsigned char FUN_0056f450()
{
	unsigned char local_d;
	unsigned int local_cg;
	unsigned char *local_8g;

	local_cg = 0;
	local_8g = DAT_05ccc9d0;
	local_d = 0;
	do
	{
		local_d += (*local_8g & 0x80) == 0x80;
		local_8g++;
		local_cg++;
	} while (local_cg < 0x3c);
	return local_d;
}
