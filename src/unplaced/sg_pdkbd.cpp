#include "decls.h"
extern int _sg_pad_port_tbl_[4];
extern int _sg_pdkbd_data_[4][3];

// FUNCTION: SADX 0x00432550
int *pdKbdGetData(int port)
{
	int *var2;
	int var1;
	var2 = &_sg_pad_port_tbl_[0];
	var1 = 0;
	do
	{
		if (*var2 == port)
		{
			return _sg_pdkbd_data_[var1];
		}
		var1++;
		var2++;
	} while (var1 != 4);
	return 0;
}
