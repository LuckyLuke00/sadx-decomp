#include "decls.h"

// STUB: SADX 0x005de820
float FUN_005de820(float *param_1, float *param_2)
{
	return (float)0;
}

// FUNCTION: SADX 0x005de880
void PathworkSeeingPath(struct task *tp)
{
	float local_30g;
	struct NJS_POINT3 v;
	int local_1cp;
	int local_18o;
	struct taskwk *local_14s;
	struct pathtag *local_10l;
	unsigned char local_9h;
	struct taskwk *local_8g;

	local_14s = tp->twp;
	local_10l = (struct pathtag *)local_14s->value.l;
	switch (local_14s->mode)
	{
	case 0:
		local_14s->btimer = 0;
		local_14s->counter.w[1] = 0x3c;
		local_14s->counter.w[0] = 0x3c;
		local_14s->pos.x = local_10l->tblhead->xpos;
		local_14s->scl.x = local_14s->pos.x;
		local_14s->pos.y = local_10l->tblhead->ypos;
		local_14s->scl.y = local_14s->pos.y;
		local_14s->pos.z = local_10l->tblhead->zpos;
		local_14s->scl.z = local_14s->pos.z;
		for (local_18o = 0; local_18o < local_10l->points; local_18o++)
		{
			if (local_10l->tblhead[local_18o].xpos > local_14s->scl.x)
			{
				local_14s->scl.x = local_10l->tblhead[local_18o].xpos;
			}
			if (local_10l->tblhead[local_18o].ypos > local_14s->scl.y)
			{
				local_14s->scl.y = local_10l->tblhead[local_18o].ypos;
			}
			if (local_10l->tblhead[local_18o].zpos > local_14s->scl.z)
			{
				local_14s->scl.z = local_10l->tblhead[local_18o].zpos;
			}
			if (local_10l->tblhead[local_18o].xpos < local_14s->pos.x)
			{
				local_14s->pos.x = local_10l->tblhead[local_18o].xpos;
			}
			if (local_10l->tblhead[local_18o].ypos < local_14s->pos.y)
			{
				local_14s->pos.y = local_10l->tblhead[local_18o].ypos;
			}
			if (local_10l->tblhead[local_18o].zpos < local_14s->pos.z)
			{
				local_14s->pos.z = local_10l->tblhead[local_18o].zpos;
			}
		}
		local_14s->scl.x += 40.0f;
		local_14s->scl.y += 40.0f;
		local_14s->scl.z += 40.0f;
		local_14s->pos.x -= 40.0f;
		local_14s->pos.y -= 40.0f;
		local_14s->pos.z -= 40.0f;
		local_14s->mode = 1;
		break;
	case 1:
		if ((ssStageNumber << 8 | ssActNumber) != local_14s->timer.w[0])
		{
			FreeTask(tp);
			break;
		}
		for (local_9h = 0; local_9h < 2; local_9h++)
		{
			local_8g = playertwp[local_9h];
			if (local_8g == 0)
			{
				continue;
			}
			if ((local_14s->btimer & 1 << local_9h) == 0)
			{
				if (++local_14s->counter.w[local_9h] < 0x3c)
				{
					continue;
				}
				local_14s->counter.w[local_9h] = 0x3c;
				if (local_8g->pos.x > local_14s->scl.x)
				{
					continue;
				}
				if (local_8g->pos.y > local_14s->scl.y)
				{
					continue;
				}
				if (local_8g->pos.z > local_14s->scl.z)
				{
					continue;
				}
				if (local_8g->pos.x < local_14s->pos.x)
				{
					continue;
				}
				if (local_8g->pos.y < local_14s->pos.y)
				{
					continue;
				}
				if (local_8g->pos.z < local_14s->pos.z)
				{
					continue;
				}
				for (local_1cp = 0; local_1cp < local_10l->points - 1; local_1cp++)
				{
					v.x = local_10l->tblhead[local_1cp].xpos;
					v.y = local_10l->tblhead[local_1cp].ypos;
					v.z = local_10l->tblhead[local_1cp].zpos;
					njSubVector(&v, &local_8g->pos);
					local_30g = njScalor(&v);
					if (local_30g < 40.0f)
					{
						break;
					}
				}
				if (local_1cp >= local_10l->points - 1)
				{
					continue;
				}
				RunWithSeeingPathP(local_9h, local_10l);
				local_14s->btimer |= 1 << local_9h;
			}
			else if ((local_8g->flag & 0x2000) == 0)
			{
				local_14s->counter.w[local_9h] = 0;
				local_14s->btimer &= ~(1 << local_9h);
			}
		}
	}
}

