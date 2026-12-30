#include "decls.h"
#include <list>
#include "../advertise.h"

// FUNCTION: SADX 0x009225a0
Magic::RenderCore::Texture* Magic::RenderCore::LockedSurface::GetLockedTexture() const
{
	return m_pLockedTexture;
}

// FUNCTION: SADX 0x009225b0
int Magic::RenderCore::LockedSurface::GetPitch() const
{
	return m_Pitch;
}

// FUNCTION: SADX 0x009225c0
void* Magic::RenderCore::LockedSurface::GetBaseAddr() const
{
	return m_pBaseAddr;
}

// STUB: SADX 0x009225d0
int Magic::RenderCore::LockedSurface::GetTexelOffset(int param_1, int param_2) const
{
	return (int)0;
}

// FUNCTION: SADX 0x00922640
Magic::RenderCore::LockedSurface::~LockedSurface()
{
}

// FUNCTION: SADX 0x00922650
Magic::RenderCore::LockedSurface::LockedSurface()
{
	m_pBaseAddr = 0;
	m_Pitch = 0;
	m_pLockedTexture = 0;
}

// FUNCTION: SADX 0x00922660
void Magic::RenderCore::Texture::Unlock()
{
	if (IsLoaded())
	{
		((void (__thiscall *)(void*, Texture*))(*(void***)DAT_062992fc)[0x144 / 4])((void*)DAT_062992fc, this);
		m_IsLocked = false;
	}
}

// FUNCTION: SADX 0x00922690
bool Magic::RenderCore::Texture::Lock(int param_1, LockedSurface* param_2, GRect_t* param_3, int param_4)
{
	if (!IsLoaded() || param_2 == 0)
	{
		return false;
	}
	void* local_8 = 0;
	int local_c = 0;
	m_IsLocked = ((bool (__thiscall *)(void*, Texture*, int, void**, int*, GRect_t*, int))
		(*(void***)DAT_062992fc)[0x140 / 4])((void*)DAT_062992fc, this, param_1, &local_8, &local_c, param_3, param_4);
	param_2->m_MipmapLevel = param_1;
	param_2->m_pLockedTexture = this;
	param_2->m_pBaseAddr = local_8;
	param_2->m_Pitch = local_c;
	return m_IsLocked;
}

// STUB: SADX 0x00922710
bool Magic::RenderCore::Texture::IsLocked() const
{
	return false;
}

// STUB: SADX 0x00922720
bool Magic::RenderCore::Texture::CopyFromTexture(Texture* param_1)
{
	return false;
}

// STUB: SADX 0x00922750
void Magic::RenderCore::Texture::Unload()
{
}

// FUNCTION: SADX 0x009227a0
bool Magic::RenderCore::Texture::IsLoaded() const
{
	return m_pUserData != 0;
}

// FUNCTION: SADX 0x009227b0
int Magic::RenderCore::Texture::GetSize()
{
	return m_TexSize;
}

// FUNCTION: SADX 0x009227d0
int Magic::RenderCore::Texture::GetMipmapLevelCount() const
{
	return m_MipmapLevelCount;
}

// FUNCTION: SADX 0x009227f0
int Magic::RenderCore::Texture::GetFormat() const
{
	return m_Format;
}

// STUB: SADX 0x00922810
void Magic::RenderCore::Texture::SetTexFlags(int param_1)
{
}

// FUNCTION: SADX 0x00922820
int Magic::RenderCore::Texture::GetTexFlags() const
{
	return m_TexFlags;
}

// STUB: SADX 0x00922830
void Magic::RenderCore::Texture::SetDepth(int param_1)
{
}

// STUB: SADX 0x00922840
void Magic::RenderCore::Texture::SetHeight(int param_1)
{
}

// FUNCTION: SADX 0x00922850
int Magic::RenderCore::Texture::GetHeight() const
{
	return m_Height;
}

// STUB: SADX 0x00922860
void Magic::RenderCore::Texture::SetWidth(int param_1)
{
}

// FUNCTION: SADX 0x00922870
int Magic::RenderCore::Texture::GetWidth() const
{
	return m_Width;
}

// DIFF: code: the local placement and the conditional branches differ from the original.
// FUNCTION: SADX 0x00922900
bool Magic::RenderCore::Texture::Load(void* param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
	if (IsLoaded())
	{
		return false;
	}
	if (param_1 == 0 || param_3 <= 0)
	{
		return false;
	}
	int local_8;
	int local_c;
	int local_10;
	int local_14;
	int local_18;
	int local_1c;
	if ((unsigned int)param_2 <= 3)
	{
		local_8 = 0;
		local_c = 0;
		local_10 = 0;
		local_14 = param_4;
		local_18 = param_5;
		local_1c = param_6;
		if (((bool (__thiscall *)(void*, Texture*, int, void*, int, int*, int*, int*, int*, int*, int*))
			(*(void***)DAT_062992fc)[0x138 / 4])((void*)DAT_062992fc, this, param_2, param_1, param_3,
			&local_8, &local_c, &local_10, &local_14, &local_18, &local_1c))
		{
			m_TexSize = param_3;
			m_TexType = param_2;
			if (local_8 > 0)
				m_Width = local_8;
			if (local_c > 0)
				m_Height = local_c;
			if (local_10 > 0)
				m_Depth = local_10;
			if (local_14 > 0)
			{
				if (local_14 <= 32)
				{
					m_Format = local_14;
				}
			}
			if (local_18 >= 0)
				m_MipmapLevelCount = local_18;
			m_ResPool = 1;
			m_TexFlags = local_1c;
		}
		return IsLoaded();
	}
	return false;
}

#pragma optimize("", off)
// STUB: SADX 0x00922bf0
Magic::RenderCore::Texture::~Texture()
{
}
#pragma optimize("", on)

// DIFF: code: the member initialization and the list registration differ from the original.
// FUNCTION: SADX 0x00922c80
Magic::RenderCore::Texture::Texture()
{
	m_TexSize = 0;
	m_TexFlags = 0;
	m_Width = 0;
	m_Height = 0;
	m_Depth = 0;
	m_Format = 0;
	m_Usage = 0;
	m_MipmapLevelCount = 0;
	m_IsLocked = false;
	m_ResType = 0;
	m_TexType = 1;
	int* var1 = *(int**)(DAT_062992fc + 8);
	int* var2 = (int*)var1[1];
	void* var4 = (void*)var2[1];
	Resource* local_14 = this;
	int* var3 = (int*)FUN_0040c470(var2, var4, &local_14);
	if (0x3ffffffeU - (unsigned int)var1[2] < 1)
	{
		std::_Xlength_error("list<T> too long");
	}
	var1[2]++;
	var2[1] = (int)var3;
	*(int*)var3[1] = (int)var3;
}
