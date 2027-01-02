#include <windows.h>
#include <shlobj.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "decls.h"
#include "../advertise.h"
extern float ScreenRaitoX;
extern float ScreenRaitoY;
struct FileSelWk;
void FUN_004ba980(void);
enum AvaCharEnum AvaGetlastPlayer();
extern struct _LIST_DATA *listData;
void *_SOCMalloc(unsigned int param_1, const char *param_2, int param_3);
extern unsigned char selfile;

#pragma warning(disable: 4716)

void _SOCFree(void *param_1, const char *param_2, int param_3);
void FUN_004b6c50(struct FileSelWk *param_1);
void FUN_004b7800(struct FileSelWk *param_1);
void file_sel_disp(struct task *tp);
void ChooseFileSelBg(struct FileSelWk *wkp);
void PopDrawTexture(Magic::RenderCore::Texture *param_1);

extern char *DAT_05cc3564;
extern unsigned char DAT_05cc3568;
extern unsigned char DAT_05cc3560;
extern unsigned char DAT_05cd14e9;
extern unsigned char D_CanselFlag;
extern volatile int gu32loop_count;
extern struct task *SeqTp;
extern unsigned char CRCAlertFlag;
extern unsigned char u8FirstSaveFlag;
extern struct task *CRCErrTp;
extern struct task *pFirstSaveTask;
extern struct task *FileSelTp;
extern Magic::RenderCore::Texture *NewFileTex1;
extern Magic::RenderCore::Texture *NewFileTex2;
extern char DAT_060ee900[260];

void FUN_00419350(const std::string& param_1, Magic::Base::FileTree_t* param_2);
static void AddLineList(const char *param_1, std::vector<Magic::Base::FileTree_t::FileInfo_t>::iterator param_2);

// FUNCTION: SADX 0x004b6b50
void DrawFileDelDlgSub(struct DDlgType *dlgp)
{
	int local_8g;
	int local_cj;
	float local_14h;
	float local_10m;
	struct FileSelWk *local_18;

	local_18 = (struct FileSelWk *)FileSelTp->awp;
	___njSetTexture(&texlist_ava_fsdlg);
	ghSetPvrTexMaterial(-1);
	ghGetPvrTextureSize(&texlist_ava_fsdlg, 3, &local_8g, &local_cj);
	local_14h = local_8g * 0.5 + -113.0;
	local_10m = local_cj * 0.5 + -43.0;
	ghDrawPvrTextureS(0x4000003, (float)(local_14h * dlgp->SclX + dlgp->CntrX) * ScreenRaitoX, (float)(local_10m * dlgp->SclY + dlgp->CntrY) * ScreenRaitoY, dlgp->BaseZ + -6.0, dlgp->SclX * ScreenRaitoX, dlgp->SclY * ScreenRaitoY);
}

// FUNCTION: SADX 0x004b6c50
void FUN_004b6c50(struct FileSelWk *param_1)
{
	param_1->SubMode = FILESEL_SMD_STAY;
	if (DAT_05cc3568)
	{
		DAT_05cd14e9 = DAT_05cc3560;
	}
	else
	{
		DAT_05cd14e9 = 0;
	}
	param_1->SelCh = AVA_SONIC;
	param_1->CsrAniAng = 0;
	param_1->CsrCol = 0xffff0000;
}

// FUNCTION: SADX 0x004b6ca0
void DestroyFilenameString(void)
{
	if (DAT_05cc3564)
	{
		_SOCFree(DAT_05cc3564, "..\\..\\src\\Advertise\\filesel.cpp", 3091);
		DAT_05cc3564 = 0;
	}
}

