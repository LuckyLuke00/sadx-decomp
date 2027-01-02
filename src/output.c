#include "decls.h"
extern struct PDS_VIBPARAM *DAT_05cd3014;
extern int GB_demomode;
extern unsigned char gu8Vibration;
void SetVibTask(unsigned long u32Time);

// FUNCTION: SADX 0x00597a20
void VibShot(long pno, long Time)
{
	if (GB_demomode != 0)
	{
		return;
	}
	if (gu8Vibration == 0)
	{
		return;
	}
	if (pno != 0)
	{
		return;
	}
	if (Time > 0xff)
	{
		Time = 0xff;
	}
	else if (Time < 0)
	{
		Time = 0;
	}
	if (Time < 1)
	{
		Time = 1;
	}
	SetVibTask((unsigned long)Time);
}

// FUNCTION: SADX 0x00597a80
void SetVibTask(unsigned long u32Time)
{
	struct task *local_8 = CreateElementalTask(8, 0, VibTask);
	if (local_8 == 0)
	{
		return;
	}
	*(int *)local_8->awp = u32Time << 2;
	DAT_05cd3014 = (struct PDS_VIBPARAM *)MAlloc(8);
	if (DAT_05cd3014 != 0)
	{
		*(char *)DAT_05cd3014 = 0;
		*(char *)((char *)DAT_05cd3014 + 1) = 1;
		*(char *)((char *)DAT_05cd3014 + 2) = 0xa;
		*(char *)((char *)DAT_05cd3014 + 3) = 0x32;
		*(char *)((char *)DAT_05cd3014 + 4) = 0;
		local_8->fwp = (struct forcewk *)DAT_05cd3014;
	}
	else
	{
		DestroyTask(local_8);
	}
}

// FUNCTION: SADX 0x00597b20
void VibTask(struct task *tp)
{
	if (tp->awp->work.ul[0]-- == 0)
	{
		pdVibMxStop(0);
		DestroyTask(tp);
		return;
	}
	pdVibMxStart(0, (const PDS_VIBPARAM *)tp->fwp);
}

// FUNCTION: SADX 0x00597b70
void VibConvergence(long pno, long Power, long Freq, long Time)
{
	if (GB_demomode != 0)
	{
		return;
	}
	if (gu8Vibration == 0)
	{
		return;
	}
	if (pno != 0)
	{
		return;
	}
	if (Power > 4)
	{
		Power = 4;
	}
	else if (Power < -4)
	{
		Power = -4;
	}
	if (Power == 1)
	{
		Power = 2;
	}
	else if (Power == -1)
	{
		Power = -2;
	}
	if (Freq > 0x3b)
	{
		Freq = 0x3b;
	}
	else if (Freq < 7)
	{
		Freq = 7;
	}
	Time = (Freq * Time) / (Power << 2);
	if (Time <= 0)
	{
		Time = 1;
	}
	SetVibTask((unsigned long)Time);
}
