#include "decls.h"
extern long nbEntryC;
extern struct chao_colliwk *object_entry_list;

// FUNCTION: SADX 0x00493700
struct chao_colliwk *AL_GetObjectEntryList()
{
	return object_entry_list;
}

// FUNCTION: SADX 0x00493710
long AL_GetChaoEntryNum()
{
	return nbEntryC;
}

// STUB: SADX 0x00493720
struct chao_colliwk *AL_IsHitCC(struct taskwk *twp, struct alifewk *awp, long num)
{
	return (struct chao_colliwk *)0;
}