// FUNCTION: SADX 0x005ded90
void PathworkGoWithHangingDownFromBars(struct task *tp)
{
	float local_2c;
	struct NJS_POINT3 v;
	int local_18o;
	struct taskwk *local_14s;
	struct pathtag *local_10l;
	struct taskwk *local_ci;
	int local_8g;

	local_14s = tp->twp;
	local_10l = (struct pathtag *)local_14s->value.l;
	switch (local_14s->mode)
	{
	case 0:
		local_14s->btimer = 0;
		local_14s->counter.w[1] = 0x1e;
		local_14s->counter.w[0] = 0x1e;
		local_14s->pos.x = local_10l->tblhead->xpos;
		local_14s->scl.x = local_14s->pos.x;
		local_14s->pos.y = local_10l->tblhead->ypos;
		local_14s->scl.y = local_14s->pos.y;
		local_14s->pos.z = local_10l->tblhead->zpos;
		local_14s->scl.z = local_14s->pos.z;
		for (local_8g = 0; local_8g < local_10l->points; local_8g++)
		{
			if (local_10l->tblhead[local_8g].xpos > local_14s->scl.x)
			{
				local_14s->scl.x = local_10l->tblhead[local_8g].xpos;
			}
			if (local_10l->tblhead[local_8g].ypos > local_14s->scl.y)
			{
				local_14s->scl.y = local_10l->tblhead[local_8g].ypos;
			}
			if (local_10l->tblhead[local_8g].zpos > local_14s->scl.z)
			{
				local_14s->scl.z = local_10l->tblhead[local_8g].zpos;
			}
			if (local_10l->tblhead[local_8g].xpos < local_14s->pos.x)
			{
				local_14s->pos.x = local_10l->tblhead[local_8g].xpos;
			}
			if (local_10l->tblhead[local_8g].ypos < local_14s->pos.y)
			{
				local_14s->pos.y = local_10l->tblhead[local_8g].ypos;
			}
			if (local_10l->tblhead[local_8g].zpos < local_14s->pos.z)
			{
				local_14s->pos.z = local_10l->tblhead[local_8g].zpos;
			}
		}
		local_14s->scl.x += 10.0f;
		local_14s->scl.y += 10.0f;
		local_14s->scl.z += 10.0f;
		local_14s->pos.x -= 10.0f;
		local_14s->pos.y -= 10.0f;
		local_14s->pos.z -= 10.0f;
		local_14s->mode = 1;
		break;
	case 1:
		if ((ssStageNumber << 8 | ssActNumber) != local_14s->timer.w[0])
		{
			FreeTask(tp);
			break;
		}
		for (local_8g = 0; local_8g < 2; local_8g++)
		{
			local_ci = playertwp[local_8g];
			if (local_ci == 0)
			{
				continue;
			}
			if ((local_14s->btimer & 1 << local_8g) == 0)
			{
				if (++local_14s->counter.w[local_8g] < 0x1e)
				{
					continue;
				}
				local_14s->counter.w[local_8g] = 0x1e;
				if (local_ci->pos.x > local_14s->scl.x)
				{
					continue;
				}
				if (local_ci->pos.y > local_14s->scl.y)
				{
					continue;
				}
				if (local_ci->pos.z > local_14s->scl.z)
				{
					continue;
				}
				if (local_ci->pos.x < local_14s->pos.x)
				{
					continue;
				}
				if (local_ci->pos.y < local_14s->pos.y)
				{
					continue;
				}
				if (local_ci->pos.z < local_14s->pos.z)
				{
					continue;
				}
				for (local_18o = 0; local_18o < local_10l->points; local_18o++)
				{
					v.x = local_10l->tblhead[local_18o].xpos;
					v.y = local_10l->tblhead[local_18o].ypos;
					v.z = local_10l->tblhead[local_18o].zpos;
					njSubVector(&v, &local_ci->pos);
					local_2c = njScalor(&v);
					if (local_2c < 10.0f)
					{
						break;
					}
				}
				if (local_18o >= local_10l->points)
				{
					continue;
				}
				HangDownFromPathP((unsigned char)local_8g, local_10l, local_18o);
				local_14s->btimer |= 1 << local_8g;
			}
			else if ((local_ci->flag & 0x2000) == 0)
			{
				local_14s->counter.w[local_8g] = 0;
				local_14s->btimer &= ~(1 << local_8g);
			}
		}
	}
}

