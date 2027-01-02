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

static const struct NJS_MOTION DAT_00962c74 = { 0 };
extern void (*_nj_motion_int_f3_func_table_[3])(const void *, Uint32, Float, void *);
extern void (*_nj_motion_int_a3_func_table_[4])(const void *, Uint32, Float, void *);
extern void (*_nj_motion_int_a1_func_table_[3])(const void *, Uint32, Float, void *);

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

// FUNCTION: SADX 0x004252d0
void njStartMotionEx(struct NJS_MOTION const *param_1,float param_2)
{
	int var1;

	if (param_1 == NULL)
	{
		param_1 = &DAT_00962c74;
	}
	var1 = (param_1->inp_fn >> 6) & 3;
	*(void **)_nj_motinfo_ptr_ = param_1->mdata;
	*(int *)(_nj_motinfo_ptr_ + 0x18) = param_1->nbFrame;
	*(int *)(_nj_motinfo_ptr_ + 0x20) = param_1->type;
	*(float *)(_nj_motinfo_ptr_ + 0x14) = param_2;
	*(int *)(_nj_motinfo_ptr_ + 0x1c) = 0;
	_njSetMDataCnt(param_1->inp_fn & ~0xc0);
	*(void (**)(const void *, Uint32, Float, void *))(_nj_motinfo_ptr_ + 0x24) = _nj_motion_int_f3_func_table_[var1];
	if ((_nj_motion_flag_ & 1) != 0)
	{
		*(void (**)(const void *, Uint32, Float, void *))(_nj_motinfo_ptr_ + 0x28) = _nj_motion_int_a3_func_table_[3];
		*(void (**)(const void *, Uint32, Float, void *))(_nj_motinfo_ptr_ + 0x2c) = _nj_motion_int_a1_func_table_[0];
	}
	else
	{
		*(void (**)(const void *, Uint32, Float, void *))(_nj_motinfo_ptr_ + 0x28) = _nj_motion_int_a3_func_table_[var1];
		*(void (**)(const void *, Uint32, Float, void *))(_nj_motinfo_ptr_ + 0x2c) = _nj_motion_int_a1_func_table_[0];
	}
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
