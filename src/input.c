#include <math.h>
#include "decls.h"
#include "advertise.h"
#include <string.h>
extern struct MOUSEMOVEDATA mousemovedata;
extern unsigned long per0on_mirror;
extern signed char softreset;
extern long now_saving;
extern unsigned char ucInputStatusForEachPlayer[2];
extern int g_PadReadOnCounter;
extern unsigned char ucInputStatus;
extern struct NJS_SCREEN _nj_screen_;
extern PDS_MOUSE_AXIS DAT_00987320;
extern PDS_MOUSE_BUTTON DAT_00987334;
extern int DAT_025d5a28[];
extern int DAT_025d5a48[];
extern int DAT_025d5a5c[];
extern int DAT_025d5a64[];
extern int DAT_025d5a68[];
extern int DAT_05b92e98[];
extern int DAT_05b93250[];
extern int DAT_05b932d8[];
extern struct PDS_PERIPHERAL DAT_05b934b0[4];
extern int DAT_05b936d8;
extern int DAT_05b936dc;
extern int DAT_05b936e0;
extern int DAT_05b936e4[];
extern int DAT_05b936f4;
extern int DAT_05b936f8;
extern int DAT_05b936fc;
extern int DAT_05b93700;
extern int DAT_05b93704;
extern int DAT_05b93708;
extern int DAT_05b9370c;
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

