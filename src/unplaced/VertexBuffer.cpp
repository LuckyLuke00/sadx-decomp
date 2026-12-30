#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00921c70
bool Magic::RenderCore::VertexBuffer::IsLocked() const
{
	return m_IsLocked;
}

// FUNCTION: SADX 0x00921c80
void Magic::RenderCore::VertexBuffer::Unload()
{
	if (IsLoaded() && !m_IsLocked)
	{
		DAT_062992fc->UnloadVertexBuffer(this);
		m_PrimitiveType = PT_TRIANGLE_LIST;
		m_VertexNum = 0;
		m_VertexSize = 0;
		m_IsLocked = false;
		m_ResPool = 0;
		m_pUserData = 0;
	}
}

// FUNCTION: SADX 0x00921cc0
bool Magic::RenderCore::VertexBuffer::Load(PrimitiveType param_1, void *param_2, int param_3, int param_4, int param_5)
{
	if (IsLoaded())
	{
		return false;
	}
	if (param_3 <= 0 || param_4 <= 0)
	{
		return false;
	}
	if (m_PrimitiveType < 0 || m_PrimitiveType >= PT_MAX)
	{
		return false;
	}
	if (DAT_062992fc->LoadVertexBuffer(this, param_2, param_3, param_4, param_5))
	{
		m_PrimitiveType = param_1;
		m_VertexNum = param_3;
		m_VertexSize = param_4;
		if (param_5 >= 0 || param_5 < 3)
			m_ResPool = param_5;
	}
	return IsLoaded();
}

// FUNCTION: SADX 0x00921d50
bool Magic::RenderCore::VertexBuffer::IsLoaded() const
{
	return m_pUserData != 0;
}

// FUNCTION: SADX 0x00921d60
int Magic::RenderCore::VertexBuffer::GetVertexSize() const
{
	return m_VertexSize;
}

// FUNCTION: SADX 0x00921d70
int Magic::RenderCore::VertexBuffer::GetVertexNum() const
{
	return m_VertexNum;
}

// FUNCTION: SADX 0x00921d80
void Magic::RenderCore::VertexBuffer::SetPrimitiveType(PrimitiveType param_1)
{
	m_PrimitiveType = param_1;
}

// FUNCTION: SADX 0x00921d90
Magic::RenderCore::VertexBuffer::PrimitiveType Magic::RenderCore::VertexBuffer::GetPrimitiveType() const
{
	return m_PrimitiveType;
}

// FUNCTION: SADX 0x00921da0
void Magic::RenderCore::VertexBuffer::Unlock()
{
	if (IsLoaded() && m_IsLocked)
	{
		DAT_062992fc->UnlockVertexBuffer(this);
		m_IsLocked = false;
	}
}

// FUNCTION: SADX 0x00921dd0
bool Magic::RenderCore::VertexBuffer::Lock(void **param_1, int param_2, int param_3, int param_4)
{
	if (!IsLoaded() || m_IsLocked)
	{
		return false;
	}
	m_IsLocked = DAT_062992fc->LockVertexBuffer(this, param_1, param_2, param_3, param_4);
	return m_IsLocked;
}

// FUNCTION: SADX 0x00921e20
int Magic::RenderCore::VertexBuffer::GetSize()
{
	return m_VertexNum * m_VertexSize;
}

// FUNCTION: SADX 0x00921e30
Magic::RenderCore::VertexBuffer::~VertexBuffer()
{
	Unload();
}

// FUNCTION: SADX 0x00921eb0
Magic::RenderCore::VertexBuffer::VertexBuffer() : m_PrimitiveType(PT_TRIANGLE_LIST), m_VertexNum(0), m_VertexSize(0), m_IsLocked(false)
{
	m_ResType = 1;
	AddToProfiler(1);
}
