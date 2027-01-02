#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00431560
TSTChunk::TSTChunk(void *param_1)
{
	field_0x0 = (struct sStChunkHeader *)param_1;
	field_0x4 = (struct sStChunkHeader *)param_1;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
TSTChunk::~TSTChunk()
{
}

// FUNCTION: SADX 0x00431580
struct sStChunkHeader *TSTChunk::Get()
{
	struct sStChunkHeader *var1;

	var1 = field_0x4;
	if (var1 != NULL)
	{
		field_0x4 = (struct sStChunkHeader *)((char *)var1 + var1->field_0x4 + 8);
	}
	return var1;
}
