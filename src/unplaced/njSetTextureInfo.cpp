#include "decls.h"

// FUNCTION: SADX 0x00435ad0
void njSetTextureInfo(NJS_TEXINFO *info, Uint16 *tex, Sint32 Type, Sint32 nWidth, Sint32 nHeight)
{
	info->texaddr = tex;
	info->texsurface.nWidth = nWidth;
	info->texsurface.nHeight = nHeight;
	info->texsurface.Type = Type << 16;
}

// FUNCTION: SADX 0x00435b00
void njSetTextureName(NJS_TEXNAME *texname, void *addr, Uint32 globalIndex, Uint32 attr)
{
	texname->attr = attr;
	if ((attr & 0x40000000) != 0)
	{
		texname->texaddr = globalIndex;
		texname->filename = addr;
	}
	else
	{
		texname->texaddr = globalIndex;
		texname->filename = addr;
	}
}
