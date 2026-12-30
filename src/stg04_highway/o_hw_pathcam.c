#include "decls.h"

// GLOBAL: SADX 0x060cf10c
static int Paths;

struct FUN_00826b20_1 {
	char field_0x0[0x18];
	char *field_0x18;
	void *field_0x1c;
};

struct FUN_00826b20_0 {
	char field_0x0[0x2c];
	struct FUN_00826b20_1 *field_0x2c;
};

// FUNCTION: SADX 0x00826b20
void FUN_00826b20(struct task *tp)
{
	struct FUN_00826b20_0 *var1 = (struct FUN_00826b20_0 *)tp->twp;
	char *var2 = var1->field_0x2c->field_0x18;
	if (var2 != 0)
	{
		Paths--;
		Free(var2 - 0x48);
		var1->field_0x2c->field_0x18 = 0;
		var1->field_0x2c->field_0x1c = 0;
	}
	Free(var1->field_0x2c);
}
