#include "decls.h"
#include "../advertise.h"
extern void (**DAT_01c6edd0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);

// FUNCTION: SADX 0x0042e4f0
void _njDirectReleaseMesh(struct NJS_MESHSET *param_1)
{
	struct FUN_004350b0_2 *var1;

	if (param_1 != NULL)
	{
		var1 = (struct FUN_004350b0_2 *)param_1->ext;
		if (var1 != NULL)
		{
			if (var1->field_0xc != NULL)
			{
				delete var1->field_0xc;
				var1->field_0xc = NULL;
			}
		}
		_njDirectResDel(param_1);
	}
}

// FUNCTION: SADX 0x0042e530
void njDirectReleaseAll(void)
{
	_njDirectResDelAll();
}

// FUNCTION: SADX 0x0042e540
static void *FUN_0042e540(struct FUN_004350b0_2 *param_1, int param_2)
{
	int var1;
	void *var2;

	if (param_1->field_0xc == NULL)
	{
		var1 = param_1->field_0x10 * param_2;
		param_1->field_0xc = new Magic::RenderCore::VertexBuffer;
		param_1->field_0xc->Load(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP, NULL, param_2, SOCGetVertexSize(param_1->field_0x8), 2);
		param_1->field_0xc->Lock(&var2, 0, var1, 0);
		if (var2 != NULL)
		{
			return var2;
		}
	}
	return NULL;
}

// FUNCTION: SADX 0x0042e5f0
void _njDirectUpdateMesh(struct NJS_MODEL *param_1, struct NJS_MESHSET *param_2)
{
	struct NJS_POINT3 *var1;
	struct NJS_POINT3 *var2;
	struct NJS_MATERIAL *var3;
	int var4;
	void (*var5)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);

	if (param_2->ext == NULL)
	{
		var1 = (struct NJS_POINT3 *)param_1->points;
		var2 = (struct NJS_POINT3 *)param_1->normals;
		var3 = param_1->mats;
		_njDirectResAdd(param_2);
		if (param_2->ext != NULL)
		{
			if (0x3fff != (unsigned short)(param_2->type_matId & 0x3fff))
			{
				_nj_basic_diff_ = var3[param_2->type_matId & 0x3fff].diffuse.color;
			}
			var4 = 0;
			if (param_2->vertuv != NULL)
			{
				var4 += 1;
			}
			if (var2 != NULL)
			{
				var4 += 2;
			}
			var5 = DAT_01c6edd0[var4][param_2->type_matId >> 14];
			if (var5 != NULL)
			{
				var5(param_2, var1, var2);
			}
		}
	}
}

// PLACEHOLDER: UNKNOWN_RELEASE_MODEL_INLINE: releases the meshes of one model, a function of its own because the exe keeps the call for each mesh.
static __inline void UNKNOWN_RELEASE_MODEL_INLINE(struct NJS_MODEL *param_1)
{
	struct NJS_MESHSET *var1;
	int var2;

	var1 = param_1->meshsets;
	for (var2 = param_1->nbMeshset; var2 != 0; var2--, var1++)
	{
		_njDirectReleaseMesh(var1);
	}
}

// FUNCTION: SADX 0x0042e680
void njDirectReleaseObject(struct obj *param_1)
{
	unsigned int var1;
	struct NJS_MODEL *var2;

	do
	{
		var1 = param_1->evalflags;
		if ((var1 & 8) == 0)
		{
			var2 = param_1->model;
			if (var2 != NULL)
			{
				UNKNOWN_RELEASE_MODEL_INLINE(var2);
			}
		}
		if ((var1 & 0x10) == 0)
		{
			njDirectReleaseObject(param_1->child);
		}
		param_1 = param_1->sibling;
	} while (param_1 != NULL);
}

