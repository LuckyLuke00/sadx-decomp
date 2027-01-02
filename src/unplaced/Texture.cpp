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

// FUNCTION: SADX 0x009225d0
int Magic::RenderCore::LockedSurface::GetTexelOffset(int param_1, int param_2) const
{
	return DAT_062992fc->GetLockedTexelOffset(m_pLockedTexture, param_1, param_2, m_Pitch, m_MipmapLevel);
}

// FUNCTION: SADX 0x00922600
void* Magic::RenderCore::LockedSurface::GetTexelAddr(int param_1, int param_2) const
{
	return (char*)m_pBaseAddr + GetTexelOffset(param_1, param_2);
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
		DAT_062992fc->UnlockTexture(this);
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
	m_IsLocked = DAT_062992fc->LockTexture(this, param_1, &local_8, &local_c, param_3, param_4);
	param_2->m_MipmapLevel = param_1;
	param_2->m_pLockedTexture = this;
	param_2->m_pBaseAddr = local_8;
	param_2->m_Pitch = local_c;
	return m_IsLocked;
}

// FUNCTION: SADX 0x00922710
bool Magic::RenderCore::Texture::IsLocked() const
{
	return m_IsLocked;
}

// FUNCTION: SADX 0x00922720
bool Magic::RenderCore::Texture::CopyFromTexture(Texture* param_1)
{
	if (this == param_1)
	{
		return true;
	}
	RenderDevice* var1 = DAT_062992fc;
	return var1->CopyTextureFromTexture(this, param_1);
}

// FUNCTION: SADX 0x00922750
void Magic::RenderCore::Texture::Unload()
{
	if (IsLoaded() && !m_IsLocked)
	{
		DAT_062992fc->UnloadTexture(this);
		m_TexType = 0;
		m_TexSize = 0;
		m_TexFlags = 0;
		m_Width = 0;
		m_Height = 0;
		m_Depth = 0;
		m_Format = 0;
		m_Usage = 0;
		m_MipmapLevelCount = 0;
		m_IsLocked = false;
		m_pUserData = 0;
	}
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

// FUNCTION: SADX 0x009227c0
void Magic::RenderCore::Texture::SetMipmapLevelCount(int param_1)
{
	if (param_1 >= 0)
		m_MipmapLevelCount = param_1;
}

// FUNCTION: SADX 0x009227d0
int Magic::RenderCore::Texture::GetMipmapLevelCount() const
{
	return m_MipmapLevelCount;
}

// FUNCTION: SADX 0x009227e0
void Magic::RenderCore::Texture::SetFormat(int param_1)
{
	if (param_1 > 0 && param_1 <= 32)
		m_Format = param_1;
}

// FUNCTION: SADX 0x009227f0
int Magic::RenderCore::Texture::GetFormat() const
{
	return m_Format;
}

// FUNCTION: SADX 0x00922810
void Magic::RenderCore::Texture::SetTexFlags(int param_1)
{
	m_TexFlags = param_1;
}

// FUNCTION: SADX 0x00922820
int Magic::RenderCore::Texture::GetTexFlags() const
{
	return m_TexFlags;
}

// FUNCTION: SADX 0x00922830
void Magic::RenderCore::Texture::SetDepth(int param_1)
{
	if (param_1 > 0)
		m_Depth = param_1;
}

// FUNCTION: SADX 0x00922840
void Magic::RenderCore::Texture::SetHeight(int param_1)
{
	if (param_1 > 0)
		m_Height = param_1;
}

// FUNCTION: SADX 0x00922850
int Magic::RenderCore::Texture::GetHeight() const
{
	return m_Height;
}

// FUNCTION: SADX 0x00922860
void Magic::RenderCore::Texture::SetWidth(int param_1)
{
	if (param_1 > 0)
		m_Width = param_1;
}

// FUNCTION: SADX 0x00922870
int Magic::RenderCore::Texture::GetWidth() const
{
	return m_Width;
}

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
		if (DAT_062992fc->LoadTexture(this, param_2, param_1, param_3, &local_8, &local_c, &local_10, &local_14, &local_18, &local_1c))
		{
			m_TexSize = param_3;
			m_TexType = param_2;
			SetWidth(local_8);
			SetHeight(local_c);
			SetDepth(local_10);
			SetFormat(local_14);
			SetMipmapLevelCount(local_18);
			m_ResPool = 1;
			SetTexFlags(local_1c);
		}
		return IsLoaded();
	}
	return false;
}

// FUNCTION: SADX 0x00922a00
bool Magic::RenderCore::Texture::CreateRenderTarget(int param_1, int param_2, int param_3, int param_4)
{
	if (IsLoaded())
	{
		return false;
	}
	if (param_1 <= 0 || param_2 <= 0 || param_4 < 0)
	{
		return false;
	}
	int local_8 = 0;
	int local_c = 0;
	if (DAT_062992fc->CreateRenderTarget(this, param_1, param_2, param_3, local_8, local_c))
	{
		m_TexType = 1;
		m_Usage = 3;
		SetWidth(param_1);
		SetHeight(param_2);
		SetFormat(param_3);
		SetMipmapLevelCount(1);
		if (local_8 >= 0 || local_8 < 3)
		{
			m_ResPool = local_8;
		}
		SetTexFlags(local_c);
	}
	return IsLoaded();
}

// FUNCTION: SADX 0x00922ac0
bool Magic::RenderCore::Texture::Create(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
	if (IsLoaded())
		return false;
	if (param_1 < 0 || param_1 > 3)
		return false;
	if (param_2 <= 0 || (param_1 == 1 || param_1 == 3) && param_3 <= 0 || param_1 == 3 && param_4 <= 0)
		return false;
	if (param_7 < 0 || param_7 > 2)
		return false;
	int local_8 = param_2;
	int local_c = param_3;
	int local_10 = param_4;
	int local_14 = param_5;
	int local_18 = param_6;
	int local_1c = param_7;
	int local_20 = param_8;
	if (DAT_062992fc->CreateTexture(this, param_1, &local_8, &local_c, &local_10, &local_14, &local_18, &local_1c, &local_20))
	{
		m_TexType = 1;
		SetWidth(local_8);
		SetHeight(local_c);
		SetDepth(local_10);
		SetFormat(local_14);
		SetMipmapLevelCount(local_18);
		if (local_1c >= 0 || local_1c < 3)
			m_ResPool = local_1c;
		SetTexFlags(local_20);
	}
	return IsLoaded();
}

// FUNCTION: SADX 0x00922bf0
Magic::RenderCore::Texture::~Texture()
{
	Unload();
}

// FUNCTION: SADX 0x00922c80
Magic::RenderCore::Texture::Texture() : m_TexSize(0), m_TexFlags(0), m_Width(0), m_Height(0), m_Depth(0), m_Format(0), m_Usage(0), m_MipmapLevelCount(0), m_IsLocked(false)
{
	m_ResType = 0;
	m_TexType = 1;
	AddToProfiler(0);
}
