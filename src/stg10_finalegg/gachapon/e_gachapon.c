#include "decls.h"
extern long gachapon_sortnum;
extern long gachawall_num;
void ColliGachapon();
void QSortGachapon();
extern struct NJS_TEXLIST texlist_gachapon;
extern struct obj object_shadow[];

// STUB: SADX 0x0088e830
void GachaSetPosition(struct taskwk *twp, struct gachamotionwk *mwp)
{
}

// STUB: SADX 0x0088eaf0
long GachaCheckExplode(struct taskwk *twp, struct gachamotionwk *mwp)
{
	return (long)0;
}

// STUB: SADX 0x0088eb50
int FUN_0088eb50(void *param_1, void *param_2)
{
	return (int)0;
}

// FUNCTION: SADX 0x0088ed40
void GachaponDestructor(struct task *tp)
{
	if (tp->mwp != NULL)
	{
		Free(tp->mwp);
		tp->mwp = NULL;
	}
}

// STUB: SADX 0x0088f040
void FUN_0088f040(float param_1)
{
}

// FUNCTION: SADX 0x0088f7a0
void GachaponPartsDisplayer(struct task *tp)
{
	struct motionwk *var1 = tp->mwp;
	struct taskwk *var2 = tp->twp;

	___njSetTexture(&texlist_gachapon);
	njPushMatrix(0);
	njTranslateV(0, &var2->pos);
	njRotateZXY(0, var2->ang.x, var2->ang.y, var2->ang.z);
	___dsDrawModel((struct NJS_MODEL *)var2->value.l);
	njPopMatrix(1);
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, var2->pos.x, var1->height + 0.5, var2->pos.z);
	late_DrawShadowObject(object_shadow, 1.0);
	njPopMatrix(1);
}

// STUB: SADX 0x008902b0
void InitGachaponTask(struct task *tp)
{
}

// FUNCTION: SADX 0x008903d0
void GachaponManager(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	switch (var1->mode)
	{
		case 0:
			var1->mode = 1;
			break;
		case 1:
			if (gachapon_sortnum != 0)
			{
				ColliGachapon();
				QSortGachapon();
			}
			break;
	}
	gachapon_sortnum = 0;
	gachawall_num = 0;
}

// STUB: SADX 0x008909c0
void GachaponGenerateAsChildTask(struct task *tp, struct gacha_cmd *cmd)
{
}
