#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00921410
int Magic::RenderCore::DeviceUtility::GetSizeByPixelFormatInBit(int param_1)
{
	int var1 = 0;
	switch (param_1)
	{
	case 15:
		var1 = 4;
		break;
	case 8:
	case 13:
	case 16:
	case 17:
	case 18:
	case 19:
		var1 = 8;
		break;
	case 14:
		var1 = 12;
		break;
	case 4:
	case 5:
	case 6:
	case 7:
	case 20:
	case 24:
	case 26:
		var1 = 16;
		break;
	case 1:
		var1 = 24;
		break;
	case 2:
	case 3:
	case 9:
	case 10:
	case 11:
	case 21:
	case 22:
	case 23:
	case 25:
	case 27:
	case 29:
		var1 = 32;
		break;
	case 12:
	case 28:
	case 30:
		var1 = 64;
		break;
	case 31:
		var1 = 128;
		break;
	}
	return var1;
}
