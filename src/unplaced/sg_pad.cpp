#include "decls.h"
extern int _sg_pad_port_tbl_[4];
extern struct PDS_PERIPHERAL DAT_05ad9db8[4];

// FUNCTION: SADX 0x00430e60
const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
	int var1;
	int *var2;
	var2 = &_sg_pad_port_tbl_[0];
	var1 = 0;
	do
	{
		if (*var2 == port)
		{
			return &DAT_05ad9db8[var1];
		}
		var1++;
		var2++;
	} while (var1 != 4);
	return 0;
}
