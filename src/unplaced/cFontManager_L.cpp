#include "decls.h"
#include <stdlib.h>
#include <string.h>
#include "../advertise.h"

// FUNCTION: SADX 0x0040d630
Magic::Font::cFontTex::cFontTex(const _FTFontInfo& param_1, cFontManager *param_2)
{
	field_0x0 = param_1;
	field_0x44 = param_2;
}

// FUNCTION: SADX 0x0040d770
void Magic::Font::cFontTex::ClearAll()
{
	for (std::map<int, _FTFontTexUVInfo *>::iterator var1 = field_0x34.begin(); var1 != field_0x34.end(); ++var1)
	{
		delete var1->second;
	}
	field_0x34.clear();
	for (std::vector<FTFontTexInfo *>::iterator var2 = field_0x24.begin(); var2 != field_0x24.end(); ++var2)
	{
		delete *var2;
	}
	field_0x24.clear();
}

// FUNCTION: SADX 0x0040d890
Magic::Font::cFontManager::cFontManager()
{
	field_0x14 = 5;
	field_0x18 = 0;
	field_0x10 = new Magic::RenderCore::Texture[field_0x14];
}

// FUNCTION: SADX 0x0040d9a0
Magic::Font::cFontManager::~cFontManager()
{
	for (std::vector<cFontTex *>::iterator var1 = field_0x0.begin(); var1 != field_0x0.end(); ++var1)
	{
		delete *var1;
	}
	delete[] field_0x10;
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x0040dad0
void Magic::Font::cFontManager::LoadFontFromMem(const char *param_1, unsigned long param_2, const char *param_3, const char *param_4)
{
	if (field_0x18 != field_0x14 - 1)
	{
		Magic::Base::FileStream var1;
		if (var1.ReadFile(param_4))
		{
			LoadFontFromMem(param_1, param_2, param_3, var1.GetBuffer(), var1.GetSize());
		}
	}
}

// DIFF: code: the original multiplies the old texture count before it stores the new one, and ours does it the other way round.
// FUNCTION: SADX 0x0040dbf0
void Magic::Font::cFontManager::LoadFontFromMem(const char *param_1, unsigned long param_2, const char *param_3, void *param_4, unsigned long param_5)
{
	if (field_0x18 == field_0x14 - 1)
	{
		return;
	}
	Magic::RenderCore::Texture *var14 = field_0x10;
	int var15 = field_0x18++;
	Magic::RenderCore::Texture *var1 = &var14[var15];
	var1->Load(param_4, 1, param_5, 0, 1, 0);
	_FTFontInfo var2(param_3);
	cFontTex *var3 = NULL;
	std::vector<cFontTex *>::iterator var4 = field_0x0.begin();
	while (var4 != field_0x0.end())
	{
		if ((*var4)->field_0x0 == var2)
		{
			var3 = *var4;
		}
		++var4;
	}
	if (var3 == NULL)
	{
		var3 = new cFontTex(var2, this);
		field_0x0.push_back(var3);
	}
	bool var5 = true;
	const unsigned char *var6 = (const unsigned char *)param_1;
	if (var6[0] == 0xfe && var6[1] == 0xff)
	{
		Magic::Base::SwapMemory((void *)var6, var6, 2, param_2 / 2);
	}
	if (var6[0] == 0xff && var6[1] == 0xfe)
	{
		var5 = false;
		var6 += 2;
	}
	wchar_t var7[8];
	memset(var7, 0, sizeof(var7));
	int var8[5];
	int var9 = 0;
	for (int var10 = 0; var10 < (int)param_2; var5 ? var10++ : var10 += 2)
	{
		wchar_t var11 = var5 ? var6[var10] : *(const wchar_t *)(var6 + var10);
		if (var11 != ' ' && var11 != '\r' && var11 != '\n')
		{
			var7[wcslen(var7)] = var11;
		}
		else if (var7[0] != 0)
		{
			if (var9 == 0)
			{
				var8[0] = var7[0];
				var9 = 1;
			}
			else
			{
				var8[var9++] = _wtoi(var7);
				if (var9 == 5)
				{
					_FTFontTexUVInfo *var12 = new _FTFontTexUVInfo;
					var12->field_0x0 = var8[0];
					var12->field_0x4 = var1;
					var12->field_0x8 = (float)var8[1] / var1->GetWidth();
					var12->field_0x10 = (float)var8[2] / var1->GetHeight();
					var12->field_0xc = (float)(var8[1] + var8[3]) / var1->GetWidth();
					var12->field_0x14 = (float)(var8[2] + var8[4]) / var1->GetHeight();
					var12->field_0x18 = var8[3];
					var12->field_0x1c = var8[4];
					std::map<int, _FTFontTexUVInfo *>::iterator var13 = var3->field_0x34.find(var12->field_0x0);
					if (var13 != var3->field_0x34.end())
					{
						delete var13->second;
						var3->field_0x34.erase(var13);
					}
					var3->field_0x34[var12->field_0x0] = var12;
					var9 = 0;
				}
			}
			memset(var7, 0, sizeof(var7));
		}
	}
}

// FUNCTION: SADX 0x0040df40
Magic::Font::_FTFontTexUVInfo *Magic::Font::cFontManager::GetFontTexInfo(int param_1, const _FTFontInfo& param_2)
{
	std::vector<cFontTex *>::iterator var1 = field_0x0.begin();
	while (var1 != field_0x0.end())
	{
		if ((*var1)->field_0x0 == param_2)
		{
			return (*var1)->UNKNOWN_GET_UV_INFO_INLINE(param_1);
		}
		++var1;
	}
	field_0x0.push_back(new cFontTex(param_2, this));
	return GetFontTexInfo(param_1, param_2);
}

// DIFF: code: the original keeps four zero stores to an unused object in the not-found path; what used it is unknown.
// FUNCTION: SADX 0x0040e170
void Magic::Font::cFontManager::GetTextSize(const wchar_t *param_1, const _FTFontInfo& param_2, int& param_3, int& param_4)
{
	param_3 = 0;
	param_4 = 0;
	for (unsigned int var1 = 0; var1 < wcslen(param_1); var1++)
	{
		wchar_t var2 = param_1[var1];
		if (var2 == ' ')
		{
			var2 = '-';
		}
		_FTFontTexUVInfo *var3 = GetFontTexInfo(var2, param_2);
		if (var3 != NULL)
		{
			param_3 += var3->field_0x18;
			if (var3->field_0x1c > param_4)
			{
				param_4 = var3->field_0x1c;
			}
		}
	}
}
