#include "decls.h"
extern const struct NJS_POINT2 WarpSclDataBorn[16];
extern const struct NJS_POINT2 WarpSclDataVanish[16];
extern const unsigned long StyleBtn[6][2];
extern struct PanelPrmType DAT_009917a8[];
extern struct PanelPrmType DAT_009917cc[];
extern struct task *DialogTp;
void FUN_00422560(int param_1);
void dialog_exec(struct task *tp);
void FUN_00576a10(struct DialogWk *param_1);
void set_disable_csrs(signed char *param_1);
void FUN_00576bf0(struct DialogWk *param_1);
void dialog_disp(struct task *tp);
void SetDlgCsr(signed char param_1);
void SetDialogNoKeyTime(short time);
int is_disable_csrs(signed char *param_1, signed char param_2);
void DrawDialogBg(struct DialogWk *wkp);
void DrawDialogs(struct DialogWk *wkp);
void SetDialogLocalPrm(struct task *param_1);

// FUNCTION: SADX 0x00575c00
void SetDlgCsrStat(unsigned char *alphap, long *ani_angp, float *sclp)
{
	*ani_angp += 0x2d8;
	*sclp = *sclp > 1.0f ? *sclp - gu32loop_count * 0.05f / 2.0f : 1.0f;
	*alphap = (unsigned char)((1.0f - njSqrt((*sclp - 1.0f) / 0.5f)) * 255.0f);
}

// FUNCTION: SADX 0x00575cb0
unsigned long BetweenCol(unsigned long src, unsigned long dst, float avg)
{
	unsigned long local_14;
	unsigned long local_10;
	unsigned long local_ci;
	unsigned long local_8g;

	local_8g = (unsigned long)((src >> 0x18) * (1.0f - avg) + (dst >> 0x18) * avg);
	local_14 = (unsigned long)((int)(src >> 0x10 & 0xff) * (1.0f - avg) + (int)(dst >> 0x10 & 0xff) * avg);
	local_10 = (unsigned long)((int)(src >> 8 & 0xff) * (1.0f - avg) + (int)(dst >> 8 & 0xff) * avg);
	local_ci = (unsigned long)((int)(src & 0xff) * (1.0f - avg) + (int)(dst & 0xff) * avg);
	return local_8g << 0x18 | local_14 << 0x10 | local_10 << 8 | local_ci;
}

// FUNCTION: SADX 0x00575e10
void DrawDlgCsr(unsigned char col_alpha, float x, float y, float z, float magx, float magy)
{
	unsigned long local_cg = (col_alpha << 0x18) | 0xffeb00;
	unsigned long local_8g = (col_alpha << 0x18) | 0xec9800;
	___njSetTexture(&texlist_ava_csr);
	ghSetPvrTexVertexColor(local_cg, local_8g, local_cg, local_8g);
	ghDrawPvrTextureS(0x4000003, x * ScreenRaitoX, y * ScreenRaitoY, z, magx * ScreenRaitoX * 0.25f, magy * ScreenRaitoY * 0.25f);
}

// FUNCTION: SADX 0x00575ed0
void DrawDlgCsrSqr(unsigned char col_alpha, float x, float y, float z, float magx, float magy)
{
	___njSetTexture(&texlist_ava_square);
	ghSetPvrTexMaterial(col_alpha << 0x18 | 0xec9800);
	ghDrawPvrTextureS(0x4000002, x * ScreenRaitoX, y * ScreenRaitoY, z, magx * ScreenRaitoX, magy * ScreenRaitoY);
}

// FUNCTION: SADX 0x00575f60
void DrawPanelC(unsigned long col, float x, float y, float z, float magx, float magy)
{
	___njSetTexture(&texlist_ava_csr);
	ghSetPvrTexMaterial(col);
	ghDrawPvrTextureS(0x4000002, x, y, z + -0.3f, magx, magy);
	ghSetPvrTexMaterial((col & 0xff000000) | 0xffffff);
	ghDrawPvrTextureS(0x4000001, x, y, z + -0.6f, magx, magy);
}

