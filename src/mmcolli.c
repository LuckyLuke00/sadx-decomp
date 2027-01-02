#include "decls.h"
extern unsigned long matctr;
extern NJS_MATRIX DAT_05cced18[0x80];
extern int DAT_05cced14;

// FUNCTION: SADX 0x00570bf0
long CalcMMMatrix(float (*inpmat)[16], struct NJS_ACTION *actptr, float motfrm, unsigned long srcnmb, float (*ansmat)[16])
{
	unsigned int local_1c;
	struct SMMparams smmp;

	matctr = 0;
	DAT_05cced14 = srcnmb + 1;
	if ((unsigned int)DAT_05cced14 > 0x80)
	{
		DAT_05cced14 = 0x80;
	}
	njPushMatrix(0);
	if (inpmat != 0)
	{
		njSetMatrix(0, (NJS_MATRIX *)inpmat);
	}
	smmp.mot = actptr->motion->mdata;
	smmp.mbp = (float (*)[16])DAT_05cced18;
	smmp.type = actptr->motion->type;
	smmp.motfrm = actptr->motion->nbFrame;
	local_1c = (unsigned int)motfrm / actptr->motion->nbFrame;
	smmp.frm = motfrm - local_1c * actptr->motion->nbFrame;
	ScanMotionModel(actptr->object, &smmp);
	if (ansmat != 0)
	{
		njSetMatrix((NJS_MATRIX *)ansmat, (NJS_MATRIX *)DAT_05cced18[srcnmb]);
	}
	njPopMatrix(1);
	return 1;
}

// FUNCTION: SADX 0x00570d00
struct obj *ScanMotionModel(struct obj *obj, struct SMMparams *smmpp)
{
	float local_c0;
	float *local_bcl;
	float *local_b8x;
	float local_b4r;
	float local_b0g;
	int local_acm;
	int local_a8k;
	int local_a4y;
	int local_a0t;
	int *local_9cp;
	int local_98j;
	int local_94w;
	int *local_90p;
	float local_8cg;
	float *local_88g;
	float *local_84j;
	float local_80w;
	float local_7cz;
	unsigned long local_78;
	float local_74;
	char *local_70;
	int local_6c;
	void *local_68j;
	char *local_64g;
	int local_60w;
	int local_5cp;
	int local_58u;
	int local_54q;
	int *local_50t;
	int local_4c;
	int local_48q;
	int *local_44s;
	float local_40u;
	float *local_3ch;
	float *local_38x;
	float local_34g;
	float local_30h;
	unsigned long local_2cm;
	float local_28k;
	char *local_24k;
	int local_20g;
	void *local_1cp;
	char *local_18o;
	long local_14s;
	int local_10l;
	struct obj *local_ci;
	int local_8g;

