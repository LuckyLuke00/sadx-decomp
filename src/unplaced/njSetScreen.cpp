#include "decls.h"
extern struct NJS_SCREEN _nj_screen_;

// FUNCTION: SADX 0x0067ee70
void njSetScreen(NJS_SCREEN *s)
{
	_nj_screen_.dist = s->dist;
	_nj_screen_.cx = s->cx;
	_nj_screen_.cy = s->cy;
}