// FUNCTION: SADX 0x005df800
void PathworkCameraTube(struct task *tp)
{
	tp->twp->smode = 0;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005df820
void InitPathworkCamera(struct task *tp)
{
	struct taskwk *local_14;
	void *local_10;
	struct PATHCAMERA1WORK *local_ci;
	long local_8g;

	local_14 = tp->twp;
	local_10 = (void *)local_14->value.l;
	local_ci = pathcamera1works[local_14->smode];
	local_14->btimer = 0;
	local_14->counter.w[1] = 0x3c;
	local_14->counter.w[0] = 0x3c;
	local_14->pos.x = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_ci->nTopPathGap * 0x14 + 8);
	local_14->scl.x = local_14->pos.x;
	local_14->pos.y = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_ci->nTopPathGap * 0x14 + 0xc);
	local_14->scl.y = local_14->pos.y;
	local_14->pos.z = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_ci->nTopPathGap * 0x14 + 0x10);
	local_14->scl.z = local_14->pos.z;
	for (local_8g = local_ci->nTopPathGap; local_8g < *(unsigned short *)((char *)local_10 + 2) - local_ci->nBottomPathGap; local_8g++)
	{
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 8) > local_14->scl.x)
		{
			local_14->scl.x = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 8);
		}
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0xc) > local_14->scl.y)
		{
			local_14->scl.y = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0xc);
		}
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0x10) > local_14->scl.z)
		{
			local_14->scl.z = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0x10);
		}
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 8) < local_14->pos.x)
		{
			local_14->pos.x = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 8);
		}
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0xc) < local_14->pos.y)
		{
			local_14->pos.y = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0xc);
		}
		if (*(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0x10) < local_14->pos.z)
		{
			local_14->pos.z = *(float *)((char *)*(int *)((char *)local_10 + 8) + local_8g * 0x14 + 0x10);
		}
	}
	local_14->scl.x += 50.0f;
	local_14->scl.y += 50.0f;
	local_14->scl.z += 50.0f;
	local_14->pos.x -= 50.0f;
	local_14->pos.y -= 50.0f;
	local_14->pos.z -= 50.0f;
	tp->exec = PathworkCamera;
}

