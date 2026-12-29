#include "decls.h"
extern float _nj_near_clip_;
extern float _nj_far_clip_;

// FUNCTION: SADX 0x0067e580
void njClipZ(float param_1, float param_2)
{
	if (param_1 > -1.0f)
	{
		param_1 = -1.0f;
	}
	if (param_1 < -65535.0f)
	{
		param_1 = -65535.0f;
	}
	if (param_2 > -1.0f)
	{
		param_2 = -1.0f;
	}
	if (param_2 < -65535.0f)
	{
		param_2 = -65535.0f;
	}
	_nj_near_clip_ = -param_1;
	_nj_far_clip_ = -param_2;
}
