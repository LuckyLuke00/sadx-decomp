#include "decls.h"
extern struct CMoviePolyWork *CMoviePoly_gWorkP;

// STUB: SADX 0x0061f920
void saito_initX(struct CMoviePolyTag *tagp)
{
}

// FUNCTION: SADX 0x0061fb00
void saito_exit()
{
	syFree(CMoviePoly_gWorkP);
}
