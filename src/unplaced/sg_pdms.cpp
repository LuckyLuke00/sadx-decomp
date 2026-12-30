#include "decls.h"
extern int _sg_pdms_button_;

// FUNCTION: SADX 0x00432430
int *pdMouseGetButton(int port)
{
	return &_sg_pdms_button_ + port * 6;
}

// STUB: SADX 0x00432450
int *pdMouseGetAxis(int port)
{
	return (int *)0;
}
