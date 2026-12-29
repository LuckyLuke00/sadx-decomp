#include "decls.h"
extern struct NJS_SCREEN _nj_screen_;

// FUNCTION: SADX 0x0067e550
void njSetPerspective(Angle ang)
{
	double local_c;
	local_c = _nj_screen_.w;
	local_c = local_c / (njTan((int)(ang / 2)) * 2.0);
	_nj_screen_.dist = (float)local_c;
}
