#include "decls.h"
extern short ssActNumber;
extern float wings_break_y;
extern float wings_break_x;

// STUB: SADX 0x0083f650
void ObjectSkydeck_wings_init()
{
}

// FUNCTION: SADX 0x0083f690
int SkydeckCheck_break(float posx, float posy, float posz)
{
	if ((char)ssActNumber != 1)
	{
		return 0;
	}
	if (posz < 0.0f)
	{
		return 0;
	}
	if (posx > wings_break_x)
	{
		return 0;
	}
	if (posy > wings_break_y)
	{
		return 0;
	}
	return 1;
}

// STUB: SADX 0x0083f6e0
void ControlSkydeck_wing_groundbreak(struct task *tp)
{
}

// STUB: SADX 0x0083f990
void ControlSkydeck_wing_childgen(struct task *tp)
{
}
