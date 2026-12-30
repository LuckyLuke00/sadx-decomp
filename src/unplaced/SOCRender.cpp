#include "decls.h"
#include <new>
#include "../advertise.h"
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
extern class Magic::RenderCore::Material *DAT_05ab426c;
extern class Magic::RenderCore::Material *DAT_05ab4270;
extern class Magic::RenderCore::Material *DAT_05ab4274;
extern class Magic::RenderCore::Material *DAT_05ab4278;
extern class Magic::RenderCore::Material *DAT_05ab427c;
extern class Magic::RenderCore::Texture *DAT_05ab41b0;
extern class Magic::RenderCore::Texture *DAT_05ab39a8;
void FUN_00426980(void);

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

// STUB: SADX 0x004199b0
void SOCRender::SetSpecularEnable(bool param_1)
{
}

// FUNCTION: SADX 0x00419ac0
void __fastcall FUN_00419ac0(void *param_1, int param_2, int param_3)
{
	*(int *)((char *)param_1 + 0x18) = param_3;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419ae0
void __fastcall FUN_00419ae0(void *param_1, void *param_2, int param_3)
{
	*(void **)((char *)param_1 + 8) = (void *)param_3;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b00
void __fastcall FUN_00419b00(void *param_1, float param_2)
{
	*(float *)((char *)param_1 + 0x14) = param_2;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b20
void __fastcall FUN_00419b20(int param_1, float param_2)
{
	*(float *)(param_1 + 0x10) = param_2;
	DAT_05ab4243 = 0;
}

// FUNCTION: SADX 0x00419b40
void __fastcall FUN_00419b40(float param_1, void *param_2)
{
	*(float *)((char *)param_2 + 0xc) = param_1;
	DAT_05ab4243 = 0;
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

// STUB: SADX 0x00419d40
void __fastcall FUN_00419d40(int param_1, float param_2)
{
}

// STUB: SADX 0x00419d80
void __fastcall FUN_00419d80(int param_1, int param_2)
{
}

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

extern class SOCRender *g_pSOCRender;
extern unsigned char g_bSetShaderTex;
extern unsigned char g_bNeedPresent;
extern class Magic::RenderCore::VertexBuffer *g_pUIVertexBuffer;
extern class Magic::RenderCore::Material *DAT_05ab4278;
extern unsigned int DAT_05ab4288;
extern class Magic::RenderCore::RenderDevice *g_pRenderDevice;

// FUNCTION: SADX 0x00419f10
void SOCRender::SetDeviceShader(bool param_1)
{
	if (param_1)
	{
		DAT_05ab4278->SetDeviceShader();
		return;
	}
	switch (field_0x27a4)
	{
		case 0:
			DAT_05ab426c->SetDeviceShader();
			break;
		case 1:
			DAT_05ab4270->SetDeviceShader();
			break;
		case 2:
			DAT_05ab4274->SetDeviceShader();
			break;
		case 4:
			DAT_05ab427c->SetDeviceShader();
			break;
		default:
			switch (ssStageNumber << 8 | ssActNumber)
			{
				case 0x200:
				case 0x201:
				case 0x601:
				case 0x700:
					DAT_05ab4274->SetDeviceShader();
					break;
				default:
					if (field_0x7 || field_0x278c || DAT_05ab42b9 || DAT_05ab4292 || DAT_05ab42b8 || DAT_05ab4293)
					{
						DAT_05ab426c->SetDeviceShader();
					}
					else
					{
						DAT_05ab4270->SetDeviceShader();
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

// STUB: SADX 0x0041a170
void UnknowTochar(char *param_1, unsigned long param_2)
{
}

// STUB: SADX 0x0041a1c0
void SOCsetZwrite(bool param_1)
{
}

// STUB: SADX 0x0041a1e0
bool SOCGetZwrite(void)
{
	return (bool)0;
}

// FUNCTION: SADX 0x0041a370
void SOCRender::FUN_0041a370(int param_1)
{
	field_0x27a4 = param_1;
}

// FUNCTION: SADX 0x0041a380
void FUN_0041a380(void)
{
	OutputDebugStringA("Render::OnLostDevice\n");
	if (DAT_05ab41b0 != 0)
	{
		delete DAT_05ab41b0;
		DAT_05ab41b0 = 0;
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

// STUB: SADX 0x0041a620
void SOCRender::SetWorldMatrix(const float *param_1)
{
}

// FUNCTION: SADX 0x0041a7d0
void FUN_0041a7d0(int param_1)
{
	g_pSOCRender->SetSkipPresent(param_1);
}

// STUB: SADX 0x0041b120
void SOCRender::FUN_0041b120(int param_1, int param_2)
{
}

// FUNCTION: SADX 0x0041b7e0
void RenderTexture(int param_1, int param_2, int param_3, int param_4, float param_5, Magic::RenderCore::Texture *param_6, float param_7, float param_8, float param_9, float param_10, int param_11)
{
	g_bNeedPresent = 1;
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
	g_bSetShaderTex = 0;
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
	DAT_05ab4278->SetDeviceShader();
	g_pRenderDevice->DrawPrimitive(g_InputLayout_VERTEXTEXTURE, g_pUIVertexBuffer, DAT_05ab4288 / 28, 4, 0, 0, 0);
	DAT_05ab4288 += 112;
	if (DAT_05ab4288 >= 112000)
		DAT_05ab4288 = 0;
}

// STUB: SADX 0x0041cc20
void __fastcall FUN_0041cc20(int param_1)
{
}

// STUB: SADX 0x0041cf30
void __fastcall FUN_0041cf30(void *param_1, void *param_2)
{
}

// STUB: SADX 0x0041cfb0
void __fastcall FUN_0041cfb0(void *param_1, void *param_2, int param_3)
{
}

// STUB: SADX 0x0041d020
void __fastcall FUN_0041d020(int param_1, int param_2)
{
}

// STUB: SADX 0x0041d130
void __fastcall FUN_0041d130(void *param_1, void *param_2, int param_3)
{
}

// FUNCTION: SADX 0x0041dc60
void GetTextSize(const wchar_t *param_1, int& param_2, int& param_3)
{
	g_pFontManager->GetTextSize(param_1, Magic::Font::_FTFontInfo(), param_2, param_3);
	param_2 = (int)(param_2 * ScreenRaitoX);
	param_3 = (int)(param_3 * ScreenRaitoY);
}

extern class Magic::Font::cFontManager *g_pFontManager;





// STUB: SADX 0x0041e270
void __fastcall FUN_0041e270(void *param_1, void *param_2, int param_3, int param_4)
{
}

// STUB: SADX 0x0041ec00
void SOCRender::ShaderSet()
{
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
	DAT_05ab426c->UnsetDeviceShader();
	if (DAT_05ab426c != 0)
	{
		delete DAT_05ab426c;
		DAT_05ab426c = 0;
	}
	DAT_05ab426c = new Magic::RenderCore::Material();
	DAT_05ab426c->SetShader(DAT_05ab424c, DAT_05ab4250);
	DAT_05ab4270->UnsetDeviceShader();
	if (DAT_05ab4270 != 0)
	{
		delete DAT_05ab4270;
		DAT_05ab4270 = 0;
	}
	DAT_05ab4270 = new Magic::RenderCore::Material();
	DAT_05ab4270->SetShader(DAT_05ab424c, DAT_05ab4254);
	DAT_05ab4274->UnsetDeviceShader();
	if (DAT_05ab4274 != 0)
	{
		delete DAT_05ab4274;
		DAT_05ab4274 = 0;
	}
	DAT_05ab4274 = new Magic::RenderCore::Material();
	DAT_05ab4274->SetShader(DAT_05ab424c, DAT_05ab4258);
	DAT_05ab4278->UnsetDeviceShader();
	if (DAT_05ab4278 != 0)
	{
		delete DAT_05ab4278;
		DAT_05ab4278 = 0;
	}
	DAT_05ab4278 = new Magic::RenderCore::Material();
	DAT_05ab4278->SetShader(DAT_05ab425c, DAT_05ab4260);
	DAT_05ab427c->UnsetDeviceShader();
	if (DAT_05ab427c != 0)
	{
		delete DAT_05ab427c;
		DAT_05ab427c = 0;
	}
	DAT_05ab427c = new Magic::RenderCore::Material();
	DAT_05ab427c->SetShader(DAT_05ab4264, DAT_05ab4268);
}

// STUB: SADX 0x004207b0
void FUN_004207b0(void)
{
}

// STUB: SADX 0x004207c0
void SOCRender::FUN_004207c0()
{
}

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

extern int DAT_05ab42ac;
extern wchar_t DAT_05ab39b0[1024];
// GLOBAL: SADX 0x05ab42cc
static std::vector<FUN_004208c0_0> DAT_05ab42cc;

// FUNCTION: SADX 0x004208c0
void DrawStringWZ(int param_1, int param_2, const wchar_t *param_3, int param_4, float param_5, float param_6)
{
	int var1 = wcslen(param_3);
	int var2 = DAT_05ab42ac + var1;
	if (var2 <= 1024)
	{
		FUN_004208c0_0 local_24;
		local_24.field_0x0 = param_1;
		local_24.field_0x18 = param_6;
		local_24.field_0x4 = param_2;
		local_24.field_0x14 = param_5;
		local_24.field_0x8 = DAT_05ab42ac;
		local_24.field_0xc = var2;
		local_24.field_0x10 = param_4;
		memcpy(&DAT_05ab39b0[DAT_05ab42ac], param_3, var1 * 2);
		DAT_05ab42ac = var2;
		DAT_05ab42cc.push_back(local_24);
	}
}

extern unsigned char g_bNeedPresent;
// GLOBAL: SADX 0x05ab42dc
std::vector<struct FUN_00420960_0, std::allocator<struct FUN_00420960_0> > g_UITextureDrawInfos;

// FUNCTION: SADX 0x00420960
void DrawTexture(int param_1, int param_2, int param_3, int param_4, float param_5, Magic::RenderCore::Texture *param_6, float param_7, float param_8, float param_9, float param_10, int param_11)
{
	g_bNeedPresent = 1;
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

// FUNCTION: SADX 0x00421180
void DrawStringW(int param_1, int param_2, const wchar_t *param_3, int param_4, float param_5)
{
	DrawStringWZ(param_1, param_2, param_3, param_4, param_5, 0.0f);
}
