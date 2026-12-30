#include "decls.h"
extern int DAT_05ada440;

struct FUN_004350b0_1
{
	struct FUN_004350b0_1 *field_0x0;
	struct FUN_004350b0_1 *field_0x4;
	struct NJS_MESHSET *field_0x8;
};

struct FUN_004350b0_2
{
	struct NJS_MESHSET *field_0x0;
	struct FUN_004350b0_1 *field_0x4;
	char field_0x8[0x20];
};

// GLOBAL: SADX 0x01c77698
static struct FUN_004350b0_1 DAT_01c77698 = { &DAT_01c77698 };

// FUNCTION: SADX 0x004350b0
void _njDirectResAdd(struct NJS_MESHSET *param_1)
{
	struct FUN_004350b0_1 *var1;
	struct FUN_004350b0_2 *var2;
	struct FUN_004350b0_1 *var3;

	if (param_1->ext == 0)
	{
		var1 = (struct FUN_004350b0_1 *)syCalloc(sizeof(struct FUN_004350b0_1), 1);
		var2 = (struct FUN_004350b0_2 *)syCalloc(sizeof(struct FUN_004350b0_2), 1);
		if (var2)
		{
			if (var1)
			{
				DAT_05ada440++;
				var3 = DAT_01c77698.field_0x0;
				var1->field_0x0 = var3;
				var1->field_0x4 = 0;
				var3->field_0x4 = var1;
				DAT_01c77698.field_0x0 = var1;
				var1->field_0x8 = param_1;
				param_1->ext = var2;
				var2->field_0x4 = var1;
				var2->field_0x0 = param_1;
			}
			else
			{
				syFree(var2);
			}
		}
		else
		{
			if (var1)
			{
				syFree(var1);
			}
		}
	}
}

// FUNCTION: SADX 0x00435130
void _njDirectResDel(struct NJS_MESHSET *param_1)
{
	struct FUN_004350b0_2 *var1;
	struct FUN_004350b0_1 *var2;

	var1 = (struct FUN_004350b0_2 *)param_1->ext;
	if (var1)
	{
		var2 = var1->field_0x4;
		if (var2->field_0x0)
		{
			var2->field_0x0->field_0x4 = var2->field_0x4;
		}
		if (var2->field_0x4)
		{
			var2->field_0x4->field_0x0 = var2->field_0x0;
		}
		else
		{
			DAT_01c77698.field_0x0 = var2->field_0x0;
		}
		syFree(var1);
		syFree(var2);
		DAT_05ada440--;
		param_1->ext = 0;
	}
}

// FUNCTION: SADX 0x00435190
void _njDirectResDelAll(void)
{
	while (DAT_01c77698.field_0x4 != 0)
	{
		_njDirectReleaseMesh(DAT_01c77698.field_0x4->field_0x8);
	}
}
