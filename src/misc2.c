#include "decls.h"
#include "___now/___draw.h"
struct NJS_SPHERE
{
	struct NJS_POINT3 c;
	float r;
};

// FUNCTION: SADX 0x005d8d20
void DrawCustomObject(struct obj *top_object, struct CUSTOM_OBJ *custom)
{
	int local_8;

	njPushMatrix(0);
	if (top_object->model)
	{
		local_8 = 0;
		while (custom[local_8].obj)
		{
			if (custom[local_8].obj == top_object)
			{
				break;
			}
			local_8++;
		}
		if (!custom[local_8].obj)
		{
			if (!loop_count)
			{
				njTranslateV(0, (struct NJS_POINT3 *)top_object->pos);
				if (top_object->ang[2])
				{
					njRotateZ(0, (unsigned short)top_object->ang[2]);
				}
				if (top_object->ang[0])
				{
					njRotateX(0, (unsigned short)top_object->ang[0]);
				}
				if (top_object->ang[1])
				{
					njRotateY(0, (unsigned short)top_object->ang[1]);
				}
				njScaleV(0, (struct NJS_POINT3 *)top_object->scl);
				___dsDrawModel(top_object->model);
			}
		}
		else if (custom[local_8].exad)
		{
			custom[local_8].exad(top_object);
		}
	}
	else
	{
		njTranslateV(0, (struct NJS_POINT3 *)top_object->pos);
		if (top_object->ang[2])
		{
			njRotateZ(0, (unsigned short)top_object->ang[2]);
		}
		if (top_object->ang[0])
		{
			njRotateX(0, (unsigned short)top_object->ang[0]);
		}
		if (top_object->ang[1])
		{
			njRotateY(0, (unsigned short)top_object->ang[1]);
		}
		njScaleV(0, (struct NJS_POINT3 *)top_object->scl);
	}
	if (top_object->child)
	{
		njPushMatrix(0);
		DrawCustomObject(top_object->child, custom);
		njPopMatrix(1);
	}
	njPopMatrix(1);
	if (top_object->sibling)
	{
		DrawCustomObject(top_object->sibling, custom);
	}
}

// FUNCTION: SADX 0x005d8f00
void DrawCustomObject_wz(struct obj *top_object, struct CUSTOM_OBJ *custom)
{
	int local_8;

	njPushMatrix(0);
	if (top_object->model != 0)
	{
		local_8 = 0;
		while (custom[local_8].obj != 0)
		{
			if (custom[local_8].obj == top_object)
			{
				break;
			}
			local_8++;
		}
		if (custom[local_8].obj == 0)
		{
			if (loop_count == 0)
			{
				njTranslateV(0, (struct NJS_POINT3 *)top_object->pos);
				if (top_object->ang[2] != 0)
				{
					njRotateZ(0, (unsigned short)top_object->ang[2]);
				}
				if (top_object->ang[0] != 0)
				{
					njRotateX(0, (unsigned short)top_object->ang[0]);
				}
				if (top_object->ang[1] != 0)
				{
					njRotateY(0, (unsigned short)top_object->ang[1]);
				}
				njScaleV(0, (struct NJS_POINT3 *)top_object->scl);
				late_DrawModelClipEx(top_object->model, 1, FUN_004a1e90(top_object->scl));
			}
		}
		else if (custom[local_8].exad != 0)
		{
			custom[local_8].exad(top_object);
		}
	}
	else
	{
		njTranslateV(0, (struct NJS_POINT3 *)top_object->pos);
		if (top_object->ang[2] != 0)
		{
			njRotateZ(0, (unsigned short)top_object->ang[2]);
		}
		if (top_object->ang[0] != 0)
		{
			njRotateX(0, (unsigned short)top_object->ang[0]);
		}
		if (top_object->ang[1] != 0)
		{
			njRotateY(0, (unsigned short)top_object->ang[1]);
		}
		njScaleV(0, (struct NJS_POINT3 *)top_object->scl);
	}
	if (top_object->child != 0)
	{
		njPushMatrix(0);
		DrawCustomObject_wz(top_object->child, custom);
		njPopMatrix(1);
	}
	njPopMatrix(1);
	if (top_object->sibling != 0)
	{
		DrawCustomObject_wz(top_object->sibling, custom);
	}
}

// FUNCTION: SADX 0x005d90f0
void CalcAdvanceAsPossible(struct NJS_POINT3 *src, struct NJS_POINT3 *dst, float dist, struct NJS_POINT3 *ans)
{
	struct NJS_POINT3 pos;

	pos.x = dst->x - src->x;
	pos.y = dst->y - src->y;
	pos.z = dst->z - src->z;
	if (___njUnitVector(&pos) == 0.0f)
	{
		*ans = *src;
		return;
	}
	pos.x *= dist;
	pos.y *= dist;
	pos.z *= dist;
	pos.x += src->x;
	pos.y += src->y;
	pos.z += src->z;
	*ans = pos;
}

// FUNCTION: SADX 0x005d91c0
long CheckBallColli(struct NJS_POINT3 *point1, float r1, struct NJS_POINT3 *point2, float r2)
{
	struct NJS_SPHERE tmp_point[2];
	tmp_point[0].c.x = point1->x;
	tmp_point[0].c.y = point1->y;
	tmp_point[0].c.z = point1->z;
	tmp_point[0].r = r1;
	tmp_point[1].c.x = point2->x;
	tmp_point[1].c.y = point2->y;
	tmp_point[1].c.z = point2->z;
	tmp_point[1].r = r2;
	return njCollisionCheckSS(&tmp_point[0], &tmp_point[1]);
}
