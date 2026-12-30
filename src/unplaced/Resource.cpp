#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x009210a0
void Magic::RenderCore::Resource::SetPool(int param_1)
{
	if (param_1 < 3)
		m_ResPool = param_1;
}

// FUNCTION: SADX 0x009210b0
int Magic::RenderCore::Resource::GetPool() const
{
	return m_ResPool;
}

// FUNCTION: SADX 0x009210c0
void Magic::RenderCore::Resource::SetType(int param_1)
{
	m_ResType = param_1;
}

// FUNCTION: SADX 0x009210d0
int Magic::RenderCore::Resource::GetType() const
{
	return m_ResType;
}

// FUNCTION: SADX 0x009210e0
void Magic::RenderCore::Resource::SetUserData(void* param_1)
{
	m_pUserData = param_1;
}

// FUNCTION: SADX 0x009210f0
void* Magic::RenderCore::Resource::GetUserData() const
{
	return m_pUserData;
}

// FUNCTION: SADX 0x00921100
void Magic::RenderCore::Resource::RemoveFromProfiler()
{
	DAT_062992fc->GetResourceProfiler()->RemoveResource(this);
}

// FUNCTION: SADX 0x00921150
void Magic::RenderCore::Resource::AddToProfiler(int param_1)
{
	DAT_062992fc->GetResourceProfiler()->AddResource(this, param_1);
}

// FUNCTION: SADX 0x009211b0
Magic::RenderCore::Resource::~Resource()
{
	RemoveFromProfiler();
}

// FUNCTION: SADX 0x00921250
Magic::RenderCore::Resource::Resource() : m_ResType(11), m_ResPool(1), m_pUserData(0), m_ResMask(0)
{
}
