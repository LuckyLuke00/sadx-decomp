#include "decls.h"
extern struct particle_info ruin_fire;

// GLOBAL: SADX 0x043ac5c8
static struct NJS_TEXANIM anim_jet[1];

void FUN_00853490(void);
extern struct NJS_SPRITE sprite_ruin;
extern int loop_count;
extern struct NJS_TEXLIST tex_jet;

// FUNCTION: SADX 0x008533b0
void DrawFire(struct task *tp)
{
	struct NJS_ARGB argb;
	struct taskwk *var1;

	var1 = tp->twp;
	if (loop_count)
	{
		return;
	}
	___njSetTexture(&tex_jet);
	argb.a = 1.0f;
	argb.r = 0.14f;
	argb.g = 0.11f;
	argb.b = 0.0f;
	___njSetConstantMaterial(&argb);
	___njColorBlendingMode(0, 0xa);
	___njColorBlendingMode(1, 0xa);
	njPushMatrix(0);
	FUN_0067d830(0, var1->pos.x, var1->pos.y, var1->pos.z);
	___njFogDisable();
	___njDrawSprite3D(&sprite_ruin, 0, 0x33);
	njPopMatrix(1);
	___njFogEnable();
	ResetMaterial();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x00853490
void FUN_00853490(void)
{
	sprite_ruin.sx = 0.35f;
	sprite_ruin.tlist = &tex_jet;
	sprite_ruin.sy = 0.35f;
	sprite_ruin.tanim = anim_jet;
	sprite_ruin.p.x = 0.0f;
	sprite_ruin.p.y = 0.0f;
	sprite_ruin.p.z = 0.0f;
}

// FUNCTION: SADX 0x008534d0
void ObjectRuinFire(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (CheckRangeOut(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			FUN_00853490();
			tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
			tp->disp = DrawFire;
			var1->mode = 1;
			break;
		case 1:
			if (dsCheckViewV(&var1->pos, 10.0f))
			{
				if (FUN_004c39c0(tp))
				{
					njPrintC(0x110014, "SCL Y -> FIRE SCL");
				}
				var1->wtimer++;
				ruin_fire.pos = var1->pos;
				ruin_fire.scl = (var1->scl.y + 1.0) * 0.11999999731779099;
				CreateFire2(&ruin_fire);
				DrawFire(tp);
			}
			break;
		}
	}
}
