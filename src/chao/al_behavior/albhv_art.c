#include "decls.h"
extern long nbRakugaki;

// STUB: SADX 0x00452460
void ALO_RakugakiExecutor(struct task *tp)
{
}

// FUNCTION: SADX 0x00452660
void ALO_RakugakiDestructor(struct task *tp)
{
	nbRakugaki--;
}
