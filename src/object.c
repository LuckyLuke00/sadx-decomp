#include "decls.h"
#include "unplaced/FUN_00500c70.h"
void ObjectGCollisionDisplay___Mesh(struct task *tp);
void FUN_00422560(int param_1);
void FUN_005015e0(void *param_1);
void FUN_00501300(struct task *param_1, struct obj *param_2);
extern int loop_count;
extern struct obj *pObjectForDrawing;
extern struct obj *pNewObjectForDrawing;

// FUNCTION: SADX 0x004ff920
void ObjectCCollision_setWZ(struct task *tp)
{
	tp->twp->flag |= 0x4000;
}

// FUNCTION: SADX 0x004ff940
void ObjectCCollision_setNWZ(struct task *tp)
{
	tp->twp->flag |= 0x8000;
}

// FUNCTION: SADX 0x004ff960
void ObjectCCollision_setMeshWZ(struct task *tp)
{
	tp->twp->flag |= 0x6000;
}

// FUNCTION: SADX 0x004ff980
void ObjectCCollision_setMeshNWZ(struct task *tp)
{
	tp->twp->flag |= 0xa000;
}

// FUNCTION: SADX 0x004ff9a0
long ObjectMovableInitialize(struct taskwk *twp, struct motionwk *mwp, unsigned long mode)
{
	if (mwp == 0)
	{
		return 0;
	}
	switch (mode)
	{
		case 4:
			mwp->rad = 5.0f;
			mwp->weight = 0.02f;
			twp->flag = (short)(twp->flag | 0x240);
			break;
		case 5:
			mwp->rad = 20.0f;
			mwp->weight = 0.1f;
			twp->flag = (short)(twp->flag | 0x640);
			break;
		case 6:
			mwp->rad = 30.0f;
			mwp->weight = 0.2f;
			twp->flag = (short)(twp->flag | 0x640);
			break;
		case 7:
			mwp->rad = 5.0f;
			mwp->weight = 1.0f;
			twp->flag = (short)(twp->flag | 0x840);
			break;
		default:
			return 0;
	}
	twp->id = (unsigned char)mode;
	return 1;
}

// FUNCTION: SADX 0x00500320
void ObjectSwingableRegularExecute(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;
	local_cg = tp->twp;
	local_8g = tp->mwp;
	EntryColliList(local_cg);
	ObjectSetupInput(local_cg, local_8g);
}

// FUNCTION: SADX 0x00500360
void ObjectSetupInput(struct taskwk *twp, struct motionwk *mwp)
{
	twp->flag &= (short)0xffc7;
	if (mwp != 0)
	{
		mwp->acc.z = 0.0f;
		mwp->acc.y = 0.0f;
		mwp->acc.x = 0.0f;
	}
}

// FUNCTION: SADX 0x005003a0
void OConvertVector_O2G(struct taskwk *twp, struct NJS_POINT3 *vp)
{
	struct NJS_POINT3 v;

	v.x = vp->x;
	v.y = vp->y;
	v.z = vp->z;
	njPushMatrix(&_nj_unit_matrix_);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (Uint16)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(0, (Uint16)twp->ang.y);
	}
	njCalcVector(0, &v, vp);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00500460
void InitObjects()
{
	struct obj *local_8g;
	struct task *local_cg;

	pObjectForDrawing = NULL;
	pNewObjectForDrawing = 0;
	local_8g = (struct obj *)CAlloc(1, 0x34);
	if (local_8g == NULL)
	{
		return;
	}
	pObjectForDrawing = local_8g;
	pNewObjectForDrawing = local_8g;
	local_8g->evalflags = 0x1f;
	local_8g->child = NULL;
	local_8g->sibling = NULL;
	local_8g->model = NULL;
	local_cg = CreateElementalTask(0, 3, DrawObjects);
	if (local_cg != NULL)
	{
		local_cg->dest = EndDrawObjects;
		local_cg->disp = DrawObjects;
	}
	ReviveSetObject();
	InitJumpPanel();
	ClrRocketTaskWorkBuff();
	InitReleaseBox();
	InitialDynamite();
	ClearAllSwitches();
	InitItemBoxManager();
}

// FUNCTION: SADX 0x00500530
void EndDrawObjects(struct task *tp)
{
	struct obj *local_8;

	pNewObjectForDrawing = 0;
	while (pObjectForDrawing != NULL)
	{
		local_8 = pObjectForDrawing->child;
		if (local_8 != NULL)
		{
			pObjectForDrawing->child = local_8->sibling;
		}
		else
		{
			local_8 = pObjectForDrawing;
			pObjectForDrawing = NULL;
		}
		Free(local_8);
	}
}

// FUNCTION: SADX 0x00500590
void DrawObjects(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count)
		return;
	SetObjectTexture();
	occ_DrawObject(local_8, pObjectForDrawing, 1.0f);
}