// FUNCTION: SADX 0x004c3340
void mouseshot()
{
	struct NJS_POINT3 pxy;
	long local_8g;

	if ((*(int *)mbutton & 4) != 0)
	{
		mousemovedata.x = *(short *)((char *)maxis + 2) + mousemovedata.x;
		mousemovedata.y = *(short *)((char *)maxis + 4) + mousemovedata.y;
		if (mousemovedata.x > 0xc8)
		{
			mousemovedata.x = 0xc8;
		}
		if (mousemovedata.y > 0xc8)
		{
			mousemovedata.y = 0xc8;
		}
		if (mousemovedata.x < -0xc8)
		{
			mousemovedata.x = -0xc8;
		}
		if (mousemovedata.y < -0xc8)
		{
			mousemovedata.y = -0xc8;
		}
		if (mousemovedata.x * mousemovedata.x + mousemovedata.y * mousemovedata.y > 0x271)
		{
			local_8g = (long)(atan2((double)mousemovedata.x, (double)mousemovedata.y) * 65536.0 / 6.283184);
			mousemovedata.ps = (mousemovedata.x * mousemovedata.x + mousemovedata.y * mousemovedata.y) / 0x169;
			if (mousemovedata.ps < 1)
			{
				mousemovedata.ps = 1;
			}
			if (mousemovedata.ps > 0x78)
			{
				mousemovedata.ps = 0x7f;
			}
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			UNKNOWN_ROTATE_Z_MACRO(0, (local_8g & 0xffff));
			pxy.x = 0.0f;
			pxy.y = mousemovedata.ps * 1.2f;
			pxy.z = 0.0f;
			njCalcVector(0, &pxy, &pxy);
			mousemovedata.px = (long)pxy.x;
			mousemovedata.py = (long)pxy.y;
			njPopMatrix(1);
		}
		else
		{
			mousemovedata.ps = 0;
		}
		return;
	}
	if (MouseMode == 0)
	{
		mousemovedata.ps = 0;
		mousemovedata.px = 0;
		mousemovedata.py = 0;
		mousemovedata.x = 0;
		mousemovedata.y = 0;
	}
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

// FUNCTION: SADX 0x004c3770
void SaveKeyCheckData(int sw)
{
	// GLOBAL: SADX 0x05b935d8
	static unsigned char DAT_05b935d8[256];
	// GLOBAL: SADX 0x05b935d4
	static unsigned char DAT_05b935d4;
	int local_8;

	switch (sw)
	{
	case 0:
		for (local_8 = 0; local_8 < 0x100; local_8++)
		{
			DAT_05b935d8[local_8] = keycheckdata[local_8].press;
		}
		DAT_05b935d4 = keyctrl.press;
		break;
	case 1:
		for (local_8 = 0; local_8 < 0x100; local_8++)
		{
			DAT_05b935d8[local_8] |= keycheckdata[local_8].press;
		}
		DAT_05b935d4 |= keyctrl.press;
		break;
	case 2:
		for (local_8 = 0; local_8 < 0x100; local_8++)
		{
			keycheckdata[local_8].press |= DAT_05b935d8[local_8];
		}
		keyctrl.press |= DAT_05b935d4;
		break;
	}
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

// FUNCTION: SADX 0x004c3a50
void GetAdvertizeInputData(long pad_num)
{
	int local_8g;

	local_8g = 0;
	if (per[pad_num] == 0)
	{
		return;
	}
	if (per[pad_num]->y1 > 0x4e)
	{
		local_8g |= 0x20;
	}
	if (per[pad_num]->y1 < -0x4e)
	{
		local_8g |= 0x10;
	}
	if (per[pad_num]->x1 > 0x4e)
	{
		local_8g |= 0x80;
	}
	if (per[pad_num]->x1 < -0x4e)
	{
		local_8g |= 0x40;
	}
	SWDATAE[pad_num] = ~DAT_05b92e98[pad_num] & local_8g;
	DAT_05b92e98[pad_num] = local_8g;
	DAT_05b92e98[pad_num] |= per[pad_num]->on;
	SWDATAE[pad_num] |= per[pad_num]->press;
	if (FUN_00405f00()->GetEnterButtonAssign() == 6)
	{
		if ((per[pad_num]->on & 4) != 0)
		{
			DAT_05b92e98[pad_num] |= 2;
		}
		else
		{
			DAT_05b92e98[pad_num] &= ~2;
		}
		if ((per[pad_num]->on & 2) != 0)
		{
			DAT_05b92e98[pad_num] |= 4;
		}
		else
		{
			DAT_05b92e98[pad_num] &= ~4;
		}
		if ((per[pad_num]->press & 4) != 0)
		{
			SWDATAE[pad_num] |= 2;
		}
		else
		{
			SWDATAE[pad_num] &= ~2;
		}
		if ((per[pad_num]->press & 2) != 0)
		{
			SWDATAE[pad_num] |= 4;
		}
		else
		{
			SWDATAE[pad_num] &= ~4;
		}
	}
	if ((SWDATAE[pad_num] & 0xf0) != 0)
	{
		SW_REP[pad_num] = 0;
	}
	else if ((DAT_05b92e98[pad_num] & 0xf0) != 0)
	{
		if (++SW_REP[pad_num] > 0x1e)
		{
			SW_REP[pad_num] -= 6;
			SWDATAE[pad_num] = DAT_05b92e98[pad_num] & 0xf0 | SWDATAE[pad_num];
		}
	}
	else
	{
		SW_REP[pad_num] = 0;
	}
	if (ucInputStatus == 0)
	{
		DAT_05b932d8[pad_num] = 0;
		swdatae[pad_num] = 0;
		return;
	}
	DAT_05b932d8[pad_num] = DAT_05b92e98[pad_num];
	swdatae[pad_num] = SWDATAE[pad_num];
}

// FUNCTION: SADX 0x004c3d70
void GetSwitchData()
{
	int local_8;

	FUN_004c4f60();
	if (ucInputStatus == 1)
	{
		for (local_8 = 0; local_8 < 8; local_8++)
		{
			if (local_8 == 0)
			{
				if (ucInputStatusForEachPlayer[0] == 1)
				{
					perG[0] = *per[0];
					continue;
				}
			}
			else if (local_8 == 1 && ucInputStatusForEachPlayer[1] == 1)
			{
				perG[1] = *per[1];
				continue;
			}
			perG[local_8].old = perG[local_8].on;
			perG[local_8].on = 0;
			perG[local_8].off = -1;
			perG[local_8].press = 0;
			perG[local_8].release = 0;
			perG[local_8].x1 = 0;
			perG[local_8].y1 = 0;
			perG[local_8].l = 0;
			perG[local_8].r = 0;
			perG[local_8].x2 = 0;
			perG[local_8].y2 = 0;
		}
	}
	else
	{
		for (local_8 = 0; local_8 < 8; local_8++)
		{
			perG[local_8].old = perG[local_8].on;
			perG[local_8].on = 0;
			perG[local_8].off = -1;
			perG[local_8].press = 0;
			perG[local_8].release = 0;
			perG[local_8].x1 = 0;
			perG[local_8].y1 = 0;
			perG[local_8].l = 0;
			perG[local_8].r = 0;
			perG[local_8].x2 = 0;
			perG[local_8].y2 = 0;
		}
	}
	FUN_004c3fc0();
	for (local_8 = 0; local_8 < 4; local_8++)
	{
		GetAdvertizeInputData(local_8);
	}
}

// FUNCTION: SADX 0x004c3fc0
void FUN_004c3fc0()
{
	float local_1c;
	float local_18;
	int local_14;
	float local_10;
	float local_ci;
	int local_8g;

	for (local_14 = 0; local_14 < 8; local_14++)
	{
		if (local_14 < 2)
		{
			local_10 = per[local_14]->x1 << 8;
			local_ci = per[local_14]->y1 << 8;
		}
		else
		{
			local_ci = 0.0f;
			local_10 = local_ci;
		}
		if (local_10 > 3072.0f || local_10 < -3072.0f || local_ci > 3072.0f || local_ci < -3072.0f)
		{
			if (local_10 > 3072.0f)
			{
				local_10 -= 3072.0f;
			}
			else if (local_10 < -3072.0f)
			{
				local_10 += 3072.0f;
			}
			else
			{
				local_10 = 0.0f;
			}
			if (local_ci > 3072.0f)
			{
				local_ci -= 3072.0f;
			}
			else if (local_ci < -3072.0f)
			{
				local_ci += 3072.0f;
			}
			else
			{
				local_ci = 0.0f;
			}
			if (camera_twp != 0)
			{
				local_8g = (int)(atan2((double)local_ci, (double)local_10) * 65536.0 / 6.283184) - camera_twp->ang.y;
			}
			else
			{
				local_8g = (long)(atan2((double)local_ci, (double)local_10) * 65536.0 / 6.283184);
			}
			local_1c = 29441.0f;
			local_18 = local_10 * local_10 + local_ci * local_ci;
			local_18 = njSqrt(local_18) * local_18 / (local_1c * local_1c * local_1c);
			if (local_18 > 1.0f)
			{
				local_18 = 1.0f;
			}
		}
		else
		{
			local_8g = 0;
			local_18 = 0.0f;
		}
		local_8g &= 0xffff;
		input_data[local_14].angle = local_8g;
		input_data[local_14].stroke = local_18;
		if (ucInputStatus == 1 && ucInputStatusForEachPlayer[local_14] == 1)
		{
			input_dataG[local_14].angle = local_8g;
			input_dataG[local_14].stroke = local_18;
		}
		else
		{
			input_dataG[local_14].angle = 0;
			input_dataG[local_14].stroke = 0.0f;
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

// FUNCTION: SADX 0x004c42e0
void input_reset()
{
	int local_8;

	memset(DAT_05b934b0, 0, 0xd0);
	for (local_8 = 0; local_8 < 4; local_8++)
	{
		per[local_8] = &DAT_05b934b0[local_8];
		DAT_05b934b0[local_8] = per_dummy[0];
		input_rept[local_8] = 0;
		DAT_05b93250[local_8] = 0;
	}
	for (local_8 = 0; local_8 < 4; local_8++)
	{
		save_per_onBtn[local_8] = 0;
		save_per_onBtn_flg[local_8] = 0;
	}
	mousemovedata.ps = 0;
	mousemovedata.px = 0;
	mousemovedata.py = 0;
	mousemovedata.x = 0;
	mousemovedata.y = 0;
}

// DIFF: frame: the original frame has 4 more bytes; their source is unknown.
// FUNCTION: SADX 0x004c43d0
void input_padUpdate()
{
	unsigned char local_55g;
	long local_54g;
	struct MOUSECONFIG *local_50j;
	int local_4c;
	long local_48q;
	float local_44s;
	struct playerwk *local_40u;
	long local_3ch;
	struct PDS_PERIPHERAL *local_38x;
	int local_34g;
	int local_30h;
	int local_2cm;
	const struct PDS_PERIPHERAL *local_28k;
	long local_24k;
	int local_20g;
	int local_1cp;
	int local_18o;
	int local_14s;
	int local_10l;
	long local_ci;
	struct PDS_PERIPHERAL *local_8g;

	key = pdKbdGetData(0);
	if (DAT_05a92378 != 0)
	{
		maxis = pdMouseGetAxis(0);
		mbutton = pdMouseGetButton(0);
	}
	else
	{
		maxis = &DAT_00987320;
		mbutton = &DAT_00987334;
	}
	mouseshot();
	if (DAT_05a92378 == 0)
	{
		for (local_34g = 0; local_34g < 6; local_34g++)
		{
			((struct PDS_KEYBOARD *)key)->key[local_34g] = 0;
		}
		((struct PDS_KEYBOARD *)key)->ctrl = 0;
	}
	FUN_004c4e50();
	DAT_05b9370c = 0;
	for (local_2cm = 0; local_2cm < 4; local_2cm++)
	{
		if (local_2cm == 0)
		{
			local_ci = DAT_05b9370c;
		}
		else
		{
			local_ci = local_2cm;
		}
		local_8g = &DAT_05b934b0[local_ci];
		if (DAT_05b9370c != 0 && local_2cm == DAT_05b9370c)
		{
			continue;
		}
		else
		{
			local_8g->y2 = 0;
			local_8g->x2 = 0;
			local_8g->y1 = 0;
			local_8g->x1 = 0;
			local_30h = 0;
			local_1cp = 0;
			local_18o = 0;
			local_14s = 0;
			local_10l = 0;
		}
		if (local_2cm == 0)
		{
			if (KeyGetOn(0x16) != 0)
			{
				local_30h |= 4;
			}
			if (KeyGetOn(7) != 0)
			{
				local_30h |= 2;
			}
			if (KeyGetOn(0x28) != 0)
			{
				local_30h |= 8;
			}
			if (KeyGetOn(4) != 0)
			{
				local_30h |= 0x400;
			}
			if (KeyGetOn(0x1a) != 0)
			{
				local_30h |= 0x200;
			}
			if (KeyGetOn(0x14) != 0)
			{
				local_30h |= 0x20000;
			}
			if (KeyGetOn(8) != 0)
			{
				local_30h |= 0x10000;
			}
			for (local_24k = 0; local_24k < 6; local_24k++)
			{
				if ((local_20g = key->key[local_24k] - 0x59) >= 0 && local_20g < 9)
				{
					local_1cp += DAT_025d5a64[local_20g % 3];
					local_18o -= DAT_025d5a64[local_20g / 3];
				}
				else if ((local_20g = key->key[local_24k] - 0x4f) >= 0 && local_20g < 4)
				{
					if (local_20g < 2)
					{
						local_1cp += DAT_025d5a5c[local_20g];
					}
					else
					{
						local_18o += DAT_025d5a5c[(local_20g & 1)];
					}
				}
			}
			local_10l += DAT_025d5a68[KeyGetOn(0xc)];
			local_14s -= DAT_025d5a68[KeyGetOn(0xd)];
			local_14s += DAT_025d5a68[KeyGetOn(0xf)];
			local_10l -= DAT_025d5a68[KeyGetOn(0xe)];
			local_40u = GetPlayerWorkPointer(0);
			local_3ch = (long)(atan2((double)local_18o, (double)local_1cp) * 65536.0 / 6.283184);
			if ((local_1cp | local_18o) != 0 && (DAT_05b93708 | DAT_05b93704) != 0)
			{
				if (DAT_05b93700 != 0)
				{
					DAT_05b93700--;
					local_1cp = DAT_05b93708;
					local_18o = DAT_05b93704;
				}
				else if ((local_3ch - DAT_05b936fc <= 0x4000 || DAT_05b936fc - local_3ch <= 0x4000) && local_40u != 0)
				{
					if (DAT_05b936f8 == 0)
					{
						local_44s = local_40u->p.run_speed;
					}
					else
					{
						local_44s = local_40u->p.rush_speed;
					}
					if (fabsf(playermwp[0]->accel * 5.0f + local_40u->spd.x) >= local_44s)
					{
						local_1cp = (local_1cp + DAT_05b93708) / 2;
						local_18o = (local_18o + DAT_05b93704) / 2;
						DAT_05b93700 = DAT_025d5a48[4];
					}
				}
			}
			else
			{
				DAT_05b93700 = 0;
			}
			DAT_05b936fc = local_3ch;
			DAT_05b93708 = local_1cp;
			DAT_05b93704 = local_18o;
		}
		local_28k = pdGetPeripheral(DAT_025d5a48[local_2cm]);
		local_38x = (struct PDS_PERIPHERAL *)local_28k;
		if (local_38x->x1 <= -0x3c)
		{
			local_38x->x1 = -0x80;
		}
		else if (local_38x->x1 >= 0x3c)
		{
			local_38x->x1 = 0x7f;
		}
		else
		{
			local_38x->x1 = (short)((short)(float)local_38x->x1 * 128.0f / 60.0f);
		}
		if (local_38x->y1 <= -0x3c)
		{
			local_38x->y1 = -0x80;
		}
		else if (local_38x->y1 >= 0x3c)
		{
			local_38x->y1 = 0x7f;
		}
		else
		{
			local_38x->y1 = (short)((short)(float)local_38x->y1 * 128.0f / 60.0f);
		}
		if (local_38x->x2 <= -0x3c)
		{
			local_38x->x2 = -0x80;
		}
		else if (local_38x->x2 >= 0x3c)
		{
			local_38x->x2 = 0x7f;
		}
		else
		{
			local_38x->x2 = (short)((short)(float)local_38x->x2 * 128.0f / 60.0f);
		}
		if (local_38x->y2 <= -0x3c)
		{
			local_38x->y2 = -0x80;
		}
		else if (local_38x->y2 >= 0x3c)
		{
			local_38x->y2 = 0x7f;
		}
		else
		{
			local_38x->y2 = (short)((short)(float)local_38x->y2 * 128.0f / 60.0f);
		}
		local_30h |= local_28k->on;
		local_1cp = local_28k->x1 + local_1cp;
		local_18o = local_28k->y1 + local_18o;
		local_14s = local_28k->x2 + local_14s;
		local_10l = local_28k->y2 + local_10l;
		local_8g->support = 0x3f07fe;
		if (save_per_onBtn_flg[local_2cm] != 0)
		{
			local_8g->on = save_per_onBtn[local_2cm];
			save_per_onBtn_flg[local_2cm] = 0;
		}
		if (local_2cm == 0)
		{
			if (local_1cp != 0 || local_18o != 0)
			{
				mousemovedata.ps = 0;
				mousemovedata.px = 0;
				mousemovedata.py = 0;
				mousemovedata.x = 0;
				mousemovedata.y = 0;
			}
			else if (mousemovedata.ps > 0)
			{
				local_1cp = -mousemovedata.px;
				local_18o = mousemovedata.py;
			}
			local_55g = 0;
			DAT_05b936e4[DAT_05b936f4] = 0;
			DAT_05b936f4 = DAT_05b936f4 + 1 & 3;
			local_50j = mouseconfig;
			local_54g = mouseconfignum;
			if (playertwp[0] != 0 && (local_48q = GetPlayerCharacterName(0)) >= 0 && local_48q < 8 && playertwp[0]->mode == DAT_025d5a28[local_48q] && playertwp[0]->smode == 0x12)
			{
				local_50j = mouseminicart;
				local_54g = mouseminicartnum;
				nowcartmode = 1;
			}
			for (local_4c = 0; local_4c < local_54g; local_4c++)
			{
				if (DAT_05b936e4[(DAT_05b936f4 - 1 & 3)] == local_50j[local_4c].button)
				{
					local_30h = local_50j[local_4c].action | local_30h;
					break;
				}
			}
			DAT_05b936e0 = local_55g;
			if ((*(int *)mbutton & 0x20000) != 0)
			{
				DAT_05b936dc = 0x14;
				DAT_05b936d8 = 1;
			}
			if ((*(int *)mbutton & 0x10000) != 0)
			{
				DAT_05b936dc = 0x14;
				DAT_05b936d8 = 2;
			}
			if (DAT_05b936dc != 0)
			{
				if (DAT_05b936d8 == 1)
				{
					local_30h |= 0x20000;
				}
				else if (DAT_05b936d8 == 2)
				{
					local_30h |= 0x10000;
				}
				DAT_05b936dc--;
			}
			else
			{
				DAT_05b936d8 = 0;
			}
		}
		if (local_1cp < -0x7f)
		{
			local_1cp = -0x7f;
		}
		if (local_1cp > 0x7f)
		{
			local_1cp = 0x7f;
		}
		if (local_18o < -0x7f)
		{
			local_18o = -0x7f;
		}
		if (local_18o > 0x7f)
		{
			local_18o = 0x7f;
		}
		local_8g->x1 = (short)local_1cp;
		local_8g->y1 = (short)local_18o;
		if (local_14s < -0x7f)
		{
			local_14s = -0x7f;
		}
		if (local_14s > 0x7f)
		{
			local_14s = 0x7f;
		}
		if (local_10l < -0x7f)
		{
			local_10l = -0x7f;
		}
		if (local_10l > 0x7f)
		{
			local_10l = 0x7f;
		}
		local_8g->x2 = (short)local_14s;
		local_8g->y2 = (short)local_10l;
		if ((local_30h & 0x20000) != 0)
		{
			local_8g->l = 0xff;
		}
		else
		{
			local_8g->l = 0;
		}
		if ((local_30h & 0x10000) != 0)
		{
			local_8g->r = 0xff;
		}
		else
		{
			local_8g->r = 0;
		}
		local_8g->old = local_8g->on;
		local_8g->on = local_30h;
		local_8g->off = ~local_30h;
		local_8g->press = (local_8g->on ^ local_8g->old) & local_8g->on;
		local_8g->release = (local_8g->on ^ local_8g->old) & local_8g->old;
		local_24k = local_ci;
		input_rept[local_24k] = local_8g->press;
		if (local_8g->on == local_8g->old)
		{
			DAT_05b93250[local_24k]++;
			if (DAT_05b93250[local_24k] == 0xf)
			{
				input_rept[local_24k] = local_8g->on;
			}
			else if (DAT_05b93250[local_24k] == 0x13)
			{
				input_rept[local_24k] = local_8g->on;
				DAT_05b93250[local_24k] = 0xf;
			}
		}
		else
		{
			DAT_05b93250[local_24k] = 0;
		}
	}
	if (g_PadReadOnCounter > 0 && --g_PadReadOnCounter == 0)
	{
		PadReadOn();
	}
	if (ssGameMode == 0xf && GB_demomode != 0)
	{
		GetDemoInputData();
	}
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
