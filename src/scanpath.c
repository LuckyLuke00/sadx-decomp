#include "decls.h"
#include "___now/___draw.h"
void SetPathWork();
struct pathtag;
struct pathinfo;
struct pathtbl;
void CalcPNNPntParam(struct pathtag *tag, struct pathinfo *pi, long pnmb, struct pathtbl *pt);
extern short ssStageNumber;
extern short ssActNumber;

// FUNCTION: SADX 0x0056fd90
unsigned long InitPathWork()
{
	struct task *local_8g;
	struct taskwk *local_cg;

	local_8g = CreateElementalTask(2, 2, ManagePathWork);
	if (local_8g != 0)
	{
		local_cg = local_8g->twp;
		local_cg->timer.w[0] = (ssStageNumber << 8) | ssActNumber;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0056fde0
void ManagePathWork(struct task *tp)
{
	struct taskwk *local_8g = tp->twp;
	unsigned short local_cg;
	switch (local_8g->mode)
	{
	case 0:
		SetPathWork();
		local_8g->mode = 1;
		break;
	case 1:
		local_cg = (ssStageNumber << 8) | ssActNumber;
		if (local_8g->timer.w[0] != local_cg)
		{
			SetPathWork();
			local_8g->timer.w[0] = local_cg;
		}
		break;
	}
}

// FUNCTION: SADX 0x0056fe50
void SetPathWork()
{
	struct pathtag **local_1c;
	struct task *local_18;
	unsigned short local_14;
	struct pathgrp *local_10;
	void *local_ci;
	struct taskwk *local_8g;

	local_10 = pathgrp_tbl;
	for (local_14 = ssStageNumber << 8 | ssActNumber; ; local_10++)
	{
		if (local_10->wanmb == local_14)
		{
			break;
		}
		if (local_10->wanmb == 0xffff)
		{
			return;
		}
	}
	for (local_1c = local_10->tags; *local_1c != 0; local_1c++)
	{
		local_ci = *local_1c;
		if (*(int *)((char *)local_ci + 0xc) != 0)
		{
			local_18 = CreateElementalTask(2, 2, (void (*)(struct task *))*(int *)((char *)local_ci + 0xc));
			if (local_18 != 0)
			{
				local_8g = local_18->twp;
				local_8g->value.l = (long)local_ci;
				local_8g->timer.w[0] = local_14;
			}
		}
	}
}

// FUNCTION: SADX 0x0056ff10
long GetStatusOnPath(struct pathtag *tag, struct pathinfo *pi)
{
	float local_50;
	struct NJS_POINT3 tonext;
	struct pathtbl local_40g[2];
	float local_14k;
	struct pathtbl *local_10l;
	float local_ci;
	int local_8g;

	switch (tag->pathtype)
	{
	case 0:
		if (pi->onpathpos < 0.0f || pi->onpathpos / 1000.0f > tag->totallen / 1000.0f)
		{
			return 0;
		}
		break;
	case 1:
		pi->onpathpos = GetFloatMod(pi->onpathpos, tag->totallen);
	}
	local_8g = 0;
	local_ci = 0.0f;
	for (local_10l = tag->tblhead; local_8g < tag->points; local_8g++, local_ci += local_14k, local_10l++)
	{
		if (local_10l->length == 0.0f)
		{
			local_14k = 1.0f;
		}
		else
		{
			local_14k = local_10l->length;
		}
		if (local_ci + local_14k > pi->onpathpos)
		{
			break;
		}
	}
	CalcPNNPntParam(tag, pi, local_8g, local_40g);
	local_50 = (pi->onpathpos - local_ci) / local_14k;
	pi->slangx = local_10l->slangx;
	pi->slangz = local_10l->slangz;
	pi->slangax = local_40g[0].slangx + (int)(SubAngle(local_40g[0].slangx, local_40g[1].slangx) * local_50);
	pi->slangaz = local_40g[0].slangz + (int)(SubAngle(local_40g[0].slangz, local_40g[1].slangz) * local_50);
	tonext.x = local_40g[1].xpos - local_40g[0].xpos;
	tonext.y = local_40g[1].ypos - local_40g[0].ypos;
	tonext.z = local_40g[1].zpos - local_40g[0].zpos;
	pi->xpos = tonext.x * local_50 + local_40g[0].xpos;
	pi->ypos = tonext.y * local_50 + local_40g[0].ypos;
	pi->zpos = tonext.z * local_50 + local_40g[0].zpos;
	pi->pos.x = pi->xpos;
	pi->pos.y = pi->ypos;
	pi->pos.z = pi->zpos;
	pi->normal.x = -njSin(pi->slangz) * njCos(pi->slangx);
	pi->normal.y = njCos(pi->slangz) * njCos(pi->slangx);
	pi->normal.z = njSin(pi->slangx);
	pi->normala.x = -njSin(pi->slangaz) * njCos(pi->slangax);
	pi->normala.y = njCos(pi->slangaz) * njCos(pi->slangax);
	pi->normala.z = njSin(pi->slangax);
	___njUnitVector(&tonext);
	pi->front = tonext;
	return 1;
}

// FUNCTION: SADX 0x00570230
void CalcPNNPntParam(struct pathtag *tag, struct pathinfo *pi, long pnmb, struct pathtbl *pt)
{
	int local_4cg;
	int local_48;
	struct pathtbl local_44;
	struct pathtbl local_30;
	struct pathtbl local_1ch;

	local_30 = tag->tblhead[pnmb];
	local_4cg = pnmb - 1;
	local_48 = pnmb + 1;
	switch (tag->pathtype)
	{
	case 0:
		if (local_4cg < 0)
		{
			local_4cg = 0;
		}
		else if (local_48 >= tag->points)
		{
			local_48 = tag->points - 1;
		}
		break;
	case 1:
		if (local_4cg < 0)
		{
			local_4cg = tag->points - 1;
			break;
		}
		if (local_48 >= tag->points)
		{
			local_48 = 0;
		}
	}
	local_44 = tag->tblhead[local_4cg];
	local_1ch = tag->tblhead[local_48];
	pt->slangx = local_44.slangx + (SubAngle(local_44.slangx, local_30.slangx) >> 1);
	pt->slangz = local_44.slangz + (SubAngle(local_44.slangz, local_30.slangz) >> 1);
	pt->xpos = local_30.xpos;
	pt->ypos = local_30.ypos;
	pt->zpos = local_30.zpos;
	pt[1].slangx = local_30.slangx + (SubAngle(local_30.slangx, local_1ch.slangx) >> 1);
	pt[1].slangz = local_30.slangz + (SubAngle(local_30.slangz, local_1ch.slangz) >> 1);
	pt[1].xpos = local_1ch.xpos;
	pt[1].ypos = local_1ch.ypos;
	pt[1].zpos = local_1ch.zpos;
}

// STUB: SADX 0x00570410
long SCPathOnposToPntnmb(struct pathtag *tag, float onpos, unsigned long *pntnmb)
{
	return (long)0;
}

// FUNCTION: SADX 0x00570480
long SCPathPntnmbToOnpos(struct pathtag *tag, unsigned long pntnmb, float *onpos)
{
	float local_8g;
	struct pathtbl *local_10;
	int local_cj;

	if (pntnmb >= tag->points)
	{
		return 0;
	}
	local_8g = 0.0f;
	local_10 = tag->tblhead;
	for (local_cj = 0; local_cj < pntnmb; local_cj++)
	{
		local_10 = (struct pathtbl *)((char *)local_10 + 0x14);
		local_8g += local_10->length;
	}
	*onpos = local_8g;
	return 1;
}

// FUNCTION: SADX 0x005704f0
float SCPathPntNearToOnpos(struct pathtag *tag, struct NJS_POINT3 *pnt, struct NJS_POINT3 *onpnt3, float *onpos)
{
	float local_4cg;
	struct NJS_POINT3 local_48w;
	float local_3c;
	float local_38o;
	struct NJS_POINT3 local_34q;
	float *local_24;
	int local_20;
	struct NJS_POINT3 *local_1c;
	int local_18;
	float local_14;
	struct pathtbl *local_10;
	float local_ci;
	float local_8g;

	local_8g = 0.0f;
	local_14 = 0.0f;
	local_10 = tag->tblhead;
	local_18 = 1 - tag->pathtype;
	for (local_20 = tag->points; local_20 > local_18; local_20--)
	{
		local_ci = local_10->length;
		local_1c = (struct NJS_POINT3 *)&local_10->xpos;
		local_10++;
		if (local_20 != 1)
		{
			local_24 = &local_10->xpos;
		}
		else
		{
			local_24 = &tag->tblhead->xpos;
		}
		if (local_14 == 0.0f)
		{
			local_8g = DistanceP2SegL(pnt, local_1c, (struct NJS_POINT3 *)local_24, &local_34q);
			if (onpnt3 != 0)
			{
				*onpnt3 = local_34q;
			}
			if (onpos != 0)
			{
				local_38o = njSqrt((local_1c->x - local_34q.x) * (local_1c->x - local_34q.x) + (local_1c->y - local_34q.y) * (local_1c->y - local_34q.y) + (local_1c->z - local_34q.z) * (local_1c->z - local_34q.z)) / local_ci;
				*onpos = local_38o * local_ci + local_14;
			}
		}
		else
		{
			local_3c = DistanceP2SegL(pnt, local_1c, (struct NJS_POINT3 *)local_24, &local_48w);
			if (local_3c < local_8g)
			{
				local_8g = local_3c;
				if (onpnt3 != 0)
				{
					*onpnt3 = local_48w;
				}
				if (onpos != 0)
				{
					local_4cg = njSqrt((local_1c->x - local_48w.x) * (local_1c->x - local_48w.x) + (local_1c->y - local_48w.y) * (local_1c->y - local_48w.y) + (local_1c->z - local_48w.z) * (local_1c->z - local_48w.z)) / local_ci;
					*onpos = local_4cg * local_ci + local_14;
				}
			}
		}
		local_14 += local_ci;
	}
	return local_8g;
}
