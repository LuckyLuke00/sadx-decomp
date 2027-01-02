#include "decls.h"
#include <math.h>
#include "___now/___draw.h"
#include <stdlib.h>
extern struct NJS_POINT3 DAT_026791b4[8];
extern "C" int rand(void);
extern int DAT_05a7bb54;
void FUN_005e4370(struct enemywk *param_1);
void FUN_0067d2d0(float *param_1, float param_2, float param_3, float param_4);
void FUN_005e4370(struct enemywk *param_1);
void EnemyBaneDraw(struct taskwk *twp);
void EnemyBaneDisplayer(struct task *tp);
void FUN_005e2cc0(struct taskwk *param_1, struct enemywk *param_2);

// FUNCTION: SADX 0x005e28c0
struct enemywk *EnemyInitialize(struct task *tp, struct taskwk *twp)
{
	struct enemywk *local_8g;

	local_8g = (struct enemywk *)CAlloc(1, 0x23c);
	if (local_8g == 0)
	{
		FreeTask(tp);
		return 0;
	}
	tp->mwp = (struct motionwk *)local_8g;
	local_8g->home = twp->pos;
	local_8g->colli_radius = 15.0f;
	local_8g->colli_center.y = 5.0f;
	local_8g->colli_top = 10.0f;
	local_8g->colli_bottom = -1.0f;
	local_8g->cliff_height = 50.0f;
	local_8g->bound_floor = 0.9f;
	local_8g->bound_friction = 0.8f;
	local_8g->bound_ceiling = 0.1f;
	local_8g->bound_side = 0.7f;
	local_8g->bound_add_angle = 0x400;
	local_8g->view_angle = 0x38e3;
	local_8g->view_range = 22500.0f;
	local_8g->hear_range = 1225.0f;
	local_8g->angy_spd = 0x100;
	local_8g->flag = local_8g->flag | 0x480;
	local_8g->flag = local_8g->flag & ~0x3000;
	return local_8g;
}