// FUNCTION: SADX 0x0042e700
static void FUN_0042e700(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x42;
	var2->field_0x10 = 0x10;
	var2->field_0x14 = 5;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var10 = param_1->vertcolor;
	var15 = param_1->nbMesh;
	var4 = var3;
	var6 = 0;
	for (var5 = var15; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	var2->field_0x24 = var6 - 2;
	var8 = (struct FUN_0042bdc0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		var5 = param_1->nbMesh;
		if (var10 == NULL)
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
				var8++;
				for (; var7 != 0; var7--, var8++, var3++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = var1;
				}
				var3--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
				var8++;
				var3++;
			}
		}
		else
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var10->color;
				var8++;
				for (; var7 != 0; var7--, var8++, var3++, var10++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = var10->color;
				}
				var3--;
				var10--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var10->color;
				var8++;
				var3++;
				var10++;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042e9a0
static void FUN_0042e9a0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x42;
	var2->field_0x10 = 0x10;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var10 = param_1->vertcolor;
	var3 = param_1->meshes;
	var6 = param_1->nbMesh * 3;
	var2->field_0x24 = param_1->nbMesh;
	var8 = (struct FUN_0042bdc0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var10->color;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042ea90
static void FUN_0042ea90(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	struct FUN_0042bdc0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x42;
	var2->field_0x10 = 0x10;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3 * 2;
	var2->field_0x24 = param_1->nbMesh * 2;
	var8 = (struct FUN_0042bdc0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				int var12;
				int var13;

				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						var8->field_0xc = var1;
						var8++;
					}
				}
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				struct FUN_0042c730_0 var19;
				int var12;
				int var13;

				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var19 = *(struct FUN_0042c730_0 *)var10;
				var3 += 4;
				var10 += 4;
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						var8->field_0xc = var19.field_0x0[var17.field_0x0[var12 + var13]];
						var8++;
					}
				}
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042ec30
static void FUN_0042ec30(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x142;
	var2->field_0x10 = 0x18;
	var2->field_0x14 = 5;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var15 = param_1->nbMesh;
	var4 = var3;
	var6 = 0;
	for (var5 = var15; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	var2->field_0x24 = var6 - 2;
	var8 = (struct FUN_0042c090_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			var5 = param_1->nbMesh;
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
				var8++;
				for (; var7 != 0; var7--, var8++, var3++, var9++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = var1;
					var8->field_0x10 = var9->tex.u * 0.003921569f;
					var8->field_0x14 = var9->tex.v * 0.003921569f;
				}
				var3--;
				var9--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
				var8++;
				var3++;
				var9++;
			}
		}
		else
		{
			var7 = *var3++ & 0x3fff;
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = var10->color;
			var8->field_0x10 = var9->tex.u * 0.003921569f;
			var8->field_0x14 = var9->tex.v * 0.003921569f;
			var8++;
			for (; var7 != 0; var7--, var8++, var3++, var9++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var10->color;
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
			}
			var3--;
			var9--;
			var10--;
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = var10->color;
			var8->field_0x10 = var9->tex.u * 0.003921569f;
			var8->field_0x14 = var9->tex.v * 0.003921569f;
			var8++;
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042efa0
static void FUN_0042efa0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x142;
	var2->field_0x10 = 0x18;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3;
	var2->field_0x24 = param_1->nbMesh;
	var8 = (struct FUN_0042c090_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var10->color;
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// DIFF: code: one array with the texture coordinates lies at another place in the frame.
// FUNCTION: SADX 0x0042f0f0
static void FUN_0042f0f0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	struct FUN_0042c090_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x142;
	var2->field_0x10 = 0x18;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3 * 2;
	var2->field_0x24 = param_1->nbMesh * 2;
	var8 = (struct FUN_0042c090_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				union NJS_COLOR *var18[4];
				int var12;
				int var13;

				for (var12 = 0; var12 != 4; var12++)
				{
					var17.field_0x0[var12] = *var3++;
					var18[var12] = var9++;
				}
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						var8->field_0xc = var1;
						var8->field_0x10 = var18[var12 + var13]->tex.u * 0.003921569f;
						var8->field_0x14 = var18[var12 + var13]->tex.v * 0.003921569f;
						var8++;
					}
				}
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				struct FUN_0042c730_0 var19;
				union NJS_COLOR *var18[4];
				int var12;
				int var13;

				for (var12 = 0; var12 != 4; var12++)
				{
					var17.field_0x0[var12] = *var3++;
					var19.field_0x0[var12] = var10++->color;
					var18[var12] = var9++;
				}
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						var8->field_0xc = var19.field_0x0[var17.field_0x0[var12 + var13]];
						var8->field_0x10 = var18[var12 + var13]->tex.u * 0.003921569f;
						var8->field_0x14 = var18[var12 + var13]->tex.v * 0.003921569f;
						var8++;
					}
				}
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042f350
static void FUN_0042f350(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x52;
	var2->field_0x10 = 0x1c;
	var2->field_0x14 = 5;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var10 = param_1->vertcolor;
	var15 = param_1->nbMesh;
	var4 = var3;
	var6 = 0;
	for (var5 = var15; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	var2->field_0x24 = var6 - 2;
	var8 = (struct FUN_0042cef0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		var5 = param_1->nbMesh;
		if (var10 == NULL)
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
				var8++;
				for (; var7 != 0; var7--, var8++, var3++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = param_3[var14];
					var8->field_0x18 = var1;
				}
				var3--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
				var8++;
				var3++;
			}
		}
		else
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
				var8++;
				for (; var7 != 0; var7--, var8++, var3++, var10++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = param_3[var14];
					var8->field_0x18 = var10->color;
				}
				var3--;
				var10--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
				var8++;
				var3++;
				var10++;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042f6a0
static void FUN_0042f6a0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x52;
	var2->field_0x10 = 0x1c;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var10 = param_1->vertcolor;
	var3 = param_1->meshes;
	var6 = param_1->nbMesh * 3;
	var2->field_0x24 = param_1->nbMesh;
	var8 = (struct FUN_0042cef0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042f7d0
static void FUN_0042f7d0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	struct FUN_0042cef0_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x52;
	var2->field_0x10 = 0x1c;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3 * 2;
	var2->field_0x24 = param_1->nbMesh * 2;
	var8 = (struct FUN_0042cef0_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				int var12;
				int var13;

				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						UNKNOWN_NORMAL_COPY_MACRO(&var8->field_0xc, &param_3[var17.field_0x0[var12 + var13]]);
						var8->field_0x18 = var1;
						var8++;
					}
				}
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				struct FUN_0042c730_0 var19;
				int var12;
				int var13;

				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var19 = *(struct FUN_0042c730_0 *)var10;
				var3 += 4;
				var10 += 4;
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						UNKNOWN_NORMAL_COPY_MACRO(&var8->field_0xc, &param_3[var17.field_0x0[var12 + var13]]);
						var8->field_0x18 = var19.field_0x0[var17.field_0x0[var12 + var13]];
						var8++;
					}
				}
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042f9e0
static void FUN_0042f9e0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x152;
	var2->field_0x10 = 0x24;
	var2->field_0x14 = 5;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var15 = param_1->nbMesh;
	var4 = var3;
	var6 = 0;
	for (var5 = var15; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	var2->field_0x24 = var6 - 2;
	var8 = (struct FUN_0042d250_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		var5 = param_1->nbMesh;
		if (var10 == NULL)
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
				var8++;
				for (; var7 != 0; var7--, var8++, var3++, var9++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = param_3[var14];
					var8->field_0x18 = var1;
					if (g_buvTOvu)
					{
						var8->field_0x1c = var9->tex.v * 0.003921569f;
						var8->field_0x20 = var9->tex.u * 0.003921569f;
					}
					else
					{
						var8->field_0x1c = var9->tex.u * 0.003921569f;
						var8->field_0x20 = var9->tex.v * 0.003921569f;
					}
				}
				var3--;
				var9--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
				var8++;
				var3++;
				var9++;
			}
		}
		else
		{
			for (; var5 != 0; var5--)
			{
				var7 = *var3++ & 0x3fff;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
				var8++;
				for (; var7 != 0; var7--, var8++, var3++, var9++, var10++)
				{
					var14 = *var3;
					var8->field_0x0 = param_2[var14];
					var8->field_0xc = param_3[var14];
					var8->field_0x18 = var10->color;
					if (g_buvTOvu)
					{
						var8->field_0x1c = var9->tex.v * 0.003921569f;
						var8->field_0x20 = var9->tex.u * 0.003921569f;
					}
					else
					{
						var8->field_0x1c = var9->tex.u * 0.003921569f;
						var8->field_0x20 = var9->tex.v * 0.003921569f;
					}
				}
				var3--;
				var9--;
				var10--;
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
				var8++;
				var3++;
				var9++;
				var10++;
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// FUNCTION: SADX 0x0042fef0
static void FUN_0042fef0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x152;
	var2->field_0x10 = 0x24;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3;
	var2->field_0x24 = param_1->nbMesh;
	var8 = (struct FUN_0042d250_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var9++, var3++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var9++, var3++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var10->color;
				if (g_buvTOvu)
				{
					var8->field_0x1c = var9->tex.v * 0.003921569f;
					var8->field_0x20 = var9->tex.u * 0.003921569f;
				}
				else
				{
					var8->field_0x1c = var9->tex.u * 0.003921569f;
					var8->field_0x20 = var9->tex.v * 0.003921569f;
				}
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// DIFF: code: the store of the normal's last part comes one instruction earlier in the game.
// FUNCTION: SADX 0x004300e0
static void FUN_004300e0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	struct FUN_004350b0_2 *var2;
	unsigned long var1;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var5;
	int var6;
	struct FUN_0042d250_0 *var8;

	var2 = (struct FUN_004350b0_2 *)param_1->ext;
	var2->field_0x8 = 0x152;
	var2->field_0x10 = 0x24;
	var2->field_0x14 = 4;
	var2->field_0x18 = 0;
	var2->field_0x20 = 0;
	var1 = _nj_basic_diff_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3 * 2;
	var2->field_0x24 = param_1->nbMesh * 2;
	var8 = (struct FUN_0042d250_0 *)FUN_0042e540(var2, var6);
	if (var8 != NULL)
	{
		if (var10 == NULL)
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				union NJS_COLOR *var18[4];
				int var12;
				int var13;

				for (var12 = 0; var12 != 4; var12++)
				{
					var17.field_0x0[var12] = *var3++;
					var18[var12] = var9++;
				}
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						UNKNOWN_NORMAL_COPY_MACRO(&var8->field_0xc, &param_3[var17.field_0x0[var12 + var13]]);
						var8->field_0x18 = var1;
						var8->field_0x1c = var18[var12 + var13]->tex.u * 0.003921569f;
						var8->field_0x20 = var18[var12 + var13]->tex.v * 0.003921569f;
						var8++;
					}
				}
			}
		}
		else
		{
			for (var5 = var6; var5 != 0; var5 -= 6)
			{
				struct FUN_0042bfa0_0 var17;
				struct FUN_0042c730_0 var19;
				union NJS_COLOR *var18[4];
				int var12;
				int var13;

				for (var12 = 0; var12 != 4; var12++)
				{
					var17.field_0x0[var12] = *var3++;
					var19.field_0x0[var12] = var10++->color;
					var18[var12] = var9++;
				}
				for (var12 = 0; var12 != 2; var12++)
				{
					for (var13 = 0; var13 != 3; var13++)
					{
						var8->field_0x0 = param_2[var17.field_0x0[var12 + var13]];
						UNKNOWN_NORMAL_COPY_MACRO(&var8->field_0xc, &param_3[var17.field_0x0[var12 + var13]]);
						var8->field_0x18 = var19.field_0x0[var17.field_0x0[var12 + var13]];
						var8->field_0x1c = var18[var12 + var13]->tex.u * 0.003921569f;
						var8->field_0x20 = var18[var12 + var13]->tex.v * 0.003921569f;
						var8++;
					}
				}
			}
		}
	}
	if (var2->field_0xc != NULL)
	{
		var2->field_0xc->Unlock();
	}
}

