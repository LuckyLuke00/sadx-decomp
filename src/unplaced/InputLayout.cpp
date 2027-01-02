#include "decls.h"
#include "../advertise.h"

// GLOBAL: SADX 0x05ab1ff8
static int DAT_05ab1ff8[18] = { 4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 12, 12, 4, 8, 0 };

// FUNCTION: SADX 0x00921960
void Magic::RenderCore::InputLayout::SetUserData(void *param_1)
{
	m_pData = param_1;
}

// FUNCTION: SADX 0x00921970
void *Magic::RenderCore::InputLayout::GetUserData() const
{
	return m_pData;
}

// FUNCTION: SADX 0x00921980
bool Magic::RenderCore::InputLayout::IsLoaded() const
{
	return m_pData != NULL;
}

// FUNCTION: SADX 0x00921990
int Magic::RenderCore::InputLayout::GetUniqueID() const
{
	return field_0x28;
}

// FUNCTION: SADX 0x009219a0
int Magic::RenderCore::InputElementDesc_t::GetSize() const
{
	if (m_Format < 0 && m_Format >= 18)
	{
		return 0;
	}
	return DAT_05ab1ff8[m_Format];
}

// FUNCTION: SADX 0x009219c0
void Magic::RenderCore::InputLayout::Clear()
{
	m_InputElements.clear();
	m_StreamCount = 0;
	for (int var1 = 0; var1 < 3; var1++)
	{
		m_StreamSize[var1] = 0;
	}
}

// FUNCTION: SADX 0x009219f0
void Magic::RenderCore::InputLayout::AddElement(const InputElementDesc_t &param_1)
{
	m_InputElements.push_back(param_1);
}

// FUNCTION: SADX 0x00921a00
Magic::RenderCore::InputLayout::InputLayout() : m_pData(NULL), m_StreamCount(0), field_0x28(0)
{
	Clear();
}

// FUNCTION: SADX 0x00921a50
void Magic::RenderCore::InputLayout::Unload()
{
	Clear();
	if (IsLoaded())
	{
		DAT_062992fc->UnloadInputLayout(this);
	}
}

// FUNCTION: SADX 0x00921a90
bool Magic::RenderCore::InputLayout::Load(InputElementDesc_t *param_1)
{
	if (IsLoaded())
	{
		Unload();
	}
	if (param_1 == NULL)
	{
		return false;
	}
	for (int var1 = 0; var1 < 63; var1++)
	{
		int var2 = 0;
		if (param_1[var1].m_StreamIndex != 0xff)
		{
			var2 = param_1[var1].GetSize();
		}
		AddElement(param_1[var1]);
		if (param_1[var1].m_StreamIndex != 0xff)
		{
			m_StreamSize[param_1[var1].m_StreamIndex] += var2;
		}
		if (param_1[var1].m_StreamIndex == 0xff)
		{
			break;
		}
	}
	for (int var3 = 0; var3 < 3; var3++)
	{
		if (m_StreamSize[var3] > 0)
		{
			m_StreamCount++;
		}
	}
	bool var4 = DAT_062992fc->LoadInputLayout(this, &m_InputElements[0]);
	if (!var4)
	{
		Clear();
	}
	return var4;
}

// FUNCTION: SADX 0x00921be0
Magic::RenderCore::InputLayout::~InputLayout()
{
	Unload();
}
