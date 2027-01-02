#include "decls.h"

// PLACEHOLDER: UNKNOWN_SPLINE_SOURCE_MACRO: likely a macro, since the code multiplies the size of a point by the constant 0 where the first point is read.
#define UNKNOWN_SPLINE_SOURCE_MACRO(type, param_2) (*(type *)((char *)spline_data->src + (param_2) * local_14 + box[local_18]))

// PLACEHOLDER: UNKNOWN_SPLINE_MACRO: likely a macro, since the same block stands there once for every number type, with a test of a constant at its end.
#define UNKNOWN_SPLINE_MACRO(type) \
	do \
	{ \
		if (local_8g == 0) \
			(*(type *)(local_ci + box[local_18]) = (type)(UNKNOWN_SPLINE_SOURCE_MACRO(type, spline_data->data_size - 1) * local_30j[0] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 0) * local_30j[1] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 1) * local_30j[2] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 2) * local_30j[3])); \
		else if (local_8g == spline_data->data_size - 2) \
			(*(type *)(local_ci + box[local_18]) = (type)(UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g - 1) * local_30j[0] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g) * local_30j[1] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g + 1) * local_30j[2] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 0) * local_30j[3])); \
		else if (local_8g == spline_data->data_size - 1) \
			(*(type *)(local_ci + box[local_18]) = (type)(UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g - 1) * local_30j[0] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g) * local_30j[1] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 0) * local_30j[2] + UNKNOWN_SPLINE_SOURCE_MACRO(type, 1) * local_30j[3])); \
		else \
			(*(type *)(local_ci + box[local_18]) = (type)(UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g - 1) * local_30j[0] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g) * local_30j[1] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g + 1) * local_30j[2] + UNKNOWN_SPLINE_SOURCE_MACRO(type, local_8g + 2) * local_30j[3])); \
	} while (0)

// FUNCTION: SADX 0x008bf740
long CalcSpline(struct SPLINE_DATA *spline_data)
{
	long box[20];
	float local_38g;
	int local_34l;
	float local_30j[4];
	int local_1c;
	int local_18;
	long local_14;
	char *local_10;
	char *local_ci;
	int local_8g;

	local_1c = 0;
	local_34l = FUN_008c15e0((int)spline_data->fmt, (int *)box);
	local_14 = box[local_34l];
	local_1c = 0;
	for (local_8g = 0; local_8g < spline_data->data_size; local_8g++)
	{
		for (local_38g = 0.0f; 1.0f - spline_data->rate >= local_38g; local_38g += spline_data->rate)
		{
			switch (spline_data->spline_type)
			{
			case 0:
				local_30j[0] = -local_38g * (local_38g - 1.0f) * (local_38g - 2.0f) / 6.0f;
				local_30j[1] = (local_38g + 1.0f) * (local_38g - 1.0f) * (local_38g - 2.0f) / 2.0f;
				local_30j[2] = -(local_38g + 1.0f) * local_38g * (local_38g - 2.0f) / 2.0f;
				local_30j[3] = (local_38g + 1.0f) * local_38g * (local_38g - 1.0f) / 6.0f;
				break;
			default:
			{
				float local_ac[4];
				float local_9c[4];

				local_ac[2] = local_38g * local_38g;
				local_ac[3] = local_38g * local_ac[2];
				local_9c[1] = 1.0f - local_38g;
				local_9c[2] = (1.0f - local_38g) * (1.0f - local_38g);
				local_9c[3] = local_9c[1] * local_9c[2];
				local_30j[0] = local_9c[3] / 6.0f;
				local_30j[1] = local_ac[3] / 2.0f - local_ac[2] + 0.6666667f;
				local_30j[2] = -local_ac[3] / 2.0f + local_ac[2] / 2.0f + local_38g / 2.0f + 0.16666667f;
				local_30j[3] = local_ac[3] / 6.0f;
			}
			}
			local_10 = spline_data->fmt;
			local_ci = (char *)spline_data->dst + local_1c * local_14;
			for (local_18 = 0; local_18 < local_34l; local_18++)
			{
				switch (*local_10)
				{
				case 0x63:
					UNKNOWN_SPLINE_MACRO(unsigned char);
					break;
				case 0x43:
					UNKNOWN_SPLINE_MACRO(char);
					break;
				case 0x73:
					UNKNOWN_SPLINE_MACRO(unsigned short);
					break;
				case 0x53:
					UNKNOWN_SPLINE_MACRO(short);
					break;
				case 0x6c:
					UNKNOWN_SPLINE_MACRO(unsigned long);
					break;
				case 0x41:
				case 0x4c:
				case 0x61:
					UNKNOWN_SPLINE_MACRO(long);
					break;
				case 0x49:
				case 0x69:
					UNKNOWN_SPLINE_MACRO(int);
					break;
				case 0x46:
				case 0x66:
					UNKNOWN_SPLINE_MACRO(float);
					break;
				}
				local_10++;
			}
			local_1c++;
		}
	}
	return local_1c;
}

// FUNCTION: SADX 0x008c15e0
int FUN_008c15e0(int param_1, int *param_2)
{
	int local_10;
	int local_ci;
	int local_8g;

	local_ci = 0;
	local_10 = 0;
	local_8g = 1;
	while (*(signed char *)param_1 != 0)
	{
		switch (*(signed char *)param_1)
		{
		case 0x43:
		case 0x63:
			param_2[local_10] = local_ci;
			local_ci++;
			break;
		case 0x53:
		case 0x73:
			local_ci = local_ci % 2 + local_ci;
			param_2[local_10] = local_ci;
			local_ci += 2;
			if (local_8g < 2)
			{
				local_8g = 2;
			}
			break;
		case 0x41:
		case 0x46:
		case 0x49:
		case 0x4c:
		case 0x61:
		case 0x66:
		case 0x69:
		case 0x6c:
			if (local_ci % 4 != 0)
			{
				local_ci = 4 - local_ci % 4 + local_ci;
			}
			param_2[local_10] = local_ci;
			local_ci += 4;
			if (local_8g < 4)
			{
				local_8g = 4;
			}
			break;
		default:
			*(int *)1 = 0;
		}
		local_10++;
		param_1++;
	}
	if (local_ci % local_8g != 0)
	{
		local_ci = (local_ci / local_8g + 1) * local_8g;
	}
	param_2[local_10] = local_ci;
	return local_10;
}