// FUNCTION: SADX 0x005005d0
void occ_DrawObject(struct taskwk *twp, struct obj *o, float clipScl)
{
	if (twp != NULL)
	{
		if ((twp->flag & 0x2000) != 0)
		{
			if ((twp->flag & 0x8000) != 0)
			{
				late_DrawObjectClipMesh(o, 0, clipScl);
			}
			else
			{
				late_DrawObjectClipMesh(o, 1, clipScl);
			}
		}
		else if ((twp->flag & 0x8000) != 0)
		{
			late_DrawObjectClipEx(o, 0, clipScl);
		}
		else if ((twp->flag & 0x4000) != 0)
		{
			late_DrawObjectClipEx(o, 1, clipScl);
		}
		else
		{
			ds_DrawObjectClip(o, clipScl);
		}
	}
	else
	{
		ds_DrawObjectClip(o, clipScl);
	}
}

// FUNCTION: SADX 0x005006a0
long ObjectNormal(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.l);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->exec = ObjectNormalDisplay;
			tp->disp = ObjectNormalDisplay;
			tp->dest = ObjectNormalExit;
		}
	}
	ObjectNormalDisplay(tp);
	return 0;
}

// FUNCTION: SADX 0x00500740
long ObjectNormal_LE(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.l);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->exec = ObjectNormalDisplay_LE;
			tp->disp = ObjectNormalDisplay_LE;
			tp->dest = ObjectNormalExit;
		}
	}
	ObjectNormalDisplay_LE(tp);
	return 0;
}

// FUNCTION: SADX 0x005007e0
void ObjectNormalExit(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (local_8->value.l != 0)
	{
		late_ReleaseTexture((NJS_TEXLIST *)local_8->value.l);
	}
}

// FUNCTION: SADX 0x00500810
void ObjectNormalDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	if (SetObjectTexture() == 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	occ_DrawObject(local_8, (struct obj *)local_8->counter.ptr, 1.0f);
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
}

// FUNCTION: SADX 0x00500920
void ObjectNormalDisplay_LE(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	if (SetObjectTexture() == 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	FUN_00422560(3);
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	occ_DrawObject(local_8, (struct obj *)local_8->counter.ptr, 1.0f);
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
	npSetZCompare();
}

// FUNCTION: SADX 0x00500a40
long ObjectScaleNormal(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.l);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->exec = ObjectScaleDisplay;
			tp->disp = ObjectScaleDisplay;
			tp->dest = ObjectNormalExit;
		}
	}
	ObjectScaleDisplay(tp);
	return 0;
}

// FUNCTION: SADX 0x00500ae0
void ObjectScaleDisplay(struct task *tp)
{
	struct taskwk *local_cg;
	float local_8g;

	local_cg = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	FUN_00422560(3);
	if (SetObjectTexture() == 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)local_cg->value.l);
	}
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	if (local_cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_cg->ang.x);
	}
	if (local_cg->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_cg->ang.y);
	}
	local_8g = FUN_00500c70(local_cg->scl.x + 1.0f, local_cg->scl.y + 1.0f, local_cg->scl.z + 1.0f);
	FUN_0067d2d0(0, local_cg->scl.x + 1.0f, local_cg->scl.y + 1.0f, local_cg->scl.z + 1.0f);
	occ_DrawObject(local_cg, (struct obj *)local_cg->counter.l, local_8g);
	njPopMatrix(1);
	npSetZCompare();
}

// FUNCTION: SADX 0x00500d30
long ObjectCCollision(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.l);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->dest = ObjectNormalExit;
			tp->exec = ObjectCCollisionExecute;
			tp->disp = ObjectNormalDisplay;
		}
	}
	ObjectNormalDisplay(tp);
	return 0;
}

// FUNCTION: SADX 0x00500dd0
void ObjectCCollisionExecute(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (FUN_004c39c0(tp) == 0)
	{
		EntryColliList(local_8);
		ObjectSetupInput(local_8, NULL);
	}
	if (tp->dest == ObjectNormalExit)
	{
		ObjectNormalDisplay(tp);
	}
}

// FUNCTION: SADX 0x00500e40
long ObjectCCollision_L(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut_L(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->dest = ObjectNormalExit;
			tp->exec = ObjectCCollisionExecute_L;
			tp->disp = ObjectNormalDisplay;
		}
	}
	ObjectNormalDisplay(tp);
	return 0;
}

// FUNCTION: SADX 0x00500ee0
void ObjectCCollisionExecute_L(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut_L(tp) != 0)
	{
		return;
	}
	if (FUN_004c39c0(tp) == 0)
	{
		EntryColliList(local_8);
		ObjectSetupInput(local_8, 0);
	}
	if (tp->dest == ObjectNormalExit)
	{
		ObjectNormalDisplay(tp);
	}
}

