#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x0091d490
bool Magic::RenderCore::IndexBuffer::IsLocked() const
{
	return m_IsLocked;
}

// FUNCTION: SADX 0x0091d4a0
int Magic::RenderCore::IndexBuffer::GetIndexSize() const
{
	return m_IndexSize;
}

// FUNCTION: SADX 0x0091d4b0
int Magic::RenderCore::IndexBuffer::GetIndexNum() const
{
	return m_IndexNum;
}

// FUNCTION: SADX 0x0091d4c0
int Magic::RenderCore::IndexBuffer::GetSize()
{
	return m_IndexNum * m_IndexSize;
}

// FUNCTION: SADX 0x0091d4d0
void Magic::RenderCore::IndexBuffer::Unload()
{
	if (IsLoaded() && !m_IsLocked)
	{
		DAT_062992fc->UnloadIndexBuffer(this);
		m_IndexNum = 0;
		m_IndexSize = 0;
		m_IsLocked = false;
		m_ResPool = 0;
		m_pUserData = 0;
	}
}

// FUNCTION: SADX 0x0091d510
bool Magic::RenderCore::IndexBuffer::IsLoaded() const
{
	return m_pUserData != 0;
}

// FUNCTION: SADX 0x0091d520
Magic::RenderCore::IndexBuffer::~IndexBuffer()
{
	Unload();
}
