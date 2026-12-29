#include "decls.h"
extern const unsigned long kCrc32Tbl[256];

// FUNCTION: SADX 0x00446e70
unsigned long AL_Crc32(const unsigned char *data, int len, unsigned long initial, unsigned long final)
{
	while (len != 0)
	{
		initial = (initial >> 8) ^ kCrc32Tbl[(initial & 0xff) ^ *data];
		data++;
		len--;
	}
	return initial ^ final;
}
