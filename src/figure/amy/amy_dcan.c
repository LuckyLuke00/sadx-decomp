#include "decls.h"
void ADC_Displayer(struct task *tp);
static void ADC_DrumCanExe(struct task *tp);
extern int loop_count;
extern struct NJS_MODEL **___AMY_MODELS;
extern struct CCL_INFO colliinfo_dcan[1];
extern struct task *dcantp;

// FUNCTION: SADX 0x005d5270
long ADC_PutDrumCan(struct NJS_POINT3 *pos)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 6, ADC_DrumCanIni);
	if (local_8 != NULL)
	{
		local_8->twp->pos = *pos;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005d52c0
void ADC_DrumCanIni(struct task *tp)
{
	CCL_Init(tp, (struct CCL_INFO *)&colliinfo_dcan, 2, 4);
	tp->exec = ADC_DrumCanExe;
	tp->disp = ADC_Displayer;
}

// FUNCTION: SADX 0x005d52f0
void ADC_Displayer(struct task *tp)
{
	if (loop_count == 0)
	{
		___njSetTexture(&texlist_amy);
		njPushMatrix(0);
		njTranslateV(0, (struct NJS_POINT3 *)((char *)tp->twp + 0x20));
		___dsDrawModel(*___AMY_MODELS);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x005d5350
static void ADC_DrumCanExe(struct task *tp)
{
}

// STUB: SADX 0x005d5510
long ADC_SetDrumCan()
{
	return (long)0;
}

// FUNCTION: SADX 0x005d55d0
struct task *ADC_DrumCanTouchCheck()
{
	return dcantp;
}

// FUNCTION: SADX 0x005d55e0
void ADC_ResetDrumCanTouchCheck()
{
	dcantp = 0;
}
