#include "decls.h"

// GLOBAL: SADX 0x045d9e98
static struct NJS_SPRITE sprite_yukikemu;

extern long SetObjectTexture();
extern unsigned char NadareStart;
extern struct taskwk *camera_twp;
extern int loop_count;

// STUB: SADX 0x0085c040
void Exit2(struct task *tp)
{
}

// STUB: SADX 0x0085c0a0
void Disp1(struct task *tp)
{
}

// FUNCTION: SADX 0x0085ced0
void cDispYukikemu(struct task *ctp)
{
	struct taskwk *var1 = ctp->twp;
	if (loop_count == 0)
	{
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (camera_twp->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)(short)camera_twp->ang.y);
		}
		if (camera_twp->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)camera_twp->ang.x);
		}
		late_DrawSprite3D(&sprite_yukikemu, var1->timer.l / 2, 0x20, 4);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x0085d080
void cDispSnow(struct task *ctp)
{
}

// FUNCTION: SADX 0x0085d290
void cDispRock(struct task *ctp)
{
	struct taskwk *var1 = ctp->twp;
	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->value.l != 0)
		{
			ds_DrawModelClip((struct NJS_MODEL *)&model_sky_h_hahen01a_h_hahen01a, 1.0f);
		}
		else
		{
			ds_DrawModelClip((struct NJS_MODEL *)&model_sky_h_hahen02a_h_hahen02a, 1.0f);
		}
		njPopMatrix(1);
	}
}

// STUB: SADX 0x0085d560
void PlayerJump(struct task *ctp)
{
}

// FUNCTION: SADX 0x0085d630
void ObjectNadareStart()
{
	NadareStart = 1;
}
