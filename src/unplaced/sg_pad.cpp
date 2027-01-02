#include "decls.h"
#include "../advertise.h"
#include <string.h>
extern Uint32 _sg_pad_port_tbl_[4];
extern struct PDS_PERIPHERAL DAT_05ad9db8[4];
extern struct PDS_PERIPHERALINFO DAT_05ad9e88[4];
void _pdVibMxInit(void);
void _pdVibMxFinish(void);

// FUNCTION: SADX 0x00430e60
const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
	int var1;
	Uint32 *var2;

	var2 = _sg_pad_port_tbl_;
	for (var1 = 0; var1 != 4; var1++)
	{
		if (*var2 == port)
		{
			return &DAT_05ad9db8[var1];
		}
		var2++;
	}
	return NULL;
}

// FUNCTION: SADX 0x00430e90
void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf)
{
	int var1;
	struct PDS_PERIPHERAL *var2;
	struct PDS_PERIPHERALINFO *var3;

	var3 = DAT_05ad9e88;
	for (var1 = 0; var1 != 4; var1++)
	{
		var3->type = 0;
		memset(var3->reserved, 0, sizeof(var3->reserved));
		var3->is_root = 0;
		var3->area_code = 0;
		memset(var3->connector_dir, 0, sizeof(var3->connector_dir));
		memset(var3->product_name, 0, sizeof(var3->product_name));
		memset(var3->license, 0, sizeof(var3->license));
		var3->stdby_pow = 0;
		var3->max_pow = 0;
		var3++;
	}
	var2 = DAT_05ad9db8;
	var3 = DAT_05ad9e88;
	for (var1 = 0; var1 != 4; var1++)
	{
		var2->id = 0;
		var2->support = 0;
		var2->on = 0;
		var2->off = 0;
		var2->press = 0;
		var2->release = 0;
		var2->r = 0;
		var2->l = 0;
		var2->x1 = 0;
		var2->y1 = 0;
		var2->x2 = 0;
		var2->y2 = 0;
		var2->name = NULL;
		var2->extend = NULL;
		var2->old = 0;
		var2->info = var3;
		var2++;
		var3++;
	}
	FUN_00405f00()->PeripheralInit(DAT_05ad9db8, 4);
	njEntryWaitVSyncFunc((void (__cdecl *)(void))FUN_007d21b0);
	_pdVibMxInit();
}

// FUNCTION: SADX 0x00430f80
void pdExitPeripheral(void)
{
	_pdVibMxFinish();
	FUN_00405f00()->PeripheralFinish();
	njDeleteWaitVSyncFunc((void (__cdecl *)(void))FUN_007d21b0);
}
