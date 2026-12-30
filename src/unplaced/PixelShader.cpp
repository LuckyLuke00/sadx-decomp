#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00921780
int Magic::RenderCore::PixelShader::GetSize()
{
	return m_ShaderCodeSize;
}

// FUNCTION: SADX 0x00921790
void Magic::RenderCore::PixelShader::Unload()
{
	if (IsLoaded())
	{
		DAT_062992fc->UnloadPixelShader(this);
		m_ShaderCodeSize = 0;
		m_pUserData = 0;
	}
}

// FUNCTION: SADX 0x009217c0
bool Magic::RenderCore::PixelShader::Load(void *param_1, int param_2, int param_3)
{
	if (IsLoaded())
	{
		return false;
	}
	if (param_1 == 0 || param_2 <= 0)
	{
		return false;
	}
	if (DAT_062992fc->LoadPixelShader(this, param_1, param_2, param_3))
	{
		m_ShaderCodeSize = param_2;
		return true;
	}
	return false;
}

// FUNCTION: SADX 0x00921820
Magic::RenderCore::PixelShader::~PixelShader()
{
	Unload();
}

// FUNCTION: SADX 0x009218a0
Magic::RenderCore::PixelShader::PixelShader()
{
	m_ShaderStageType = PIXEL_SHADER_STAGE;
	m_ResType = 7;
	AddToProfiler(7);
}
