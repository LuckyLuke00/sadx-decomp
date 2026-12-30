#include "decls.h"
extern float CamSpdAvrg;
extern struct NJS_POINT3 CamOfs;

// FUNCTION: SADX 0x006c3eb0
void SetCamEgm1Flying()
{
	CamOfs.x = 0.0;
	CamOfs.y = 10.0;
	CamOfs.z = 40.0;
	CamSpdAvrg = 4.0;
}

// FUNCTION: SADX 0x006c3ee0
void SetCamEgm1Attack()
{
	CamOfs.x = 0.0f;
	CamOfs.y = 40.0f;
	CamOfs.z = 100.0f;
	CamSpdAvrg = 1.0f;
}

// FUNCTION: SADX 0x006c3f10
void SetCamEgm1SpdSlowFlying()
{
	CamOfs.x = 0.0f;
	CamOfs.y = 10.0f;
	CamOfs.z = 40.0f;
	CamSpdAvrg = 1.0f;
}

// FUNCTION: SADX 0x006c3f40
void SetCamEgm1SpdFastFlying()
{
	CamOfs.x = 0.0;
	CamOfs.y = 10.0;
	CamOfs.z = 40.0;
	CamSpdAvrg = 100.0;
}

// STUB: SADX 0x006c3f70
void SetCamPrmAlways(struct task *tp)
{
}
