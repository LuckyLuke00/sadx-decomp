// Every source file includes this: the shared types, functions and globals.
#pragma once

namespace std
{
	template<class> struct char_traits;
	template<class> class allocator;
	template<class, class, class> class basic_string;
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
	typedef basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstring;
	template<class, class> class vector;
}
#include "shinobi.h"
#include "ninja.h"

namespace Magic
{
namespace Base
{
struct SystemTime_t
{
	SystemTime_t();
	unsigned short m_Year;
	unsigned short m_Month;
	unsigned short m_DayOfWeek;
	unsigned short m_Day;
	unsigned short m_Hour;
	unsigned short m_Minute;
	unsigned short m_Second;
	unsigned short m_Milliseconds;
};
}
}
#include "types.h"

// PLACEHOLDER: UNKNOWN_NO_CODE: the original has a conditional body or an exception handler here that makes no code, so its text is unknown.
#define UNKNOWN_NO_CODE()

// PLACEHOLDER: UNKNOWN_CONDITION: the original tests a condition here that makes no code and takes one register, so its text is unknown and a constant stands in for it.
#define UNKNOWN_CONDITION 0

// PLACEHOLDER: UNKNOWN_CONSTANT_MATERIAL_MACRO: likely a macro, since the code is a do-while (0) block that fills an NJS_ARGB and passes it to ___njSetConstantMaterial.
#define UNKNOWN_CONSTANT_MATERIAL_MACRO(param_1, param_2, param_3, param_4) \
	do \
	{ \
		NJS_ARGB local_30; \
		local_30.a = (param_1); \
		local_30.r = (param_2); \
		local_30.g = (param_3); \
		local_30.b = (param_4); \
		___njSetConstantMaterial(&local_30); \
	} while (0)