// FUNCTION: SADX 0x005dfac0
void PathworkCamera(struct task *tp)
{
	float local_50;
	float local_4cg;
	struct NJS_POINT3 local_48;
	long local_3cl;
	float local_38i;
	float local_34m;
	long local_30g;
	struct NJS_POINT3 local_2c;
	long local_1cm;
	struct taskwk *local_18;
	struct pathtag *local_14;
	struct PATHCAMERA1WORK *local_10;
	struct taskwk *local_ci;
	int local_8g;

	local_18 = tp->twp;
	local_14 = (struct pathtag *)local_18->value.l;
	local_10 = pathcamera1works[local_18->smode];
	if ((ssStageNumber << 8 | ssActNumber) != local_18->timer.w[0])
	{
		FreeTask(tp);
		return;
	}
	for (local_8g = 0; local_8g < 2; local_8g++)
	{
		local_ci = playertwp[local_8g];
		if (local_ci == 0)
		{
			continue;
		}
		if ((local_18->btimer & 1 << local_8g) == 0)
		{
			local_34m = 0.0f;
			local_30g = 0;
			if (++local_18->counter.w[local_8g] < 0x3c)
			{
				continue;
			}
			if (IsCompulsionCamera() != 0 || IsEventCamera() != 0)
			{
				continue;
			}
			local_18->counter.w[local_8g] = 0x3c;
			if (local_18->scl.x + 50.0f < local_ci->pos.x)
			{
				continue;
			}
			if (local_18->scl.y + 50.0f < local_ci->pos.y)
			{
				continue;
			}
			if (local_18->scl.z + 50.0f < local_ci->pos.z)
			{
				continue;
			}
			if (local_18->pos.x - 50.0f > local_ci->pos.x)
			{
				continue;
			}
			if (local_18->pos.y - 50.0f > local_ci->pos.y)
			{
				continue;
			}
			if (local_18->pos.z - 50.0f > local_ci->pos.z)
			{
				continue;
			}
			for (local_1cm = local_10->nTopPathGap; local_1cm < local_14->points - local_10->nBottomPathGap; local_1cm++)
			{
				local_2c.x = local_14->tblhead[local_1cm].xpos;
				local_2c.y = local_14->tblhead[local_1cm].ypos;
				local_2c.z = local_14->tblhead[local_1cm].zpos;
				njSubVector(&local_2c, &local_ci->pos);
				local_38i = njScalor(&local_2c);
				if (local_38i < local_34m || local_1cm == local_10->nTopPathGap)
				{
					local_30g = local_1cm;
					local_34m = local_38i;
				}
			}
			if (local_34m > 50.0f)
			{
				continue;
			}
			local_10->pPathTag = local_14;
			camera_twp->counter.l = (unsigned long)local_10;
			CameraSetEventCameraFunc(PathCamera1, 0, 0);
			local_18->counter.w[local_8g] = 0;
			local_18->btimer |= 1 << local_8g;
		}
		else
		{
			if (IsCompulsionCamera() != 0 || IsEventCamera() == 0)
			{
				local_18->counter.w[local_8g] = 0;
				local_18->btimer &= ~(1 << local_8g);
				return;
			}
			if ((camera_twp->smode & 7) == 0)
			{
				if (++local_18->counter.w[local_8g] > 3)
				{
					local_18->counter.w[local_8g] = 3;
				}
				continue;
			}
			if (local_18->counter.w[local_8g] < 3 && (camera_twp->smode & 1) == 0)
			{
				continue;
			}
			if (!(local_18->scl.x + 90.0f < local_ci->pos.x) && !(local_18->scl.y + 90.0f < local_ci->pos.y) && !(local_18->scl.z + 90.0f < local_ci->pos.z) && !(local_18->pos.x - 90.0f > local_ci->pos.x) && !(local_18->pos.y - 90.0f > local_ci->pos.y) && !(local_18->pos.z - 90.0f > local_ci->pos.z))
			{
				local_4cg = 0.0f;
				for (local_3cl = local_10->nTopPathGap; local_3cl < local_14->points - local_10->nBottomPathGap; local_3cl++)
				{
					local_48.x = local_14->tblhead[local_3cl].xpos;
					local_48.y = local_14->tblhead[local_3cl].ypos;
					local_48.z = local_14->tblhead[local_3cl].zpos;
					njSubVector(&local_48, &local_ci->pos);
					local_50 = njScalor(&local_48);
					if (local_4cg < local_50)
					{
						local_4cg = local_50;
					}
				}
				if (local_4cg <= 90.0f)
				{
					continue;
				}
			}
			local_18->counter.w[local_8g] = 0;
			local_18->btimer &= ~(1 << local_8g);
			CameraReleaseEventCamera();
		}
	}
}

// FUNCTION: SADX 0x005e0010
void PathworkCameraYamacamera1(struct task *tp)
{
	tp->twp->smode = 1;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e0030
void PathworkCameraYamacamera2(struct task *tp)
{
	tp->twp->smode = 2;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e0050
void PathworkCameraYamacamera3(struct task *tp)
{
	tp->twp->smode = 3;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e0070
void PathworkCameraYamacamera4(struct task *tp)
{
	tp->twp->smode = 4;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e0090
void PathworkCameraYamacamera5(struct task *tp)
{
	tp->twp->smode = 5;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e00b0
void PathworkCameraYamacamera6(struct task *tp)
{
	tp->twp->smode = 6;
	InitPathworkCamera(tp);
}

// FUNCTION: SADX 0x005e00d0
void PathworkCameraYE3(struct task *tp)
{
	tp->twp->smode = 9;
	InitPathworkCamera(tp);
}