// FUNCTION: SADX 0x00500f50
long ObjectScaleCCollision(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.l);
	}
	if (CheckObjectTexture() != 0)
	{
		if (FUN_004c39c0(tp) == 0)
		{
			tp->dest = ObjectNormalExit;
			tp->exec = ObjectScaleCCollisionExecute;
			tp->disp = ObjectScaleDisplay;
		}
	}
	ObjectScaleDisplay(tp);
	return 0;
}

// FUNCTION: SADX 0x00500ff0
void ObjectScaleCCollisionExecute(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (FUN_004c39c0(tp) == 0)
	{
		EntryColliList(local_8);
		ObjectSetupInput(local_8, NULL);
	}
	if (tp->dest == ObjectNormalExit)
	{
		ObjectScaleDisplay(tp);
	}
}

// FUNCTION: SADX 0x00501060
long ObjectGCollision(struct task *tp)
{
	int local_10;
	struct obj *local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return 1;
	}
	if (CheckObjectTexture() != 0)
	{
		local_8g->value.l = 0;
	}
	else
	{
		NeonuLoadTexture((struct NJS_TEXLIST *)local_8g->value.l);
	}
	if (FUN_004c39c0(tp) == 0)
	{
		local_ci = GetMobileLandObject();
		local_8g->counter.l = (unsigned long)local_ci;
		local_ci->evalflags = *(int *)local_8g->timer.l & ~3;
		local_ci->scl[0] = 1.0f;
		local_ci->scl[1] = 1.0f;
		local_ci->scl[2] = 1.0f;
		local_ci->ang[0] = local_8g->ang.x;
		local_ci->ang[1] = local_8g->ang.y;
		local_ci->ang[2] = local_8g->ang.z;
		local_ci->pos[0] = local_8g->pos.x;
		local_ci->pos[1] = local_8g->pos.y;
		local_ci->pos[2] = local_8g->pos.z;
		local_ci->model = (struct NJS_MODEL *)*(int *)((char *)local_8g->timer.l + 4);
		local_ci->child = (struct obj *)*(int *)((char *)local_8g->timer.l + 0x2c);
		local_ci->sibling = (struct obj *)*(int *)((char *)local_8g->timer.l + 0x30);
		local_10 = 1;
		if (local_ci->model->r > 20.0f)
		{
			local_10 = local_10;
		}
		else if (local_ci->model->r > 10.0f)
		{
			local_10 |= 0x20000000;
		}
		else if (local_ci->model->r > 3.0f)
		{
			local_10 |= 0x40000000;
		}
		else
		{
			local_10 |= 0x60000000;
		}
		RegisterCollisionEntry(local_10, tp, local_ci);
	}
	if ((local_8g->flag & 0x2000) != 0 && CheckObjectTexture() != 0 && local_8g->counter.l != 0)
	{
		tp->dest = ObjectGCollisionExit;
		tp->exec = ObjectGCollisionExecute___Mesh;
		tp->disp = ObjectGCollisionDisplay___Mesh;
	}
	else if (CheckObjectTexture() != 0 && local_8g->counter.l != 0 && FUN_005012a0((struct task *)local_8g) != 0)
	{
		tp->dest = FUN_00501570;
		tp->exec = ObjectGCollisionExecute;
	}
	else
	{
		tp->dest = ObjectGCollisionExit;
		tp->exec = ObjectGCollisionExecute;
		tp->disp = ObjectGCollisionDisplay;
	}
	return 0;
}

// FUNCTION: SADX 0x005012a0
int FUN_005012a0(struct task *param_1)
{
	struct obj *local_8;
	if (pObjectForDrawing == 0)
	{
		return 0;
	}
	local_8 = (struct obj *)MAlloc(0x34);
	if (local_8 == 0)
	{
		return 0;
	}
	*local_8 = *(struct obj *)param_1->ptp;
	FUN_00501300(param_1, local_8);
	return 1;
}

// FUNCTION: SADX 0x00501300
void FUN_00501300(struct task *param_1, struct obj *param_2)
{
	if (pObjectForDrawing->child == 0)
	{
		pObjectForDrawing->child = param_2;
		pObjectForDrawing->evalflags &= 0xffffffef;
	}
	else
	{
		pNewObjectForDrawing->sibling = param_2;
	}
	param_1->ctp = (struct task *)param_2;
	pNewObjectForDrawing = param_2;
}

