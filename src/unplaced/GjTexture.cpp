#include "decls.h"
#include "../advertise.h"

extern float DAT_01c77618[16];
extern float DAT_01c77658[16];

// FUNCTION: SADX 0x00434fd0
void _gjTextureInit(void)
{
	g_pSOCRender->SetAlphaOP(0);
	g_pSOCRender->SetSamplerState(5, 2);
	g_pSOCRender->SetSamplerState(6, 2);
	g_pSOCRender->SetSamplerState(7, 2);
}

// FUNCTION: SADX 0x00435010
void _gjTextureSetEnv(void)
{
	g_pSOCRender->SetTexTransformEnable(1);
	Magic::MATH::Matrix4<float> var1 = *(Magic::MATH::Matrix4<float> *)DAT_01c77618;
	g_pSOCRender->SetTexMaterial(var1);
	g_pSOCRender->SetTexCoordIndex(1);
}

// FUNCTION: SADX 0x00435060
void _gjTextureResetEnv(void)
{
	g_pSOCRender->SetTexTransformEnable(0);
	Magic::MATH::Matrix4<float> var1 = *(Magic::MATH::Matrix4<float> *)DAT_01c77658;
	g_pSOCRender->SetTexMaterial(var1);
	g_pSOCRender->SetTexCoordIndex(0);
}