	matctr++;
	if (matctr > DAT_05cced14)
	{
		matctr = DAT_05cced14;
		return 0;
	}
	local_8g = 0;
	local_14s = smmpp->type;
	for (local_10l = 1; local_8g < 5 && local_14s != 0; local_8g++, local_14s = ~local_10l & local_14s, local_10l <<= 1)
	{
	}
	njPushMatrix(0);
	switch (local_8g)
	{
	case 2:
		local_1cp = smmpp->mot;
		for (local_20g = 0; local_20g < 2; local_20g++)
		{
			if (*(int *)((char *)local_1cp + local_20g * 4) == 0)
			{
				switch (local_20g)
				{
				case 0:
					njTranslateV(0, (struct NJS_POINT3 *)obj->pos);
					break;
				case 1:
					if ((obj->evalflags & 2) == 0)
					{
						njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
					}
				}
				continue;
			}
			local_2cm = (unsigned long)smmpp->frm;
			local_24k = (char *)*(int *)((char *)local_1cp + local_20g * 4);
			for (local_18o = local_24k + 0x10; local_2cm > *(int *)local_24k && local_2cm >= *(int *)local_18o; local_24k += 0x10, local_18o += 0x10)
			{
			}
			if (*(int *)local_24k == smmpp->motfrm - 1)
			{
				local_18o = (char *)*(int *)((char *)local_1cp + local_20g * 4);
				local_28k = smmpp->frm - (unsigned int)*(int *)local_24k;
			}
			else
			{
				local_28k = (smmpp->frm - (unsigned int)*(int *)local_24k) / (unsigned int)(*(int *)local_18o - *(int *)local_24k);
			}
			switch (local_20g)
			{
			case 0:
				local_3ch = (float *)(local_24k + 4);
				local_38x = (float *)(local_18o + 4);
				local_34g = *local_3ch;
				local_3ch++;
				local_30h = *local_3ch;
				local_3ch++;
				local_40u = *local_3ch;
				local_3ch++;
				local_34g = (*local_38x - local_34g) * local_28k + local_34g;
				local_38x++;
				local_30h = (*local_38x - local_30h) * local_28k + local_30h;
				local_38x++;
				local_40u = (*local_38x - local_40u) * local_28k + local_40u;
				local_38x++;
				FUN_0067d830(0, local_34g, local_30h, local_40u);
				break;
			case 1:
				local_50t = (int *)(local_24k + 4);
				local_44s = (int *)(local_18o + 4);
				local_4c = *local_50t;
				local_50t++;
				local_54q = *local_50t;
				local_50t++;
				local_5cp = *local_50t;
				local_50t++;
				local_60w = SubAngle(local_4c, *local_44s++);
				local_48q = SubAngle(local_54q, *local_44s++);
				local_58u = SubAngle(local_5cp, *local_44s++);
				local_60w = (int)(local_60w * local_28k) + local_4c;
				local_48q = (int)(local_48q * local_28k) + local_54q;
				local_58u = (int)(local_58u * local_28k) + local_5cp;
				njRotateXYZ(0, local_60w, local_48q, local_58u);
			}
		}
		if ((obj->evalflags & 4) == 0)
		{
			njScaleV(0, (struct NJS_POINT3 *)obj->scl);
		}
		local_1cp = (char *)local_1cp + 0x10;
		smmpp->mot = local_1cp;
		break;
	case 3:
		local_68j = smmpp->mot;
		for (local_6c = 0; local_6c < 3; local_6c++)
		{
			if (*(int *)((char *)local_68j + local_6c * 4) == 0)
			{
				switch (local_6c)
				{
				case 0:
					if ((obj->evalflags & 1) == 0)
					{
						njTranslateV(0, (struct NJS_POINT3 *)obj->pos);
					}
					break;
				case 1:
					if ((obj->evalflags & 2) == 0)
					{
						njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
					}
					break;
				case 2:
					if ((obj->evalflags & 4) == 0)
					{
						njScaleV(0, (struct NJS_POINT3 *)obj->scl);
					}
				}
				continue;
			}
			local_78 = (unsigned long)smmpp->frm;
			local_70 = (char *)*(int *)((char *)local_68j + local_6c * 4);
			for (local_64g = local_70 + 0x10; local_78 > *(int *)local_70 && local_78 >= *(int *)local_64g; local_70 += 0x10, local_64g += 0x10)
			{
			}
			if (*(int *)local_70 == smmpp->motfrm - 1)
			{
				local_64g = (char *)*(int *)((char *)local_68j + local_6c * 4);
				local_74 = smmpp->frm - (unsigned int)*(int *)local_70;
			}
			else
			{
				local_74 = (smmpp->frm - (unsigned int)*(int *)local_70) / (unsigned int)(*(int *)local_64g - *(int *)local_70);
			}
			switch (local_6c)
			{
			case 0:
				local_88g = (float *)(local_70 + 4);
				local_84j = (float *)(local_64g + 4);
				local_80w = *local_88g;
				local_88g++;
				local_7cz = *local_88g;
				local_88g++;
				local_8cg = *local_88g;
				local_88g++;
				local_80w = (*local_84j - local_80w) * local_74 + local_80w;
				local_84j++;
				local_7cz = (*local_84j - local_7cz) * local_74 + local_7cz;
				local_84j++;
				local_8cg = (*local_84j - local_8cg) * local_74 + local_8cg;
				local_84j++;
				FUN_0067d830(0, local_80w, local_7cz, local_8cg);
				break;
			case 1:
				local_9cp = (int *)(local_70 + 4);
				local_90p = (int *)(local_64g + 4);
				local_98j = *local_9cp;
				local_9cp++;
				local_a0t = *local_9cp;
				local_9cp++;
				local_a8k = *local_9cp;
				local_9cp++;
				local_acm = SubAngle(local_98j, *local_90p++);
				local_94w = SubAngle(local_a0t, *local_90p++);
				local_a4y = SubAngle(local_a8k, *local_90p++);
				local_acm = (int)(local_acm * local_74) + local_98j;
				local_94w = (int)(local_94w * local_74) + local_a0t;
				local_a4y = (int)(local_a4y * local_74) + local_a8k;
				njRotateXYZ(0, local_acm, local_94w, local_a4y);
				break;
			case 2:
				local_bcl = (float *)(local_70 + 4);
				local_b8x = (float *)(local_64g + 4);
				local_c0 = *local_bcl;
				local_bcl++;
				local_b0g = *local_bcl;
				local_bcl++;
				local_b4r = *local_bcl;
				local_bcl++;
				local_c0 = (*local_b8x - local_c0) * local_74 + local_c0;
				local_b8x++;
				local_b0g = (*local_b8x - local_b0g) * local_74 + local_b0g;
				local_b8x++;
				local_b4r = (*local_b8x - local_b4r) * local_74 + local_b4r;
				local_b8x++;
				FUN_0067d2d0(0, local_c0, local_b0g, local_b4r);
			}
		}
		local_68j = (char *)local_68j + 0x18;
		smmpp->mot = local_68j;
		break;
	default:
		while (1)
		{
		}
	}
	njGetMatrix((NJS_MATRIX *)smmpp->mbp);
	smmpp->mbp++;
	for (local_ci = obj->child; local_ci != 0; local_ci = ScanMotionModel(local_ci, smmpp))
	{
	}
	njPopMatrix(1);
	return obj->sibling;
}

// FUNCTION: SADX 0x00571750
long GetMMMatrix(unsigned long srcnmb, float (*ansmat)[16])
{
	if (srcnmb >= matctr)
	{
		return 0;
	}
	njSetMatrix((NJS_MATRIX *)ansmat, &DAT_05cced18[srcnmb]);
	return 1;
}
