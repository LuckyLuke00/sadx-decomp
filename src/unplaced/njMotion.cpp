#include "decls.h"
extern struct NJS_MOTION *DAT_0629c400;
extern float _nj_motionlink_info_;
void _njPushPopGetMotionDataArray(struct obj const *param_1);
extern float *_nj_shape_buf_;
void njStartMotionObjEx(struct NJS_MOTION const *,float);
extern void (*_nj_motion_callback_)(struct obj *);
extern int _nj_motinfo_ptr_;
extern int _nj_motion_info_;
extern int _nj_motion_flag_;

// FUNCTION: SADX 0x004252b0
void njCnkSetShortAngleUser(void)
{
	_nj_motion_flag_ |= 1;
}

// FUNCTION: SADX 0x004252c0
void njCnkClrShortAngleUser(void)
{
	_nj_motion_flag_ &= 0xfffffffe;
}

// FUNCTION: SADX 0x004253a0
void njSetCurMotionInfoSlot(int param_1)
{
	_nj_motinfo_ptr_ = (int)(&_nj_motion_info_) + param_1 * 0x40;
}

// FUNCTION: SADX 0x004253c0
void njSetMotionCallback(void (*func)(struct obj *))
{
	_nj_motion_callback_ = func;
}

#pragma optimize("", off)
// STUB: SADX 0x004253d0
void njStartMotionObjEx(struct NJS_MOTION const *param_1,float param_2)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00425470
void njStartMotionLink(struct NJS_MOTION_LINK const *param_1,float param_2)
{
	_nj_motinfo_ptr_ = (int)&DAT_0629c400;
	njStartMotionObjEx((struct NJS_MOTION const *)(*(int *)((char *)param_1 + 4)),param_1->frame[1]);
	_nj_motinfo_ptr_ = (int)&_nj_motion_info_;
	njStartMotionObjEx((struct NJS_MOTION const *)(*(int *)param_1),param_1->frame[0]);
	_nj_motionlink_info_ = param_2;
}

// FUNCTION: SADX 0x004254c0
void njInitShape(float *buf)
{
	_nj_shape_buf_ = buf;
}

// FUNCTION: SADX 0x00425610
void njStartMotionObj(struct NJS_MOTION const *param_1,float param_2)
{
	_nj_motinfo_ptr_ = (int)&_nj_motion_info_;
	njStartMotionObjEx(param_1,param_2);
}

// STUB: SADX 0x00425640
void njMotionTransformEx(struct obj const *param_1)
{
}

// STUB: SADX 0x004258c0
void _njPushPopGetMotionDataArray(struct obj const *param_1)
{
}
