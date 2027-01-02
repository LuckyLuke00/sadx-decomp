#include "decls.h"
#include "../advertise.h"
extern void *DAT_05ad9640;
extern int DAT_05ad9634;
extern int DAT_05ad95f0;
extern union NJS_COLOR DAT_05ad9604[4];
extern struct NJS_POINT2 DAT_05ad9614[4];

// FUNCTION: SADX 0x00424580
void njWaitVSync(void)
{
	_gjExecServer();
	_gjDoneRender();
	_gjSwapBuffers();
	_gjRenderClear();
	_gjBeforeRender();
	_gjWaitVsync();
}

// FUNCTION: SADX 0x004245a0
void njSetBackColor(Uint32 param_1, Uint32 param_2, Uint32 param_3)
{
	DAT_05ad9604[0].color = param_1;
	DAT_05ad9604[1].color = param_2;
	DAT_05ad9604[2].color = param_3;
	DAT_05ad9604[3].color = param_3;
}

// FUNCTION: SADX 0x004245d0
void njInitSystem(Int param_1, Int param_2, Int param_3)
{
	_nj_display_mode_ = param_1;
	_nj_frame_mode_ = param_2;
	_nj_waitvsync_count = param_3;
	stHWSetVSync(param_3);
	if (param_1 & 0x10)
	{
		_nj_screen_.w = 640.0f;
		_nj_frame_size_w = 640;
	}
	else
	{
		_nj_screen_.w = 320.0f;
		_nj_frame_size_w = 320;
	}
	if (param_1 & 0x20)
	{
		_nj_screen_.h = 480.0f;
		_nj_frame_size_h = 480;
	}
	else
	{
		_nj_screen_.h = 240.0f;
		_nj_frame_size_h = 240;
	}
	_nj_screen_high_.w = (float)_st_d3d_viewport_.Width;
	_nj_screen_high_.h = (float)_st_d3d_viewport_.Height;
	_nj_screen_high_.cx = _nj_screen_high_.w * 0.5;
	_nj_screen_high_.cy = _nj_screen_high_.h * 0.5;
	if (param_1 & 0x10000)
	{
		_nj_screen_.w = _nj_screen_.w * 2.0f;
		if (_nj_screen_.h == 240.0)
		{
			_nj_screen_.h = 480.0f;
		}
	}
	DAT_05ad95f0 = 2;
	_nj_2d_clip_[0] = 0.0f;
	_nj_2d_clip_[1] = 0.0f;
	_nj_2d_clip_[2] = _nj_screen_.w - 1.0f;
	_nj_2d_clip_[3] = _nj_screen_.h - 1.0f;
	if (_nj_2d_clip_[2] >= _nj_screen_.w)
	{
		_nj_2d_clip_[2] = _nj_screen_.w - 1.0f;
	}
	if (_nj_2d_clip_[3] >= _nj_screen_.h)
	{
		_nj_2d_clip_[3] = _nj_screen_.h - 1.0f;
	}
	stUserClippingOff();
	njColorBlendingMode(0, 8);
	njColorBlendingMode(1, 6);
	njSetConstantAttr(0xffffffff, 0);
	njInitWaitVsyncFunc();
	DAT_05ad9614[0].x = 0.0f;
	DAT_05ad9640 = 0;
	DAT_05ad9614[0].y = 0.0f;
	DAT_05ad9634 = 0;
	DAT_05ad9604[0].color = 0;
	DAT_05ad9614[1].x = _nj_screen_high_.w;
	DAT_05ad9604[1].color = 0;
	DAT_05ad9614[2].x = _nj_screen_high_.w;
	DAT_05ad9604[2].color = 0;
	DAT_05ad9604[3].color = 0;
	_nj_system_bg_p2c_.p = DAT_05ad9614;
	DAT_05ad9614[1].y = 0.0f;
	_nj_system_bg_p2c_.col = DAT_05ad9604;
	_nj_system_bg_p2c_.num = 4;
	DAT_05ad9614[2].y = _nj_screen_high_.h;
	DAT_05ad9614[3].y = _nj_screen_high_.h;
	DAT_05ad9614[3].x = 0.0f;
}

// FUNCTION: SADX 0x00424810
void njExitSystem(void)
{
	if (DAT_05ad9640)
	{
		syFree(DAT_05ad9640);
		DAT_05ad9640 = 0;
		DAT_05ad9634 = 0;
	}
}

// FUNCTION: SADX 0x00424840
void njInitVertexBuffer(long param_1, long param_2, long param_3, long param_4, long param_5)
{
	if (DAT_05ad9640)
	{
		syFree(DAT_05ad9640);
		DAT_05ad9640 = 0;
	}
	if (param_1 < 0)
	{
		param_1 = 0;
	}
	if (param_2 < 0)
	{
		param_2 = 0;
	}
	if (param_3 < 0)
	{
		param_3 = 0;
	}
	if (param_4 < 0)
	{
		param_4 = 0;
	}
	if (param_5 < 0)
	{
		param_5 = 0;
	}
	DAT_05ad9634 = (param_1 + param_2 + param_3 + param_4 + param_5) * 4;
	if (DAT_05ad9634 != 0)
	{
		DAT_05ad9640 = (void (__cdecl *)(struct obj *))syMalloc(DAT_05ad9634);
	}
}
