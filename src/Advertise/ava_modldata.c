#include "decls.h"
extern struct NJS_ACTION **___SONIC_ACTIONS;
extern struct NJS_ACTION **___KNUCKLES_ACTIONS;
extern struct NJS_ACTION **___BIG_ACTIONS;
extern struct PL_ACTION sonic_action[];
extern struct PL_ACTION knuckles_action[];
extern struct PL_ACTION big_action[];

// FUNCTION: SADX 0x0059bcc0
void _advertise_prolog()
{
	sonic_action[75].actptr = ___SONIC_ACTIONS[100];
	sonic_action[76].actptr = ___SONIC_ACTIONS[101];
	knuckles_action[39].actptr = ___KNUCKLES_ACTIONS[40];
	knuckles_action[40].actptr = ___KNUCKLES_ACTIONS[41];
	big_action[50].actptr = ___BIG_ACTIONS[4];
	big_action[51].actptr = ___BIG_ACTIONS[4];
	big_action[52].actptr = ___BIG_ACTIONS[29];
	big_action[54].actptr = ___BIG_ACTIONS[30];
	big_action[53].actptr = big_action[54].actptr;
}