// FUNCTION: SADX 0x00501350
void ObjectGCollisionExecute(struct task *tp)
{
	struct taskwk *local_8g;
	struct OBJ_CONDITION *local_cg;

	local_8g = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	local_cg = (struct OBJ_CONDITION *)local_8g->counter.l;
	if (local_cg != NULL)
	{
		*(float *)((char *)local_cg + 8) = local_8g->pos.x;
		local_cg->unionStatus.fRangeOut = local_8g->pos.y;
		*(float *)((char *)local_cg + 0x10) = local_8g->pos.z;
		*(long *)((char *)local_cg + 0x14) = local_8g->ang.x;
		*(long *)((char *)local_cg + 0x18) = local_8g->ang.y;
		*(long *)((char *)local_cg + 0x1c) = local_8g->ang.z;
		if (CheckCollisionP(&local_8g->pos, *(float *)((char *)local_cg->pTask + 0x24) + 16.0f) != 0)
		{
			local_8g->flag |= 0x100;
		}
		else
		{
			local_8g->flag &= ~0x100;
		}
	}
	if (tp->dest == ObjectGCollisionExit)
	{
		ObjectGCollisionDisplay(tp);
	}
}

// FUNCTION: SADX 0x00501440
void ObjectGCollisionDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (SetObjectTexture() == 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	occ_DrawObject(local_8, (struct obj *)local_8->counter.ptr, 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00501510
void ObjectGCollisionExit(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	if (local_8->value.ptr != 0)
	{
		late_ReleaseTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	if (local_8->counter.ptr != 0)
	{
		WithdrawCollisionEntry(tp, (struct obj *)local_8->counter.ptr);
		ReleaseMobileLandObject((struct obj *)local_8->counter.ptr);
	}
}

// FUNCTION: SADX 0x00501570
void FUN_00501570(struct task *param_1)
{
	struct taskwk *local_8;
	local_8 = param_1->twp;
	if (local_8->value.ptr != 0)
	{
		late_ReleaseTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	}
	if (local_8->counter.ptr != 0)
	{
		WithdrawCollisionEntry(param_1, (struct obj *)local_8->counter.ptr);
		ReleaseMobileLandObject((struct obj *)local_8->counter.ptr);
	}
	FUN_005015e0(local_8->timer.ptr);
}

// FUNCTION: SADX 0x005015e0
void FUN_005015e0(void *param_1)
{
	struct obj *local_8;

	local_8 = pObjectForDrawing;
	if (local_8 == 0)
	{
		return;
	}
	if (param_1 == (void *)local_8->child)
	{
		local_8->child = (struct obj *)*(int *)((char *)param_1 + 0x30);
	}
	else
	{
		local_8 = local_8->child;
		while (local_8->sibling != (struct obj *)param_1)
		{
			local_8 = local_8->sibling;
		}
		local_8->sibling = (struct obj *)*(int *)((char *)param_1 + 0x30);
	}
	if (pNewObjectForDrawing == (struct obj *)param_1)
	{
		pNewObjectForDrawing = local_8;
	}
	Free(param_1);
	if (pObjectForDrawing->child == 0)
	{
		pObjectForDrawing->evalflags |= 0x10;
	}
}

// FUNCTION: SADX 0x00501680
void ObjectGCollisionExecute___Mesh(struct task *tp)
{
	struct taskwk *local_8g;
	struct OBJ_CONDITION *local_cg;

	local_8g = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	local_cg = (struct OBJ_CONDITION *)local_8g->counter.l;
	if (local_cg != NULL)
	{
		*(float *)((char *)local_cg + 8) = local_8g->pos.x;
		local_cg->unionStatus.fRangeOut = local_8g->pos.y;
		*(float *)((char *)local_cg + 0x10) = local_8g->pos.z;
		*(long *)((char *)local_cg + 0x14) = local_8g->ang.x;
		*(long *)((char *)local_cg + 0x18) = local_8g->ang.y;
		*(long *)((char *)local_cg + 0x1c) = local_8g->ang.z;
		if (CheckCollisionP(&local_8g->pos, *(float *)((char *)local_cg->pTask + 0x24) + 16.0f) != 0)
		{
			local_8g->flag |= 0x100;
		}
		else
		{
			local_8g->flag &= ~0x100;
		}
	}
	if (tp->dest == ObjectGCollisionExit)
	{
		ObjectGCollisionDisplay___Mesh(tp);
	}
}

// FUNCTION: SADX 0x00501770
void ObjectGCollisionDisplay___Mesh(struct task *tp)
{
	struct taskwk *local_8 = *(struct taskwk **)((char *)tp + 0x20);
	if (loop_count != 0)
		return;
	if (0 == SetObjectTexture())
	{
		___njSetTexture((struct NJS_TEXLIST *)(int *)local_8->value.ptr);
	}
	occ_DrawObject(local_8, (struct obj *)(int *)local_8->counter.ptr, 1.0f);
}

// STUB: SADX 0x005017c0
void CheckCollisionScale(struct taskwk *twp)
{
}

// STUB: SADX 0x00501910
struct obj *SetModelCollision(struct obj *OriginalObj, struct task *tp, long Flag)
{
	return (struct obj *)0;
}
