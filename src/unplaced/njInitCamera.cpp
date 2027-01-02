#include "decls.h"

// FUNCTION: SADX 0x004259f0
void njInitCamera(NJS_CAMERA *c)
{
	c->px = 0.0f;
	c->py = 0.0f;
	c->pz = 0.0f;
	c->vx = 0.0f;
	c->vy = 0.0f;
	c->vz = -1.0f;
	c->roll = 0;
	c->ang = 0x2aaa;
	c->n_clip = -1.0f;
	c->f_clip = -60000.0f;
	c->lx.x = 1.0f;
	c->lx.y = 0.0f;
	c->lx.z = 0.0f;
	c->ly.x = 0.0f;
	c->ly.y = 1.0f;
	c->ly.z = 0.0f;
}
