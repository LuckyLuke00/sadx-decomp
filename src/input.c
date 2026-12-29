#include <math.h>
#include "decls.h"
extern struct MOUSEMOVEDATA mousemovedata;
extern unsigned long per0on_mirror;
extern signed char softreset;
extern long now_saving;
extern unsigned char ucInputStatusForEachPlayer[2];
extern int g_PadReadOnCounter;
extern unsigned char ucInputStatus;
extern struct NJS_SCREEN _nj_screen_;
int KeyCtrlGetOn();
void FUN_0067d2d0(float *param_1, float param_2, float param_3, float param_4);

// GLOBAL: SADX 0x05b92e30
static const struct PDS_KEYBOARD *key;

// GLOBAL: SADX 0x05b92e54
// keyctrl
static struct
{
	unsigned char on;
	unsigned char old;
	unsigned char press;
} keyctrl;

// GLOBAL: SADX 0x05b92ec8
// keycheckdata
static struct
{
	unsigned char on;
	unsigned char old;
	unsigned char press;
} keycheckdata[256];

// STUB: SADX 0x004c3340
void mouseshot()
{
}

// FUNCTION: SADX 0x004c3560
void drawmouseshot()
{
	int local_8;

	if (mousemovedata.ps > 0)
	{
		float local_28r;
		struct NJS_POINT3 p3q;
		struct NJS_POINT3 local_58p[3] = { { -5.0f, -5.0f, 0.0f }, { 0.0f, 10.0f, 0.0f }, { 5.0f, -5.0f, 0.0f } };
		unsigned long local_64v[3];
		struct NJS_POINT2 local_24s[3];
		struct NJS_POINT2COL tri;

		local_8 = (int)(atan2(UNKNOWN_DOUBLE_MACRO(mousemovedata.px), mousemovedata.py) * 65536.0 / 6.283184);
		tri.p = local_24s;
		tri.col = (union NJS_COLOR *)local_64v;
		tri.num = 3;
		njPushMatrix(&_nj_unit_matrix_);
		if ((local_8 & 0xffff) != 0)
		{
			njRotateZ(0, (unsigned short)(local_8 & 0xffff));
		}
		local_28r = mousemovedata.ps / 32.0;
		if (local_28r < 1.0)
		{
			local_28r = 1.0f;
		}
		if (local_28r > 3.0)
		{
			local_28r = 3.0f;
		}
		FUN_0067d2d0(0, local_28r, local_28r, local_28r);
		njCalcVector(0, &local_58p[0], &p3q);
		local_24s[0].x = p3q.x + _nj_screen_.cx;
		local_24s[0].y = p3q.y + _nj_screen_.cy;
		local_64v[0] = 0xf00000f0;
		njCalcVector(0, &local_58p[1], &p3q);
		local_24s[1].x = p3q.x + _nj_screen_.cx;
		local_24s[1].y = p3q.y + _nj_screen_.cy;
		local_64v[1] = 0x8000ff00;
		njCalcVector(0, &local_58p[2], &p3q);
		local_24s[2].x = p3q.x + _nj_screen_.cx;
		local_24s[2].y = p3q.y + _nj_screen_.cy;
		local_64v[2] = 0xf00000f0;
		njPopMatrix(1);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		njDrawTriangle2D(&tri, 1, -1.0f, 0x60);
	}
}

// STUB: SADX 0x004c3770
void SaveKeyCheckData(int sw)
{
}

// FUNCTION: SADX 0x004c3890
int KeyGetPress(int keycode)
{
	return keycheckdata[keycode].press;
}

// FUNCTION: SADX 0x004c38b0
int KeyGetOn(int keycode)
{
	return keycheckdata[keycode].on;
}

// FUNCTION: SADX 0x004c38d0
int KeyCtrlGetOn()
{
	return keyctrl.on;
}

// FUNCTION: SADX 0x004c38e0
void PadReadOn()
{
	ucInputStatus = 1;
}

// FUNCTION: SADX 0x004c38f0
void PadReadOn(int counter)
{
	if (counter == 0)
	{
		ucInputStatus = 1;
	}
	else
	{
		g_PadReadOnCounter = counter;
	}
}

// FUNCTION: SADX 0x004c3910
void PadReadOff()
{
	ucInputStatus = 0;
}

// FUNCTION: SADX 0x004c3920
long CheckPadReadMode()
{
	return ucInputStatus;
}

// FUNCTION: SADX 0x004c3930
void PadReadOnP(unsigned char pno)
{
	if (pno != 0 && pno != 1)
	{
		ucInputStatusForEachPlayer[0] = 1;
		ucInputStatusForEachPlayer[1] = 1;
	}
	else
	{
		ucInputStatusForEachPlayer[pno] = 1;
	}
}

// FUNCTION: SADX 0x004c3970
void PadReadOffP(unsigned char pno)
{
	if (pno != 0 && pno != 1)
	{
		ucInputStatusForEachPlayer[0] = 0;
		ucInputStatusForEachPlayer[1] = 0;
	}
	else
	{
		ucInputStatusForEachPlayer[pno] = 0;
	}
}

// FUNCTION: SADX 0x004c39b0
long CheckPadReadModeP(unsigned char pno)
{
	return ucInputStatusForEachPlayer[pno];
}

// FUNCTION: SADX 0x004c39c0
int FUN_004c39c0(...)
{
	return 0;
}

// FUNCTION: SADX 0x004c39d0
void CheckSoftResetTiming()
{
	char local_9;
	int local_8g;

	local_9 = 0;
	local_8g = per0on_mirror;
	if (softreset)
	{
		if (now_saving == 0)
		{
			softreset |= 1;
		}
	}
	else
	{
		if (KeyGetPress(0x3b) && (KeyCtrlGetOn() & 0x44))
		{
			softreset |= 4;
		}
		else
		{
			softreset &= ~4;
		}
	}
}

// FUNCTION: SADX 0x004c4240
void input_init()
{
	int local_8;
	for (local_8 = 0; 0x100 > local_8; local_8++)
	{
		keycheckdata[local_8].press = 0;
		keycheckdata[local_8].old = 0;
		keycheckdata[local_8].on = 0;
	}
	keyctrl.press = 0;
	keyctrl.old = keyctrl.press;
	keyctrl.on = keyctrl.old;
	mousemovedata.ps = 0;
	mousemovedata.px = 0;
	mousemovedata.py = 0;
	mousemovedata.x = 0;
	mousemovedata.y = 0;
}

// FUNCTION: SADX 0x004c4e50
void FUN_004c4e50()
{
	int local_8;

	for (local_8 = 0; local_8 < 256; local_8++)
	{
		keycheckdata[local_8].old = keycheckdata[local_8].on;
		keycheckdata[local_8].on = 0;
	}
	for (local_8 = 0; local_8 < 6; local_8++)
	{
		keycheckdata[key->key[local_8]].on = 1;
	}
	for (local_8 = 0; local_8 < 256; local_8++)
	{
		keycheckdata[local_8].press = (keycheckdata[local_8].on ^ keycheckdata[local_8].old) & keycheckdata[local_8].on;
	}
	keyctrl.old = keyctrl.on;
	keyctrl.on = key->ctrl;
	keyctrl.press = (keyctrl.on ^ keyctrl.old) & keyctrl.on;
}
