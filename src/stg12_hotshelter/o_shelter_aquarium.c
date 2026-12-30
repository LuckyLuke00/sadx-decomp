#include "decls.h"
static void Exec(struct task *tp);
extern float aquarium_suimen_y;
extern long aquarium_flag;
extern float late_z_ofs___;
extern struct obj object_suisou_taki_o_garass_o_garass[];
long SetObjectTexture();
static void Disp(struct task *tp);

// FUNCTION: SADX 0x008b4d40
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	late_z_ofs___ = -17952.0f;
	late_DrawObjectClip(object_suisou_taki_o_garass_o_garass, 0, 1.0f);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
}

// STUB: SADX 0x008b4da0
static void Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x008b4fa0
void ObjShelterAquarium(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->mode = 0;
	var1->wtimer = (short)(ssStageNumber << 8 | ssActNumber);
	var1->pos.x = 750.0f;
	var1->pos.y = 0.0f;
	var1->pos.z = -650.0f;
	var1->timer.f = 75.0f;
	aquarium_suimen_y = 65.0f;
	SetSwitchOnOff(0, 0);
	aquarium_flag = 0;
	CreateChildTask(2, ObjShelterAqusuimen, tp);
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = ExplosionRockDestructor;
}