// FUNCTION: SADX 0x00576010
void DrawSquareC(unsigned long col, float x, float y, float z, float magx, float magy)
{
	___njSetTexture(&texlist_ava_square);
	ghSetPvrTexMaterial((col & 0xff000000) | 0xffffff);
	ghDrawPvrTextureS(0x4000001, x * ScreenRaitoX, y * ScreenRaitoY, z, magx * 1.0460431575775146 * ScreenRaitoX, magy * 1.177024483680725 * ScreenRaitoY);
	ghSetPvrTexMaterial(col);
	ghDrawPvrTextureS(0x4000000, x * ScreenRaitoX, y * ScreenRaitoY, z + -0.30000001192092896, magx * ScreenRaitoX, magy * ScreenRaitoY);
}

// FUNCTION: SADX 0x00576130
void DrawShadowWinCenter(float cx, float cy, float z, float w, float h)
{
	DrawShadowWindow((float)(cx - w * 0.5f) * ScreenRaitoX, (float)(cy - h * 0.5f) * ScreenRaitoY, z, w * ScreenRaitoX, h * ScreenRaitoY);
}

// FUNCTION: SADX 0x005761c0
void DialogExec()
{
	if (DialogTp != 0)
	{
		dialog_exec(DialogTp);
		DialogTp->disp = 0;
	}
}

// FUNCTION: SADX 0x005761f0
void DialogDisplay(void)
{
	if (DialogTp)
	{
		FUN_00422560(7);
		dialog_disp(DialogTp);
		FUN_00422560(1);
	}
}

