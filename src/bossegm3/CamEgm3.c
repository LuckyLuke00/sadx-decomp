#include "decls.h"
extern int DAT_060b9ffc;
extern long localmode;
extern int DAT_060b9ff4;
extern long quakereq;

// FUNCTION: SADX 0x006ccad0
void egm3CamInit()
{
	DAT_060b9ffc = 0;
	localmode = 0;
	DAT_060b9ff4 = 0;
	quakereq = 0;
}

// FUNCTION: SADX 0x006ccea0
void egm3EarthQuakeReq()
{
	quakereq = 1;
}

// STUB: SADX 0x006cceb0
void camEarthQuake()
{
}

// STUB: SADX 0x006cd550
void camWait(struct taskwk *ptwp, struct taskwk *etwp)
{
}

// STUB: SADX 0x006cd650
void camLaser1(struct taskwk *ptwp, struct taskwk *etwp)
{
}

// STUB: SADX 0x006cdc70
void CameraEgm3(struct _OBJ_CAMERAPARAM *pParam)
{
}