// PLACEHOLDER: UNKNOWN_UPDATE_MODEL_INLINE: updates the meshes of one model, a function of its own because the exe keeps the call for each mesh.
static __inline void UNKNOWN_UPDATE_MODEL_INLINE(struct NJS_MODEL *param_1)
{
	struct NJS_MESHSET *var1;
	int var2;

	var1 = param_1->meshsets;
	for (var2 = param_1->nbMeshset; var2 != 0; var2--, var1++)
	{
		_njDirectUpdateMesh(param_1, var1);
	}
}

// FUNCTION: SADX 0x00430390
void njDirectUpdateObject(struct obj *param_1)
{
	unsigned int var1;
	struct NJS_MODEL *var2;

	do
	{
		var1 = param_1->evalflags;
		if ((var1 & 8) == 0)
		{
			var2 = param_1->model;
			if (var2 != NULL)
			{
				UNKNOWN_UPDATE_MODEL_INLINE(var2);
			}
		}
		if ((var1 & 0x10) == 0)
		{
			njDirectUpdateObject(param_1->child);
		}
		param_1 = param_1->sibling;
	} while (param_1 != NULL);
}

// GLOBAL: SADX 0x01c6ed90
static void (*DAT_01c6ed90[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042e9a0,
	FUN_0042ea90,
	NULL,
	FUN_0042e700,
};

// GLOBAL: SADX 0x01c6eda0
static void (*DAT_01c6eda0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042efa0,
	FUN_0042f0f0,
	NULL,
	FUN_0042ec30,
};

// GLOBAL: SADX 0x01c6edb0
static void (*DAT_01c6edb0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042f6a0,
	FUN_0042f7d0,
	NULL,
	FUN_0042f350,
};

// GLOBAL: SADX 0x01c6edc0
static void (*DAT_01c6edc0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042fef0,
	FUN_004300e0,
	NULL,
	FUN_0042f9e0,
};

// GLOBAL: SADX 0x01c6edd0
void (**DAT_01c6edd0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	DAT_01c6ed90,
	DAT_01c6eda0,
	DAT_01c6edb0,
	DAT_01c6edc0,
};
