#include "decls.h"
void FUN_007d21b0(...);

// FUNCTION: SADX 0x007d4be0
void COverlayExec(struct task *_this)
{
	struct taskwk *local_8 = _this->twp;
	float local_c = local_8->scl.y + local_8->scl.x;
	if (local_c > 1.0f)
	{
		local_c = 1.0f;
	}
	else if (local_c < 0.0f)
	{
		local_c = 0.0f;
	}
	local_8->scl.x = local_c;
	COverlayDisp(_this);
}

// FUNCTION: SADX 0x007d4c50
void COverlayCons(struct task *_this)
{
	_this->exec = COverlayExec;
	_this->disp = COverlayDisp;
	_this->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
	COverlayExec(_this);
}

// FUNCTION: SADX 0x007d4c80
struct task *COverlayCreate(float s, float a, float r, float g, float b)
{
	struct task *var1 = CreateElementalTask(2, 6, COverlayCons);
	struct taskwk *var2 = var1->twp;
	var2->scl.y = s;
	var2->scl.x = a;
	var2->pos.x = r;
	var2->pos.y = g;
	var2->pos.z = b;
	var2->scl.z = -1.0f;
	return var1;
}

// FUNCTION: SADX 0x007d4cd0
void COverlaySetSpeed(struct task *_this, float s)
{
	_this->twp->scl.y = s;
}

// FUNCTION: SADX 0x007d4ce0
void COverlaySetAlpha(struct task *_this, float a)
{
	((struct taskwk *)_this->twp)->scl.x = a;
}
