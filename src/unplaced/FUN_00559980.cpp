#include "decls.h"

// FUNCTION: SADX 0x00559980
long FUN_00559980(int param_1, int param_2, int param_3)
{
	int local_10;
	long local_ci;
	int local_8g;

	switch (param_3)
	{
	case 0:
		local_8g = ucMinutes * 0x3c * 0x3c + ucSeconds * 0x3c + ucFrames;
		switch (param_1)
		{
		default:
			local_ci = clear_time_table[0][param_2];
			if (local_8g < local_ci)
			{
				local_10 = 1;
			}
			else
			{
				local_10 = 0;
			}
			break;
		case 2:
			local_10 = 1;
			break;
		case 3:
			local_ci = clear_time_table[1][param_2];
			if (local_8g <= local_ci)
			{
				local_10 = 1;
			}
			else
			{
				local_10 = 0;
			}
			break;
		case 5:
			local_ci = clear_time_table[2][param_2];
			if (local_8g <= local_ci)
			{
				local_10 = 1;
			}
			else
			{
				local_10 = 0;
			}
			break;
		case 6:
			local_ci = clear_time_table[3][param_2];
			if (local_8g <= local_ci)
			{
				local_10 = 0;
			}
			else
			{
				local_10 = 1;
			}
			break;
		case 7:
			if (Big_Sakana_Weight_High >= 0x7d0)
			{
				local_10 = 1;
				break;
			}
			local_10 = 0;
		}
		break;
	case 1:
		switch (param_1)
		{
		default:
			if (ssNumRing < 0x32)
			{
				local_10 = 0;
			}
			else
			{
				local_10 = 1;
			}
			break;
		case 7:
			if (Big_Sakana_Weight_High >= 0x3e8)
			{
				local_10 = 1;
			}
			else
			{
				local_10 = 0;
			}
			break;
		case 3:
			if (slTikalCall != 0)
			{
				local_10 = 0;
				break;
			}
			local_10 = 1;
		}
		break;
	case 2:
		local_10 = 1;
		break;
	default:
		local_10 = 0;
	}
	return local_10;
}
