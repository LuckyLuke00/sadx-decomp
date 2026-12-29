#include "decls.h"
extern int _nj_texture_memory_size;
extern void (*_nj_system_vsync_function_)(void);
extern unsigned long _nj_constant_attr_and_;
extern unsigned long _nj_constant_attr_or_;
extern struct NJS_ARGB _nj_constant_material_;
extern unsigned int _nj_system_vsync_func_num_;
extern void (*_nj_system_vsync_func_tbl_[32])(void);
extern void (*_nj_eor_function_)(void);
extern void (*_nj_eor_function2_)(void);
extern void (*_nj_system_waitvsync_function_)(int);
extern int _nj_system_waitvsync_function_arg_;

// FUNCTION: SADX 0x00425150
void njSetTextureMemorySize(unsigned long size)
{
	_nj_texture_memory_size = size;
}

// FUNCTION: SADX 0x00425160
void njSetVSyncFunction(void (*func)(void))
{
	_nj_system_vsync_function_ = func;
}

// FUNCTION: SADX 0x00425170
void njControl3D(Uint32 flag)
{
	_nj_control_3d_flag_ = flag;
}

// FUNCTION: SADX 0x00425180
void njSetConstantAttr(Uint32 and_attr, Uint32 or_attr)
{
	_nj_constant_attr_and_ = and_attr;
	_nj_constant_attr_or_ = or_attr;
}

// FUNCTION: SADX 0x004251a0
void njSetConstantMaterial(NJS_ARGB *mat)
{
	if (mat)
	{
		_nj_constant_material_ = *mat;
	}
}

// FUNCTION: SADX 0x004251d0
void njEntryWaitVSyncFunc(void (*param_1)(void))
{
	_nj_system_vsync_func_tbl_[_nj_system_vsync_func_num_++] = param_1;
}

// FUNCTION: SADX 0x004251f0
void njDeleteWaitVSyncFunc(void (*param_1)(void))
{
	unsigned int var1;
	unsigned int var2;

	var1 = _nj_system_vsync_func_num_;
	for (var2 = 0; var2 != var1; var2++)
	{
		if (_nj_system_vsync_func_tbl_[var2] == param_1)
		{
			_nj_system_vsync_func_tbl_[var2] = 0;
			if (var1 != 1)
			{
				_nj_system_vsync_func_tbl_[var2] = _nj_system_vsync_func_tbl_[var1 - 1];
				_nj_system_vsync_func_num_ = var1 - 1;
				return;
			}
		}
	}
}

// FUNCTION: SADX 0x00425240
void njExecWaitVsyncFunc(void)
{
	void (**var1)(void);
	unsigned int var2;

	for (var2 = 0, var1 = _nj_system_vsync_func_tbl_; var2 != _nj_system_vsync_func_num_; var2++, var1++)
	{
		(*var1)();
	}
	if (_nj_eor_function_)
	{
		_nj_eor_function_();
	}
	if (_nj_eor_function2_)
	{
		_nj_eor_function2_();
	}
	if (_nj_system_vsync_function_)
	{
		_nj_system_vsync_function_();
	}
	if (_nj_system_waitvsync_function_)
	{
		_nj_system_waitvsync_function_(_nj_system_waitvsync_function_arg_);
	}
}

// FUNCTION: SADX 0x004252a0
void njInitWaitVsyncFunc(void)
{
	_nj_system_vsync_func_num_ = 0;
}
