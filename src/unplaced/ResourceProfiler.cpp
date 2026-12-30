#include "decls.h"
#include <list>
#include <algorithm>
#include "../advertise.h"

// FUNCTION: SADX 0x0092aff0
Magic::RenderCore::ResourceProfiler::~ResourceProfiler()
{
}

// FUNCTION: SADX 0x0092b010
Magic::RenderCore::ResourceProfiler::ResourceProfiler()
{
}

// FUNCTION: SADX 0x0092b030
void Magic::RenderCore::ResourceProfiler::RemoveResource(Resource *param_1)
{
	int var1 = param_1->GetType();
	std::list<Resource *>::iterator var2 = std::remove(m_pResources[var1].begin(), m_pResources[var1].end(), param_1);
	m_pResources[var1].erase(var2, m_pResources[var1].end());
}

// FUNCTION: SADX 0x0092b080
void Magic::RenderCore::ResourceProfiler::AddResource(Resource *param_1, int param_2)
{
	m_pResources[param_2].push_back(param_1);
}
