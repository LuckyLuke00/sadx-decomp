#include "decls.h"

extern struct NJS_TEXTURE_VTX DAT_060dd8c8[2][35][4];

// FUNCTION: SADX 0x008b8cb0
void InitWaterSurface(unsigned long u32NoIn)
{
	float local_cg;
	unsigned int local_8g;

	local_8g = 0;
	local_cg = 0.0f;
	for (local_8g = 0; local_8g < gasPoolStat[u32NoIn].u8WrapZ; local_8g++, local_cg += gasPoolStat[u32NoIn].f32WrapXZ)
	{
		DAT_060dd8c8[u32NoIn][local_8g][2].x = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][0].x = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][1].x = DAT_060dd8c8[u32NoIn][local_8g][3].x = gasPoolStat[u32NoIn].f32WrapXZ;
		DAT_060dd8c8[u32NoIn][local_8g][3].y = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][2].y = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][1].y = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][0].y = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][0].z = DAT_060dd8c8[u32NoIn][local_8g][1].z = 0.0f + local_cg;
		DAT_060dd8c8[u32NoIn][local_8g][2].z = DAT_060dd8c8[u32NoIn][local_8g][3].z = gasPoolStat[u32NoIn].f32WrapXZ + local_cg;
		DAT_060dd8c8[u32NoIn][local_8g][2].v = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][0].v = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][1].u = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][0].u = 0.0f;
		DAT_060dd8c8[u32NoIn][local_8g][3].v = 1.0f;
		DAT_060dd8c8[u32NoIn][local_8g][1].v = 1.0f;
		DAT_060dd8c8[u32NoIn][local_8g][3].u = 1.0f;
		DAT_060dd8c8[u32NoIn][local_8g][2].u = 1.0f;
		DAT_060dd8c8[u32NoIn][local_8g][3].col = 0xffffffff;
		DAT_060dd8c8[u32NoIn][local_8g][2].col = 0xffffffff;
		DAT_060dd8c8[u32NoIn][local_8g][1].col = 0xffffffff;
		DAT_060dd8c8[u32NoIn][local_8g][0].col = 0xffffffff;
	}
	gasPoolStat[u32NoIn].u8StripArrayNo = (signed char)u32NoIn;
}
