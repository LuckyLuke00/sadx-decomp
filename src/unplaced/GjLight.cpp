#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00434230
static void FUN_00434230(int param_1)
{
	_gj_light_[param_1].Type = D3DLIGHT_DIRECTIONAL;
	_gj_light_[param_1].Diffuse.a = 1.0f;
	_gj_light_[param_1].Diffuse.r = 1.0f;
	_gj_light_[param_1].Diffuse.g = 1.0f;
	_gj_light_[param_1].Diffuse.b = 1.0f;
	_gj_light_[param_1].Specular.a = 0.0f;
	_gj_light_[param_1].Specular.r = 0.0f;
	_gj_light_[param_1].Specular.g = 0.0f;
	_gj_light_[param_1].Specular.b = 0.0f;
	_gj_light_[param_1].Ambient.a = 0.0f;
	_gj_light_[param_1].Ambient.r = 0.0f;
	_gj_light_[param_1].Ambient.g = 0.0f;
	_gj_light_[param_1].Ambient.b = 0.0f;
	_gj_light_[param_1].Direction.x = 1.0f;
	_gj_light_[param_1].Direction.y = 0.0f;
	_gj_light_[param_1].Direction.z = 0.0f;
	_gj_light_[param_1].Falloff = 1.0f;
	_gj_light_[param_1].Attenuation0 = 0.0f;
	_gj_light_[param_1].Attenuation1 = 0.0f;
	_gj_light_[param_1].Attenuation2 = 0.0f;
}

// FUNCTION: SADX 0x004342c0
static void FUN_004342c0(int param_1)
{
	_gj_light_[param_1].Type = D3DLIGHT_POINT;
	_gj_light_[param_1].Diffuse.a = 1.0f;
	_gj_light_[param_1].Diffuse.r = 1.0f;
	_gj_light_[param_1].Diffuse.g = 1.0f;
	_gj_light_[param_1].Diffuse.b = 1.0f;
	_gj_light_[param_1].Specular.a = 0.0f;
	_gj_light_[param_1].Specular.r = 0.0f;
	_gj_light_[param_1].Specular.g = 0.0f;
	_gj_light_[param_1].Specular.b = 0.0f;
	_gj_light_[param_1].Ambient.a = 0.0f;
	_gj_light_[param_1].Ambient.r = 0.0f;
	_gj_light_[param_1].Ambient.g = 0.0f;
	_gj_light_[param_1].Ambient.b = 0.0f;
	_gj_light_[param_1].Position.x = 1.0f;
	_gj_light_[param_1].Position.y = 0.0f;
	_gj_light_[param_1].Position.z = 0.0f;
	_gj_light_[param_1].Range = 0.0f;
	_gj_light_[param_1].Falloff = 1.0f;
	_gj_light_[param_1].Attenuation0 = 0.0f;
	_gj_light_[param_1].Attenuation1 = 0.05f;
	_gj_light_[param_1].Attenuation2 = 0.0f;
}

void gjLoadLight(enum GJ_LIGHT_ID param_1)
{
	if (_gj_light_[param_1].Type == D3DLIGHT_DIRECTIONAL && FUN_004272f0()->Vec3LengthSq((Magic::MATH::Vector3<float> *)&_gj_light_[param_1].Direction) < 0.03f)
	{
		return;
	}
	g_pSOCRender->SetLight(param_1, &_gj_light_[param_1]);
}

// FUNCTION: SADX 0x00434360
void gjLightInit(void)
{
	g_pSOCRender->SetLightEnable(true);
	g_pSOCRender->SetAmbientLight(0xff888888);
	FUN_00434230(0);
	gjLoadLight((enum GJ_LIGHT_ID)0);
	g_pSOCRender->LightEnable(0, true);
	FUN_004342c0(1);
	gjLoadLight((enum GJ_LIGHT_ID)1);
	g_pSOCRender->LightEnable(1, false);
	FUN_004342c0(2);
	gjLoadLight((enum GJ_LIGHT_ID)2);
	g_pSOCRender->LightEnable(2, false);
	FUN_004342c0(3);
	gjLoadLight((enum GJ_LIGHT_ID)3);
	g_pSOCRender->LightEnable(3, false);
	FUN_004342c0(4);
	gjLoadLight((enum GJ_LIGHT_ID)4);
	g_pSOCRender->LightEnable(4, false);
}