// FUNCTION: SADX 0x004b6cd0
struct task *SetAdvaFileSelTask(struct ModeSelPrmType *prmp)
{
	void *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(0, 3, file_sel_exec);
	FileSelTp = local_8g;
	if (FileSelTp != 0)
	{
		local_cg = CAlloc(1, 0x38);
		local_8g->awp = (struct anywk *)local_cg;
		FUN_004b6d40(local_8g, prmp);
		local_8g->exec = file_sel_exec;
		local_8g->disp = file_sel_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x004b6d40
void FUN_004b6d40(struct task *param_1, struct ModeSelPrmType *param_2)
{
	struct FileSelWk *local_8;

	local_8 = (struct FileSelWk *)param_1->awp;
	local_8->PrevMode = *(enum AdvaModeEnum *)param_2;
	local_8->NextMode = *(enum AdvaModeEnum *)((char *)param_2 + 4);
	local_8->BaseZ = 5900.0f;
	local_8->Stat = ADVA_STAT_REQWAIT;
	FUN_004b6c50(local_8);
}

// FUNCTION: SADX 0x004b6d90
void file_sel_exec(struct task *tp)
{
	struct FileSelWk *local_8;

	local_8 = (struct FileSelWk *)tp->awp;
	if (SeqTp->awp->work.sl[1] == 2 && local_8->Stat == ADVA_STAT_REQWAIT)
	{
		FileSelModeWakeProcedure(local_8);
		local_8->T = 0.0f;
		local_8->Stat = ADVA_STAT_FADEIN;
	}
	if (SeqTp->awp->work.sl[2] == 2 && local_8->Stat == ADVA_STAT_KEEP)
	{
		FUN_004b7800(local_8);
		local_8->T = 0.0f;
		local_8->Stat = ADVA_STAT_FADEOUT;
	}
	switch (local_8->Stat)
	{
	case ADVA_STAT_REQWAIT:
		local_8->BaseCol = 0;
		break;
	case ADVA_STAT_FADEIN:
		local_8->BaseCol = GetFadeInColFromT(local_8->T);
		local_8->T = (float)(gu32loop_count * 0.05) + local_8->T;
		if (local_8->T >= 1.0)
		{
			CloseDialog();
			local_8->Stat = ADVA_STAT_KEEP;
		}
		D_CanselFlag = 1;
		break;
	case ADVA_STAT_KEEP:
		local_8->BaseCol = -1;
		SeqTp->awp->work.sl[3] = 2;
		file_sel_sub_exec(local_8);
		break;
	case ADVA_STAT_FADEOUT:
		local_8->BaseCol = GetFadeOutColFromT(local_8->T);
		local_8->T = (float)(gu32loop_count * 0.05) + local_8->T;
		if (local_8->T > 1.0)
		{
			local_8->T = 1.0f;
		}
		if (local_8->T >= 1.0)
		{
			AvaReleaseTexForEachMode(ADVA_MODE_FILE_SEL);
			ghReleaseFontTexture(Ascii16x16FontInfo);
			*((unsigned char *)SeqTp->awp + 0x1f) = 1;
			local_8->Stat = ADVA_STAT_REQWAIT;
			ReleaseLineList();
		}
		break;
	}
}

// FUNCTION: SADX 0x004b7800
void FUN_004b7800(struct FileSelWk *param_1)
{
	if (NewFileTex1)
	{
		PopDrawTexture(NewFileTex1);
		delete NewFileTex1;
		NewFileTex1 = 0;
	}
	if (NewFileTex2)
	{
		PopDrawTexture(NewFileTex2);
		delete NewFileTex2;
		NewFileTex2 = 0;
	}
}

// FUNCTION: SADX 0x004b83c0
void file_sel_disp(struct task *tp)
{
	struct FileSelWk *local_8;

	local_8 = (struct FileSelWk *)tp->awp;
	if (local_8->BaseCol == 0)
	{
		return;
	}
	ghDefaultBlendingMode();
	local_8->OfsX = 20.0f;
	DrawSkyBg(local_8->BaseZ + -2.0);
	ChooseFileSelBg(local_8);
	ghSetPvrTexBaseColor(local_8->BaseCol);
	DrawFileSelScoreWindow(local_8);
	DrawFileSelBallChar(local_8);
	DrawFileSelCsr(local_8);
	DrawFileSelBg(local_8);
	DrawFileEmblem(local_8);
	FUN_004b9330((struct task *)local_8);
	DrawStartChiten(local_8);
	DrawSaishuuClear(local_8);
	DrawPlayTime(local_8);
	if (CRCAlertFlag)
	{
		AlertWindowTask(CRCErrTp);
	}
	if (u8FirstSaveFlag)
	{
		AlertWindowTask(pFirstSaveTask);
	}
}

// STUB: SADX 0x004b84d0
void DrawStartChiten(struct FileSelWk *wkp)
{
}

// STUB: SADX 0x004b85b0
void DrawSaishuuClear(struct FileSelWk *wkp)
{
}

// STUB: SADX 0x004b8710
void DrawPlayTime(struct FileSelWk *wkp)
{
}

// STUB: SADX 0x004b8860
void DrawFileEmblem(struct FileSelWk *wkp)
{
}

// FUNCTION: SADX 0x004b9330
void FUN_004b9330(struct task *param_1)
{
	if (!selfile)
	{
		return;
	}
	DrawMCharName(AvaGetlastPlayer(), 0xffffffff,
		*(float *)((char *)param_1 + 0x34) + 248.0 + 160.0, 122.0f,
		*(float *)((char *)param_1 + 0x0c) + -12.0, 0.7f, 0.7f);
}

// FUNCTION: SADX 0x004b9bc0
void FreeAdvaFileSelTask(void)
{
	if (FileSelTp)
	{
		DestroyTask(FileSelTp);
	}
}

// FUNCTION: SADX 0x004b9be0
void ChgSeqFileSel(void)
{
	((struct FileSelWk *)FileSelTp->awp)->NextMode = (enum AdvaModeEnum)7;
	((struct FileSelWk *)FileSelTp->awp)->PrevMode = (enum AdvaModeEnum)7;
}

// FUNCTION: SADX 0x004b9c10
void ChooseFileSelBg(struct FileSelWk *wkp)
{
	ghSetPvrTexMaterial(-1);
	___njSetTexture(&texlist_ava_vmssel);
	DrawTitleBack(0.0f * ScreenRaitoX, ScreenRaitoX * 38.0f, wkp->BaseZ + -8.0f, ScreenRaitoX * 564.0f, ScreenRaitoY * 41.0f);
	ghDrawPvrTextureS(8, ScreenRaitoX * 42.0f, ScreenRaitoY * 46.0f, wkp->BaseZ + -14.0f, ScreenRaitoX, ScreenRaitoY);
	ghSetPvrTexMaterial(0x78004fff);
	DrawShadowWindow(ScreenRaitoX * 47.0f, ScreenRaitoY * 84.0f, wkp->BaseZ + -6.0f, ScreenRaitoX * 200.0f, ScreenRaitoX * 340.0f);
	AvaDrawInfo(wkp);
}

// FUNCTION: SADX 0x004ba3f0
unsigned char CountSaveNum()
{
	char local_158t[260];
	LPITEMIDLIST local_15ci;
	unsigned char local_15dj;
	char local_268g[260];
	Magic::Base::FileTree_t *local_26cg;
	unsigned char local_26dg;

	local_15dj = 0;
	local_26dg = 0;
	local_26cg = new Magic::Base::FileTree_t;
	if (SHGetSpecialFolderLocation(0, CSIDL_PERSONAL, &local_15ci) >= 0)
	{
		if (SHGetPathFromIDListA(local_15ci, local_158t))
		{
			sprintf(local_268g, "%s\\SEGA\\Sonic Adventure DX\\SAVEDATA", local_158t);
		}
		CoTaskMemFree(local_15ci);
	}
	sprintf(DAT_060ee900, "%s\\", local_268g);
	FUN_00419350(DAT_060ee900, local_26cg);
	FUN_004ba980();
	std::vector<Magic::Base::FileTree_t::FileInfo_t>::iterator local_50x = local_26cg->m_FileInfoList.begin();
	for (; local_50x != local_26cg->m_FileInfoList.end(); ++local_50x)
	{
		size_t local_278g = strlen("SonicAdventure");
		if (local_50x->m_Name.size() != strlen("SonicAdventure**.snc")
			|| _strnicmp(local_50x->m_Name.c_str(), "SonicAdventure", local_278g) != 0
			|| !isdigit(local_50x->m_Name.c_str()[local_278g])
			|| !isdigit(local_50x->m_Name.c_str()[local_278g + 1]))
		{
			continue;
		}
		sprintf(DAT_060ee900, "%s\\%s", local_268g, local_50x->m_Name.c_str());
		local_26dg = atoi(local_50x->m_Name.c_str() + local_278g);
		SOCFile file;
		if (!file.Open(DAT_060ee900, 1))
		{
			continue;
		}
		unsigned long local_274v = 0;
		if (file.Read(SaveData, sizeof(struct SAVE_DATA), &local_274v) && local_26dg > 0 && local_26dg < 100)
		{
			sprintf(DAT_060ee900, "SonicAdventure%02d.snc", local_26dg);
			AddLineList(DAT_060ee900, local_50x);
			local_15dj++;
		}
	}
	delete local_26cg;
	return local_15dj;
	return 0;
}

// FUNCTION: SADX 0x004ba980
void FUN_004ba980(void)
{
	if (listData == 0)
	{
		listData = (struct _LIST_DATA *)_SOCMalloc(0x18, "..\\..\\src\\Advertise\\filesel.cpp", 3481);
		listData->next = 0;
	}
}

// FUNCTION: SADX 0x004ba9c0
static void AddLineList(const char *param_1, std::vector<Magic::Base::FileTree_t::FileInfo_t>::iterator param_2)
{
	struct _LIST_DATA *local_cg;
	int local_8g;

	if (listData == 0)
	{
		FUN_004ba980();
	}
	local_cg = listData;
	while (local_cg->next)
	{
		local_cg = (struct _LIST_DATA *)local_cg->next;
	}
	local_cg->next = (unsigned long *)_SOCMalloc(sizeof(struct _LIST_DATA), "..\\..\\src\\Advertise\\filesel.cpp", 3634);
	local_cg = (struct _LIST_DATA *)local_cg->next;
	local_8g = param_2->m_Name.size();
	local_cg->name = (char *)_SOCMalloc(local_8g + 1, "..\\..\\src\\Advertise\\filesel.cpp", 3637);
	strcpy(local_cg->name, param_1);
	local_cg->time = SaveData[0].m_LastWritenTime;
	local_cg->next = 0;
}

// FUNCTION: SADX 0x004baaa0
void ReleaseLineList()
{
	struct _LIST_DATA *local_cg;
	struct _LIST_DATA *local_8g;

	if (!listData)
	{
		return;
	}
	while (listData->next)
	{
		local_cg = (struct _LIST_DATA *)listData;
		while (*(struct _LIST_DATA **)((char *)local_cg + 0x14))
		{
			local_8g = local_cg;
			local_cg = *(struct _LIST_DATA **)((char *)local_cg + 0x14);
		}
		_SOCFree(*(void **)local_cg, "..\\..\\src\\Advertise\\filesel.cpp", 0xe4b);
		_SOCFree(local_cg, "..\\..\\src\\Advertise\\filesel.cpp", 0xe4c);
		*(struct _LIST_DATA **)((char *)local_8g + 0x14) = 0;
	}
	_SOCFree(listData, "..\\..\\src\\Advertise\\filesel.cpp", 0xe4f);
	listData = 0;
}