// FUNCTION: SADX 0x005e2a10
signed char EnemySearchPlayer(struct taskwk *twp, struct enemywk *ewp)
{
	long local_1c;
	float local_18;
	struct taskwk *local_14;
	signed char local_dg;
	int local_ci;
	long local_8g;

	for (local_dg = 0; local_dg < 2; local_dg++)
	{
		local_14 = playertwp[local_dg];
		if (local_14 != 0)
		{
			local_18 = (local_14->pos.x - twp->pos.x) * (local_14->pos.x - twp->pos.x) + (local_14->pos.y - twp->pos.y) * (local_14->pos.y - twp->pos.y) + (local_14->pos.z - twp->pos.z) * (local_14->pos.z - twp->pos.z);
			if (local_18 < ewp->view_range)
			{
				local_1c = twp->ang.y;
				local_ci = (int)(atan2((double)(local_14->pos.x - twp->pos.x), (double)(local_14->pos.z - twp->pos.z)) * 65536.0 / 6.283184) - 0x4000;
				local_8g = DiffAngle(local_ci, local_1c);
				local_8g &= 0xffff;
				if (local_8g < ewp->view_angle)
				{
					return 1;
				}
				else if (local_18 < ewp->hear_range)
				{
					return 1;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x005e2b60
void EnemyGetShadow(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 local_34l;
	struct xyyzzxsdwstr *local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	local_28 = &ewp->shadow;
	local_18 = ewp->colli_radius;
	local_24 = 0.0f;
	local_20 = 0.0f;
	local_1c = 0.0f;
	local_34l = ewp->colli_center;
	njPushMatrix(0);
	njUnitMatrix(0);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	njCalcPoint(0, &local_34l, &local_14);
	njPopMatrix(1);
	local_28->pos.x = twp->pos.x + local_14.x;
	local_28->pos.y = twp->pos.y + local_14.y;
	local_28->pos.z = twp->pos.z + local_14.z;
	if ((ewp->flag & 0x2000) != 0)
	{
		if (GetShadowPosXYZonWater(local_28) != 0)
		{
			ewp->flag |= 0x4000;
		}
		else
		{
			ewp->flag &= ~0x4000;
		}
		return;
	}
	GetShadowPosXYZ(local_28);
}

// FUNCTION: SADX 0x005e2cc0
void FUN_005e2cc0(struct taskwk *param_1, struct enemywk *param_2)
{
	float local_cg;
	float *local_8g;

	local_cg = param_2->shadow.pos.y + param_2->colli_top;
	local_8g = (float *)((char *)param_2 + 0x140);
	param_2->flag &= ~0x8;
	if (local_cg > local_8g[4])
	{
		param_2->velo.y = 0.0f;
		param_1->pos.y = param_1->pos.y - (local_cg - local_8g[4]) * 0.3f;
		param_2->flag |= 8;
	}
}

// FUNCTION: SADX 0x005e2d50
void EnemyCheckFloor(struct taskwk *twp, struct enemywk *ewp)
{
	float local_14;
	float local_10;
	float local_ci;
	struct xssunit *local_8g;

	local_ci = ewp->shadow.pos.y + ewp->colli_bottom;
	local_8g = &ewp->shadow.hit[2];
	if ((ewp->flag & 1) != 0 && (ewp->flag & 0x80) == 0 && (local_ci - ewp->cliff_height > local_8g->onpos || local_8g->findflag == 0))
	{
		EnemyBackToPreviousPosition(twp, ewp);
		ewp->flag |= 0x90;
		twp->pos.x -= ewp->velo.x * 0.4f;
		twp->pos.z -= ewp->velo.z * 0.4f;
		ewp->velo.x = 0.0f;
		ewp->velo.y = 0.0f;
		ewp->velo.z = 0.0f;
	}
	else
	{
		ewp->flag &= ~0x10;
		if (local_ci < local_8g->onpos)
		{
			ewp->velo.y = -ewp->bound_floor * ewp->velo.y;
			ewp->velo.x *= ewp->bound_friction;
			ewp->velo.z *= ewp->bound_friction;
			twp->pos.y = (local_8g->onpos - local_ci) * 0.3f + twp->pos.y;
			if ((ewp->flag & 4) != 0)
			{
				twp->ang.x = AdjustAngle(twp->ang.x, local_8g->angx, 0x80);
				twp->ang.z = AdjustAngle(twp->ang.z, local_8g->angz, 0x80);
			}
			ewp->flag |= 0x10;
			ewp->flag &= ~0x80;
		}
	}
	if ((ewp->flag & 2) != 0 && loop_count == 0)
	{
		local_14 = ewp->shadow_scl / (1.0f + (float)fabs(local_ci - local_8g->onpos) * 0.03f);
		local_10 = ewp->shadow_scl * ewp->shadow_scl_ratio;
		SetRegularTexture();
		SetMaterial(-0.05f, 0.0f, 0.0f, 0.0f);
		njPushMatrix(0);
		FUN_0067d830(0, twp->pos.x, local_8g->onpos + 0.2f, twp->pos.z);
		if (local_8g->angz != 0)
		{
			njRotateZ(0, (unsigned short)local_8g->angz);
		}
		if (local_8g->angx != 0)
		{
			njRotateX(0, (unsigned short)local_8g->angx);
		}
		if (twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)twp->ang.y);
		}
		FUN_0067d2d0(0, local_14, local_14, local_10);
		late_DrawShadowObject(object_shadow, local_14 > local_10 ? local_14 : local_10);
		njPopMatrix(1);
		ResetMaterial();
	}
}

// FUNCTION: SADX 0x005e30b0
void EnemyCheckWall(struct taskwk *twp, struct enemywk *ewp)
{
	struct NJS_POINT3 local_154h;
	struct NJS_POINT3 local_148p;
	float local_13cw;
	struct NJS_POINT3 local_138;
	float local_12cg;
	struct NJS_POINT3 local_128r;
	struct NJS_POINT3 local_11c;
	struct xssunit *local_110i;
	struct NJS_POINT3 local_10cs;
	struct NJS_POINT3 local_100h;
	float local_f4i;
	struct NJS_POINT3 local_f0k;
	float local_e4;
	struct NJS_POINT3 local_e0;
	struct NJS_POINT3 local_d4;
	struct xssunit *local_c8g;
	struct NJS_POINT3 local_c4h;
	struct NJS_POINT3 local_b8g;
	float local_acn;
	struct NJS_POINT3 local_a8;
	float local_9cn;
	struct NJS_POINT3 local_98;
	struct NJS_POINT3 local_8c;
	struct xssunit *local_80i;
	struct NJS_POINT3 local_7cp;
	struct NJS_POINT3 local_70h;
	float local_64l;
	struct NJS_POINT3 local_60i;
	float local_54l;
	struct NJS_POINT3 local_50x;
	struct NJS_POINT3 local_44g;
	struct xssunit *local_38;
	struct xyyzzxsdwstr *local_34;
	float local_30;
	struct NJS_POINT3 local_2cj;
	struct NJS_LINE wall;

	local_34 = &ewp->shadow;
	local_30 = ewp->colli_radius;
	local_2cj = local_34->pos;
	ewp->flag &= ~0x40;
	if (local_34->hit[0].findflag != 0)
	{
		local_44g.x = -1.0f;
		local_44g.y = 0.0f;
		local_44g.z = 0.0f;
		local_38 = local_34->hit;
		if (njInnerProduct(&local_44g, &local_38->normal) < -0.5f)
		{
			wall.px = local_38->onpos;
			wall.py = local_2cj.y;
			wall.pz = local_2cj.z;
			wall.vx = local_38->normal.x;
			wall.vy = local_38->normal.y;
			wall.vz = local_38->normal.z;
			local_54l = local_30 - njDistanceP2PL(&local_2cj, &wall, &local_50x);
			if (local_54l > 0.0f)
			{
				local_60i.x = local_38->normal.x;
				local_60i.y = 0.0f;
				local_60i.z = local_38->normal.z;
				local_60i.x = local_54l * 0.35f * local_60i.x;
				local_60i.y = local_54l * 0.35f * local_60i.y;
				local_60i.z = local_54l * 0.35f * local_60i.z;
				njAddVector(&twp->pos, &local_60i);
				ewp->flag |= 0x40;
				if (njInnerProduct(&ewp->velo, &local_38->normal) < 0.0f)
				{
					local_70h = local_38->normal;
					if (___njUnitVector(&local_70h) == 0.0f)
					{
						local_70h.x = 1.0f;
						local_70h.y = 0.0f;
						local_70h.z = 0.0f;
					}
					local_64l = njInnerProduct(&ewp->velo, &local_70h) * -2.0f * ewp->bound_side;
					local_70h.x *= local_64l;
					local_70h.y *= local_64l;
					local_70h.z *= local_64l;
					njAddVector(&ewp->velo, &local_70h);
					FUN_0067e0b0(&local_70h, &ewp->velo, &local_7cp);
					if (local_7cp.y > 0.0f)
					{
						twp->ang.y -= ewp->bound_add_angle;
					}
					else
					{
						twp->ang.y += ewp->bound_add_angle;
					}
				}
			}
		}
	}
	if (local_34->hit[1].findflag != 0)
	{
		local_8c.x = 1.0f;
		local_8c.y = 0.0f;
		local_8c.z = 0.0f;
		local_80i = &local_34->hit[1];
		if (njInnerProduct(&local_8c, &local_80i->normal) < -0.5f)
		{
			wall.px = local_80i->onpos;
			wall.py = local_2cj.y;
			wall.pz = local_2cj.z;
			wall.vx = local_80i->normal.x;
			wall.vy = local_80i->normal.y;
			wall.vz = local_80i->normal.z;
			local_9cn = local_30 - njDistanceP2PL(&local_2cj, &wall, &local_98);
			if (local_9cn > 0.0f)
			{
				local_a8.x = local_80i->normal.x;
				local_a8.y = 0.0f;
				local_a8.z = local_80i->normal.z;
				local_a8.x = local_9cn * 0.35f * local_a8.x;
				local_a8.y = local_9cn * 0.35f * local_a8.y;
				local_a8.z = local_9cn * 0.35f * local_a8.z;
				njAddVector(&twp->pos, &local_a8);
				ewp->flag |= 0x40;
				if (njInnerProduct(&ewp->velo, &local_80i->normal) < 0.0f)
				{
					local_b8g = local_80i->normal;
					if (___njUnitVector(&local_b8g) == 0.0f)
					{
						local_b8g.x = 1.0f;
						local_b8g.y = 0.0f;
						local_b8g.z = 0.0f;
					}
					local_acn = njInnerProduct(&ewp->velo, &local_b8g) * -2.0f * ewp->bound_side;
					local_b8g.x *= local_acn;
					local_b8g.y *= local_acn;
					local_b8g.z *= local_acn;
					njAddVector(&ewp->velo, &local_b8g);
					FUN_0067e0b0(&local_b8g, &ewp->velo, &local_c4h);
					if (local_c4h.y > 0.0f)
					{
						twp->ang.y -= ewp->bound_add_angle;
					}
					else
					{
						twp->ang.y += ewp->bound_add_angle;
					}
				}
			}
		}
	}
	if (local_34->hit[4].findflag != 0)
	{
		local_d4.x = 0.0f;
		local_d4.y = 0.0f;
		local_d4.z = -1.0f;
		local_c8g = &local_34->hit[4];
		if (njInnerProduct(&local_d4, &local_c8g->normal) < -0.5f)
		{
			wall.px = local_2cj.x;
			wall.py = local_2cj.y;
			wall.pz = local_c8g->onpos;
			wall.vx = local_c8g->normal.x;
			wall.vy = local_c8g->normal.y;
			wall.vz = local_c8g->normal.z;
			local_e4 = local_30 - njDistanceP2PL(&local_2cj, &wall, &local_e0);
			if (local_e4 > 0.0f)
			{
				local_f0k.x = local_c8g->normal.x;
				local_f0k.y = 0.0f;
				local_f0k.z = local_c8g->normal.z;
				local_f0k.x = local_e4 * 0.35f * local_f0k.x;
				local_f0k.y = local_e4 * 0.35f * local_f0k.y;
				local_f0k.z = local_e4 * 0.35f * local_f0k.z;
				njAddVector(&twp->pos, &local_f0k);
				ewp->flag |= 0x40;
				if (njInnerProduct(&ewp->velo, &local_c8g->normal) < 0.0f)
				{
					local_100h = local_c8g->normal;
					if (___njUnitVector(&local_100h) == 0.0f)
					{
						local_100h.x = 1.0f;
						local_100h.y = 0.0f;
						local_100h.z = 0.0f;
					}
					local_f4i = njInnerProduct(&ewp->velo, &local_100h) * -2.0f * ewp->bound_side;
					local_100h.x *= local_f4i;
					local_100h.y *= local_f4i;
					local_100h.z *= local_f4i;
					njAddVector(&ewp->velo, &local_100h);
					FUN_0067e0b0(&local_100h, &ewp->velo, &local_10cs);
					if (local_10cs.y > 0.0f)
					{
						twp->ang.y -= ewp->bound_add_angle;
					}
					else
					{
						twp->ang.y += ewp->bound_add_angle;
					}
				}
			}
		}
	}
	if (local_34->hit[5].findflag != 0)
	{
		local_11c.x = 0.0f;
		local_11c.y = 0.0f;
		local_11c.z = 1.0f;
		local_110i = &local_34->hit[5];
		if (njInnerProduct(&local_11c, &local_110i->normal) < -0.5f)
		{
			wall.px = local_2cj.x;
			wall.py = local_2cj.y;
			wall.pz = local_110i->onpos;
			wall.vx = local_110i->normal.x;
			wall.vy = local_110i->normal.y;
			wall.vz = local_110i->normal.z;
			local_12cg = local_30 - njDistanceP2PL(&local_2cj, &wall, &local_128r);
			if (local_12cg > 0.0f)
			{
				local_138.x = local_110i->normal.x;
				local_138.y = 0.0f;
				local_138.z = local_110i->normal.z;
				local_138.x = local_12cg * 0.35f * local_138.x;
				local_138.y = local_12cg * 0.35f * local_138.y;
				local_138.z = local_12cg * 0.35f * local_138.z;
				njAddVector(&twp->pos, &local_138);
				ewp->flag |= 0x40;
				if (njInnerProduct(&ewp->velo, &local_110i->normal) < 0.0f)
				{
					local_148p = local_110i->normal;
					if (___njUnitVector(&local_148p) == 0.0f)
					{
						local_148p.x = 1.0f;
						local_148p.y = 0.0f;
						local_148p.z = 0.0f;
					}
					local_13cw = njInnerProduct(&ewp->velo, &local_148p) * -2.0f * ewp->bound_side;
					local_148p.x *= local_13cw;
					local_148p.y *= local_13cw;
					local_148p.z *= local_13cw;
					njAddVector(&ewp->velo, &local_148p);
					FUN_0067e0b0(&local_148p, &ewp->velo, &local_154h);
					if (local_154h.y > 0.0f)
					{
						twp->ang.y -= ewp->bound_add_angle;
						return;
					}
					twp->ang.y += ewp->bound_add_angle;
				}
			}
		}
	}
}

// FUNCTION: SADX 0x005e3b40
void EnemyCheckGroundCollision(struct taskwk *twp, struct enemywk *ewp)
{
	EnemyGetShadow(twp, ewp);
	FUN_005e2cc0(twp, ewp);
	EnemyCheckFloor(twp, ewp);
	EnemyCheckWall(twp, ewp);
}

// FUNCTION: SADX 0x005e3b90
void EnemyPreserveHomePosition(struct taskwk *twp, struct enemywk *ewp)
{
	ewp->home = twp->pos;
}

// FUNCTION: SADX 0x005e3bc0
void EnemyPreservePreviousPosition(struct taskwk *twp, struct enemywk *ewp)
{
	ewp->pre = twp->pos;
}

// FUNCTION: SADX 0x005e3bf0
void EnemyBackToPreviousPosition(struct taskwk *twp, struct enemywk *ewp)
{
	twp->pos = ewp->pre;
}

// FUNCTION: SADX 0x005e3c20
float EnemyDist2FromAim(struct taskwk *twp, struct enemywk *ewp)
{
	float local_8;

	local_8 = (ewp->aim.x - twp->pos.x) * (ewp->aim.x - twp->pos.x) +
	         (ewp->aim.y - twp->pos.y) * (ewp->aim.y - twp->pos.y) +
	         (ewp->aim.z - twp->pos.z) * (ewp->aim.z - twp->pos.z);
	return local_8;
}

// FUNCTION: SADX 0x005e3c80
long EnemyCalcAimAngle(struct taskwk *twp, struct enemywk *ewp)
{
	long local_cg;
	long local_8g;

	local_cg = twp->ang.y;
	ewp->aim_angle = (long)(atan2((double)(ewp->aim.x - twp->pos.x), (double)(ewp->aim.z - twp->pos.z)) * 65536.0 / 6.283184) - 0x4000;
	local_8g = DiffAngle(ewp->aim_angle, local_cg);
	local_8g &= 0xffff;
	return local_8g;
}

// FUNCTION: SADX 0x005e3d10
long EnemyTurnToAim(struct taskwk *twp, struct enemywk *ewp)
{
	long local_8;
	local_8 = EnemyCalcAimAngle(twp, ewp);
	twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle, ewp->angy_spd);
	return local_8;
}

// FUNCTION: SADX 0x005e3d60
float EnemyDistFromHome(struct taskwk *twp, struct enemywk *ewp)
{
	float local_8;

	local_8 = (ewp->home.x - twp->pos.x) * (ewp->home.x - twp->pos.x) +
	         (ewp->home.y - twp->pos.y) * (ewp->home.y - twp->pos.y) +
	         (ewp->home.z - twp->pos.z) * (ewp->home.z - twp->pos.z);
	return njSqrt(local_8);
}

// FUNCTION: SADX 0x005e3dd0
float EnemyDist2FromHome(struct taskwk *twp, struct enemywk *ewp)
{
	float local_8;

	local_8 = (ewp->home.x - twp->pos.x) * (ewp->home.x - twp->pos.x) + (ewp->home.y - twp->pos.y) * (ewp->home.y - twp->pos.y) + (ewp->home.z - twp->pos.z) * (ewp->home.z - twp->pos.z);
	return local_8;
}

// FUNCTION: SADX 0x005e3e30
long EnemyCalcHomeAngle(struct taskwk *twp, struct enemywk *ewp)
{
	long local_cg;
	long local_8g;

	local_cg = twp->ang.y;
	ewp->aim_angle = (long)(atan2((double)(ewp->home.x - twp->pos.x), (double)(ewp->home.z - twp->pos.z)) * 65536.0 / 6.283184) - 0x4000;
	local_8g = DiffAngle(ewp->aim_angle, local_cg);
	local_8g &= 0xffff;
	return local_8g;
}

// FUNCTION: SADX 0x005e3ec0
long EnemyTurnToHome(struct taskwk *twp, struct enemywk *ewp)
{
	long local_8;
	local_8 = EnemyCalcHomeAngle(twp, ewp);
	twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle, ewp->angy_spd);
	return local_8;
}

// FUNCTION: SADX 0x005e3f10
float EnemyDist2FromPlayer(struct taskwk *twp, int num)
{
	struct taskwk *local_8g;
	float local_cg;

	local_8g = playertwp[num];
	if (local_8g == 0)
	{
		___OutputDebugString("%s %d:playertwp=0\n", "..\\..\\src\\enemy.c", 0x316);
		return 0.0f;
	}
	local_cg = (local_8g->pos.x - twp->pos.x) * (local_8g->pos.x - twp->pos.x) +
	          (local_8g->pos.y - twp->pos.y) * (local_8g->pos.y - twp->pos.y) +
	          (local_8g->pos.z - twp->pos.z) * (local_8g->pos.z - twp->pos.z);
	return local_cg;
}

// FUNCTION: SADX 0x005e3fa0
long EnemyCalcPlayerAngle(struct taskwk *twp, struct enemywk *ewp, unsigned char pnum)
{
	long local_10;
	struct taskwk *local_ci;
	long local_8g;

	local_ci = playertwp[pnum];
	if (local_ci == 0)
	{
		___OutputDebugString("%s %d:playertwp=0\n", "..\\..\\src\\enemy.c", 0x328);
		return 0;
	}
	local_10 = twp->ang.y;
	ewp->aim_angle = (int)(atan2((double)(local_ci->pos.x - twp->pos.x), (double)(local_ci->pos.z - twp->pos.z)) * 65536.0 / 6.283184) - 0x4000;
	local_8g = DiffAngle(ewp->aim_angle, local_10);
	local_8g &= 0xffff;
	return local_8g;
}

// FUNCTION: SADX 0x005e4060
long EnemyTurnToPlayer(struct taskwk *twp, struct enemywk *ewp, unsigned char pnum)
{
	long local_8;
	local_8 = EnemyCalcPlayerAngle(twp, ewp, pnum);
	twp->ang.y = AdjustAngle(twp->ang.y, ewp->aim_angle, ewp->angy_spd);
	return local_8;
}

// FUNCTION: SADX 0x005e40b0
signed char EnemyCheckFrameIn(struct NJS_POINT3 *pos)
{
	struct NJS_POINT2 prj_pos;

	njProjectScreen((float (*)[16])0, pos, &prj_pos);
	if (prj_pos.x >= 0.0f && prj_pos.x <= 640.0f && prj_pos.y >= 0.0f && prj_pos.y <= 400.0f)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x005e4120
void EnemyAimAroundPlayer(struct taskwk *twp, struct enemywk *ewp, int pnum, int aim_num)
{
	struct NJS_POINT3 aim_pos;
	struct taskwk *local_8g;
	local_8g = playertwp[pnum];
	njPushMatrix(0);
	njUnitMatrix(0);
	if (camera_twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)(camera_twp->ang.y));
	}
	njCalcPoint(0, &DAT_026791b4[aim_num], &aim_pos);
	njPopMatrix(1);
	if (local_8g == 0)
	{
		___OutputDebugString("%s %d:playertwp=0\n", "..\\..\\src\\enemy.c", 0x380);
		ewp->aim = aim_pos;
	}
	else
	{
		((NJS_POINT3 *)((char *)ewp + 0x5c))->x = local_8g->pos.x + aim_pos.x;
		((NJS_POINT3 *)((char *)ewp + 0x5c))->y = local_8g->pos.y + aim_pos.y;
		((NJS_POINT3 *)((char *)ewp + 0x5c))->z = local_8g->pos.z + aim_pos.z;
	}
}

