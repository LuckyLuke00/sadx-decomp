#include "decls.h"

// GLOBAL: SADX 0x02bc0a18
struct NJS_POINT3 *pScale_E101[1];
// GLOBAL: SADX 0x02bc0a1c
struct ___stcClip *pClipSky_E101[1];
// GLOBAL: SADX 0x02bc0a20
struct ___stcClip *pClipMap_E101[1];
// GLOBAL: SADX 0x02bc0a24
struct ___stcFog *pFogTable_E101[1];
extern struct ___stcFog gFog;
extern struct ___stcClip gClipMap;
extern struct NJS_POINT3 gSkyScale;
extern struct ___stcClip gClipSky;
extern int ClipLevel;
void SetFreeCameraMode(long sw);
void SetE101(void);
struct task *ADXTaskInit(void);
void BGM_Play(int no);
int EV_CheckCansel(void);

// FUNCTION: SADX 0x0067fa10
static void RdBossEnd(struct task *tp)
{
	___njFogDisable();
}

// FUNCTION: SADX 0x00705160
void FUN_00705160()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_E101[local_8][ClipLevel];
	gClipSky = pClipSky_E101[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_E101[local_8][ClipLevel];
	gSkyScale = pScale_E101[local_8][ClipLevel];
}

// FUNCTION: SADX 0x00705210
void Rd_E101(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	SetFreeCameraMode(0);
	switch (local_8->mode)
	{
	case 0:
		tp->dest = RdBossEnd;
		++local_8->mode;
	case 1:
		if (EV_CheckCansel() != 1)
			++local_8->mode;
		break;
	case 2:
		FUN_00705160();
		SetE101();
		ADXTaskInit();
		BGM_Play(11);
		++local_8->mode;
		break;
	}
}
