#include "decls.h"
extern long CamPathCam2Core_AliveFlag;

// GLOBAL: SADX 0x060ceaa4
static int Paths;

struct FUN_008009d0_1 {
	char field_0x0[0x18];
	char *field_0x18;
	void *field_0x1c;
};

struct FUN_008009d0_0 {
	char field_0x0[0x2c];
	struct FUN_008009d0_1 *field_0x2c;
};

// FUNCTION: SADX 0x008009d0
void FUN_008009d0(struct task *tp)
{
	struct FUN_008009d0_0 *var1 = (struct FUN_008009d0_0 *)tp->twp;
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

// FUNCTION: SADX 0x008014a0
int FUN_008014a0()
{
	if (IsCompulsionCamera() == 0)
	{
		if (IsEventCamera() != 0)
		{
			CameraReleaseEventCamera();
		}
	}
	CamPathCam2Core_AliveFlag = 0;
	return 1;
}
