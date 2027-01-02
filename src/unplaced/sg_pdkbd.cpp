#include "decls.h"
#include "../advertise.h"
#include <string.h>
extern Uint32 _sg_pad_port_tbl_[4];
extern struct PDS_KEYBOARD _sg_pdkbd_data_[4];
extern struct PDS_KEYBOARDINFO DAT_05ada200[4];

// FUNCTION: SADX 0x00432550
const PDS_KEYBOARD *pdKbdGetData(Uint32 port)
{
	int var1;
	Uint32 *var2;

	var2 = _sg_pad_port_tbl_;
	for (var1 = 0; var1 != 4; var1++)
	{
		if (*var2 == port)
		{
			return &_sg_pdkbd_data_[var1];
		}
		var2++;
	}
	return NULL;
}

// FUNCTION: SADX 0x00432580
void pdKbdInit(void)
{
	int var1;
	struct PDS_KEYBOARD *var2;
	struct PDS_KEYBOARDINFO *var3;

	var2 = _sg_pdkbd_data_;
	var3 = DAT_05ada200;
	for (var1 = 0; var1 != 4; var1++)
	{
		var2->ctrl = 0;
		var2->led = 0;
		memset(var2->key, 0, sizeof(var2->key));
		var2->info = var3;
		var2++;
		var3++;
	}
	FUN_00405f00()->KeyboardInit(_sg_pdkbd_data_, 4);
}

// FOLD: the game's link folded this copy into the one of sg_pdms.cpp (0x00432510).
void pdKbdExit(void)
{
	FUN_00405f00()->KeyboardFinish();
}
