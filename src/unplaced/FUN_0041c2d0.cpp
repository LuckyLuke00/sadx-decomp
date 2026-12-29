#include "decls.h"
#include "../advertise.h"
extern std::vector<struct FUN_00420960_0, std::allocator<struct FUN_00420960_0> > g_UITextureDrawInfos;

// FUNCTION: SADX 0x0041c2d0
void PopDrawTexture(Magic::RenderCore::Texture *param_1)
{
	std::vector<FUN_00420960_0>::iterator var1;
	var1 = g_UITextureDrawInfos.begin();
	if (g_UITextureDrawInfos.begin() != g_UITextureDrawInfos.end())
	{
		do
		{
			if (var1->field_0x14 == param_1)
			{
				var1->field_0x14 = 0;
			}
			++var1;
		} while (var1 != g_UITextureDrawInfos.end());
	}
}