// FUNCTION: SADX 0x00576220
void dialog_exec(struct task *tp)
{
	union NJS_COLOR blackARGB;
	float local_2cm;
	float local_28z;
	float local_24v;
	float local_20l;
	float local_1cg;
	float local_18r;
	int local_14k;
	signed char local_e;
	signed char local_dg;
	struct DialogWk *local_ci;
	struct DialogPrmType *local_8g;

	local_ci = (struct DialogWk *)tp->awp;
	local_8g = local_ci->Dp;
	SetDlgCsrStat(&local_ci->CsrAlpha, &local_ci->CsrAniAng, &local_ci->CsrScale);
	local_ci->CsrCol = 0xffff0000;
	if (local_8g != 0)
	{
		switch (local_8g->DlgStyle)
		{
		case DLG_PNLSTYLE_MARU:
		case DLG_PNLSTYLE_MARU4:
		case DLG_PNLSTYLE_MARUSO:
		case DLG_PNLSTYLE_MARU2:
			local_ci->NotSelCol = 0xff0000ff;
			break;
		case DLG_PNLSTYLE_SIKAKU:
		case DLG_PNLSTYLE_SIKAKU2:
			local_ci->NotSelCol = 0xff12b4ff;
		}
	}
	else
	{
		local_ci->NotSelCol = 0xff12b4ff;
	}
	switch (local_ci->DiaCmd)
	{
	case DIA_CMD_REQWAIT:
		FUN_00576a10(local_ci);
		return;
	case DIA_CMD_WARPIN:
		local_ci->BaseCol = -1;
		local_ci->SclX = WarpSclDataBorn[local_ci->Cnt].x;
		local_ci->SclY = WarpSclDataBorn[local_ci->Cnt].y;
		gu32loop_count == 1 ? (local_ci->Cnt += 1) : (local_ci->Cnt += gu32loop_count / 2);
		if (local_ci->Cnt >= 0x10)
		{
			FUN_00576bf0(local_ci);
		}
		return;
	case DIA_CMD_KEEP:
		local_e = 0;
		local_ci->BaseCol = -1;
		local_ci->SclY = 1.0f;
		local_ci->SclX = 1.0f;
		switch (local_8g->DlgStyle)
		{
		case DLG_PNLSTYLE_MARU:
		case DLG_PNLSTYLE_MARU4:
		case DLG_PNLSTYLE_MARUSO:
		case DLG_PNLSTYLE_MARU2:
			local_ci->CsrCol = BetweenCol(0xff0000ff, 0xffff0000, (float)((1.0f + njCos(local_ci->CsrAniAng * local_ci->lp)) / 2.0));
			break;
		case DLG_PNLSTYLE_SIKAKU:
		case DLG_PNLSTYLE_SIKAKU2:
			local_ci->CsrCol = BetweenCol(0xff12b4ff, 0xffff0000, (float)((1.0f + njCos(local_ci->CsrAniAng * local_ci->lp)) / 2.0));
		}
		local_dg = local_ci->Csr;
		if (local_8g->DlgStyle == DLG_PNLSTYLE_MARU4)
		{
			if ((SWDATAE[0] & 0xf0) != 0 && local_e == 0)
			{
				local_1cg = local_8g->PnlPrmPtr[local_ci->Csr].OfsX;
				local_2cm = local_8g->PnlPrmPtr[local_ci->Csr].OfsY;
				for (local_14k = 0; local_14k < local_8g->CsrMax; local_14k++)
				{
					local_18r = local_8g->PnlPrmPtr[local_14k].OfsX - local_1cg;
					local_20l = (local_8g->PnlPrmPtr[local_14k].OfsY - local_2cm) * 2.0f;
					local_28z = local_18r * local_18r + local_20l * local_20l;
					if (local_14k != local_ci->Csr && ((SWDATAE[0] & 0x40) == 0 || local_8g->PnlPrmPtr[local_14k].OfsX - local_1cg < -5.0f) && ((SWDATAE[0] & 0x80) == 0 || local_8g->PnlPrmPtr[local_14k].OfsX - local_1cg > 5.0f) && ((SWDATAE[0] & 0x10) == 0 || local_8g->PnlPrmPtr[local_14k].OfsY - local_2cm < -5.0f) && ((SWDATAE[0] & 0x20) == 0 || local_8g->PnlPrmPtr[local_14k].OfsY - local_2cm > 5.0f) && (local_e == 0 || local_28z < local_24v))
					{
						local_ci->Csr = (signed char)local_14k;
						local_e = 1;
						local_24v = local_28z;
					}
				}
			}
		}
		else if (local_8g->DlgStyle == DLG_PNLSTYLE_MARUSO)
		{
			local_e = 1;
			if ((SWDATAE[0] & 0x80) != 0 && local_ci->Csr != 1)
			{
				local_ci->Csr = 1;
			}
			else if ((SWDATAE[0] & 0x40) != 0 && local_ci->Csr != 0)
			{
				local_ci->Csr = 0;
			}
			else if ((SWDATAE[0] & 0x10) != 0 && local_ci->Csr == 2)
			{
				local_ci->Csr = 0;
			}
			else if ((SWDATAE[0] & 0x20) != 0 && local_ci->Csr != 2)
			{
				local_ci->Csr = 2;
			}
			else
			{
				local_e = 0;
			}
		}
		else if ((SWDATAE[0] & StyleBtn[local_8g->DlgStyle][0]) != 0 && local_ci->Csr > 0)
		{
			local_ci->Csr = FUN_00576ba0(local_ci->DisCsrs, local_ci->Csr);
			local_e = 1;
		}
		else if ((SWDATAE[0] & StyleBtn[local_8g->DlgStyle][1]) != 0 && local_ci->Csr < local_8g->CsrMax - 1)
		{
			local_ci->Csr = FUN_00576b40(local_ci->DisCsrs, local_ci->Csr, local_8g->CsrMax);
			local_e = 1;
		}
		if (local_e == 0)
		{
			if ((SWDATAE[0] & 4 | SWDATAE[0] & 8) != 0)
			{
				if (is_disable_csrs(local_ci->DisCsrs, local_ci->Csr) == 0)
				{
					local_ci->Cnt = 0;
					local_ci->DiaCmd = DIA_CMD_DECIDE;
					if (local_8g->DlgSndPrmPtr != 0)
					{
						dsPlay_oneshot(local_ci->Csr == local_8g->CsrCancel ? local_8g->DlgSndPrmPtr->CancelSnd : local_8g->DlgSndPrmPtr->DecideSnd, 0, 0, 0);
					}
				}
			}
			else if ((SWDATAE[0] & 2 | SWDATAE[0] & 0x400) != 0)
			{
				local_ci->Csr = local_8g->CsrCancel;
				local_ci->Cnt = 0;
				local_ci->DiaCmd = DIA_CMD_DECIDE;
				if (local_8g->DlgSndPrmPtr != 0)
				{
					dsPlay_oneshot(local_8g->DlgSndPrmPtr->CancelSnd, 0, 0, 0);
				}
			}
		}
		if (local_dg != local_ci->Csr)
		{
			local_ci->NoKeyTime = 0;
			local_ci->CsrScale = 1.5f;
			if (local_8g->DlgSndPrmPtr != 0)
			{
				dsPlay_oneshot(local_8g->DlgSndPrmPtr->MoveSnd, 0, 0, 0);
			}
		}
		else if (local_ci->NoKeyTime < 0x7fff)
		{
			local_ci->NoKeyTime += 1;
		}
		return;
	case DIA_CMD_DECIDE:
		local_ci->Cnt += 1;
		if (local_ci->Cnt >= 4)
		{
			local_ci->Cnt = 0;
			local_ci->DiaCmd = DIA_CMD_WARPOUT;
			if (local_8g->DlgSndPrmPtr != 0)
			{
				dsPlay_oneshot(local_8g->DlgSndPrmPtr->CloseSnd, 0, 0, 0);
			}
		}
		return;
	case DIA_CMD_WARPOUT:
		local_ci->BaseCol = -1;
		local_ci->SclX = WarpSclDataVanish[local_ci->Cnt].x;
		local_ci->SclY = WarpSclDataVanish[local_ci->Cnt].y;
		gu32loop_count == 1 ? (local_ci->Cnt += 1) : (local_ci->Cnt += gu32loop_count / 2);
		if (local_ci->Cnt >= 0x10)
		{
			FUN_00576a10(local_ci);
			local_ci->DiaCmd = DIA_CMD_REQEND;
		}
		return;
	case DIA_CMD_REQEND:
		blackARGB.color = 0;
		SetOffsetColor(&blackARGB);
		___njSetBackColor(0xff000000, 0xff000000, 0xff000000);
		ghSetPvrTexMaterial(-1);
		ghSetPvrTexBaseColor(-1);
		ResetMaterial();
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
}

// FUNCTION: SADX 0x00576a10
void FUN_00576a10(struct DialogWk *param_1)
{
	param_1->BaseCol = 0;
	param_1->SclX = 0.0f;
	param_1->SclY = 0.0f;
	param_1->CsrScale = 1.0f;
	param_1->NoKeyTime = 0;
	param_1->Cnt = 0;
	set_disable_csrs(0);
	param_1->exnum = -1;
}

// FUNCTION: SADX 0x00576a60
void set_disable_csrs(signed char *param_1)
{
	struct DialogWk *local_cg;
	int local_8g;

	local_cg = (struct DialogWk *)DialogTp->awp;
	local_8g = 0;
	if (param_1 != 0)
	{
		do
		{
			local_cg->DisCsrs[local_8g] = *param_1;
			local_8g++;
		}
		while (*param_1++ >= 0);
	}
	else
	{
		for (local_8g = 0; local_8g < 0x10; local_8g++)
		{
			local_cg->DisCsrs[local_8g] = -1;
		}
	}
}

// FUNCTION: SADX 0x00576ae0
int is_disable_csrs(signed char *param_1, signed char param_2)
{
	int local_8;

	local_8 = 0;
	while (*param_1 >= 0)
	{
		if (param_2 == *param_1)
		{
			local_8 = 1;
		}
		param_1++;
	}
	if (param_2 == ((struct DialogWk *)DialogTp->awp)->exnum)
	{
		local_8 = 0;
	}
	return local_8;
}

// FUNCTION: SADX 0x00576b40
signed char FUN_00576b40(signed char *param_1, signed char param_2, signed char param_3)
{
	signed char local_5;

	if (param_2 == param_3 - 1)
	{
		return param_2;
	}
	local_5 = param_2;
	do
	{
		param_2++;
		if (is_disable_csrs(param_1, param_2) == 0)
		{
			return param_2;
		}
	} while (param_2 < param_3 - 1);
	return local_5;
}

// FUNCTION: SADX 0x00576ba0
signed char FUN_00576ba0(signed char *param_1, signed char param_2)
{
	signed char local_5;

	if (param_2 <= 0)
	{
		return param_2;
	}
	local_5 = param_2;
	do
	{
		param_2--;
		if (is_disable_csrs(param_1, param_2) == 0)
		{
			return param_2;
		}
	} while (param_2 > 0);
	return local_5;
}

// FUNCTION: SADX 0x00576bf0
void FUN_00576bf0(struct DialogWk *param_1)
{
	param_1->CsrAniAng = 0;
	param_1->DiaCmd = DIA_CMD_KEEP;
}

// FUNCTION: SADX 0x00576c10
void dialog_disp(struct task *tp)
{
	struct DDlgType dprm;
	struct DialogWk *local_8g;

	local_8g = (struct DialogWk *)tp->awp;
	if (local_8g->BaseCol == 0)
	{
		return;
	}
	if (local_8g->SclX == 0.0f && local_8g->SclY == 0.0f)
	{
		return;
	}
	ghSetPvrTexBaseColor(local_8g->BaseCol);
	if (f_shadow == 0)
	{
		DrawDialogBg(local_8g);
	}
	if (local_8g->Dp->EachDrawFnc != 0)
	{
		dprm.CntrX = local_8g->Dp->CntrX;
		dprm.CntrY = local_8g->Dp->CntrY;
		dprm.BaseZ = local_8g->Dp->BaseZ;
		dprm.SclX = local_8g->SclX;
		dprm.SclY = local_8g->SclY;
		dprm.Csr = local_8g->Csr;
		local_8g->Dp->EachDrawFnc(&dprm);
	}
	if (f_shadow != 0)
	{
		DrawDialogBg(local_8g);
	}
	DrawDialogs(local_8g);
	f_shadow = 0;
}

// FUNCTION: SADX 0x00576d20
void DrawDialogBg(struct DialogWk *wkp)
{
	struct DialogPrmType *local_8;

	local_8 = wkp->Dp;
	ghDefaultBlendingMode();
	ghSetPvrTexVertexColor(local_8->DlgColU, local_8->DlgColD, local_8->DlgColU, local_8->DlgColD);
	DrawShadowWinCenter(local_8->CntrX, local_8->CntrY, local_8->BaseZ + -4.0f, local_8->SzX * wkp->SclX, local_8->SzY * wkp->SclY);
}

// FUNCTION: SADX 0x00576dc0
void DrawDialogs(struct DialogWk *wkp)
{
	unsigned char local_25i;
	unsigned long local_24;
	float local_20;
	float local_1c;
	struct DialogPrmType *local_18;
	signed char local_11;
	float local_10l;
	float local_ci;
	unsigned long local_8g;

	local_18 = wkp->Dp;
	for (local_11 = 0; local_11 < local_18->CsrMax; local_11++)
	{
		local_10l = local_18->PnlPrmPtr[local_11].OfsX * wkp->SclX + local_18->CntrX;
		local_ci = local_18->PnlPrmPtr[local_11].OfsY * wkp->SclY + local_18->CntrY;
		if (local_18->DlgStyle == DLG_PNLSTYLE_SIKAKU2 || local_18->DlgStyle == DLG_PNLSTYLE_MARU2 || local_18->DlgStyle == DLG_PNLSTYLE_MARU4 || local_18->DlgStyle == DLG_PNLSTYLE_MARUSO)
		{
			local_1c = wkp->SclX * 1.0f;
			local_20 = wkp->SclY * 1.0f;
		}
		else if (wkp->Csr == local_11)
		{
			local_1c = wkp->SclX * 1.2f;
			local_20 = wkp->SclY * 1.2f;
		}
		else
		{
			local_1c = wkp->SclX * 1.0f;
			local_20 = wkp->SclY * 1.0f;
		}
		if (wkp->exnum == local_11 || is_disable_csrs(wkp->DisCsrs, local_11) != 0)
		{
			local_8g = wkp->NotSelCol & 0xffffff | 0x30000000;
			local_24 = 0xb0ffffff;
		}
		else
		{
			local_8g = wkp->Csr == local_11 ? wkp->CsrCol : wkp->NotSelCol;
			local_24 = -1;
		}
		switch (local_18->DlgStyle)
		{
		case DLG_PNLSTYLE_MARU:
		case DLG_PNLSTYLE_MARU4:
		case DLG_PNLSTYLE_MARU2:
			if ((local_18->PnlPrmPtr == DAT_009917a8 || local_18->PnlPrmPtr == DAT_009917cc) && (local_11 == 0 || local_11 == 2 || local_11 == 3))
			{
				DrawPanelC(local_8g, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -10.0f, local_18->MagX * local_1c * ScreenRaitoX, local_18->MagY * local_20 * ScreenRaitoY);
			}
			else
			{
				DrawPanelC(local_8g, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -6.0f, local_18->MagX * local_1c * ScreenRaitoX, local_18->MagY * local_20 * ScreenRaitoY);
			}
			break;
		case DLG_PNLSTYLE_SIKAKU:
		case DLG_PNLSTYLE_SIKAKU2:
			DrawSquareC(local_8g, local_10l, local_ci, local_18->BaseZ + -6.0f, local_18->MagX * local_1c, local_18->MagY * local_20);
			break;
		case DLG_PNLSTYLE_MARUSO:
			if (local_18->CsrMax - 1 != local_11)
			{
				DrawPanelC(local_8g, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -6.0f, local_18->MagX * local_1c * ScreenRaitoX, local_18->MagY * local_20 * ScreenRaitoY);
				break;
			}
			DrawPanelC(local_8g, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -6.0f, local_1c * 3.5f * ScreenRaitoX, local_20 * 0.8f * ScreenRaitoY);
		}
		___njSetTexture(local_18->PnlTlsPtr);
		ghSetPvrTexMaterial(local_24);
		if ((local_18->PnlPrmPtr == DAT_009917a8 || local_18->PnlPrmPtr == DAT_009917cc) && (local_11 == 0 || local_11 == 2 || local_11 == 3))
		{
			ghDrawPvrTextureS(local_18->PnlPrmPtr[local_11].PvrIdx | 0x4000000, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -12.0f, local_1c * ScreenRaitoX, local_20 * ScreenRaitoY);
		}
		else
		{
			ghDrawPvrTextureS(local_18->PnlPrmPtr[local_11].PvrIdx | 0x4000000, local_10l * ScreenRaitoX, local_ci * ScreenRaitoY, local_18->BaseZ + -8.0f, local_1c * ScreenRaitoX, local_20 * ScreenRaitoY);
		}
	}
	if (wkp->Csr < local_18->CsrMax)
	{
		local_25i = is_disable_csrs(wkp->DisCsrs, wkp->Csr) != 0 ? wkp->CsrAlpha / 2 : wkp->CsrAlpha;
		if (local_18->DlgStyle == DLG_PNLSTYLE_SIKAKU2 || local_18->DlgStyle == DLG_PNLSTYLE_MARU2 || local_18->DlgStyle == DLG_PNLSTYLE_MARU4 || local_18->DlgStyle == DLG_PNLSTYLE_MARUSO)
		{
			local_1c = local_18->MagX * wkp->SclX * wkp->CsrScale * 1.0f;
			local_20 = local_18->MagY * wkp->SclY * wkp->CsrScale * 1.0f;
		}
		else
		{
			local_1c = local_18->MagX * wkp->SclX * wkp->CsrScale * 1.2f;
			local_20 = local_18->MagY * wkp->SclY * wkp->CsrScale * 1.2f;
		}
		switch (local_18->DlgStyle)
		{
		case DLG_PNLSTYLE_MARU:
		case DLG_PNLSTYLE_MARU4:
		case DLG_PNLSTYLE_MARU2:
			if (local_18->PnlPrmPtr == DAT_009917a8 || local_18->PnlPrmPtr == DAT_009917cc)
			{
				DrawDlgCsr(local_25i, local_18->PnlPrmPtr[wkp->Csr].OfsX * wkp->SclX + local_18->CntrX, local_18->PnlPrmPtr[wkp->Csr].OfsY * wkp->SclY + local_18->CntrY, local_18->BaseZ + -12.0f, local_1c, local_20);
			}
			else
			{
				DrawDlgCsr(local_25i, local_18->PnlPrmPtr[wkp->Csr].OfsX * wkp->SclX + local_18->CntrX, local_18->PnlPrmPtr[wkp->Csr].OfsY * wkp->SclY + local_18->CntrY, local_18->BaseZ + -10.0f, local_1c, local_20);
			}
			return;
		case DLG_PNLSTYLE_SIKAKU:
		case DLG_PNLSTYLE_SIKAKU2:
			DrawDlgCsrSqr(local_25i, local_18->PnlPrmPtr[wkp->Csr].OfsX * wkp->SclX + local_18->CntrX, local_18->PnlPrmPtr[wkp->Csr].OfsY * wkp->SclY + local_18->CntrY, local_18->BaseZ + -10.0f, local_1c, local_20);
			return;
		case DLG_PNLSTYLE_MARUSO:
			if (local_18->CsrMax - 1 != wkp->Csr)
			{
				DrawDlgCsr(local_25i, local_18->PnlPrmPtr[wkp->Csr].OfsX * wkp->SclX + local_18->CntrX, local_18->PnlPrmPtr[wkp->Csr].OfsY * wkp->SclY + local_18->CntrY, local_18->BaseZ + -10.0f, local_1c, local_20);
				return;
			}
			DrawDlgCsr(local_25i, local_18->PnlPrmPtr[wkp->Csr].OfsX * wkp->SclX + local_18->CntrX, local_18->PnlPrmPtr[wkp->Csr].OfsY * wkp->SclY + local_18->CntrY, local_18->BaseZ + -10.0f, wkp->SclX * wkp->CsrScale * 1.2f * 3.5f, wkp->SclY * wkp->CsrScale * 1.2f * 0.8f);
		}
	}
}

// FUNCTION: SADX 0x00577850
struct task *SetDialogTask()
{
	struct task *local_8g;
	struct DialogWk *local_cg;

	local_8g = CreateElementalTask(0, 5, dialog_exec);
	DialogTp = local_8g;
	if (DialogTp != 0)
	{
		local_cg = (struct DialogWk *)MAlloc(sizeof(struct DialogWk));
		local_8g->awp = (struct anywk *)local_cg;
		SetDialogLocalPrm(local_8g);
		local_8g->exec = dialog_exec;
		local_8g->disp = dialog_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005778c0
void SetDialogLocalPrm(struct task *param_1)
{
	struct DialogWk *local_8g;

	local_8g = (struct DialogWk *)param_1->awp;
	local_8g->Dp = 0;
	local_8g->DiaCmd = DIA_CMD_REQWAIT;
	gu32loop_count == 0 ? (local_8g->lp = 1) : (local_8g->lp = gu32loop_count);
	FUN_00576a10(local_8g);
}

// FUNCTION: SADX 0x00577930
void FreeDialogTask()
{
	if (DialogTp != 0)
	{
		DestroyTask(DialogTp);
		DialogTp = 0;
	}
}

// FUNCTION: SADX 0x00577960
void OpenDialogQuick(struct DialogPrmType *dp, signed char csr, signed char *dis_csr_ptr)
{
	((struct DialogWk *)DialogTp->awp)->Dp = dp;
	set_disable_csrs(dis_csr_ptr);
	((struct DialogWk *)DialogTp->awp)->exnum = -1;
	SetDlgCsr(csr);
	SetDialogNoKeyTime(0);
	FUN_00576bf0((struct DialogWk *)DialogTp->awp);
}

// FUNCTION: SADX 0x005779c0
void SetDlgCsr(signed char param_1)
{
	struct DialogWk *local_ch;
	signed char local_5;

	local_ch = (struct DialogWk *)DialogTp->awp;
	for (local_5 = 0; local_5 < local_ch->Dp->CsrMax; local_5++)
	{
		if (is_disable_csrs(local_ch->DisCsrs, param_1) != 0)
		{
			param_1++;
			if (param_1 >= local_ch->Dp->CsrMax)
			{
				param_1 = 0;
			}
		}
	}
	local_ch->Csr = param_1;
}

// FUNCTION: SADX 0x00577a40
void OpenDialogCsrLet(struct DialogPrmType *dp, signed char csr, signed char *dis_csr_ptr)
{
	((struct DialogWk *)DialogTp->awp)->Dp = dp;
	((struct DialogWk *)DialogTp->awp)->DiaCmd = DIA_CMD_WARPIN;
	set_disable_csrs(dis_csr_ptr);
	((struct DialogWk *)DialogTp->awp)->exnum = -1;
	SetDlgCsr(csr);
	SetDialogNoKeyTime(0);
	if (dp->DlgSndPrmPtr != 0)
	{
		dsPlay_oneshot(dp->DlgSndPrmPtr->OpenSnd, 0, 0, 0);
	}
}

// FUNCTION: SADX 0x00577ac0
void OpenDialog(struct DialogPrmType *param_1, int param_2)
{
	OpenDialogCsrLet(param_1, (signed char)param_2, 0);
}

// FUNCTION: SADX 0x00577ae0
signed char GetDialogStat()
{
	int local_8;
	if (DialogTp == 0)
	{
		return -1;
	}
	if (DialogTp->awp == 0)
	{
		return -1;
	}
	if ((int)DialogTp->awp->work.ptr[1] >= 5)
	{
		local_8 = *(signed char *)((char *)DialogTp->awp + 0x28);
	}
	else
	{
		local_8 = -1;
	}
	return (signed char)local_8;
}

// FUNCTION: SADX 0x00577b30
int CloseDialog()
{
	struct anywk *local_8;
	local_8 = DialogTp->awp;
	if (local_8->work.sl[1] < 2)
	{
		return 0;
	}
	else
	{
		if (local_8->work.sl[1] == 2)
		{
			*(short *)((char *)local_8 + 0x26) = 4;
			local_8->work.sl[1] = 3;
		}
		return 1;
	}
}

// FUNCTION: SADX 0x00577b80
short GetDialogNoKeyTime()
{
	struct anywk *local_8;
	local_8 = DialogTp->awp;
	return *(short *)((char *)local_8 + 0x24);
}

// FUNCTION: SADX 0x00577ba0
void SetDialogNoKeyTime(short time)
{
	struct anywk *local_8;
	local_8 = DialogTp->awp;
	*(short *)((char *)local_8 + 0x24) = time;
}
