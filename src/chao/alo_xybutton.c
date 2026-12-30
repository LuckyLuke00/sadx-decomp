#include "decls.h"
extern unsigned long gsHide;

// FUNCTION: SADX 0x00443ab0
void ALO_XYButtonHide(int id)
{
	gsHide |= 1 << id;
}

// FUNCTION: SADX 0x00443ad0
void ALO_XYButtonShow(int id)
{
	gsHide &= ~(1 << id);
}
