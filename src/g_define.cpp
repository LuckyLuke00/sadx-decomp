#include "decls.h"
#include "advertise.h"
void FUN_00401040();
void FUN_00401770();
void FUN_00401ae0();
void FUN_00401fd0();
void FUN_00402440();
void FUN_004027b0();
void FUN_00402d00();
extern int DAT_06299468;

extern void* DAT_060ee7d0;
extern void* DAT_06298cec;
extern void* DAT_060eea80;
extern void* DAT_06276c40;
extern void* DAT_06274ae4;
extern void* DAT_06276c28;

// FUNCTION: SADX 0x00402aa0
void LoadBosschaos0models(void *param)
{
	void* var1 = DAT_060ee7d0 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->FUN_004035e0(std::string("bosschaos0models"));
	if (var1 != 0)
	{
		DAT_06298cec = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->GetFuncAddress(DAT_060ee7d0, "___LANDTABLEBOSSCHAOS0");
		DAT_060eea80 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->GetFuncAddress(DAT_060ee7d0, "___BOSSCHAOS0LAND_OBJECTS");
		DAT_06276c40 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->GetFuncAddress(DAT_060ee7d0, "___BOSSCHAOS0_OBJECTS");
		DAT_06274ae4 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->GetFuncAddress(DAT_060ee7d0, "___BOSSCHAOS0_ACTIONS");
		DAT_06276c28 = UNKNOWN_SINGLETON_SUBJECT_MACRO(DAT_0629c338)->GetFuncAddress(DAT_060ee7d0, "___BOSSCHAOS0_TEXLISTS");
	}
}

// FUNCTION: SADX 0x00402cd0
void LoadModules(void *param)
{
	FUN_00401040();
	FUN_00401770();
	FUN_00401ae0();
	FUN_00401fd0();
	FUN_00402440();
	FUN_004027b0();
	LoadBosschaos0models(param);
}

// FUNCTION: SADX 0x00402db0
int FUN_00402db0()
{
	FUN_00402d00();
	return (int)&DAT_06299468;
}
