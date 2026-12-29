#include "decls.h"
extern int loop_count;
extern struct NJS_POINT3 player_pos[1];
extern struct taskwk *playertwp[8];
extern signed char chaos7_0_posno;
extern float DAT_060c36a0;
extern float DAT_060c36a4;
extern unsigned char fade_color_base;
extern short fade_color_tmr;
extern short fade_disable_tmr;
extern struct task *chaostp;
extern struct task *chaos7_gamemantp;

// STUB: SADX 0x006fd9d0
float CheckAttack()
{
	return (float)0;
}

// STUB: SADX 0x006fdc40
void LimitPosPlayer()
{
}

// FUNCTION: SADX 0x006fdd20
void Chaos7_0GameManager_dest(struct task *tp)
{
	FreeTask(chaostp);
	chaos7_gamemantp = 0;
}

// FUNCTION: SADX 0x006fdd40
void ChaosFadeScreenDisplay(void)
{
	int var1;

	if (loop_count == 0 && fade_color_tmr != 0)
	{
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		var1 = (int)DAT_060c36a0;
		late_DrawBoxFill2D(0.0f, 0.0f, ScreenRaitoX * 640.0f, ScreenRaitoY * 480.0f, 22047.9f, (unsigned long)((unsigned char)var1) << 0x18 | (unsigned long)(unsigned char)fade_color_base << 0x10 | (unsigned long)(unsigned char)fade_color_base << 8 | (unsigned long)(unsigned char)fade_color_base, 4);
	}
}

// FUNCTION: SADX 0x006fde10
void ChaosFadeScreen(int sa, int ea, int color, int time, int distime)
{
	if (fade_disable_tmr <= 0)
	{
		DAT_060c36a0 = (float)sa;
		fade_color_base = (char)color;
		DAT_060c36a4 = (float)(ea - sa) / (float)time;
		fade_color_tmr = (short)time;
		fade_disable_tmr = (short)distime;
	}
}

// STUB: SADX 0x006fde60
void SetChaos7Pos()
{
}

// FUNCTION: SADX 0x006fdeb0
void FUN_006fdeb0(void)
{
	int var1 = chaos7_0_posno;
	struct NJS_POINT3 *var2 = &player_pos[var1];
	short *var3 = (short *)playertwp[0];

	*(int *)((char *)var3 + 0x20) = *(int *)((char *)var2 + 0x0);
	*(int *)((char *)var3 + 0x24) = *(int *)((char *)var2 + 0x4);
	*(int *)((char *)var3 + 0x28) = *(int *)((char *)var2 + 0x8);
}

// STUB: SADX 0x006fdee0
void SetChaos7Pos2(struct task *tp, int num)
{
}

// STUB: SADX 0x006fdf30
void SonicPathAttackOn()
{
}

// STUB: SADX 0x006fdfd0
void SonicPathAttackOff()
{
}

// STUB: SADX 0x006fe0b0
int CheckPathEnable(int num)
{
	return (int)0;
}
