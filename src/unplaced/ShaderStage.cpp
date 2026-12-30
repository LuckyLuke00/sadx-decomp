#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00920f60
void Magic::RenderCore::ShaderStage::SetConstTableHandle(void* param_1)
{
	m_ConstTableHandle = param_1;
}

// FUNCTION: SADX 0x00920f70
void* Magic::RenderCore::ShaderStage::GetConstTableHandle() const
{
	return m_ConstTableHandle;
}

// FUNCTION: SADX 0x00920f80
int Magic::RenderCore::ShaderStage::GetShaderStageType() const
{
	return m_ShaderStageType;
}

// FUNCTION: SADX 0x00920f90
bool Magic::RenderCore::ShaderStage::IsLoaded() const
{
	return m_pUserData != 0;
}

// FUNCTION: SADX 0x00920fa0
Magic::RenderCore::ShaderStage::~ShaderStage()
{
}

// FUNCTION: SADX 0x00920fb0
Magic::RenderCore::ShaderStage::ShaderStage() : m_ShaderStageType(0), m_ConstTableHandle(0), m_ShaderCodeSize(0)
{
	m_ResPool = 1;
}
