#include "decls.h"
#include <new>
#include "../advertise.h"
#include "../ConfigManager.h"
#include <windows.h>
#include <wchar.h>
#include <string.h>
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEX_CS_N_D8;
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEXTEXTURE_NT;
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEXPOLYGON;
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEX;
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEXTEXTURE;
extern class Magic::RenderCore::InputLayout *g_InputLayout_VERTEXPOLYGON_NT;
void FUN_004207b0(void);
void UnknowTochar(char *param_1, unsigned long param_2);
extern unsigned char DAT_05ab4243;
extern bool DAT_05ab4292;
extern bool DAT_05ab4293;
extern bool DAT_05ab42b8;
extern bool DAT_05ab42b9;
extern short ssStageNumber;
extern short ssActNumber;
extern class Magic::RenderCore::VertexShader *DAT_05ab424c;
extern class Magic::RenderCore::PixelShader *DAT_05ab4250;
extern class Magic::RenderCore::PixelShader *DAT_05ab4254;
extern class Magic::RenderCore::PixelShader *DAT_05ab4258;
extern class Magic::RenderCore::VertexShader *DAT_05ab425c;
extern class Magic::RenderCore::PixelShader *DAT_05ab4260;
extern class Magic::RenderCore::PixelShader *DAT_05ab4268;
extern class Magic::RenderCore::VertexShader *DAT_05ab4264;
extern class Magic::RenderCore::Material *DAT_05ab426c[5];
extern class Magic::RenderCore::Texture *g_pBackRenderTarget;
extern class Magic::RenderCore::Texture *DAT_05ab39a8;
void FUN_00426980(void);
extern class SOCRender *g_pSOCRender;
extern bool g_bSetShaderTex;
extern bool g_bNeedPresent;
extern class Magic::RenderCore::VertexBuffer *g_pUIVertexBuffer;
// GLOBAL: SADX 0x05ab4288
static unsigned int DAT_05ab4288;
extern class Magic::RenderCore::RenderDevice *g_pRenderDevice;
struct FUN_0041b7e0_0
{
	float field_0x0;
	float field_0x4;
	float field_0x8;
	float field_0xc;
	unsigned long field_0x10;
	float field_0x14;
	float field_0x18;
};
extern class Magic::Font::cFontManager *g_pFontManager;
extern int g_UIFontCurrentIndex;
extern wchar_t g_UIwstrBuf[1024];
extern bool g_bIsWideScreen;
extern class Magic::RenderCore::Texture *g_pBackBuf;
extern class Magic::RenderCore::Texture *g_pBorderTex;
extern class Magic::RenderCore::Texture *g_pLoadingBackTex;
extern class Magic::RenderCore::Texture *g_pNowSavingTex;
extern bool g_bEndScene;
extern int g_NowLoadingFrame;
extern bool g_IsDrawLoading;
extern bool g_bDrawLoadingBack;
extern int g_SavDisTime;
extern int g_SavintStartTime;
extern float g_SavingScale;
extern bool g_bIsUseRenderTarget;
extern int g_SavingX;
extern int g_SavingY;
extern bool DAT_05ab4224;
extern bool DAT_05ab4225;
extern bool DAT_05ab4226;
// GLOBAL: SADX 0x05ab4301
static bool DAT_05ab4301;
extern bool DAT_05ab4241;
extern float DAT_05ab423c;
void FUN_00922530(void);
void DeleteRenderDevice(Magic::RenderCore::RenderDevice *param_1);
void FUN_004269a0(void);
void FUN_0042aa50(void);
void FUN_0041a7c0(void);
void DrawLine(float x1, float y1, float z1, float x2, float y2, float z2);
struct FUN_004208c0_0
{
	int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	float field_0x14;
	float field_0x18;
};

template class std::vector<FUN_004208c0_0>;

struct FUN_00420a50_0
{
	void (*field_0x0)(Magic::RenderCore::Texture *);
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	int field_0x14;
	int field_0x18;
};

// GLOBAL: SADX 0x01c6e4b8
static const char *DAT_01c6e4b8[4] = { "sega640x480sw_e", "sega1280x720sw_e", "sega640x480sw", "sega1280x720sw" };

// GLOBAL: SADX 0x05ab41b4
Magic::RenderCore::Texture *g_ppNowLoadingTex[15];

// GLOBAL: SADX 0x05ab41f8
Magic::RenderCore::RenderDeviceInitInfo_t g_pRenderDeviceInfo;

// GLOBAL: SADX 0x05ab42cc
std::vector<FUN_004208c0_0> g_UIFontDrawInfos;

// GLOBAL: SADX 0x05ab42dc
std::vector<struct FUN_00420960_0, std::allocator<struct FUN_00420960_0> > g_UITextureDrawInfos;

// GLOBAL: SADX 0x05ab42ec
std::map<int, class Magic::RenderCore::InputLayout *> g_SOCInputLayoutMap;

extern bool g_bSetShaderLight;
extern bool g_bSetShaderMatrix;
extern bool g_bSetShaderMaterial;
extern bool DAT_05ab4300;
extern bool DAT_05ab4242;
extern int DAT_05ab4244;
extern bool g_bFirstDrawLoading;
extern unsigned int DAT_01c6e4b4;
extern class Magic::RenderCore::Texture *DAT_05ab42b4;

using namespace Magic::MATH;

// FUNCTION: SADX 0x004196b0
int SOCGetVertexSize(int param_1)
{
	switch (param_1)
	{
		case 68:
		case 194:
			return 20;
		case 66:
		case 130:
			return 16;
		case 2:
			return 12;
		case 338:
			return 36;
		case 82:
		case 324:
		case 450:
			return 28;
		case 18:
		case 322:
		case 386:
			return 24;
		case 258:
			return 20;
		case 274:
			return 32;
	}
	return 0;
}

// FUNCTION: SADX 0x004198d0
class Magic::RenderCore::InputLayout *SOCGetInputLayout(int param_1)
{
	switch (param_1)
	{
		case 66:
			return g_InputLayout_VERTEXPOLYGON_NT;
		case 68:
			return g_InputLayout_VERTEXPOLYGON;
		case 82:
			return g_InputLayout_VERTEX_CS_N_D8;
		case 322:
			return g_InputLayout_VERTEXTEXTURE_NT;
		case 324:
			return g_InputLayout_VERTEXTEXTURE;
		case 338:
			return g_InputLayout_VERTEX;
	}
	return 0;
}

// FUNCTION: SADX 0x00419930
void SOCRender::SetLightEnable(bool param_1)
{
	m_bLightEnable = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(0, 35, &var1, 1);
}

// FUNCTION: SADX 0x00419970
void SOCRender::SetColorVertexEnable(bool param_1)
{
	m_bColorVertex = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(1, 19, &var1, 1);
}

// FUNCTION: SADX 0x004199b0
void SOCRender::SetSpecularEnable(bool param_1)
{
	m_bSpecularEnable = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(0, 18, &var1, 1);
}

// FUNCTION: SADX 0x004199f0
void SOCRender::FUN_004199f0(float param_1)
{
	m_Material.Power = param_1;
}

// FUNCTION: SADX 0x00419a00
void SOCRender::SetSamplerState(int param_1, int param_2)
{
	g_bSetShaderTex = false;
	switch (param_1)
	{
		case 6:
			m_SamplerState.m_MinFilter = param_2;
			break;
		case 5:
			m_SamplerState.m_MagFilter = param_2;
			break;
		case 7:
			m_SamplerState.m_MipFilter = param_2;
			break;
		case 1:
			m_SamplerState.m_AddressU = param_2;
			break;
		case 2:
			m_SamplerState.m_AddressV = param_2;
			break;
		case 3:
			m_SamplerState.m_AddressW = param_2;
			break;
		case 4:
			m_SamplerState.m_BorderColor = param_2;
			break;
	}
}

// FUNCTION: SADX 0x00419aa0
void SOCRender::SetTexture(int param_1, void *param_2)
{
	if (m_pTex != param_2)
	{
		m_pTex = param_2;
		g_bSetShaderTex = false;
	}
}

