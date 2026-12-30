#include "decls.h"
extern struct taskwk *camera_twp;
extern unsigned char PinballCameraMode;
static void Normal(struct task *tp);

// STUB: SADX 0x00887ea0
static void Normal(struct task *tp)
{
}

// FUNCTION: SADX 0x00888080
void CameraPinball(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	CameraSetEventCamera(0x3e, 0);
	var1->btimer = 0xff;
	PinballCameraMode = 0x80;
	camera_twp->scl.x = var1->scl.x;
	camera_twp->scl.y = var1->scl.y;
	camera_twp->scl.z = var1->scl.z;
	camera_twp->counter.f = var1->pos.x;
	camera_twp->timer.f = var1->pos.y;
	camera_twp->value.f = var1->pos.z;
	tp->exec = Normal;
}
