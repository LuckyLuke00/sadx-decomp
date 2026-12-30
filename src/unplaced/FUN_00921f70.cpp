#include "decls.h"
#include "../advertise.h"
extern class Magic::RenderCore::RenderDevice *DAT_062992fc;

// FUNCTION: SADX 0x00921f70
void Magic::RenderCore::Material::UnsetDeviceShader()
{
	DAT_062992fc->UnsetShader();
}

// FUNCTION: SADX 0x00921f80
void Magic::RenderCore::Material::SetDeviceShader()
{
	DAT_062992fc->SetShader(m_pVertexShader, m_pPixelShader);
}

// FUNCTION: SADX 0x00921fb0
bool Magic::RenderCore::Material::IsLoaded() const
{
	for (int var1 = 0; var1 < 2; var1++)
	{
		for (TrieShaderParam<ShaderParam<Sampler *> *>::iterator var2 = m_ShaderParamData[var1].m_SamplerParamPool.m_Params.begin(), var3 = m_ShaderParamData[var1].m_SamplerParamPool.m_Params.end(); var2 != var3; ++var2)
		{
			if ((*var2)->m_Param->GetTexture() && !(*var2)->m_Param->GetTexture()->IsLoaded())
				return false;
		}
	}
	if (m_pVertexShader && !m_pVertexShader->IsLoaded())
		return false;
	if (m_pPixelShader && !m_pPixelShader->IsLoaded())
		return false;
	return true;
}

// FUNCTION: SADX 0x00922060
int Magic::RenderCore::Material::GetSize()
{
	int var1 = 0;
	for (int var2 = 0; var2 < 2; var2++)
	{
		for (TrieShaderParam<ShaderParam<Sampler *> *>::iterator var3 = m_ShaderParamData[var2].m_SamplerParamPool.m_Params.begin(), var4 = m_ShaderParamData[var2].m_SamplerParamPool.m_Params.end(); var3 != var4; ++var3)
		{
			if ((*var3)->m_Param->GetTexture())
				var1 += (*var3)->m_Param->GetTexture()->GetSize();
		}
	}
	if (m_pVertexShader)
		var1 += m_pVertexShader->GetSize();
	if (m_pPixelShader)
		var1 += m_pPixelShader->GetSize();
	return var1;
}

// FUNCTION: SADX 0x00922100
void Magic::RenderCore::Material::ClearSampler(int param_1)
{
	for (TrieShaderParam<ShaderParam<Sampler *> *>::iterator var1 = m_ShaderParamData[param_1].m_SamplerParamPool.m_Params.begin(), var2 = m_ShaderParamData[param_1].m_SamplerParamPool.m_Params.end(); var1 != var2; ++var1)
	{
		delete (*var1)->m_Param;
	}
}

// FUNCTION: SADX 0x00922140
void Magic::RenderCore::Material::SetPixelShader(PixelShader *param_1)
{
	if (m_pPixelShader != param_1)
	{
		ClearSampler(1);
		m_ShaderParamData[1].Clear();
		m_pPixelShader = param_1;
	}
}

// FUNCTION: SADX 0x009221e0
void Magic::RenderCore::Material::SetVertexShader(VertexShader *param_1)
{
	if (m_pVertexShader != param_1)
	{
		ClearSampler(0);
		m_ShaderParamData[0].Clear();
		m_pVertexShader = param_1;
	}
}

// FUNCTION: SADX 0x00922270
void Magic::RenderCore::Material::SetShader(VertexShader *param_1, PixelShader *param_2)
{
	SetVertexShader(param_1);
	SetPixelShader(param_2);
}

// FUNCTION: SADX 0x00922390
Magic::RenderCore::Material::~Material()
{
	int var1 = 0;
	while (var1 < 2)
	{
		ClearSampler(var1);
		var1++;
	}
}

// FUNCTION: SADX 0x00922440
Magic::RenderCore::Material::Material() : m_MaterialState(0), m_AlphaRef(0), m_pVertexShader(0), m_pPixelShader(0)
{
	m_ResType = 5;
	m_ResPool = 1;
	AddToProfiler(5);
}