// FUNCTION: SADX 0x005e4210
void EnemyPartsMove(struct taskwk *twp)
{
	float local_1c;
	float local_18;
	struct Angle3 ang;

	twp->scl.y -= 0.06f;
	if (twp->btimer++ > 9)
	{
		twp->btimer = 0;
		local_1c = GetShadowPos(twp->pos.x, twp->pos.y + 4.0f, twp->pos.z, &ang);
		local_18 = fabs(local_1c - twp->pos.y);
		if (twp->scl.y < 0.0f && local_18 < 1.0f)
		{
			twp->scl.y = -twp->scl.y * 0.8f;
		}
	}
	twp->pos.x += twp->scl.x;
	twp->pos.y += twp->scl.y;
	twp->pos.z += twp->scl.z;
	twp->ang.x += twp->timer.l;
	twp->ang.y += twp->timer.l;
	twp->ang.z = twp->flag + twp->ang.z;
}

// FUNCTION: SADX 0x005e4370
void FUN_005e4370(struct enemywk *param_1)
{
	*(float *)((char *)param_1 + 0x30) -= 0.089999996f;
	*(float *)((char *)param_1 + 0x20) += *(float *)((char *)param_1 + 0x2c);
	*(float *)((char *)param_1 + 0x24) += *(float *)((char *)param_1 + 0x30);
	*(float *)((char *)param_1 + 0x28) += param_1->radius;
	*(int *)((char *)param_1 + 0x14) += 0x200;
	*(int *)((char *)param_1 + 0x18) += 0x1000;
	param_1->ang_aim.x += 0x700;
}

