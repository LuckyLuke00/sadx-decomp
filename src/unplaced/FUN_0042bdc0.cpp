#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x0042bdc0
void FUN_0042bdc0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLock(&_st_d3d_vs_[5], var6, var2);
	for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDraw(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042bf00
void FUN_0042bf00(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLockList(&_st_d3d_vs_[5], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5--, var8++, var3++)
		{
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = var1;
		}
	}
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDrawList(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042bfa0
void FUN_0042bfa0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var5;
	int var6;
	struct FUN_0042bdc0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLockList(&_st_d3d_vs_[5], var6, var2);
	if (var8 != NULL)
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
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDrawList(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042c090
void FUN_0042c090(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLock(&_st_d3d_vs_[7], var6, var2);
	for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDraw(&_st_d3d_vs_[7]);
}

// FUNCTION: SADX 0x0042c230
void FUN_0042c230(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLockList(&_st_d3d_vs_[7], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5--, var8++, var9++, var3++)
		{
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = var1;
			var8->field_0x10 = var9->tex.u * 0.003921569f;
			var8->field_0x14 = var9->tex.v * 0.003921569f;
		}
	}
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDrawList(&_st_d3d_vs_[7]);
}

// FUNCTION: SADX 0x0042c300
void FUN_0042c300(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var5;
	int var6;
	struct FUN_0042c090_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLockList(&_st_d3d_vs_[7], var6, var2);
	if (var8 != NULL)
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
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDrawList(&_st_d3d_vs_[7]);
}

// FUNCTION: SADX 0x0042c450
void FUN_0042c450(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLock(&_st_d3d_vs_[5], var6, var2);
	if ((_nj_basic_attr_ & 4) == 0)
	{
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDraw(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042c660
void FUN_0042c660(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042bdc0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLockList(&_st_d3d_vs_[5], var6, var2);
	if (var8 != NULL)
	{
		if ((_nj_basic_attr_ & 4) == 0)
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
			for (var5 = var6; var5 != 0; var5--, var8++, var3++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = var1;
			}
		}
	}
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDrawList(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042c730
void FUN_0042c730(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var16;
	int var5;
	int var6;
	struct FUN_0042bdc0_0 *var8;

	var3 = param_1->meshes;
	var16 = _nj_basic_attr_;
	var6 = param_1->nbMesh * 3 * 2;
	var2 = _nj_basic_cull_;
	var10 = param_1->vertcolor;
	stVSReady(&_st_d3d_vs_[5]);
	var8 = (struct FUN_0042bdc0_0 *)stVSLockList(&_st_d3d_vs_[5], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5 -= 6)
		{
			struct FUN_0042bfa0_0 var17;
			struct FUN_0042c730_0 var19;
			int var12;
			int var13;

			if ((var16 & 4) == 0)
			{
				for (var12 = 0; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = (var10++)->color;
					var17.field_0x0[var12] = *var3++;
				}
			}
			else
			{
				var12 = 0;
				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = _njCalcOffsetMaterial(var10++);
				}
			}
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
	stVSUnlock(&_st_d3d_vs_[5]);
	stVSDrawList(&_st_d3d_vs_[5]);
}

// FUNCTION: SADX 0x0042c890
void FUN_0042c890(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var16;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var10 = param_1->vertcolor;
	var2 = _nj_basic_cull_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var16 = _nj_basic_attr_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLock(&_st_d3d_vs_[7], var6, var2);
	if ((var16 & 4) == 0)
	{
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
			var3++;
			var9++;
			var10++;
		}
	}
	else
	{
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
		{
			var7 = *var3++ & 0x3fff;
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = _njCalcOffsetMaterial(var10);
			var8->field_0x10 = var9->tex.u * 0.003921569f;
			var8->field_0x14 = var9->tex.v * 0.003921569f;
			var8++;
			for (; var7 != 0; var7--, var8++, var3++, var9++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = _njCalcOffsetMaterial(var10);
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
			}
			var3--;
			var9--;
			var10--;
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = _njCalcOffsetMaterial(var10);
			var8->field_0x10 = var9->tex.u * 0.003921569f;
			var8->field_0x14 = var9->tex.v * 0.003921569f;
			var8++;
			var3++;
			var9++;
			var10++;
		}
	}
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDraw(&_st_d3d_vs_[7]);
}

// FUNCTION: SADX 0x0042cbc0
void FUN_0042cbc0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var16;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042c090_0 *var8;

	var10 = param_1->vertcolor;
	var2 = _nj_basic_cull_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var16 = _nj_basic_attr_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLockList(&_st_d3d_vs_[7], var6, var2);
	if (var8 != NULL)
	{
		if ((var16 & 4) == 0)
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
		else
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++, var10++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = _njCalcOffsetMaterial(var10);
				var8->field_0x10 = var9->tex.u * 0.003921569f;
				var8->field_0x14 = var9->tex.v * 0.003921569f;
			}
		}
	}
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDrawList(&_st_d3d_vs_[7]);
}

// DIFF: code: the game keeps the index pointer in memory during the whole loop.
// FUNCTION: SADX 0x0042cd20
void FUN_0042cd20(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var16;
	int var5;
	int var6;
	struct FUN_0042c090_0 *var8;

	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var16 = _nj_basic_attr_;
	var10 = param_1->vertcolor;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[7]);
	var8 = (struct FUN_0042c090_0 *)stVSLockList(&_st_d3d_vs_[7], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5 -= 6)
		{
			struct FUN_0042bfa0_0 var17;
			struct FUN_0042c730_0 var19;
			union NJS_COLOR *var18[4];
			int var12;
			int var13;

			if ((var16 & 4) == 0)
			{
				for (var12 = 0; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = (var10++)->color;
					var17.field_0x0[var12] = *var3++;
					var18[var12] = var9++;
				}
			}
			else
			{
				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (var12 = 0; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = _njCalcOffsetMaterial(var10++);
					var18[var12] = var9++;
				}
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
	stVSUnlock(&_st_d3d_vs_[7]);
	stVSDrawList(&_st_d3d_vs_[7]);
}

// FUNCTION: SADX 0x0042cef0
void FUN_0042cef0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLock(&_st_d3d_vs_[6], var6, var2);
	for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDraw(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042d070
void FUN_0042d070(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLockList(&_st_d3d_vs_[6], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5--, var8++, var3++)
		{
			var14 = *var3;
			var8->field_0x0 = param_2[var14];
			var8->field_0xc = param_3[var14];
			var8->field_0x18 = var1;
		}
	}
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDrawList(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042d130
void FUN_0042d130(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var5;
	int var6;
	struct FUN_0042cef0_0 *var8;

	var1 = _nj_basic_color_;
	var2 = _nj_basic_cull_;
	var3 = param_1->meshes;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLockList(&_st_d3d_vs_[6], var6, var2);
	if (var8 != NULL)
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
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDrawList(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042d250
void FUN_0042d250(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	Sint16 *var4;
	int var5;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLock(&_st_d3d_vs_[8], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = param_1->nbMesh; var5 != 0; var5--)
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
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDraw(&_st_d3d_vs_[8]);
}

// FUNCTION: SADX 0x0042d4c0
void FUN_0042d4c0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLockList(&_st_d3d_vs_[8], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++)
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
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDrawList(&_st_d3d_vs_[8]);
}

// FUNCTION: SADX 0x0042d5d0
void FUN_0042d5d0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var5;
	int var6;
	struct FUN_0042d250_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLockList(&_st_d3d_vs_[8], var6, var2);
	if (var8 != NULL)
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
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDrawList(&_st_d3d_vs_[8]);
}

// FUNCTION: SADX 0x0042d750
void FUN_0042d750(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var16;
	Sint16 *var4;
	int var5;
	int var15;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var16 = _nj_basic_attr_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLock(&_st_d3d_vs_[6], var6, var2);
	if ((var16 & 4) == 0)
	{
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
		for (var15 = param_1->nbMesh; var15 != 0; var15--)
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
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDraw(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042d9f0
void FUN_0042d9f0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	int var16;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042cef0_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var2 = _nj_basic_cull_;
	var16 = _nj_basic_attr_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLockList(&_st_d3d_vs_[6], var6, var2);
	if (var8 != NULL)
	{
		if ((var16 & 4) == 0)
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
			for (var5 = var6; var5 != 0; var5--, var8++, var3++)
			{
				var14 = *var3;
				var8->field_0x0 = param_2[var14];
				var8->field_0xc = param_3[var14];
				var8->field_0x18 = var1;
			}
		}
	}
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDrawList(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042db10
void FUN_0042db10(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var10;
	int var16;
	int var5;
	int var6;
	struct FUN_0042cef0_0 *var8;

	var3 = param_1->meshes;
	var10 = param_1->vertcolor;
	var16 = _nj_basic_attr_;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[6]);
	var8 = (struct FUN_0042cef0_0 *)stVSLockList(&_st_d3d_vs_[6], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5 -= 6)
		{
			struct FUN_0042bfa0_0 var17;
			struct FUN_0042c730_0 var19;
			int var12;
			int var13;

			if ((var16 & 4) == 0)
			{
				for (var12 = 0; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = (var10++)->color;
					var17.field_0x0[var12] = *var3++;
				}
			}
			else
			{
				var12 = 0;
				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (; var12 != 4; var12++)
				{
					var19.field_0x0[var12] = _njCalcOffsetMaterial(var10++);
				}
			}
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
	stVSUnlock(&_st_d3d_vs_[6]);
	stVSDrawList(&_st_d3d_vs_[6]);
}

// FUNCTION: SADX 0x0042dcb0
void FUN_0042dcb0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var16;
	Sint16 *var4;
	int var5;
	int var6;
	Sint16 var7;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var16 = _nj_basic_attr_;
	var6 = 0;
	var4 = var3;
	for (var5 = param_1->nbMesh; var5 != 0; var5--)
	{
		var7 = *var4++ & 0x3fff;
		var6 += var7 + 2;
		var4 += var7;
	}
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLock(&_st_d3d_vs_[8], var6, var2);
	if ((var16 & 4) == 0)
	{
		for (var5 = param_1->nbMesh; var5 != 0; var5--)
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
		for (var5 = param_1->nbMesh; var5 != 0; var5--)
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
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDraw(&_st_d3d_vs_[8]);
}

// FUNCTION: SADX 0x0042e110
void FUN_0042e110(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var1;
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	int var16;
	int var5;
	int var6;
	Sint16 var14;
	struct FUN_0042d250_0 *var8;

	var1 = _nj_basic_color_;
	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var2 = _nj_basic_cull_;
	var16 = _nj_basic_attr_;
	var6 = param_1->nbMesh * 3;
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLockList(&_st_d3d_vs_[8], var6, var2);
	if (var8 != NULL)
	{
		if ((var16 & 4) == 0)
		{
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++)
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
			for (var5 = var6; var5 != 0; var5--, var8++, var3++, var9++)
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
	}
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDrawList(&_st_d3d_vs_[8]);
}

// DIFF: code: the game clears the counter and stores the normal's last part a few instructions earlier.
// FUNCTION: SADX 0x0042e2e0
void FUN_0042e2e0(struct NJS_MESHSET *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	unsigned long var2;
	Sint16 *var3;
	union NJS_COLOR *var9;
	union NJS_COLOR *var10;
	int var16;
	int var5;
	int var6;
	struct FUN_0042d250_0 *var8;

	var3 = param_1->meshes;
	var9 = param_1->vertuv;
	var10 = param_1->vertcolor;
	var16 = _nj_basic_attr_;
	var2 = _nj_basic_cull_;
	var6 = param_1->nbMesh * 3 * 2;
	stVSReady(&_st_d3d_vs_[8]);
	var8 = (struct FUN_0042d250_0 *)stVSLockList(&_st_d3d_vs_[8], var6, var2);
	if (var8 != NULL)
	{
		for (var5 = var6; var5 != 0; var5 -= 6)
		{
			struct FUN_0042bfa0_0 var17;
			struct FUN_0042c730_0 var19;
			union NJS_COLOR *var18[4];
			int var12;
			int var13;

			if ((var16 & 4) == 0)
			{
				for (var12 = 0; var12 != 4; var12++)
				{
					var17.field_0x0[var12] = *var3++;
					var19.field_0x0[var12] = (var10++)->color;
					var18[var12] = var9++;
				}
			}
			else
			{
				var17 = *(struct FUN_0042bfa0_0 *)var3;
				var3 += 4;
				for (var12 = 0; var12 != 4; var12++)
				{
					var18[var12] = var9++;
					var19.field_0x0[var12] = _njCalcOffsetMaterial(var10++);
				}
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
	stVSUnlock(&_st_d3d_vs_[8]);
	stVSDrawList(&_st_d3d_vs_[8]);
}

// GLOBAL: SADX 0x01c6ec80
static void (*DAT_01c6ec80[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042bf00,
	FUN_0042bfa0,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042bdc0,
};

// GLOBAL: SADX 0x01c6ec90
static void (*DAT_01c6ec90[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042c230,
	FUN_0042c300,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042c090,
};

// GLOBAL: SADX 0x01c6eca0
static void (*DAT_01c6eca0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042c660,
	FUN_0042c730,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042c450,
};

// GLOBAL: SADX 0x01c6ecb0
static void (*DAT_01c6ecb0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042cbc0,
	FUN_0042cd20,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042c890,
};

// GLOBAL: SADX 0x01c6ecc0
static void (*DAT_01c6ecc0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042d070,
	FUN_0042d130,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042cef0,
};

// GLOBAL: SADX 0x01c6ecd0
static void (*DAT_01c6ecd0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042d4c0,
	FUN_0042d5d0,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042d250,
};

// GLOBAL: SADX 0x01c6ece0
static void (*DAT_01c6ece0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042d9f0,
	FUN_0042db10,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042d750,
};

// GLOBAL: SADX 0x01c6ecf0
static void (*DAT_01c6ecf0[4])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	FUN_0042e110,
	FUN_0042e2e0,
	(void (*)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *))FUN_007d21b0,
	FUN_0042dcb0,
};

// GLOBAL: SADX 0x01c6ed00
void (**_nj_basic_df_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	DAT_01c6ec80,
	DAT_01c6ec90,
	DAT_01c6eca0,
	DAT_01c6ecb0,
	DAT_01c6ecc0,
	DAT_01c6ecd0,
	DAT_01c6ece0,
	DAT_01c6ecf0,
};

// GLOBAL: SADX 0x01c6ed20
void (**_nj_basic_df_cm_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *) =
{
	DAT_01c6ec80,
	DAT_01c6ec90,
	DAT_01c6ec80,
	DAT_01c6ec90,
	DAT_01c6ecc0,
	DAT_01c6ecd0,
	DAT_01c6ecc0,
	DAT_01c6ecd0,
};
