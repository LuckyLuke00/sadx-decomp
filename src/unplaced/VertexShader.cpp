#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x009215a0
int Magic::RenderCore::VertexShader::GetSize()
{
	return m_ShaderCodeSize;
}

// FUNCTION: SADX 0x009215b0
void Magic::RenderCore::VertexShader::Unload()
{
	if (IsLoaded())
	{
		DAT_062992fc->UnloadVertexShader(this);
		m_ShaderCodeSize = 0;
		m_pUserData = 0;
	}
}

// FUNCTION: SADX 0x009215e0
bool Magic::RenderCore::VertexShader::Load(void *param_1, int param_2, int param_3)
{
	if (IsLoaded())
	{
		return false;
	}
	if (param_1 == 0 || param_2 <= 0)
	{
		return false;
	}
	if (DAT_062992fc->LoadVertexShader(this, param_1, param_2, param_3))
	{
		m_ShaderCodeSize = param_2;
		return true;
	}
	return false;
}

// FUNCTION: SADX 0x00921640
Magic::RenderCore::VertexShader::~VertexShader()
{
	Unload();
}

// FUNCTION: SADX 0x009216c0
Magic::RenderCore::VertexShader::VertexShader()
{
	m_ShaderStageType = VERTEX_SHADER_STAGE;
	m_ResType = 6;
	AddToProfiler(6);
}
