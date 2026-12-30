#include "decls.h"
extern signed char chaos_event_flag;
extern signed char chaos_event_exit_flag;

// FUNCTION: SADX 0x008c5b80
void EvChaosInit()
{
	chaos_event_flag = 1;
	chaos_event_exit_flag = 0;
}

// FUNCTION: SADX 0x008c5ba0
void EvChaosExit()
{
	chaos_event_exit_flag = 1;
}
