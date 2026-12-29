#include "decls.h"
extern long appear_flag[16];

// FUNCTION: SADX 0x00891090
void FinalEggClearAppearZERO()
{
	int var1;
	for (var1 = 0; var1 < 16; var1++)
		appear_flag[var1] = 0;
}

// FUNCTION: SADX 0x008910f0
long FinalEggCheckAppearZERO(long no)
{
	return appear_flag[no];
}

// FUNCTION: SADX 0x00891100
void FinalEggSetAppearZERO(long no)
{
	appear_flag[no] = 1;
}
