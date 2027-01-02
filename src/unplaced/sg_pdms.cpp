#include "decls.h"
#include "../advertise.h"
#include <string.h>
struct PDS_MOUSE_INFO
{
	Uint8 reserved;
	Uint8 button;
	Uint8 axis;
};

// GLOBAL: SADX 0x05ada118
static struct PDS_MOUSE_BUTTON _sg_pdms_button_[4];

// GLOBAL: SADX 0x05ada178
static struct PDS_MOUSE_INFO DAT_05ada178[4];

// GLOBAL: SADX 0x05ada188
static struct PDS_MOUSE_AXIS DAT_05ada188[4];

// FUNCTION: SADX 0x00432430
const PDS_MOUSE_BUTTON *pdMouseGetButton(Uint32 port)
{
	return &_sg_pdms_button_[port];
}

// FUNCTION: SADX 0x00432450
const PDS_MOUSE_AXIS *pdMouseGetAxis(Uint32 port)
{
	return &DAT_05ada188[port];
}

// FUNCTION: SADX 0x00432470
void pdMouseInit(void)
{
	int var1;
	struct PDS_MOUSE_BUTTON *var2;
	struct PDS_MOUSE_AXIS *var3;

	var3 = DAT_05ada188;
	var2 = _sg_pdms_button_;
	for (var1 = 0; var1 != 4; var1++)
	{
		var2->on = 0;
		var2->off = 0;
		var2->press = 0;
		var2->release = 0;
		var2->old = 0;
		var2->connect = 0;
		var2->opt = 0;
		memset(var2->reserved, 0, 5);
		var2->reserved[1] = 0;
		var3->over = 0;
		var3->reserved = 0;
		var3->x = 0;
		var3->y = 0;
		var3->z = 0;
		memset(var3->axis, 0, sizeof(var3->axis));
		var3++;
		var2++;
	}
	FUN_00405f00()->MouseInit(DAT_05ada178, _sg_pdms_button_, DAT_05ada188, 4);
}

// FUNCTION: SADX 0x00432510
void pdMouseExit(void)
{
	FUN_00405f00()->MouseFinish();
}
