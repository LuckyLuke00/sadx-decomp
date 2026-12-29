#include "decls.h"
static void Normal(struct task *tp);
extern float late_z_ofs___;
extern struct taskwk *camera_twp;
extern int loop_count;
static void Disp(struct task *tp);

// FUNCTION: SADX 0x0087f7b0
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture2(0x22);
		njPushMatrix(0);
		njTranslateV(0, &var1->pos);
		if (camera_twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)camera_twp->ang.y);
		}
		late_z_ofs___ = 250.0f;
		late_ActionClipEx((struct NJS_ACTION *)&action_alegg_body_o, var1->counter.f, 4, 1.0f);
		late_z_ofs___ = 0.0f;
		njPopMatrix(1);
	}
}

// STUB: SADX 0x0087f840
static void Normal(struct task *tp)
{
}

// FUNCTION: SADX 0x0087f910
void ObjectSitaAlEgg(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->counter.f = 0.0f;
	var1->btimer = 0;
	tp->exec = Normal;
	tp->disp = Disp;
	tp->dest = (void (*)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x0087f940
void ObjectUeAlEgg(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->counter.f = 0.0f;
	var1->btimer = 1;
	tp->exec = Normal;
	tp->disp = Disp;
	tp->dest = (void (*)(struct task *))FUN_007d21b0;
}
