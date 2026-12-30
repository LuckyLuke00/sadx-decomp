#include "decls.h"
static void Exec(struct task *tp);
extern short ssStageNumber;
extern short ssActNumber;
extern long sen_flag;
extern float sen_suimen_y;
extern long aquarium_sequence_flag;
extern float aquarium_bottom_y;
void ObjShelterMizubashira(struct task *tp);

// FUNCTION: SADX 0x008a2800
static void Exec(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	if (var1->wtimer != ((ssStageNumber << 8) | (short)ssActNumber))
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		if ((sen_flag & 1) != 0 && aquarium_sequence_flag == 2)
		{
			var1->mode = 1;
			CreateChildTask(2, ObjShelterMizubashira, tp);
		}
		LoopTaskC(tp);
		break;
	case 1:
		sen_suimen_y -= 0.15000000596046448;
		if (sen_suimen_y <= 82.5f)
		{
			sen_suimen_y = 82.5f;
			aquarium_sequence_flag = 4;
			var1->mode = 2;
		}
		else
		{
			aquarium_bottom_y += 0.12848275899887085;
		}
		LoopTaskC(tp);
		break;
	case 2:
		LoopTaskC(tp);
		break;
	}
}

// FUNCTION: SADX 0x008a28e0
void ObjShelterSenmanager(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->mode = 0;
	var1->wtimer = (short)(ssStageNumber << 8 | ssActNumber);
	var1->pos.x = 750.0f;
	var1->pos.y = 65.0f;
	var1->pos.z = -650.0f;
	sen_flag = 0;
	CreateChildTask(3, ObjShelterSen, tp);
	CreateChildTask(2, ObjShelterSensoko, tp);
	sen_suimen_y = 155.0f;
	CreateChildTask(6, ObjShelterSensuimen, tp);
	tp->exec = Exec;
	tp->dest = ExplosionRockDestructor;
}
