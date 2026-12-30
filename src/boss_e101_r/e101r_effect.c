#include "decls.h"

// GLOBAL: SADX 0x02c0eb88
static struct CRUSHLIGHT_DATA cl_data;

void nozzleListDisp(struct task *pTask);
void CreateBomb(struct NJS_POINT3 *pos, float scl);
void nozzleListDisp(struct task *pTask);
void CreateBomb(struct NJS_POINT3 *, float);
extern "C" int rand(void);
static void exec_Lightning(struct task *pTask);
struct GHPARTICLE_INFO {
	float fFriction;
	float fGravity;
};
void nozzleListDisp(struct task *pTask);
extern struct task *pFlickPartControlTask;
void nozzleListDisp(struct task *pTask);
struct GHPARTICLE;
extern struct task *pWaveAccumePartControlTask;
extern struct task *pTaskNozzleLight;

// STUB: SADX 0x0070dab0
static void exec_Lightning(struct task *pTask)
{
}

// FUNCTION: SADX 0x0070dbc0
void E101R_Lightning(struct NJS_POINT3 *pPos)
{
	struct task *var1;
	struct taskwk *var2;
	var1 = CreateElementalTask(2, 4, exec_Lightning);
	if (var1 != 0)
	{
		var2 = var1->twp;
		var2->wtimer = 0x3c;
		var2->value.ptr = pPos;
	}
}

// STUB: SADX 0x0070dbf0
void E101R_Spark(struct NJS_POINT3 *pPos, float fRange)
{
}

// FUNCTION: SADX 0x0070de30
void E101R_CrushLight(struct NJS_POINT3 *pPos, float fLength)
{
	cl_data.angMaxSpd = 0x36;
	cl_data.fLength = fLength;
	CreateCrushLight(pPos, &cl_data);
}

// FUNCTION: SADX 0x0070de60
void E101R_Bomb(struct NJS_POINT3 *pPos, float fRadius)
{
	struct NJS_POINT3 pos;
	float local_18;

	pos.x = pPos->x;
	pos.y = pPos->y;
	pos.z = pPos->z;
	local_18 = (float)(rand() * 3.0517578125e-05);
	pos.x += fRadius * local_18 * 2.0 - fRadius;
	local_18 = (float)(rand() * 3.0517578125e-05);
	pos.y += fRadius * local_18 * 2.0 - fRadius;
	local_18 = (float)(rand() * 3.0517578125e-05);
	pos.z += fRadius * local_18 * 2.0 - fRadius;
	local_18 = (float)(rand() * 3.0517578125e-05);
	local_18 = local_18 * 0.4f + 0.3f;
	CreateBomb(&pos, local_18);
}

// STUB: SADX 0x0070df60
long moveWaveAccume(struct GHPARTICLE *pPart, struct GHPARTICLE_INFO *pInfo, struct GHSPRITE_ANIM_TABLE *pAnimTable)
{
	return (long)0;
}

// FUNCTION: SADX 0x0070dff0
void E101R_EfWaveAccumeInit()
{
	struct GHPARTICLE_INFO info;
	ghSpriteAnimTableInit(&_texlist_e101r, &animtable_waveaccume[0], 0);
	info.fFriction = 0.03f;
	info.fGravity = 0.0f;
	pWaveAccumePartControlTask = ghParticleControlSet(0x64, &info, &animtable_waveaccume[0], moveWaveAccume);
}

// FUNCTION: SADX 0x0070e040
void E101R_EfWaveAccumeExit()
{
	if (pWaveAccumePartControlTask)
	{
		FreeTask(pWaveAccumePartControlTask);
	}
}

// STUB: SADX 0x0070e240
void nozzleListDisp(struct task *pTask)
{
}

// STUB: SADX 0x0070e320
void nozzleListExec(struct task *pTask)
{
}

// FUNCTION: SADX 0x0070e510
void E101R_NozzleLightExit()
{
	if (pTaskNozzleLight)
	{
		FreeTask(pTaskNozzleLight);
		pTaskNozzleLight = 0;
	}
}

// FUNCTION: SADX 0x0070e530
void E101R_NozzleSetMode(enum NOZZLE_MODE mode)
{
	if (pTaskNozzleLight != NULL)
	{
		*(int *)((char *)pTaskNozzleLight->awp + 0x10) = mode;
	}
}

// STUB: SADX 0x0070e550
void E101R_EfShotFlickPart(struct NJS_POINT3 *pPos)
{
}

// FUNCTION: SADX 0x0070e650
void E101R_EfShotFlickInit()
{
	struct GHPARTICLE_INFO local_c;
	ghSpriteAnimTableInit(&_texlist_e101r, &animtable_flick[0], 0);
	ghSpriteAnimTableInit(&_texlist_e101r, &animtable_flick_part[0], 0);
	local_c.fFriction = 0.03f;
	local_c.fGravity = 0.0f;
	pFlickPartControlTask = ghParticleControlSet(0x14, &local_c, &animtable_flick_part[0], 0);
}

// FUNCTION: SADX 0x0070e6b0
void E101R_EfShotFlickExit()
{
	if (pFlickPartControlTask)
	{
		FreeTask(pFlickPartControlTask);
	}
}