// FUNCTION: SADX 0x00419ac0
void SOCRender::SetFogType(int param_1)
{
	m_FogType = param_1;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419ae0
void SOCRender::SetFogColor(int param_1)
{
	m_FogColor = param_1;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b00
void SOCRender::SetFogStart(float param_1)
{
	m_FogStart = param_1;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b20
void SOCRender::SetFogEnd(float param_1)
{
	m_FogEnd = param_1;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b40
void SOCRender::SetFogDensity(float param_1)
{
	m_FogDensity = param_1;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b60
void SOCRender::SetAlphaOP(int param_1)
{
	m_fAlphaOP = param_1;
	float var1 = (float)param_1;
	g_pRenderDevice->ShaderSetConstant(1, 32, &var1, 1);
}

// FUNCTION: SADX 0x00419b90
void SOCRender::SetTexCoordIndex(int param_1)
{
	float var1 = (float)param_1;
	g_pRenderDevice->ShaderSetConstant(0, 13, &var1, 1);
}

// FUNCTION: SADX 0x00419bc0
void SOCRender::SetTexMaterial(Matrix4<float>& param_1)
{
	g_pRenderDevice->ShaderSetConstant(0, 8, &param_1);
}

// FUNCTION: SADX 0x00419be0
void SOCRender::SetTexTransformEnable(int param_1)
{
	float var1 = (float)param_1;
	g_pRenderDevice->ShaderSetConstant(0, 12, &var1, 1);
}

// FUNCTION: SADX 0x00419c10
void SOCRender::GetViewport(struct _SOCViewport *param_1)
{
	Vector4<float> var1 = g_pRenderDevice->GetViewport();
	param_1->X = (unsigned long)var1.x;
	param_1->Y = (unsigned long)var1.y;
	param_1->Width = (unsigned long)var1.z;
	param_1->Height = (unsigned long)var1.w;
	param_1->MinZ = 0.0f;
	param_1->MaxZ = 1.0f;
}

// FUNCTION: SADX 0x00419cc0
void SOCRender::Clear(unsigned int param_1, const struct _D3DRECT *param_2, unsigned int param_3, unsigned long param_4, float param_5, unsigned int param_6)
{
	g_pRenderDevice->ClearFrameBuffer(param_3, param_4, param_5, param_6);
}

// FUNCTION: SADX 0x00419cf0
void SOCRender::SetSkipPresent(int param_1)
{
	m_SkipCount = param_1;
}

// FUNCTION: SADX 0x00419d00
void SOCRender::SetDrawLoadingCount(int param_1)
{
	m_LoadingCount = param_1;
}

// FUNCTION: SADX 0x00419d10
void SOCRender::Present()
{
	if (m_SkipCount > 0)
	{
		m_SkipCount--;
		return;
	}
	if (g_bNeedPresent)
	{
		g_pRenderDevice->Present();
		g_bFirstDrawLoading = true;
	}
}

// FUNCTION: SADX 0x00419d40
void SOCRender::SetPaletteEnable(int param_1)
{
	m_bPaletteEnable = param_1 != 0;
	float var1 = (float)param_1;
	g_pRenderDevice->ShaderSetConstant(1, 33, &var1, 1);
}

// FUNCTION: SADX 0x00419d80
void SOCRender::SetCurrentTexturePalette(unsigned int param_1)
{
	Magic::RenderCore::SamplerState_t var1;

	if (DAT_05ab4300)
	{
		param_1 = DAT_01c6e4b4;
	}
	var1.m_MinFilter = 2;
	var1.m_MagFilter = 2;
	var1.m_MipFilter = 2;
	var1.m_AddressU = 2;
	var1.m_AddressV = 2;
	var1.m_AddressW = 2;
	var1.m_BorderColor = 0;
	g_pRenderDevice->ShaderSetConstant(1, 1, m_pPaletteTexs[param_1], var1);
}

// FUNCTION: SADX 0x00419df0
void SOCRender::SetUseBaseColorEnable(bool param_1)
{
	DAT_05ab4292 = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(1, 36, &var1, 1);
}

// FUNCTION: SADX 0x00419e30
void SOCRender::SetBaseColorBlendEnable(bool param_1)
{
	DAT_05ab4293 = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(1, 38, &var1, 1);
}

// FUNCTION: SADX 0x00419e70
void SOCRender::SetSecondTex(Magic::RenderCore::Texture *param_1)
{
	if (param_1 != 0)
	{
		DAT_05ab42b4 = param_1;
	}
}

// FUNCTION: SADX 0x00419e90
void SOCRender::SetUseSecnodTexEnable(bool param_1)
{
	DAT_05ab42b8 = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(1, 39, &var1, 1);
}

// FUNCTION: SADX 0x00419ed0
void SOCRender::SetUseRatioColorEnable(bool param_1)
{
	DAT_05ab42b9 = param_1;
	float var1 = param_1 ? 1.0f : 0.0f;
	g_pRenderDevice->ShaderSetConstant(1, 42, &var1, 1);
}

// FUNCTION: SADX 0x00419f10
void SOCRender::SetDeviceShader(bool param_1)
{
	if (param_1)
	{
		DAT_05ab426c[3]->SetDeviceShader();
		return;
	}
	switch (field_0x27a4)
	{
		case 0:
			DAT_05ab426c[0]->SetDeviceShader();
			break;
		case 1:
			DAT_05ab426c[1]->SetDeviceShader();
			break;
		case 2:
			DAT_05ab426c[2]->SetDeviceShader();
			break;
		case 4:
			DAT_05ab426c[4]->SetDeviceShader();
			break;
		default:
			switch (ssStageNumber << 8 | ssActNumber)
			{
				case 0x200:
				case 0x201:
				case 0x601:
				case 0x700:
					DAT_05ab426c[2]->SetDeviceShader();
					break;
				default:
					if (m_bFogEnable || m_bPaletteEnable || DAT_05ab42b9 || DAT_05ab4292 || DAT_05ab42b8 || DAT_05ab4293)
					{
						DAT_05ab426c[0]->SetDeviceShader();
					}
					else
					{
						DAT_05ab426c[1]->SetDeviceShader();
					}
					break;
			}
			break;
	}
}

// FOLD: the game's link folded this copy into the one of GTask.cpp (0x007f25a0).
void SOCRender::CommitDeviceShader(bool param_1)
{
}

// FOLD: the game's link folded this copy into the one of GTask.cpp (0x007f25a0).
void SOCRender::UnsetDeviceShader(bool param_1)
{
}

// FOLD: the game's link folded this copy into the one of GTask.cpp (0x007f25a0).
void SOCRender::SetFVF(int param_1)
{
}

// FOLD: the game's link folded this copy into the one of GTask.cpp (0x007f25a0).
void SOCRender::FUN_007f25a0(int param_1)
{
}

// FUNCTION: SADX 0x0041a000
void SOCRender::SetPaletteEntries(int param_1, struct PaletteEntry_t *param_2, int param_3)
{
	if (memcmp(m_Palettes[param_1].palette, param_2, param_3 * sizeof(struct PaletteEntry_t)) != 0)
	{
		m_Palettes[param_1].index = param_1;
		memcpy(m_Palettes[param_1].palette, param_2, param_3 * sizeof(struct PaletteEntry_t));
		m_Palettes[param_1].colorNumber = param_3;
		Magic::RenderCore::LockedSurface var1;
		if (m_pPaletteTexs[param_1]->Lock(0, &var1, 0, 0) == true)
		{
			for (int i = 0; i < m_Palettes[param_1].colorNumber; i++)
			{
				unsigned char *var2 = (unsigned char *)var1.GetTexelAddr(i, 0);
				var2[0] = m_Palettes[param_1].palette[i].peBlue;
				var2[1] = m_Palettes[param_1].palette[i].peGreen;
				var2[2] = m_Palettes[param_1].palette[i].peRed;
				var2[3] = m_Palettes[param_1].palette[i].peFlags;
			}
			m_pPaletteTexs[param_1]->Unlock();
		}
	}
}

// FUNCTION: SADX 0x0041a170
void UnknowTochar(char *param_1, unsigned long param_2)
{
	unsigned long var1;

	for (var1 = 0; var1 < param_2; var1++)
	{
		param_1[var1] = (param_1[var1] & 0xe7) | ((param_1[var1] >> 1) & 8) | ((param_1[var1] & 8) << 1);
		if ((param_1[var1] & 0x80) == 0)
		{
			param_1[var1] |= 0x80;
		}
		else
		{
			param_1[var1] &= 0x7f;
		}
		if ((param_1[var1] & 1) == 0)
		{
			param_1[var1] |= 1;
		}
		else
		{
			param_1[var1] &= 0xfe;
		}
	}
}

// FUNCTION: SADX 0x0041a1c0
void SOCsetZwrite(bool param_1)
{
	g_pRenderDevice->SetRenderState(5, param_1);
}

// FUNCTION: SADX 0x0041a1e0
bool SOCGetZwrite(void)
{
	unsigned int var1;

	g_pRenderDevice->GetRenderState(5, &var1);
	return (bool)var1;
}

// FUNCTION: SADX 0x0041a210
void SOCRender::CreateRenderTarget()
{
	g_pBackRenderTarget = new Magic::RenderCore::Texture();
	DAT_05ab39a8 = new Magic::RenderCore::Texture();
	int var1 = _st_d3d_width_;
	int var2 = _st_d3d_height_;
	g_pBackRenderTarget->CreateRenderTarget(var1, var2, 3, 1);
	DAT_05ab39a8->CreateRenderTarget(var1, var2, 3, 1);
}

// FUNCTION: SADX 0x0041a2d0
void SOCRender::InitPalette()
{
	for (int i = 0; i < 128; i++)
	{
		m_pPaletteTexs[i] = new Magic::RenderCore::Texture();
		m_pPaletteTexs[i]->Create(1, 16, 1, 0, 2, 1, 1, 0);
	}
	m_bPaletteEnable = false;
}

// FUNCTION: SADX 0x0041a370
void SOCRender::FUN_0041a370(int param_1)
{
	field_0x27a4 = param_1;
}

// FUNCTION: SADX 0x0041a380
void SOCRender::FUN_0041a380()
{
	OutputDebugStringA("Render::OnLostDevice\n");
	if (g_pBackRenderTarget != 0)
	{
		delete g_pBackRenderTarget;
		g_pBackRenderTarget = 0;
	}
	if (DAT_05ab39a8 != 0)
	{
		delete DAT_05ab39a8;
		DAT_05ab39a8 = 0;
	}
	if (g_pUIVertexBuffer != 0)
	{
		g_pUIVertexBuffer->Unload();
		if (g_pUIVertexBuffer != 0)
		{
			delete g_pUIVertexBuffer;
			g_pUIVertexBuffer = 0;
		}
	}
	FUN_00426980();
}

// FUNCTION: SADX 0x0041a620
void SOCRender::SetWorldMatrix(Matrix4<float>& param_1)
{
	g_bSetShaderMatrix = false;
	m_matWorld = param_1;
	g_pRenderDevice->ShaderSetConstant(0, 60, &m_matWorld);
}

// FUNCTION: SADX 0x0041a660
void SOCRender::SetProjectionMatrix(Matrix4<float>& param_1)
{
	g_bSetShaderMatrix = false;
	m_matProjection = param_1;
	g_pRenderDevice->ShaderSetConstant(0, 68, &m_matProjection);
}

// FUNCTION: SADX 0x0041a6a0
void SOCRender::GetProjectionMatrix(Matrix4<float>& param_1)
{
	param_1 = m_matProjection;
}

// FUNCTION: SADX 0x0041a6c0
void SOCRender::FUN_0041a6c0()
{
	_st_d3d_viewcenter_[0] = (float)_st_d3d_viewport_.Width * 0.5;
	_st_d3d_viewcenter_[1] = (float)_st_d3d_viewport_.Height * 0.5;
	_st_d3d_cache_.field_0x0 = -1;
	_st_d3d_cache_.field_0x4 = -1;
	_st_d3d_cache_.field_0x8 = -1;
	_st_d3d_cache_.field_0xc = -1;
	_st_d3d_cache_.field_0x10 = -1;
	_st_d3d_cache_.field_0x14 = -1;
	_st_d3d_cache_.field_0x18 = -1;
	memcpy(_st_d3d_view_, _st_d3d_unitmatrix_, sizeof(_st_d3d_view_));
	_st_d3d_cache_.field_0x20 = _st_d3d_viewport_.X;
	_st_d3d_cache_.field_0x24 = _st_d3d_viewport_.Y;
	_st_d3d_cache_.field_0x28 = _st_d3d_cache_.field_0x20 + (_st_d3d_viewport_.Width - 1);
	_st_d3d_cache_.field_0x2c = _st_d3d_cache_.field_0x24 + (_st_d3d_viewport_.Height - 1);
}

// FUNCTION: SADX 0x0041a7c0
void FUN_0041a7c0(void)
{
	g_pSOCRender->FUN_0041a380();
}

// FUNCTION: SADX 0x0041a7d0
void FUN_0041a7d0(int param_1)
{
	g_pSOCRender->SetSkipPresent(param_1);
}

// FUNCTION: SADX 0x0041abf0
void SOCRender::SetFogEnable(bool param_1)
{
	DAT_05ab4243 = 1;
	m_bFogEnable = param_1;
	if (param_1)
	{
		Vector4<float> var1((unsigned char)(m_FogColor >> 16) / 255.0, (unsigned char)(m_FogColor >> 8) / 255.0, (unsigned char)m_FogColor / 255.0, (unsigned char)((m_FogColor & 0xff000000) >> 24) / 255.0);
		g_pRenderDevice->ShaderSetConstant(1, 27, &var1);
		g_pRenderDevice->ShaderSetConstant(1, 28, &m_FogStart, 1);
		g_pRenderDevice->ShaderSetConstant(1, 29, &m_FogEnd, 1);
		g_pRenderDevice->ShaderSetConstant(1, 30, &m_FogDensity, 1);
		float var2 = (float)m_FogType;
		g_pRenderDevice->ShaderSetConstant(1, 31, &var2, 1);
	}
	else
	{
		float var3 = 0.0f;
		g_pRenderDevice->ShaderSetConstant(1, 31, &var3, 1);
	}
}

// FUNCTION: SADX 0x0041ad10
void SOCRender::SetAmbientLight(int param_1)
{
	DAT_05ab4244 = param_1;
	Vector4<float> var1((unsigned char)((param_1 & 0xff000000) >> 24) / 255.0, (unsigned char)(param_1 >> 16) / 255.0, (unsigned char)(param_1 >> 8) / 255.0, (unsigned char)param_1 / 255.0);
	g_pRenderDevice->ShaderSetConstant(1, 9, &var1);
}

// FUNCTION: SADX 0x0041ad90
void SOCRender::FUN_0041ad90(NJS_COLOR param_1)
{
	field_0x80 = param_1;
	m_Material.Diffuse.a = field_0x80.argb.a / 255.0;
	m_Material.Diffuse.r = field_0x80.argb.r / 255.0;
	m_Material.Diffuse.g = field_0x80.argb.g / 255.0;
	m_Material.Diffuse.b = field_0x80.argb.b / 255.0;
	Vector4<float> var1(m_Material.Diffuse.r, m_Material.Diffuse.g, m_Material.Diffuse.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 20, &var1);
}

// FUNCTION: SADX 0x0041ae30
void SOCRender::FUN_0041ae30(NJS_COLOR param_1)
{
	field_0x84 = param_1;
	m_Material.Ambient.a = field_0x84.argb.a / 255.0;
	m_Material.Ambient.r = field_0x84.argb.r / 255.0;
	m_Material.Ambient.g = field_0x84.argb.g / 255.0;
	m_Material.Ambient.b = field_0x84.argb.b / 255.0;
	Vector4<float> var1(m_Material.Ambient.r, m_Material.Ambient.g, m_Material.Ambient.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 21, &var1);
}

// FUNCTION: SADX 0x0041aed0
void SOCRender::FUN_0041aed0(NJS_COLOR param_1)
{
	field_0x88 = param_1;
	m_Material.Specular.a = field_0x88.argb.a / 255.0;
	m_Material.Specular.r = field_0x88.argb.r / 255.0;
	m_Material.Specular.g = field_0x88.argb.g / 255.0;
	m_Material.Specular.b = field_0x88.argb.b / 255.0;
	Vector4<float> var1(m_Material.Specular.r, m_Material.Specular.g, m_Material.Specular.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 22, &var1);
}

// FUNCTION: SADX 0x0041af70
void SOCRender::SetMaterial(struct _D3DMATERIAL9 *param_1)
{
	m_Material = *param_1;
	g_bSetShaderMaterial = false;
	Vector4<float> var1(m_Material.Diffuse.r, m_Material.Diffuse.g, m_Material.Diffuse.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 20, &var1);
	Vector4<float> var2(m_Material.Ambient.r, m_Material.Ambient.g, m_Material.Ambient.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 21, &var2);
	Vector4<float> var3(m_Material.Specular.r, m_Material.Specular.g, m_Material.Specular.b, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 22, &var3);
	g_pRenderDevice->ShaderSetConstant(1, 24, &m_Material.Power, 1);
	Vector4<float> var4(m_bMaterialEnable[0], m_bMaterialEnable[1], m_bMaterialEnable[2], m_bMaterialEnable[3]);
	g_pRenderDevice->ShaderSetConstant(1, 25, &var4);
}

// FUNCTION: SADX 0x0041b090
void SOCRender::SetViewMatrix(Matrix4<float>& param_1)
{
	g_bSetShaderMatrix = false;
	m_matView = param_1;
	Vector4<float> var1(View.px, View.py, View.pz, 1.0f);
	g_pRenderDevice->ShaderSetConstant(1, 8, &var1);
	g_pRenderDevice->ShaderSetConstant(0, 55, &var1);
	g_pRenderDevice->ShaderSetConstant(0, 64, &m_matView);
}

// FUNCTION: SADX 0x0041b120
void SOCRender::SetMaterialSourceEnable(int param_1, bool param_2)
{
	m_bMaterialEnable[param_1] = param_2;
	Vector4<float> var1(m_bMaterialEnable[0], m_bMaterialEnable[1], m_bMaterialEnable[2], m_bMaterialEnable[3]);
	g_pRenderDevice->ShaderSetConstant(1, 25, &var1);
}

// FUNCTION: SADX 0x0041b190
void SOCRender::SetViewport(const struct _SOCViewport *param_1)
{
	Vector4<float> var1(param_1->X, param_1->Y, param_1->Width, param_1->Height);
	g_pRenderDevice->SetViewport(var1);
}

// FUNCTION: SADX 0x0041b200
void SOCRender::SetBaseColor(int param_1)
{
	Vector4<float> var1((unsigned char)(param_1 >> 16) / 255.0, (unsigned char)(param_1 >> 8) / 255.0, (unsigned char)param_1 / 255.0, (unsigned char)((param_1 & 0xff000000) >> 24) / 255.0);
	g_pRenderDevice->ShaderSetConstant(1, 37, &var1);
}

// FUNCTION: SADX 0x0041b280
void SOCRender::SetViewPortWH(int param_1, int param_2)
{
	m_ViewPortW = param_1;
	m_ViewPortH = param_2;
	m_ViewPort.X = 0;
	m_ViewPort.Y = 0;
	m_ViewPort.Width = param_1;
	m_ViewPort.Height = param_2;
	SetViewport(&m_ViewPort);
}

// FUNCTION: SADX 0x0041b2d0
void SOCRender::UIShaderSet()
{
	g_bNeedPresent = true;
	g_pRenderDevice->ShaderSetConstant(1, 0, (Magic::RenderCore::Texture *)m_pTex, m_SamplerState);
	if (m_bUseSamplerFilterEnable && m_pTex != 0)
	{
		float var1 = (float)((Magic::RenderCore::Texture *)m_pTex)->GetWidth();
		float var2 = (float)((Magic::RenderCore::Texture *)m_pTex)->GetHeight();
		g_pRenderDevice->ShaderSetConstant(1, 105, &var1, 1);
		g_pRenderDevice->ShaderSetConstant(1, 106, &var2, 1);
	}
	Matrix4<float> var3(2.0 / m_ViewPortW, 0.0f, 0.0f, 0.0f, 0.0f, -2.0 / m_ViewPortH, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f);
	g_pRenderDevice->ShaderSetConstant(0, 100, &var3);
	float var4 = m_pTex != 0 ? 1.0f : 0.0f;
	if ((float)DAT_05ab4242 != var4)
	{
		DAT_05ab4242 = var4 != 0.0f;
		g_pRenderDevice->ShaderSetConstant(1, 101, &var4, 1);
	}
}

// FUNCTION: SADX 0x0041b4e0
void FUN_0041b4e0(int param_1, int param_2, int param_3, int param_4, float param_5, Magic::RenderCore::Texture *param_6, float param_7, float param_8, float param_9, float param_10, int param_11)
{
	g_bNeedPresent = true;
	float var1 = (float)param_1;
	float var2 = (float)param_2;
	float var3 = (float)param_3;
	float var4 = (float)param_4;
	g_pSOCRender->SetTexture(0, param_6);
	g_pSOCRender->SetSamplerState(5, 2);
	g_pSOCRender->SetSamplerState(6, 2);
	g_pSOCRender->SetSamplerState(7, 2);
	FUN_0041b7e0_0 local_78[4] = {
		{var1, var2 + var4, param_5, 1.0f, (unsigned long)param_11, param_7, param_10},
		{var1, var2, param_5, 1.0f, (unsigned long)param_11, param_7, param_8},
		{var1 + var3, var2 + var4, param_5, 1.0f, (unsigned long)param_11, param_9, param_10},
		{var1 + var3, var2, param_5, 1.0f, (unsigned long)param_11, param_9, param_8}
	};
	for (int var9 = 0; var9 < 4; var9++)
	{
		local_78[var9].field_0x0 -= 0.5;
		local_78[var9].field_0x4 -= 0.5;
	}
	void *var5 = 0;
	if (g_pUIVertexBuffer->Lock(&var5, DAT_05ab4288, 112, 0))
	{
		memcpy(var5, local_78, sizeof(local_78));
		g_pUIVertexBuffer->Unlock();
	}
	g_pSOCRender->UIShaderSet();
	Vector4<float> var6(1.0f / param_3, 1.0f / param_4, 0.0f, 0.0f);
	Vector4<float> var7(1.0f, 0.063f, 0.0312f, 0.0f);
	Vector4<float> var8(0.0f, 0.0f, 0.0f, 0.0f);
	g_pRenderDevice->ShaderSetConstant(1, 149, &var7);
	g_pRenderDevice->ShaderSetConstant(1, 150, &var6);
	g_pRenderDevice->ShaderSetConstant(0, 151, &var8);
	g_pSOCRender->SetDeviceShader(false);
	g_pRenderDevice->DrawPrimitive(g_InputLayout_VERTEXTEXTURE, g_pUIVertexBuffer, DAT_05ab4288 / 28, 4, 0, 0, 0);
	DAT_05ab4288 += 112;
	if (DAT_05ab4288 >= 112000)
		DAT_05ab4288 = 0;
}

// FUNCTION: SADX 0x0041b7e0
void RenderTexture(int param_1, int param_2, int param_3, int param_4, float param_5, Magic::RenderCore::Texture *param_6, float param_7, float param_8, float param_9, float param_10, int param_11)
{
	g_bNeedPresent = true;
	float local_8 = (float)param_1;
	float local_c = (float)param_2;
	float var1 = (float)param_3;
	float var2 = (float)param_4;
	if (*(Magic::RenderCore::Texture **)((char *)g_pSOCRender + 0x168) != param_6)
	{
		*(Magic::RenderCore::Texture **)((char *)g_pSOCRender + 0x168) = param_6;
	}
	*(int *)((char *)g_pSOCRender + 0x150) = 2;
	*(int *)((char *)g_pSOCRender + 0x14c) = 2;
	g_bSetShaderTex = false;
	*(int *)((char *)g_pSOCRender + 0x154) = 2;
	FUN_0041b7e0_0 local_7c[4] = {
		{local_8, local_c + var2, param_5, 1.0f, (unsigned long)param_11, param_7, param_10},
		{local_8, local_c, param_5, 1.0f, (unsigned long)param_11, param_7, param_8},
		{local_8 + var1, local_c + var2, param_5, 1.0f, (unsigned long)param_11, param_9, param_10},
		{local_8 + var1, local_c, param_5, 1.0f, (unsigned long)param_11, param_9, param_8}
	};
	void *var3 = 0;
	if (g_pUIVertexBuffer->Lock(&var3, DAT_05ab4288, 112, 0))
	{
		memcpy(var3, local_7c, sizeof(local_7c));
		g_pUIVertexBuffer->Unlock();
	}
	g_pSOCRender->UIShaderSet();
	DAT_05ab426c[3]->SetDeviceShader();
	g_pRenderDevice->DrawPrimitive(g_InputLayout_VERTEXTEXTURE, g_pUIVertexBuffer, DAT_05ab4288 / 28, 4, 0, 0, 0);
	DAT_05ab4288 += 112;
	if (DAT_05ab4288 >= 112000)
		DAT_05ab4288 = 0;
}

// FUNCTION: SADX 0x0041b9a0
void RenderLogoTex(Magic::RenderCore::Texture *param_1, int param_2, int param_3, int param_4)
{
	float var1;
	float var2;

	if (g_bIsWideScreen)
	{
		var1 = g_pRenderDeviceInfo.m_BackBufferWidth / 1280.0;
		var2 = g_pRenderDeviceInfo.m_BackBufferHeight / 720.0;
	}
	else
	{
		var1 = g_pRenderDeviceInfo.m_BackBufferWidth / 640.0;
		var2 = g_pRenderDeviceInfo.m_BackBufferHeight / 480.0;
	}
	int var3 = (int)(param_1->GetWidth() * var1);
	int var4 = (int)(param_1->GetHeight() * var2);
	int var5 = (g_pRenderDeviceInfo.m_BackBufferWidth - (int)(param_2 * var1)) / 2;
	int var6 = (g_pRenderDeviceInfo.m_BackBufferHeight - (int)(param_3 * var2)) / 2;
	int var7 = g_pRenderDeviceInfo.m_BackBufferHeight - var6 - var4;
	int var8 = g_pRenderDeviceInfo.m_BackBufferWidth - var5 - var3;
	RenderTexture(0, 0, g_pRenderDeviceInfo.m_BackBufferWidth, var6, 0.0f, NULL, 0.0f, 0.0f, 1.0f, 1.0f, param_4);
	RenderTexture(0, var6 + var4, g_pRenderDeviceInfo.m_BackBufferWidth, var7, 0.0f, NULL, 0.0f, 0.0f, 1.0f, 1.0f, param_4);
	RenderTexture(0, var6, var5, var4, 0.0f, NULL, 0.0f, 0.0f, 1.0f, 1.0f, param_4);
	RenderTexture(var5 + var3, var6, var8, var4, 0.0f, NULL, 0.0f, 0.0f, 1.0f, 1.0f, param_4);
	RenderTexture(var5, var6, var3, var4, 0.0f, param_1, 0.0f, 0.0f, 1.0f, 1.0f, param_4);
}

// FUNCTION: SADX 0x0041bb70
bool FUN_0041bb70(void)
{
	FUN_00405f00()->Update();
	return FUN_00405f00()->WhoPress(SOCController::BTN_START) != -1 || FUN_00405f00()->WhoPress(FUN_00405f00()->GetEnterButtonAssign()) != -1;
}

// FUNCTION: SADX 0x0041c1a0
void SOCRender::BeginScene()
{
	if (DAT_05ab834c == 0)
	{
		FUN_0042aa50();
		g_bNeedPresent = false;
		g_bEndScene = false;
		DAT_05ab4288 = 0;
		g_pRenderDevice->BeginFrame();
		if (g_bIsUseRenderTarget)
		{
			g_pRenderDevice->BeginRenderToTargets(Magic::RenderCore::MultiRenderTargets_t(g_pBackRenderTarget));
			SetViewPortWH(g_pBackRenderTarget->GetWidth(), g_pBackRenderTarget->GetHeight());
			m_ViewPortW = _st_d3d_width_;
			m_ViewPortH = _st_d3d_height_;
		}
		else
		{
			SetViewPortWH(g_pRenderDeviceInfo.m_BackBufferWidth, g_pRenderDeviceInfo.m_BackBufferHeight);
		}
		g_pRenderDevice->ClearFrameBuffer(3, 0xff000000, 1.0f, 0);
	}
}

// FUNCTION: SADX 0x0041d4d0
void SOCCreateInputLayout(void)
{
	{
		Magic::RenderCore::InputElementDesc_t var1[] = {
			{0, 0, 2, 0, 0, 0},
			{0, 12, 2, 0, 3, 0},
			{0, 24, 4, 0, 9, 0},
			{0, 28, 1, 0, 5, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEX != NULL)
		{
			delete g_InputLayout_VERTEX;
			g_InputLayout_VERTEX = NULL;
		}
		g_InputLayout_VERTEX = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEX->Load(var1);
	}
	{
		Magic::RenderCore::InputElementDesc_t var2[] = {
			{0, 0, 2, 0, 0, 0},
			{0, 12, 2, 0, 3, 0},
			{0, 24, 4, 0, 9, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEX_CS_N_D8 != NULL)
		{
			delete g_InputLayout_VERTEX_CS_N_D8;
			g_InputLayout_VERTEX_CS_N_D8 = NULL;
		}
		g_InputLayout_VERTEX_CS_N_D8 = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEX_CS_N_D8->Load(var2);
	}
	{
		Magic::RenderCore::InputElementDesc_t var3[] = {
			{0, 0, 3, 0, 0, 0},
			{0, 16, 4, 0, 9, 0},
			{0, 20, 1, 0, 5, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEXTEXTURE != NULL)
		{
			delete g_InputLayout_VERTEXTEXTURE;
			g_InputLayout_VERTEXTEXTURE = NULL;
		}
		g_InputLayout_VERTEXTEXTURE = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEXTEXTURE->Load(var3);
	}
	{
		Magic::RenderCore::InputElementDesc_t var4[] = {
			{0, 0, 3, 0, 0, 0},
			{0, 16, 4, 0, 9, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEXPOLYGON != NULL)
		{
			delete g_InputLayout_VERTEXPOLYGON;
			g_InputLayout_VERTEXPOLYGON = NULL;
		}
		g_InputLayout_VERTEXPOLYGON = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEXPOLYGON->Load(var4);
	}
	{
		Magic::RenderCore::InputElementDesc_t var5[] = {
			{0, 0, 2, 0, 0, 0},
			{0, 12, 4, 0, 9, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEXPOLYGON_NT != NULL)
		{
			delete g_InputLayout_VERTEXPOLYGON_NT;
			g_InputLayout_VERTEXPOLYGON_NT = NULL;
		}
		g_InputLayout_VERTEXPOLYGON_NT = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEXPOLYGON_NT->Load(var5);
	}
	{
		Magic::RenderCore::InputElementDesc_t var6[] = {
			{0, 0, 2, 0, 0, 0},
			{0, 12, 4, 0, 9, 0},
			{0, 16, 1, 0, 5, 0},
			{255, 0, 17, 0, 0, 0}
		};
		if (g_InputLayout_VERTEXTEXTURE_NT != NULL)
		{
			delete g_InputLayout_VERTEXTEXTURE_NT;
			g_InputLayout_VERTEXTEXTURE_NT = NULL;
		}
		g_InputLayout_VERTEXTEXTURE_NT = new Magic::RenderCore::InputLayout();
		g_InputLayout_VERTEXTEXTURE_NT->Load(var6);
	}
	g_SOCInputLayoutMap[338] = g_InputLayout_VERTEX;
	g_SOCInputLayoutMap[82] = g_InputLayout_VERTEX_CS_N_D8;
	g_SOCInputLayoutMap[324] = g_InputLayout_VERTEXTEXTURE;
	g_SOCInputLayoutMap[68] = g_InputLayout_VERTEXPOLYGON;
	g_SOCInputLayoutMap[66] = g_InputLayout_VERTEXPOLYGON_NT;
	g_SOCInputLayoutMap[322] = g_InputLayout_VERTEXTEXTURE_NT;
}

// FUNCTION: SADX 0x0041da30
void RenderFont(int param_1, int param_2, wchar_t *param_3, int param_4, int param_5, int param_6, float param_7, float param_8)
{
	float var1 = (float)param_1;
	float var2 = (float)param_2;
	Magic::Font::_FTFontInfo var3("ASCII");
	int var4 = 10;
	int var5 = 10;
	// STRING: SADX 0x009565e8
	g_pFontManager->GetTextSize(L" ", var3, var4, var5);
	var4 = (int)(var4 * ScreenRaitoX);
	var5 = (int)(var5 * ScreenRaitoY);
	for (int i = param_4; i < param_5; i++)
	{
		if (param_3[i] == L' ')
		{
			var1 += var4 * param_7;
		}
		else
		{
			Magic::Font::_FTFontTexUVInfo *var6 = g_pFontManager->GetFontTexInfo(param_3[i], var3);
			if (var6 != NULL)
			{
				Magic::RenderCore::Texture *var7 = var6->field_0x4;
				g_pSOCRender->SetSamplerState(5, 2);
				g_pSOCRender->SetSamplerState(6, 2);
				g_pSOCRender->SetSamplerState(7, 2);
				float var8 = var6->field_0x8;
				var8 = var8 - 1.0 / var7->GetWidth();
				float var9 = var6->field_0xc;
				var9 = var9 + 1.0 / var7->GetWidth();
				float var10 = var6->field_0x18 * ScreenRaitoX;
				var10 *= param_7;
				float var11 = var6->field_0x1c * ScreenRaitoY;
				var11 *= param_7;
				RenderTexture((int)var1, (int)var2, (int)var10, (int)var11, param_8, var7, var8, var6->field_0x10, var9, var6->field_0x14, param_6);
				var1 += var10;
			}
		}
	}
}

// FUNCTION: SADX 0x0041dc60
void GetTextSize(const wchar_t *param_1, int& param_2, int& param_3)
{
	g_pFontManager->GetTextSize(param_1, Magic::Font::_FTFontInfo("ASCII"), param_2, param_3);
	param_2 = (int)(param_2 * ScreenRaitoX);
	param_3 = (int)(param_3 * ScreenRaitoY);
}

// FUNCTION: SADX 0x0041df70
SOCRender::~SOCRender()
{
	std::map<int, class Magic::RenderCore::InputLayout *>::iterator var1 = g_SOCInputLayoutMap.begin();
	while (var1 != g_SOCInputLayoutMap.end())
	{
		if (var1->second != NULL)
		{
			delete var1->second;
		}
		++var1;
	}
	g_SOCInputLayoutMap.clear();
	if (DAT_05ab424c != NULL)
	{
		delete DAT_05ab424c;
		DAT_05ab424c = NULL;
	}
	if (DAT_05ab4250 != NULL)
	{
		delete DAT_05ab4250;
		DAT_05ab4250 = NULL;
	}
	if (DAT_05ab4254 != NULL)
	{
		delete DAT_05ab4254;
		DAT_05ab4254 = NULL;
	}
	if (DAT_05ab4258 != NULL)
	{
		delete DAT_05ab4258;
		DAT_05ab4258 = NULL;
	}
	if (DAT_05ab425c != NULL)
	{
		delete DAT_05ab425c;
		DAT_05ab425c = NULL;
	}
	if (DAT_05ab4260 != NULL)
	{
		delete DAT_05ab4260;
		DAT_05ab4260 = NULL;
	}
	if (DAT_05ab4264 != NULL)
	{
		delete DAT_05ab4264;
		DAT_05ab4264 = NULL;
	}
	if (DAT_05ab4268 != NULL)
	{
		delete DAT_05ab4268;
		DAT_05ab4268 = NULL;
	}
	for (int i = 0; i < 5; i++)
	{
		if (DAT_05ab426c[i] != NULL)
		{
			delete DAT_05ab426c[i];
			DAT_05ab426c[i] = NULL;
		}
	}
	delete g_pFontManager;
	if (g_pUIVertexBuffer != NULL)
	{
		delete g_pUIVertexBuffer;
	}
	if (g_pBackRenderTarget != NULL)
	{
		delete g_pBackRenderTarget;
		g_pBackRenderTarget = NULL;
	}
	if (DAT_05ab39a8 != NULL)
	{
		delete DAT_05ab39a8;
		DAT_05ab39a8 = NULL;
	}
	if (g_pBackBuf != NULL)
	{
		delete g_pBackBuf;
		g_pBackBuf = NULL;
	}
	if (g_pBorderTex != NULL)
	{
		delete g_pBorderTex;
		g_pBorderTex = NULL;
	}
	for (int i = 0; i < 15; i++)
	{
		if (g_ppNowLoadingTex[i] != NULL)
		{
			delete g_ppNowLoadingTex[i];
			g_ppNowLoadingTex[i] = NULL;
		}
	}
	if (g_pNowSavingTex != NULL)
	{
		delete g_pNowSavingTex;
	}
	for (int i = 0; i < 128; i++)
	{
		if (m_pPaletteTexs[i] != NULL)
		{
			delete m_pPaletteTexs[i];
			m_pPaletteTexs[i] = NULL;
		}
	}
	if (g_pLoadingBackTex != NULL)
	{
		delete g_pLoadingBackTex;
		g_pLoadingBackTex = NULL;
	}
	FUN_00922530();
	DeleteRenderDevice(g_pRenderDevice);
}

// FUNCTION: SADX 0x0041e270
void SOCRender::SetLight(int param_1, struct _D3DLIGHT9 *param_2)
{
	g_bSetShaderLight = false;
	m_Lights[param_1] = *param_2;
}

// FUNCTION: SADX 0x0041e2b0
void SOCRender::LightEnable(int param_1, bool param_2)
{
	m_LightsEnable[param_1] = param_2;
}

// FUNCTION: SADX 0x0041e2d0
void SOCRender::EndScene()
{
	if (DAT_05ab834c == 0)
	{
		bool var1 = g_bNeedPresent;
		std::vector<FUN_00420960_0>::iterator var2 = g_UITextureDrawInfos.begin();
		while (var2 != g_UITextureDrawInfos.end())
		{
			RenderTexture(var2->field_0x0, var2->field_0x4, var2->field_0x8, var2->field_0xc, var2->field_0x10, var2->field_0x14, var2->field_0x18, var2->field_0x1c, var2->field_0x20, var2->field_0x24, var2->field_0x28);
			++var2;
		}
		g_UITextureDrawInfos.clear();
		std::vector<FUN_004208c0_0>::iterator var3 = g_UIFontDrawInfos.begin();
		while (var3 != g_UIFontDrawInfos.end())
		{
			RenderFont(var3->field_0x0, var3->field_0x4, g_UIwstrBuf, var3->field_0x8, var3->field_0xc, var3->field_0x10, var3->field_0x14, var3->field_0x18);
			++var3;
		}
		g_UIFontDrawInfos.clear();
		g_UIFontCurrentIndex = 0;
		if (g_IsDrawLoading || m_LoadingCount > 0)
		{
			unsigned int var4 = 1;
			unsigned int var5;
			g_pRenderDevice->GetRenderState(3, &var4);
			g_pRenderDevice->GetRenderState(7, &var5);
			g_pRenderDevice->SetRenderState(3, 0);
			g_pRenderDevice->SetRenderState(7, 1);
			RenderTexture(0, 0, _st_d3d_width_, _st_d3d_height_, 0.1f, NULL, 0.0f, 0.0f, 1.0f, 1.0f, 0xff000000);
			if (g_bDrawLoadingBack && g_pLoadingBackTex != NULL && g_SavDisTime == 0)
			{
				RenderTexture(0, 0, _st_d3d_width_, _st_d3d_height_, 0.1f, g_pLoadingBackTex, 0.0f, 0.0f, 1.0f, 1.0f, -1);
			}
			if (g_SavDisTime == 0)
			{
				if (g_NowLoadingFrame >= 0 && g_NowLoadingFrame <= 26)
				{
					RenderTexture((int)(505.0 * ScreenRaitoX), (int)(570.0 * ScreenRaitoY), (int)(64.0 * ScreenRaitoX), (int)(64.0 * ScreenRaitoY), 0.0f, g_ppNowLoadingTex[g_NowLoadingFrame / 2], 0.0f, 0.0f, 1.0f, 1.0f, -1);
				}
				RenderTexture((int)(570.0 * ScreenRaitoX), (int)(585.0 * ScreenRaitoY), (int)(256.0 * ScreenRaitoX), (int)(64.0 * ScreenRaitoY), 0.0f, g_ppNowLoadingTex[14], 0.0f, 0.0f, 1.0f, 1.0f, -1);
				g_IsDrawLoading = false;
				g_NowLoadingFrame++;
				if (g_NowLoadingFrame > 26)
				{
					g_NowLoadingFrame = 0;
				}
				m_LoadingCount--;
				if (m_LoadingCount < 0)
				{
					m_LoadingCount = 0;
				}
			}
			g_pRenderDevice->SetRenderState(3, var4);
			g_pRenderDevice->SetRenderState(7, var5);
		}
		if (g_SavDisTime > 0)
		{
			unsigned int var6;
			unsigned int var7;
			g_pRenderDevice->GetRenderState(6, &var6);
			g_pRenderDevice->GetRenderState(7, &var7);
			g_pRenderDevice->SetRenderState(6, 1);
			g_pRenderDevice->SetRenderState(7, 1);
			if (g_SavDisTime > 0)
			{
				g_SavingScale = (float)(FUN_0041a800()->TimeGetTime() - g_SavintStartTime) / g_SavDisTime;
			}
			if (g_SavingScale > 1.0f)
			{
				g_SavDisTime = 0;
			}
			float var8 = 1.0f;
			g_pRenderDevice->ShaderSetConstant(1, 103, &var8, 1);
			g_pRenderDevice->ShaderSetConstant(1, 102, &g_SavingScale, 1);
			RenderTexture(g_SavingX, g_SavingY, (int)(g_pNowSavingTex->GetWidth() * ScreenRaitoX), (int)(g_pNowSavingTex->GetHeight() * ScreenRaitoY), 0.0f, g_pNowSavingTex, 0.0f, 0.0f, 1.0f, 1.0f, 0xff0000ff);
			var8 = 0.0f;
			g_pRenderDevice->ShaderSetConstant(1, 103, &var8, 1);
			g_pRenderDevice->SetRenderState(6, var6);
			g_pRenderDevice->SetRenderState(7, var7);
		}
		if (g_bIsUseRenderTarget)
		{
			g_pRenderDevice->EndRenderToTargets(true);
		}
		else
		{
			g_pRenderDevice->EndRenderToTargets(false);
		}
		DrawLine(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		ConfigManager::FUN_0040efd0();
		bool var9 = DAT_05ab15b0.field_0x104.field_0x8 != 0;
		if (g_bIsUseRenderTarget && DAT_05ab39a8 != NULL && var9)
		{
			unsigned int var10;
			unsigned int var11;
			unsigned int var12;
			int var13 = field_0x27a4;
			g_pRenderDevice->BeginRenderToTargets(Magic::RenderCore::MultiRenderTargets_t(DAT_05ab39a8));
			SetViewPortWH(DAT_05ab39a8->GetWidth(), DAT_05ab39a8->GetHeight());
			m_ViewPortW = _st_d3d_width_;
			m_ViewPortH = _st_d3d_height_;
			g_pRenderDevice->ClearFrameBuffer(3, 0xff000000, 1.0f, 0);
			g_pRenderDevice->GetRenderState(6, &var10);
			g_pRenderDevice->GetRenderState(7, &var11);
			g_pRenderDevice->GetRenderState(3, &var12);
			g_pRenderDevice->SetRenderState(6, 0);
			g_pRenderDevice->SetRenderState(7, 0);
			g_pRenderDevice->SetRenderState(3, 0);
			int var14 = DAT_05ab39a8->GetWidth();
			int var15 = DAT_05ab39a8->GetHeight();
			field_0x27a4 = 4;
			FUN_0041b4e0(0, 0, var14, var15, 0.02f, g_pBackRenderTarget, 0.0f, 0.0f, 1.0f, 1.0f, -1);
			g_pRenderDevice->EndRenderToTargets(true);
			g_pRenderDevice->SetRenderState(6, var10);
			g_pRenderDevice->SetRenderState(7, var11);
			g_pRenderDevice->SetRenderState(3, var12);
			field_0x27a4 = var13;
		}
		if (g_bIsUseRenderTarget)
		{
			g_pRenderDevice->ClearFrameBuffer(3, 0xff000000, 1.0f, 0);
			SetViewPortWH(g_pRenderDeviceInfo.m_BackBufferWidth, g_pRenderDeviceInfo.m_BackBufferHeight);
		}
		unsigned int var16;
		unsigned int var17;
		unsigned int var18;
		g_pRenderDevice->GetRenderState(6, &var16);
		g_pRenderDevice->GetRenderState(7, &var17);
		g_pRenderDevice->GetRenderState(3, &var18);
		g_pRenderDevice->SetRenderState(6, 0);
		g_pRenderDevice->SetRenderState(7, 0);
		g_pRenderDevice->SetRenderState(3, 0);
		if (g_bIsUseRenderTarget && g_pBorderTex != NULL)
		{
			RenderTexture(0, 0, g_pRenderDeviceInfo.m_BackBufferWidth, g_pRenderDeviceInfo.m_BackBufferHeight, 0.9f, g_pBorderTex, 0.0f, 0.0f, 640.0 / g_pBorderTex->GetWidth(), 360.0 / g_pBorderTex->GetHeight(), -1);
		}
		if (g_bIsUseRenderTarget)
		{
			int var19 = g_pBackRenderTarget->GetWidth();
			int var20 = g_pBackRenderTarget->GetHeight();
			Magic::RenderCore::Texture *var21 = (DAT_05ab39a8 != NULL && var9) ? DAT_05ab39a8 : g_pBackRenderTarget;
			RenderTexture((g_pRenderDeviceInfo.m_BackBufferWidth - var19) / 2, (g_pRenderDeviceInfo.m_BackBufferHeight - var20) / 2, var19, var20, 0.02f, var21, 2.0 / g_pBackRenderTarget->GetWidth(), 2.0 / g_pBackRenderTarget->GetHeight(), 1.0f, 1.0f, -1);
		}
		g_pRenderDevice->SetRenderState(6, var16);
		g_pRenderDevice->SetRenderState(7, var17);
		g_pRenderDevice->SetRenderState(3, var18);
		g_pRenderDevice->EndFrame();
		g_bNeedPresent = var1;
		g_bEndScene = true;
		DAT_05ab4224 = true;
		ShowCursor(_st_d3d_windowed_);
	}
}

// FUNCTION: SADX 0x0041ec00
void SOCRender::ShaderSet()
{
	g_bNeedPresent = true;
	if (!g_bSetShaderMatrix)
	{
		g_bSetShaderMatrix = true;
	}
	if (!g_bSetShaderTex)
	{
		g_bSetShaderTex = true;
		g_pRenderDevice->ShaderSetConstant(1, 0, (Magic::RenderCore::Texture *)m_pTex, m_SamplerState);
		float var1 = m_pTex != 0 ? 1.0f : 0.0f;
		if ((float)DAT_05ab4241 != var1)
		{
			DAT_05ab4241 = var1 != 0.0f;
			g_pRenderDevice->ShaderSetConstant(1, 34, &var1, 1);
		}
	}
	if (DAT_05ab42b8)
	{
		g_pRenderDevice->ShaderSetConstant(1, 0, DAT_05ab42b4, m_SamplerState);
	}
	DAT_05ab423c = m_Material.Power;
	g_pRenderDevice->ShaderSetConstant(1, 24, &m_Material.Power, 1);
	if (!g_bSetShaderLight)
	{
		g_bSetShaderLight = true;
		int var2 = 0;
		Vector4<float> var3;
		if (m_LightsEnable[var2])
		{
			var3.Set(m_Lights[var2].Direction.x, m_Lights[var2].Direction.y, m_Lights[var2].Direction.z, 0.0f);
			var3.Normalize();
		}
		else
		{
			var3.x = var3.y = var3.z = var3.w = 0.0f;
		}
		g_pRenderDevice->ShaderSetConstant(0, 50, &var3);
		Vector4<float> var7;
		if (m_LightsEnable[var2])
		{
			if (m_LightsEnable[1])
			{
				var7.Set(m_Lights[1].Ambient.r + m_Lights[var2].Ambient.r, m_Lights[1].Ambient.g + m_Lights[var2].Ambient.g, m_Lights[1].Ambient.b + m_Lights[var2].Ambient.b, m_Lights[var2].Ambient.a);
			}
			else
			{
				var7.Set(m_Lights[var2].Ambient.r, m_Lights[var2].Ambient.g, m_Lights[var2].Ambient.b, m_Lights[var2].Ambient.a);
			}
		}
		else
		{
			var7.x = var7.y = var7.z = var7.w = 0.0f;
		}
		g_pRenderDevice->ShaderSetConstant(0, 51, &var7);
		Vector4<float> var12;
		if (m_LightsEnable[var2])
		{
			var12.Set(m_Lights[var2].Diffuse.r, m_Lights[var2].Diffuse.g, m_Lights[var2].Diffuse.b, m_Lights[var2].Diffuse.a);
		}
		else
		{
			var12.x = var12.y = var12.z = var12.w = 0.0f;
		}
		g_pRenderDevice->ShaderSetConstant(0, 52, &var12);
		Vector4<float> var13;
		if (m_LightsEnable[var2])
		{
			var13.Set(m_Lights[var2].Specular.r, m_Lights[var2].Specular.g, m_Lights[var2].Specular.b, m_Lights[var2].Specular.a);
		}
		else
		{
			var13.x = var13.y = var13.z = var13.w = 0.0f;
		}
		g_pRenderDevice->ShaderSetConstant(1, 53, &var13);
	}
}

// FUNCTION: SADX 0x0041f050
void SOCRender::LoadShader()
{
	{
		SOCFileStream var1;
		if (var1.ReadFile("Shader/SonicVS.wvu"))
		{
			if (DAT_05ab424c != 0)
			{
				delete DAT_05ab424c;
				DAT_05ab424c = 0;
			}
			DAT_05ab424c = new Magic::RenderCore::VertexShader();
			DAT_05ab424c->Load(var1.GetBuffer(), var1.GetSize(), 0);
		}
	}
	{
		SOCFileStream var2;
		if (var2.ReadFile("Shader/SonicPS.wpu"))
		{
			if (DAT_05ab4250 != 0)
			{
				delete DAT_05ab4250;
				DAT_05ab4250 = 0;
			}
			DAT_05ab4250 = new Magic::RenderCore::PixelShader();
			DAT_05ab4250->Load(var2.GetBuffer(), var2.GetSize(), 0);
		}
	}
	{
		SOCFileStream var3;
		if (var3.ReadFile("Shader/SonicPS_Simple.wpu"))
		{
			if (DAT_05ab4254 != 0)
			{
				delete DAT_05ab4254;
				DAT_05ab4254 = 0;
			}
			DAT_05ab4254 = new Magic::RenderCore::PixelShader();
			DAT_05ab4254->Load(var3.GetBuffer(), var3.GetSize(), 0);
		}
	}
	{
		SOCFileStream var4;
		if (var4.ReadFile("Shader/SonicPS_No_Lighting.wpu"))
		{
			if (DAT_05ab4258 != 0)
			{
				delete DAT_05ab4258;
				DAT_05ab4258 = 0;
			}
			DAT_05ab4258 = new Magic::RenderCore::PixelShader();
			DAT_05ab4258->Load(var4.GetBuffer(), var4.GetSize(), 0);
		}
	}
	{
		SOCFileStream var5;
		if (var5.ReadFile("Shader/SonicUIVS.wvu"))
		{
			if (DAT_05ab425c != 0)
			{
				delete DAT_05ab425c;
				DAT_05ab425c = 0;
			}
			DAT_05ab425c = new Magic::RenderCore::VertexShader();
			DAT_05ab425c->Load(var5.GetBuffer(), var5.GetSize(), 0);
		}
	}
	{
		SOCFileStream var6;
		if (var6.ReadFile("Shader/SonicUIPS.wpu"))
		{
			if (DAT_05ab4260 != 0)
			{
				delete DAT_05ab4260;
				DAT_05ab4260 = 0;
			}
			DAT_05ab4260 = new Magic::RenderCore::PixelShader();
			DAT_05ab4260->Load(var6.GetBuffer(), var6.GetSize(), 0);
		}
	}
	{
		SOCFileStream var7;
		if (var7.ReadFile("Shader/SonicFXAA.wpu"))
		{
			if (DAT_05ab4268 != 0)
			{
				delete DAT_05ab4268;
				DAT_05ab4268 = 0;
			}
			DAT_05ab4268 = new Magic::RenderCore::PixelShader();
			DAT_05ab4268->Load(var7.GetBuffer(), var7.GetSize(), 0);
		}
	}
	{
		SOCFileStream var8;
		if (var8.ReadFile("Shader/SonicFXAA.wvu"))
		{
			if (DAT_05ab4264 != 0)
			{
				delete DAT_05ab4264;
				DAT_05ab4264 = 0;
			}
			DAT_05ab4264 = new Magic::RenderCore::VertexShader();
			DAT_05ab4264->Load(var8.GetBuffer(), var8.GetSize(), 0);
		}
	}
	DAT_05ab426c[0]->UnsetDeviceShader();
	if (DAT_05ab426c[0] != 0)
	{
		delete DAT_05ab426c[0];
		DAT_05ab426c[0] = 0;
	}
	DAT_05ab426c[0] = new Magic::RenderCore::Material();
	DAT_05ab426c[0]->SetShader(DAT_05ab424c, DAT_05ab4250);
	DAT_05ab426c[1]->UnsetDeviceShader();
	if (DAT_05ab426c[1] != 0)
	{
		delete DAT_05ab426c[1];
		DAT_05ab426c[1] = 0;
	}
	DAT_05ab426c[1] = new Magic::RenderCore::Material();
	DAT_05ab426c[1]->SetShader(DAT_05ab424c, DAT_05ab4254);
	DAT_05ab426c[2]->UnsetDeviceShader();
	if (DAT_05ab426c[2] != 0)
	{
		delete DAT_05ab426c[2];
		DAT_05ab426c[2] = 0;
	}
	DAT_05ab426c[2] = new Magic::RenderCore::Material();
	DAT_05ab426c[2]->SetShader(DAT_05ab424c, DAT_05ab4258);
	DAT_05ab426c[3]->UnsetDeviceShader();
	if (DAT_05ab426c[3] != 0)
	{
		delete DAT_05ab426c[3];
		DAT_05ab426c[3] = 0;
	}
	DAT_05ab426c[3] = new Magic::RenderCore::Material();
	DAT_05ab426c[3]->SetShader(DAT_05ab425c, DAT_05ab4260);
	DAT_05ab426c[4]->UnsetDeviceShader();
	if (DAT_05ab426c[4] != 0)
	{
		delete DAT_05ab426c[4];
		DAT_05ab426c[4] = 0;
	}
	DAT_05ab426c[4] = new Magic::RenderCore::Material();
	DAT_05ab426c[4]->SetShader(DAT_05ab4264, DAT_05ab4268);
}

// FUNCTION: SADX 0x0041f8b0
void SOCRender::LoadFont()
{
	g_pFontManager = new Magic::Font::cFontManager();
	SOCFileStream var1;
	var1.ReadFile("Font/ASCII.bin");
	char *var2 = var1.GetBuffer();
	UnknowTochar(var2, var1.GetSize());
	g_pFontManager->LoadFontFromMem(var2, var1.GetSize(), "ASCII", Magic::Base::Path::Normalize("Font/ASCII.dds").c_str());
	var1.ReadFile("Font/EASCII.bin");
	var2 = var1.GetBuffer();
	UnknowTochar(var2, var1.GetSize());
	g_pFontManager->LoadFontFromMem(var2, var1.GetSize(), "ASCII", Magic::Base::Path::Normalize("Font/EASCII.dds").c_str());
}

// FUNCTION: SADX 0x0041fb20
void SOCRender::LoadCommonTexture()
{
	g_pBackBuf = new Magic::RenderCore::Texture();
	SOCFileStream var1;
	if (var1.ReadFile("system\\BackGround\\Border.dds"))
	{
		g_pBorderTex = new Magic::RenderCore::Texture();
		g_pBorderTex->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
	}
	for (int var3 = 0; var3 < 15; var3++)
	{
		char var2[128] = { 0 };
		sprintf(var2, "system\\NowLoading\\LOAD_%d.dds", var3 + 1);
		var1.ReadFile(var2);
		g_ppNowLoadingTex[var3] = new Magic::RenderCore::Texture();
		g_ppNowLoadingTex[var3]->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
	}
	g_SavingX = 490;
	if (var1.ReadFile("system\\NowLoading\\Saving.dds"))
	{
		g_pNowSavingTex = new Magic::RenderCore::Texture();
		g_pNowSavingTex->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
	}
}

// FUNCTION: SADX 0x0041fe60
void LoadSegaLogo(Magic::RenderCore::Texture *param_1)
{
	const char *var1 = DAT_01c6e4b8[g_bIsWideScreen ? 1 : 0];
	SOCFileStream var2;
	char var3[128];
	sprintf(var3, "system\\Logo\\%s.dds", var1);
	if (var2.ReadFile(var3))
	{
		char *var4 = var2.GetBuffer();
		unsigned long var5 = var2.GetSize();
		if (var4 != NULL)
		{
			param_1->Load(var4, 1, var5, 0, 1, 0);
		}
	}
}

// FUNCTION: SADX 0x0041ffb0
void LoadCRILogo(Magic::RenderCore::Texture *param_1)
{
	SOCFileStream var1;
	bool var2;
	if (g_bIsWideScreen)
	{
		var2 = var1.ReadFile("system\\Logo\\criware1280x720sw.dds");
	}
	else
	{
		var2 = var1.ReadFile("system\\Logo\\criware640x480sw.dds");
	}
	if (var2)
	{
		param_1->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
	}
}

// DIFF: code: the original loads the language separately in both branches, this source once before the test.
// FUNCTION: SADX 0x004200d0
void LoadLightWarn(Magic::RenderCore::Texture *param_1)
{
	SOCFileStream var1;
	if (g_bIsWideScreen)
	{
		bool var2;
		switch (DAT_05b42a90)
		{
		case 0:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_j.dds");
			break;
		case 2:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_f.dds");
			break;
		case 3:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_s.dds");
			break;
		case 4:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_g.dds");
			break;
		case 5:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_i.dds");
			break;
		default:
			var2 = var1.ReadFile("system\\Logo\\warn1280x720sw_e.dds");
			break;
		}
		if (var2)
		{
			param_1->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
		}
	}
	else
	{
		bool var2;
		switch (DAT_05b42a90)
		{
		case 0:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_j.dds");
			break;
		case 2:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_f.dds");
			break;
		case 3:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_s.dds");
			break;
		case 4:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_g.dds");
			break;
		case 5:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_i.dds");
			break;
		default:
			var2 = var1.ReadFile("system\\Logo\\warn640x480sw_e.dds");
			break;
		}
		if (var2)
		{
			param_1->Load(var1.GetBuffer(), 1, var1.GetSize(), 0, 1, 0);
		}
	}
}

// FUNCTION: SADX 0x00420420
void SOCRender::FUN_00420420()
{
	CreateRenderTarget();
	g_pUIVertexBuffer = new Magic::RenderCore::VertexBuffer();
	g_pUIVertexBuffer->Load(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP, 0, 4000, 28, 0);
	FUN_004269a0();
	LoadShader();
	if (g_pRenderDevice != NULL)
	{
		g_pRenderDevice->FUN_0091faa0();
	}
	OutputDebugStringA("Render::OnResetDevice\n");
}

// FUNCTION: SADX 0x00420550
SOCRender::SOCRender()
{
	m_UISamplerFilter = 2;
	m_SkipCount = 1;
	m_LoadingCount = 0;
	m_bUseSamplerFilterEnable = false;
	field_0x27a4 = -1;
	m_bLightEnable = false;
	m_bColorVertex = false;
	m_bFogEnable = false;
	m_pTex = 0;
	LoadShader();
	g_pRenderDevice->GetRenderDeviceInitInfo(&g_pRenderDeviceInfo);
	m_ViewPort.MinZ = 0.0f;
	m_ViewPort.MaxZ = 1.0f;
	m_ViewPort.X = 0;
	m_ViewPort.Y = 0;
	m_ViewPort.Width = _st_d3d_width_;
	m_ViewPort.Height = _st_d3d_height_;
	SetViewport(&m_ViewPort);
	g_pUIVertexBuffer = new Magic::RenderCore::VertexBuffer();
	g_pUIVertexBuffer->Load(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP, 0, 4000, 28, 0);
}

// FUNCTION: SADX 0x00420740
void SOCRender::DrawPrimitiveDirectly(int param_1, int param_2, int param_3, void* param_4, int param_5)
{
	g_bNeedPresent = true;
	if ((param_1 & 2) != 0)
	{
		g_pSOCRender->ShaderSet();
		g_pSOCRender->SetDeviceShader(false);
	}
	else
	{
		g_pSOCRender->UIShaderSet();
		DAT_05ab426c[3]->SetDeviceShader();
	}
	g_pRenderDevice->DrawPrimitiveDirectly(SOCGetInputLayout(param_1), param_2, param_3, param_4, param_5);
}

// FUNCTION: SADX 0x004207b0
void FUN_004207b0(void)
{
	g_pSOCRender->FUN_00420420();
}

// FUNCTION: SADX 0x004207c0
bool SOCRender::FUN_004207c0()
{
	if (g_pRenderDevice != NULL)
	{
		return g_pRenderDevice->CheckDeviceLost(FUN_0041a7c0, FUN_004207b0);
	}
	return false;
}

// FUNCTION: SADX 0x004207f0
bool SOCRender::FUN_004207f0()
{
	if (DAT_05ab4226)
	{
		DAT_05ab4226 = false;
		if (DAT_05ab4225)
		{
			DAT_05ab4225 = false;
			if (_st_d3d_windowed_ != 0)
			{
				SetWindowLongA(DAT_05ab8348, GWL_STYLE, WS_POPUP | WS_SYSMENU);
				SetThreadExecutionState(ES_CONTINUOUS);
				ShowCursor(FALSE);
			}
			else
			{
				SetWindowLongA(DAT_05ab8348, GWL_STYLE, WS_OVERLAPPEDWINDOW);
				SetWindowPos(DAT_05ab8348, HWND_NOTOPMOST, DAT_05ab8340, DAT_05ab8344, DAT_05ab8338, DAT_05ab833c, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
				SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED);
				ShowCursor(TRUE);
			}
			if (g_pRenderDevice != NULL)
			{
				g_pRenderDevice->FUN_00920a10(FUN_0041a7c0, FUN_004207b0);
			}
		}
	}
	return false;
}

// FUNCTION: SADX 0x004208c0
void DrawStringWZ(int param_1, int param_2, const wchar_t *param_3, int param_4, float param_5, float param_6)
{
	int var1 = wcslen(param_3);
	int var2 = g_UIFontCurrentIndex + var1;
	if (var2 <= 1024)
	{
		FUN_004208c0_0 local_24;
		local_24.field_0x0 = param_1;
		local_24.field_0x18 = param_6;
		local_24.field_0x4 = param_2;
		local_24.field_0x14 = param_5;
		local_24.field_0x8 = g_UIFontCurrentIndex;
		local_24.field_0xc = var2;
		local_24.field_0x10 = param_4;
		memcpy(&g_UIwstrBuf[g_UIFontCurrentIndex], param_3, var1 * 2);
		g_UIFontCurrentIndex = var2;
		g_UIFontDrawInfos.push_back(local_24);
	}
}

// FUNCTION: SADX 0x00420960
void DrawTexture(int param_1, int param_2, int param_3, int param_4, float param_5, Magic::RenderCore::Texture *param_6, float param_7, float param_8, float param_9, float param_10, int param_11)
{
	g_bNeedPresent = true;
	FUN_00420960_0 local_30;
	local_30.field_0x0 = param_1;
	local_30.field_0x4 = param_2;
	local_30.field_0x8 = param_3;
	local_30.field_0xc = param_4;
	local_30.field_0x10 = param_5;
	local_30.field_0x14 = param_6;
	local_30.field_0x18 = param_7;
	local_30.field_0x1c = param_8;
	local_30.field_0x20 = param_9;
	local_30.field_0x24 = param_10;
	local_30.field_0x28 = param_11;
	g_UITextureDrawInfos.push_back(local_30);
}

// FUNCTION: SADX 0x00420a50
void SocRenderLogo(void)
{
	if (!DAT_05ab4301)
	{
		DAT_05ab4301 = true;
		int var1 = -1;
		g_pRenderDevice->SetRenderState(7, 1);
		g_pRenderDevice->SetRenderState(8, 4);
		g_pRenderDevice->SetRenderState(9, 5);
		g_pRenderDevice->SetRenderState(3, 0);
		g_pRenderDevice->SetRenderState(2, 0);
		g_pSOCRender->SetViewPortWH(g_pRenderDeviceInfo.m_BackBufferWidth, g_pRenderDeviceInfo.m_BackBufferHeight);
		FUN_00420a50_0 var2[8] = {
			{LoadSegaLogo, 304, 160, 500, 240, 2000, 0},
			{LoadCRILogo, 190, 160, 330, 290, 2000, 1},
			{LoadLightWarn, 484, 272, 860, 500, 5000, 1},
			{LoadLightWarn, 540, 340, 820, 540, 5000, 1},
			{LoadLightWarn, 530, 256, 850, 420, 5000, 1},
			{LoadLightWarn, 530, 256, 850, 420, 5000, 1},
			{LoadLightWarn, 530, 256, 850, 420, 5000, 1},
			{LoadLightWarn, 528, 220, 860, 500, 5000, 1}
		};
		std::vector<int> var3;
		var3.push_back(0);
		var3.push_back(1);
		var3.push_back(7);
		int var4 = 0;
		int var5 = FUN_0041a800()->TimeGetTime();
		int var6;
		int var7;
		Magic::RenderCore::Texture *var8 = NULL;
		int var9 = 0;
		int var10 = var3.size();
		while (var9 < var10)
		{
			if (giExit == 1)
			{
				break;
			}
			if (DAT_05a92378 != 0)
			{
				int var11 = FUN_0041a800()->TimeGetTime() - var5;
				g_pRenderDevice->ClearFrameBuffer(3, 0xff000000, 1.0f, 0);
				g_pRenderDevice->BeginFrame();
				int var12;
				switch (var4)
				{
				case 0:
					var5 = FUN_0041a800()->TimeGetTime();
					var11 = 0;
					var8 = new Magic::RenderCore::Texture();
					var2[var3[var9]].field_0x0(var8);
					if (!g_bIsWideScreen)
					{
						var6 = var2[var3[var9]].field_0x4;
						var7 = var2[var3[var9]].field_0x8;
					}
					else
					{
						var6 = var2[var3[var9]].field_0xc;
						var7 = var2[var3[var9]].field_0x10;
					}
					var4 = 1;
				case 1:
					var12 = var11 * 255 / 250;
					if (var12 < 0)
					{
						var12 = 0;
					}
					else if (var12 > 255)
					{
						var12 = 255;
					}
					var1 = (var12 << 24) | 0xffffff;
					RenderLogoTex(var8, var6, var7, var1);
					if (var11 >= 250)
					{
						var4 = 2;
					}
					break;
				case 2:
					var5 = FUN_0041a800()->TimeGetTime();
					var11 = 0;
					var4 = 3;
					var1 = -1;
				case 3:
					RenderLogoTex(var8, var6, var7, var1);
					if (var11 >= var2[var3[var9]].field_0x14 || (var2[var3[var9]].field_0x18 && FUN_0041bb70()))
					{
						var4 = 4;
					}
					break;
				case 4:
					var5 = FUN_0041a800()->TimeGetTime();
					var11 = 0;
					var4 = 5;
				case 5:
					var12 = 255 - var11 * 255 / 250;
					if (var12 < 0)
					{
						var12 = 0;
					}
					else if (var12 > 255)
					{
						var12 = 255;
					}
					var1 = (var12 << 24) | 0xffffff;
					RenderLogoTex(var8, var6, var7, var1);
					if (var11 >= 250)
					{
						var4 = 0;
						if (var8 != NULL)
						{
							delete var8;
							var8 = NULL;
						}
						var9++;
					}
					break;
				}
				g_pRenderDevice->EndFrame();
				g_pSOCRender->Present();
			}
			FUN_00422950();
			g_pSOCRender->FUN_004207c0();
			g_pSOCRender->FUN_004207f0();
		}
		if (var8 != NULL)
		{
			delete var8;
		}
		g_pSOCRender->SetTexture(0, NULL);
		g_pRenderDevice->SetRenderState(3, 1);
		g_pSOCRender->SetSkipPresent(1);
	}
}

// FUNCTION: SADX 0x00421180
void DrawStringW(int param_1, int param_2, const wchar_t *param_3, int param_4, float param_5)
{
	DrawStringWZ(param_1, param_2, param_3, param_4, param_5, 0.0f);
}
