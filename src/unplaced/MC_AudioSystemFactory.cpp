#include "decls.h"
#include "../advertise.h"
void FUN_00924940(void *param_1);
struct FUN_00924db0_0;
struct FUN_00924ae0_0 * __fastcall FUN_00924b10(struct FUN_00924ae0_0 *param_1, int param_2);
struct FUN_00924ae0_0;

// STUB: SADX 0x009247c0
void Magic::MEDIA::MC_AudioSystemFactory::Destroy(Magic::MEDIA::MC_AudioSystem* param_1)
{
}

// STUB: SADX 0x009247e0
Magic::MEDIA::MC_AudioSystem* Magic::MEDIA::MC_AudioSystemFactory::Create(AudioSystemType param_1, const AudioSystemParam* param_2)
{
	return 0;
}

// STUB: SADX 0x00924840
int FUN_00924840(int param_1)
{
	return (int)0;
}

// STUB: SADX 0x00924860
int FUN_00924860(int param_1)
{
	return (int)0;
}

// STUB: SADX 0x00924870
void FUN_00924870(void *param_1)
{
}

// STUB: SADX 0x00924940
void FUN_00924940(void *param_1)
{
}

// STUB: SADX 0x00924980
void FUN_00924980(float *param_1, float param_2)
{
}

// STUB: SADX 0x00924ae0
void __fastcall FUN_00924ae0(FUN_00924ae0_0 *param_1, int param_2)
{
}

// STUB: SADX 0x00924b10
struct FUN_00924ae0_0 * __fastcall FUN_00924b10(struct FUN_00924ae0_0 *param_1, int param_2)
{
	return (struct FUN_00924ae0_0 *)0;
}

// STUB: SADX 0x00924b40
int __fastcall FUN_00924b40(struct FUN_00924ae0_0 *param_1)
{
	return (int)0;
}

// STUB: SADX 0x00924d50
int __fastcall FUN_00924d50(int *param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00924db0
int __fastcall FUN_00924db0(FUN_00924db0_0 *param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00924e70
void __fastcall FUN_00924e70(int param_1, int param_2)
{
}

// FUNCTION: SADX 0x00924eb0
char __fastcall FUN_00924eb0(int param_1)
{
	return *(char *)(param_1 + 0xb8);
}

// FUNCTION: SADX 0x00924ec0
void __fastcall FUN_00924ec0(int param_1)
{
	int var1 = *(int *)(param_1 + 8);
	if (var1 != 0)
	{
		(*(void (__stdcall **)(int))(*(int *)var1 + 0x20))(var1);
	}
	*(int *)(param_1 + 8) = 0;
}
