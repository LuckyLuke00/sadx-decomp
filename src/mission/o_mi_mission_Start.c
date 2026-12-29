#include "decls.h"
extern int loop_count;
extern struct NJS_TEXLIST texlist_kariobj;
static void Disp(struct task *tp);

extern unsigned char gu8MissionClearNum;
extern unsigned char *gpu8MiStatus;
extern struct stcMissionControl gMiCtrl;
extern struct CCL_INFO mission01_colli_info[];
extern struct NJS_ACTION action_mi_ssobj_card[];

// FUNCTION: SADX 0x0049d140
static void Disp(struct task *tp)
{
	struct taskwk *var2 = tp->twp;
	if (loop_count == 0)
	{
		___njSetTexture(&texlist_kariobj);
		njPushMatrix(0);
		njTranslateV(0, &var2->pos);
		if (var2->ang.y != 0)
		{
			njRotateY(0, (unsigned short)var2->ang.y);
		}
		njScaleV(0, &var2->scl);
		ds_ActionClip((struct NJS_ACTION *)var2->counter.ptr, var2->timer.f, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x0049d1c0
static void Destructor(struct task *tp)
{
	ReleaseMiMessage();
}

// STUB: SADX 0x0049d1d0
static void Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x0049d390
void ObjectMiMission_Start(struct task *tp)
{
	struct OBJ_CONDITION *var1 = tp->ocp;
	struct taskwk *var2 = tp->twp;
	if (IsMissionAppear(tp))
	{
		if (gu8MissionClearNum < 60 && gpu8MiStatus[**(unsigned char **)((char *)var1 + 0x10)] & 0x80)
		{
			return;
		}
		if (gMiCtrl.u8ID != **(unsigned char **)((char *)var1 + 0x10))
		{
			var2->ang.x = 0;
			var2->ang.z = 0;
			var2->mode = 1;
			CCL_Init(tp, mission01_colli_info, 1, 4);
			var2->counter.ptr = action_mi_ssobj_card;
			tp->exec = Exec;
			tp->disp = Disp;
			tp->dest = Destructor;
		}
	}
}