// PLACEHOLDER: UNKNOWN_ZUPDATE_MACRO: likely a macro, since the code is a do-while (0) block of these two calls.
#define UNKNOWN_ZUPDATE_MACRO(param_1, param_2) \
	do \
	{ \
		FUN_00422560(param_1); \
		njSetZUpdateMode(param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_PALETTE_MACRO: likely a macro, since the code is a do-while (0) block that calls FUN_00598720 only when the palette number changes, also when the number is a constant.
#define UNKNOWN_PALETTE_MACRO(param_1) \
	do \
	{ \
		if ((param_1) != lig_curGjPaletteNo___) \
		{ \
			FUN_00598720(param_1); \
		} \
	} while (0)

// PLACEHOLDER: UNKNOWN_FOG_FLAG_MACRO: likely a macro, since the code tests a constant and keeps the unused value of both assignments, as a ?: does.
#define UNKNOWN_FOG_FLAG_MACRO(param_1) ((param_1) ? (gFogEmu.u8Emulation |= 2) : (gFogEmu.u8Emulation &= 0xfd))

// PLACEHOLDER: UNKNOWN_ONESHOT_MACRO: likely a macro, since the code is a do-while (0) block that plays a sound when the player number is 6.
#define UNKNOWN_ONESHOT_MACRO(param_1) \
	do \
	{ \
		if (GetPlayerNumber() == 6) \
		{ \
			dsPlay_oneshot((param_1), 0, 0, 0); \
		} \
	} while (0)

// PLACEHOLDER: UNKNOWN_ROTATE_X_MACRO: likely a macro, since the code tests the angle against 0 before it calls njRotateX, also when the angle is a constant.
#define UNKNOWN_ROTATE_X_MACRO(param_1, param_2) if ((param_2) != 0) njRotateX((param_1), (unsigned short)(param_2))

// PLACEHOLDER: UNKNOWN_ROTATE_Y_MACRO: likely a macro, since the code tests the angle against 0 before it calls njRotateY, also when the angle is a constant.
#define UNKNOWN_ROTATE_Y_MACRO(param_1, param_2) if ((param_2) != 0) njRotateY((param_1), (unsigned short)(param_2))

// PLACEHOLDER: UNKNOWN_ROTATE_Z_MACRO: likely a macro, since the code works out the angle twice, also when it comes from rand(): once to test it against 0 and once to call njRotateZ.
#define UNKNOWN_ROTATE_Z_MACRO(param_1, param_2) if ((param_2) != 0) njRotateZ((param_1), (unsigned short)(param_2))

// PLACEHOLDER: UNKNOWN_MATRIX_MACRO: likely a macro, since the code is a do-while (0) block of these two calls.
#define UNKNOWN_MATRIX_MACRO() \
	do \
	{ \
		njPopMatrixEx(); \
		njPushMatrixEx(); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_SET_MACRO: likely a macro, since the code is a do-while (0) block that sets the three parts of a vector.
#define UNKNOWN_VECTOR_SET_MACRO(param_1, param_2, param_3, param_4) \
	do \
	{ \
		(param_1).x = (param_2); \
		(param_1).y = (param_3); \
		(param_1).z = (param_4); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_COPY_MACRO: likely a macro, since the code is a do-while (0) block that copies a vector part by part.
#define UNKNOWN_VECTOR_COPY_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1).x = (param_2).x; \
		(param_1).y = (param_2).y; \
		(param_1).z = (param_2).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_DIFF_MACRO: likely a macro, since the code is a do-while (0) block that sets a vector to the difference of two others.
#define UNKNOWN_VECTOR_DIFF_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1).x = (param_2).x - (param_3).x; \
		(param_1).y = (param_2).y - (param_3).y; \
		(param_1).z = (param_2).z - (param_3).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_SUM_MACRO: likely a macro, since the code is a do-while (0) block that does the same to x, y and z.
#define UNKNOWN_VECTOR_SUM_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1).x = (param_2).x + (param_3).x; \
		(param_1).y = (param_2).y + (param_3).y; \
		(param_1).z = (param_2).z + (param_3).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_ADD_MACRO: likely a macro, since the code is a do-while (0) block that adds a vector to another.
#define UNKNOWN_VECTOR_ADD_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1).x += (param_2).x; \
		(param_1).y += (param_2).y; \
		(param_1).z += (param_2).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_SUB_MACRO: likely a macro, since the code is a do-while (0) block that takes a vector from another.
#define UNKNOWN_VECTOR_SUB_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1).x -= (param_2).x; \
		(param_1).y -= (param_2).y; \
		(param_1).z -= (param_2).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_MULTIPLE_MACRO: likely a macro, since the code is a do-while (0) block that does the same to x, y and z.
#define UNKNOWN_VECTOR_MULTIPLE_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1).x = (param_2).x * (param_3); \
		(param_1).y = (param_2).y * (param_3); \
		(param_1).z = (param_2).z * (param_3); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_SCALE_MACRO: likely a macro, since the code is a do-while (0) block that multiplies a vector by a number.
#define UNKNOWN_VECTOR_SCALE_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1).x *= (param_2); \
		(param_1).y *= (param_2); \
		(param_1).z *= (param_2); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_UNIT_MACRO: likely a macro, since the code is a do-while (0) block of this one call.
#define UNKNOWN_VECTOR_UNIT_MACRO(param_1) \
	do \
	{ \
		___njUnitVector(&(param_1)); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_POLAR_MACRO: likely a macro, since the code is a do-while (0) block with a float of its own on the frame that makes a vector from two angles and a length.
#define UNKNOWN_VECTOR_POLAR_MACRO(param_1, param_2, param_3, param_4) \
	do \
	{ \
		float local_60; \
		(param_1).y = njSin(param_2) * param_4; \
		local_60 = njCos(param_2) * param_4; \
		(param_1).x = njCos(param_3) * local_60; \
		(param_1).z = -local_60 * njSin(param_3); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_TURN_MACRO: likely a macro, since the code is a do-while (0) block that turns a vector about the y axis with a matrix of its own.
#define UNKNOWN_VECTOR_TURN_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		njUnitMatrix(param_1); \
		UNKNOWN_ROTATE_Y_MACRO(param_1, param_3); \
		njCalcVector(param_1, &(param_2), &(param_2)); \
	} while (0)

// PLACEHOLDER: UNKNOWN_VECTOR_PULL_MACRO: likely a macro, since the code is a do-while (0) block of three such blocks with a vector of its own on the frame.
#define UNKNOWN_VECTOR_PULL_MACRO(param_1, param_2, param_3, param_4) \
	do \
	{ \
		NJS_POINT3 local_24; \
		UNKNOWN_VECTOR_DIFF_MACRO(local_24, param_2, param_3); \
		UNKNOWN_VECTOR_SCALE_MACRO(local_24, param_4); \
		UNKNOWN_VECTOR_ADD_MACRO(param_1, local_24); \
	} while (0)

// PLACEHOLDER: UNKNOWN_FLOAT_PULL_MACRO: likely a macro, since the code is a do-while (0) block with a float of its own on the frame.
#define UNKNOWN_FLOAT_PULL_MACRO(param_1, param_2, param_3, param_4) \
	do \
	{ \
		float local_8; \
		local_8 = param_2 - param_3; \
		local_8 *= param_4; \
		(param_1) += local_8; \
	} while (0)

// PLACEHOLDER: UNKNOWN_ABS_MACRO: likely a macro, since the code computes its argument again in both branches of a test against 0.
#define UNKNOWN_ABS_MACRO(param_1) ((param_1) > 0 ? (param_1) : -(param_1))

// PLACEHOLDER: UNKNOWN_DOUBLE_MACRO: the bytes do this math in double precision; the source form of the conversion is unknown.
#define UNKNOWN_DOUBLE_MACRO(param_1) (double)(param_1)

namespace Magic { namespace RenderCore { class Texture; class VertexBuffer; class VertexShader; class PixelShader; class Material; class LockedSurface; class InputLayout; class RenderDevice; class VideoDevice; } namespace MEDIA { class MC_MovieSystem; } }
namespace Magic { namespace Base { template<class T> class Singleton; struct FileTree_t; class Mutex; } }
class SOCSystem;
class SOCTimer;
struct DeviceConfig_t;
namespace Magic { namespace MEDIA { class MC_AudioSystemFactory; } }
namespace Magic { namespace Font { class cFontManager; } }
#include "functions.h"
#include "globals.h"