// FUNCTION: SADX 0x005e43f0
void EnemyPartsDraw(struct taskwk *twp)
{
	struct NJS_POINT3 *local_8g;
	struct NJS_MODEL *local_cg;

	local_cg = (struct NJS_MODEL *)twp->counter.ptr;
	local_8g = (struct NJS_POINT3 *)((char *)local_cg + 0x18);
	if (dsCheckViewV(&twp->pos, 10.0f) == 0)
	{
		return;
	}
	___njSetTexture((struct NJS_TEXLIST *)twp->value.ptr);
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	FUN_0067d830(0, -local_8g->x, -local_8g->y, -local_8g->z);
	___dsDrawModel(local_cg);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005e44f0
void EnemyBaneDraw(struct taskwk *twp)
{
	struct NJS_MODEL *local_8g;
	struct NJS_MODEL *local_cg;

	local_8g = (struct NJS_MODEL *)twp->counter.ptr;
	if (local_8g == 0)
	{
		return;
	}
	local_cg = (struct NJS_MODEL *)local_8g->points;
	if (dsCheckViewV(&twp->pos, 10.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	FUN_0067d2d0(0, 0.5f, 1.5f, 0.5f);
	FUN_0067d2d0(0, 0.6f, 0.6f, 0.6f);
	___dsDrawModel(local_8g);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005e4610
void EnemySmoke(struct taskwk *twp)
{
	struct sp_task *local_8g;
	int local_cj;
	float local_10m;
	int local_14;
	float local_18g;

	local_8g = SpCreateTask(particle_smoke.link, EffectSmokeExp);
	if (local_8g != NULL)
	{
		local_8g->pos = twp->pos;
		local_8g->scl = 0.015000001f;
		local_cj = rand();
		local_10m = (float)(local_cj / 32768.0);
		local_8g->frame = (float)(local_10m * 6.0);
		local_14 = rand();
		local_18g = (float)(local_14 / 32768.0);
		local_8g->ang = (int)((local_18g * 360.0) * 65536.0 / 360.0);
	}
}

// FUNCTION: SADX 0x005e46c0
void EnemyPartsExplode(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
	case 0:
		local_8->mode = 1;
		tp->disp = EnemyPartsDisplayer;
		tp->dest = DestructorEnemyParts;
		break;
	case 1:
		if (local_8->wtimer++ >= 0x78)
		{
			local_8->wtimer = 0xff;
			local_8->mode = 2;
		}
		EnemyPartsMove(local_8);
		EnemyPartsDraw(local_8);
		if (local_8->wtimer++ % 3 == 0)
		{
			EnemySmoke(local_8);
		}
		break;
	case 2:
		if (!UNKNOWN_CONDITION)
		{
			FreeTask(tp);
			break;
		}
		local_8->wtimer -= 0xa;
		EnemyPartsMove(local_8);
		SaveConstantAttr();
		OnConstantAttr(0, 0x100000);
		SetMaterial(local_8->wtimer / 255.0f, 0.0f, 0.0f, 0.0f);
		EnemyPartsDraw(local_8);
		SetMaterial(1.0f, 0.0f, 0.0f, 0.0f);
		LoadConstantAttr();
	}
}

// FUNCTION: SADX 0x005e4850
void EnemyPartsDisplayer(struct task *tp)
{
	EnemyPartsDraw(tp->twp);
}

// FUNCTION: SADX 0x005e4870
void DestructorEnemyParts(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->wtimer = 0xff;
	local_8->counter.l = 0;
	local_8->value.l = 0;
}

// FUNCTION: SADX 0x005e48b0
void EnemyBaneExplode(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
	case 0:
		local_8->mode = 1;
		local_8->counter.l = (unsigned long)&DAT_05a7bb54;
		tp->disp = EnemyBaneDisplayer;
		break;
	case 1:
		if (local_8->wtimer++ >= 0x78)
		{
			local_8->counter.l = 0;
			local_8->value.l = 0;
			FreeTask(tp);
			break;
		}
		FUN_005e4370((struct enemywk *)local_8);
		EnemyBaneDraw(local_8);
	}
}

// FUNCTION: SADX 0x005e4950
void EnemyBaneDisplayer(struct task *tp)
{
	EnemyBaneDraw(tp->twp);
}

// FUNCTION: SADX 0x005e4970
void CreateExpParts(struct taskwk *twp, struct NJS_MODEL * *model, struct NJS_TEXLIST *tex)
{
	struct task *local_10;
	int local_ci;
	struct taskwk *local_8g;

	for (local_ci = 0; model[local_ci] != 0; local_ci++)
	{
		local_10 = CreateElementalTask(2, 2, EnemyPartsExplode);
		if (local_10 != 0)
		{
			local_8g = local_10->twp;
			local_8g->pos = twp->pos;
			local_8g->scl.x = 2.0f * ((float)(rand() / 32768.0) - 0.5f);
			local_8g->scl.y = 2.0f * (float)(rand() / 32768.0) + 0.9f;
			local_8g->scl.z = 2.0f * ((float)(rand() / 32768.0) - 0.5f);
			local_8g->ang = twp->ang;
			local_8g->btimer = local_ci % 0xa;
			local_8g->wtimer = 0;
			local_8g->counter.l = (unsigned long)model[local_ci];
			local_8g->timer.l = (long)((0.5f - (float)(rand() / 32768.0)) * 20.0f * 65536.0 / 360.0);
			local_8g->flag = (short)((0.5f - (float)(rand() / 32768.0)) * 20.0f * 65536.0 / 360.0);
			local_8g->value.l = (long)tex;
		}
	}
}

// FUNCTION: SADX 0x005e4b30
void CreateExpSpring(struct taskwk *twp, unsigned char num)
{
	struct task *local_10;
	int local_ci;
	struct taskwk *local_8g;

	for (local_ci = 0; local_ci < num; local_ci++)
	{
		local_10 = CreateElementalTask(2, 3, EnemyBaneExplode);
		if (local_10 != 0)
		{
			local_8g = local_10->twp;
			local_8g->pos = twp->pos;
			local_8g->scl.x = ((float)(rand() / 32768.0) - 0.5f) * 3.0f;
			local_8g->scl.y = (float)(rand() / 32768.0) * 3.0f + 0.1f;
			local_8g->scl.z = ((float)(rand() / 32768.0) - 0.5f) * 3.0f;
			local_8g->ang = twp->ang;
			local_8g->wtimer = 0;
			local_8g->timer.l = (long)((1.0f + (float)(rand() / 32768.0)) * 50.0f * 65536.0 / 360.0);
			local_8g->flag = (short)((1.0f + (float)(rand() / 32768.0)) * 50.0f * 65536.0 / 360.0);
		}
	}
}

// FUNCTION: SADX 0x005e4cc0
void EnemyBuyoScale(struct taskwk *twp, struct enemywk *ewp)
{
	float local_8;

	local_8 = twp->scl.y - 1.0f;
	ewp->buyoscale = (-ewp->buyoscale * 0.2f - local_8 * 0.32f) + ewp->buyoscale;
	twp->scl.y = twp->scl.y + ewp->buyoscale;
	if (twp->scl.y > 1.7f)
	{
		twp->scl.y = 1.7f;
	}
	else
	{
		if (twp->scl.y < 0.3f)
		{
			twp->scl.y = 0.3f;
		}
	}
	twp->scl.x = 2.0f - twp->scl.y;
}

// FUNCTION: SADX 0x005e4d70
void EnemyBumpPlayer(signed char pnum)
{
	int local_10;
	struct taskwk *local_ci;
	int local_8g;

	local_ci = playertwp[pnum];
	if (local_ci == 0)
	{
		return;
	}
	local_8g = local_ci->flag;
	if ((local_8g & 0x100) != 0 && (local_8g & 3) == 0 && ((local_10 = local_ci->counter.b[1]) == 0 || local_10 == 2 || local_10 == 3))
	{
		SetVelocityP((unsigned char)pnum, 0.0f, 2.0f, 0.0f);
		VibShot(pnum, 0);
	}
}

// FUNCTION: SADX 0x005e4e00
long EnemyCheckDamage(struct taskwk *twp, struct enemywk *ewp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp->hit_cwp;
	if ((twp->flag & 4) != 0)
	{
		ewp->buyoscale = 0.35f;
		if (CCL_IsHitPlayer(twp) != 0 || CCL_IsHitBullet(twp) != 0)
		{
			ewp->flag |= 0x1000;
			AddEnemyScore(0xa);
			if ((local_8->info[twp->cwp->hit_num].attr & 0x1000) != 0)
			{
				ewp->velo.y = 0.7f;
				ewp->flag |= 0x800;
			}
			else
			{
				if (playertwp[0] == local_8->mytask->twp)
				{
					EnemyBumpPlayer(0);
				}
				else
				{
					EnemyBumpPlayer(1);
				}
				ewp->flag &= ~0x400;
			}
		}
		return 1;
	}
	if (CheckItemExplosion(&twp->pos) != 0)
	{
		return 1;
	}
	return 0;
}
