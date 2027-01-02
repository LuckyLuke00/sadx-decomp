#include "decls.h"
#include "advertise.h"
#include <windows.h>
#include <string.h>
void ___njSetTexture(struct NJS_TEXLIST *texlist);
extern struct NJS_TEXLIST *pTexlist_fixed[32];
void texLoadTexturePvmFile(char *fname, struct NJS_TEXLIST *ptlo);
void late_ReleaseTexture(struct NJS_TEXLIST *tl);
extern struct TEX_PVMTABLE *ListofPlayersPvmList[9];
extern char DAT_05cc3554[9];
void PvrLoadtexture(struct NJS_TEXLIST *texlist);
long FUN_00423e50(const char *param_1, struct NJS_TEXLIST *param_2);
extern struct NJS_TEXLIST *DAT_05cc3540[5];
extern struct NJS_TEXLIST *pTexlistSpecial[64];
extern struct NJS_TEXNAME texname_tex[300];
extern struct TEX_PVMTABLE DAT_03528024;
long LoadPvmMEM(const char *filename, struct NJS_TEXLIST *texlist);

// FUNCTION: SADX 0x005019e0
void PvrLoadtexture(struct NJS_TEXLIST *texlist)
{
	struct NJS_TEXNAME *ptexnamebuf[64];
	unsigned int local_11c;
	struct NJS_TEXNAME *local_118l;
	char *pnamebuf[64];
	int local_10l;
	int local_ci;
	int local_8g;

	local_ci = 0;
	local_118l = texlist->textures;
	local_10l = texlist->nbTexture;
	for (local_8g = 0; local_8g < local_10l && local_ci < 63; local_8g++)
	{
		for (local_11c = 0; local_11c < 1; local_11c++)
		{
			if (langdepend_pvrlist[local_11c].langnum == Language && strcmp(langdepend_pvrlist[local_11c].porgfile, (char *)local_118l[local_8g].filename) == 0)
			{
				ptexnamebuf[local_ci] = &local_118l[local_8g];
				pnamebuf[local_ci] = (char *)local_118l[local_8g].filename;
				local_118l[local_8g].filename = langdepend_pvrlist[local_11c].pnewfile;
				local_ci++;
				break;
			}
		}
	}
	NeonuLoadTexture(texlist);
	while (local_ci--)
	{
		ptexnamebuf[local_ci]->filename = pnamebuf[local_ci];
	}
	gu8FrameRecalcFlag = 1;
}

// FUNCTION: SADX 0x00501b40
void LoadPlayersTexture(long pno)
{
	struct TEX_PVMTABLE *local_8;

	local_8 = ListofPlayersPvmList[pno];
	if (local_8 != 0)
	{
		if (DAT_05cc3554[pno] == 0)
		{
			while (local_8->ptexlist != 0)
			{
				if (local_8->pname == 0)
				{
					PvrLoadtexture(local_8->ptexlist);
				}
				else
				{
					texLoadTexturePvmFile(local_8->pname, local_8->ptexlist);
				}
				local_8 = (struct TEX_PVMTABLE *)((char *)local_8 + 8);
			}
			if (pno == 5)
			{
				ERobCtrlInit();
			}
		}
		DAT_05cc3554[pno]++;
	}
}

// FUNCTION: SADX 0x00501bd0
void ReleasePlayersTexture(long pno)
{
	struct TEX_PVMTABLE *local_8 = ListofPlayersPvmList[pno];
	if (!local_8)
	{
		return;
	}
	else
	{
		if (DAT_05cc3554[pno] == 1)
		{
			while (local_8->ptexlist)
			{
				if (local_8->ptexlist->textures->texaddr)
				{
					late_ReleaseTexture(local_8->ptexlist);
				}
				local_8++;
			}
		}
		if (0 < DAT_05cc3554[pno])
		{
			DAT_05cc3554[pno]--;
		}
	}
}

// FUNCTION: SADX 0x00501c60
void ReleaseAllPlayersTexture()
{
	int local_8g;
	struct TEX_PVMTABLE *local_cg;

	for (local_8g = 0; local_8g < 9; local_8g++)
	{
		local_cg = ListofPlayersPvmList[local_8g];
		if (local_cg == 0)
		{
			continue;
		}
		else
		{
			if (DAT_05cc3554[local_8g] > 0)
			{
				while (0 != local_cg->ptexlist)
				{
					late_ReleaseTexture(local_cg->ptexlist);
					local_cg = (struct TEX_PVMTABLE *)((char *)local_cg + 8);
				}
			}
			DAT_05cc3554[local_8g] = 0;
		}
	}
}

// FUNCTION: SADX 0x00501ce0
void LoadTextureForEachGameMode(long gamemode)
{
	struct NJS_TEXLIST **local_14;
	struct NJS_TEXLIST *local_10;
	struct TEX_PVMTABLE *local_cj;
	bool local_5i;

	local_5i = gbLoadTexByThread;
	gbLoadTexByThread = 1;
	local_cj = ListofFixedPvmList[gamemode];
	if (local_cj == 0)
	{
		DAT_05cc3540[0] = 0;
		return;
	}
	else
	{
		local_10 = local_cj->ptexlist;
		DAT_05cc3540[0] = local_10;
		if (local_10 != 0)
		{
			if (local_cj->pname != 0)
			{
				texLoadTexturePvmFile(local_cj->pname, local_10);
			}
			else
			{
				PvrLoadtexture(local_10);
			}
		}
		local_cj++;
		local_10 = local_cj->ptexlist;
		local_14 = pTexlist_fixed;
		while (local_10 != 0)
		{
			if (local_cj->pname != 0)
			{
				if (strcmp(local_cj->pname, "CON_REGULAR") == 0)
				{
					switch (Language)
					{
					case 5:
						texLoadTexturePvmFile("CON_REGULAR_I", local_10);
						break;
					case 4:
						texLoadTexturePvmFile("CON_REGULAR_G", local_10);
						break;
					case 3:
						texLoadTexturePvmFile("CON_REGULAR_S", local_10);
						break;
					case 2:
						texLoadTexturePvmFile("CON_REGULAR_F", local_10);
						break;
					case 0:
						texLoadTexturePvmFile(local_cj->pname, local_10);
						break;
					default:
						texLoadTexturePvmFile("CON_REGULAR_E", local_10);
					}
				}
				else
				{
					texLoadTexturePvmFile(local_cj->pname, local_10);
				}
			}
			else
			{
				PvrLoadtexture(local_10);
			}
			*local_14 = local_10;
			local_14++;
			local_cj++;
			local_10 = local_cj->ptexlist;
		}
		*local_14 = 0;
	}
	g_pSOCRender->SetSkipPresent(8);
	gbLoadTexByThread = local_5i;
}

// FUNCTION: SADX 0x00501ec0
void ReleaseTextureForEachGameMode()
{
	struct NJS_TEXLIST **local_8;

	if (DAT_05cc3540[0] != 0)
	{
		late_ReleaseTexture(DAT_05cc3540[0]);
		DAT_05cc3540[0] = 0;
	}
	local_8 = pTexlist_fixed;
	while (*local_8 != 0)
	{
		late_ReleaseTexture(*local_8);
		*local_8 = 0;
		local_8 = local_8 + 1;
	}
}

// FUNCTION: SADX 0x00501f20
void LoadTexture()
{
	struct TEX_PVMTABLE *local_10;
	unsigned short local_ci;
	int local_8g;

	local_ci = ((ssStageNumber << 8 | ssActNumber) & 0xff00) >> 8;
	local_10 = ListofPvmList[local_ci];
	if (local_ci == 0x1d && CheckEggCarrierInTheSea() != 0)
	{
		local_10 = PvmListEggCarrierAB_Sea;
	}
	if (local_10 == 0)
	{
		for (local_8g = 1; local_8g < 5; local_8g++)
		{
			DAT_05cc3540[local_8g] = 0;
		}
		pTexlistSpecial[0] = 0;
		return;
	}
	else
	{
		for (local_8g = 1; local_8g < 5; local_8g++)
		{
			DAT_05cc3540[local_8g] = local_10->ptexlist;
			if (local_10->ptexlist != 0)
			{
				if (local_10->pname != 0)
				{
					if (strcmp(local_10->pname, "OBJ_AL_RACE") == 0)
					{
						if (Language == 0)
						{
							texLoadTexturePvmFile(local_10->pname, local_10->ptexlist);
						}
						else
						{
							texLoadTexturePvmFile("OBJ_AL_RACE_E", local_10->ptexlist);
						}
					}
					else
					{
						texLoadTexturePvmFile(local_10->pname, local_10->ptexlist);
					}
				}
				else
				{
					PvrLoadtexture(local_10->ptexlist);
				}
			}
			local_10++;
		}
		local_8g = 0;
		while (local_10->ptexlist != 0)
		{
			pTexlistSpecial[local_8g] = local_10->ptexlist;
			if (local_10->pname != 0)
			{
				if (strcmp(local_10->pname, "CHAO_HYOUJI") == 0)
				{
					switch (Language)
					{
					case 0:
						texLoadTexturePvmFile("CHAO_HYOUJI", local_10->ptexlist);
						break;
					case 1:
						texLoadTexturePvmFile("CHAO_HYOUJI_E", local_10->ptexlist);
						break;
					case 2:
						texLoadTexturePvmFile("CHAO_HYOUJI_F", local_10->ptexlist);
						break;
					case 3:
						texLoadTexturePvmFile("CHAO_HYOUJI_S", local_10->ptexlist);
						break;
					case 4:
						texLoadTexturePvmFile("CHAO_HYOUJI_G", local_10->ptexlist);
					}
				}
				else
				{
					texLoadTexturePvmFile(local_10->pname, local_10->ptexlist);
				}
			}
			else
			{
				PvrLoadtexture(local_10->ptexlist);
			}
			local_10++;
			local_8g++;
		}
		if (ulGlobalMode == 0xa)
		{
			local_10 = &DAT_03528024;
			while (local_10->ptexlist != 0)
			{
				pTexlistSpecial[local_8g] = local_10->ptexlist;
				if (local_10->pname != 0)
				{
					texLoadTexturePvmFile(local_10->pname, local_10->ptexlist);
				}
				else
				{
					PvrLoadtexture(local_10->ptexlist);
				}
				local_10++;
				local_8g++;
			}
		}
		pTexlistSpecial[local_8g] = 0;
	}
}

// FUNCTION: SADX 0x00502210
long SetRegularTexture()
{
	if (DAT_05cc3540[0] != 0)
	{
		___njSetTexture(DAT_05cc3540[0]);
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x00502240
long CheckObjectTexture()
{
	if (DAT_05cc3540[1] != 0)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00502260
long SetObjectTexture()
{
	if (DAT_05cc3540[1] != 0)
	{
		___njSetTexture(DAT_05cc3540[1]);
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x00502290
void ReleaseTexture()
{
	int local_8;

	for (local_8 = 1; local_8 < 5; local_8++)
	{
		if (DAT_05cc3540[local_8] == 0)
		{
			continue;
		}
		if (DAT_05cc3540[local_8]->textures->texaddr != 0)
		{
			late_ReleaseTexture(DAT_05cc3540[local_8]);
		}
		DAT_05cc3540[local_8] = 0;
	}
	local_8 = 0;
	while (pTexlistSpecial[local_8] != 0)
	{
		late_ReleaseTexture(pTexlistSpecial[local_8]);
		pTexlistSpecial[local_8] = 0;
	}
	late_execCancel();
}

// FUNCTION: SADX 0x00502330
long LoadPvmT(unsigned short stgact)
{
	struct TEX_PVMTABLE *local_14;
	int local_10;
	struct TEX_ACTTABLE *local_ci;
	struct TEX_ACTTABLE **local_8g;

	gbLoadTexByThread = 1;
	local_8g = ListofTexActTable;
	while (*local_8g != 0)
	{
		local_ci = *local_8g;
		if (local_ci->stageact == stgact)
		{
			if (local_ci->flags == 0)
			{
				local_14 = local_ci->ppvmtable;
				for (local_10 = local_ci->num; local_10 > 0; local_10--)
				{
					texLoadTexturePvmFile(local_14->pname, local_14->ptexlist);
					local_14++;
				}
			}
			local_ci->flags++;
			gbLoadTexByThread = 0;
			return 1;
		}
		local_8g++;
	}
	gbLoadTexByThread = 0;
	return 0;
}

// DIFF: code: the original has one more statement without code of its own, and its place is unknown.
// FUNCTION: SADX 0x005023f0
long ReleasePvmT(unsigned short stgact)
{
	struct TEX_PVMTABLE *local_14;
	int local_10;
	struct TEX_ACTTABLE *local_ci;
	struct TEX_ACTTABLE **local_8g;

	local_8g = ListofTexActTable;
	while (*local_8g != 0)
	{
		local_ci = *local_8g;
		if (local_ci->stageact == stgact)
		{
			local_14 = local_ci->ppvmtable;
			local_ci->flags--;
			if (local_ci->flags == 0)
			{
				local_14 = local_ci->ppvmtable;
				for (local_10 = local_ci->num; local_10 > 0; local_10--)
				{
					if (local_14->ptexlist == 0)
					{
						continue;
					}
					late_ReleaseTexture(local_14->ptexlist);
					local_14++;
				}
			}
			return 1;
		}
		local_8g += 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005024b0
long LoadPvmMEM(const char *filename, struct NJS_TEXLIST *texlist)
{
	char local_190m[260];

	wsprintfA(local_190m, "SYSTEM\\%s", filename);
	gu8FrameRecalcFlag = 1;
	SOCFile *local_88 = new SOCFile();
	std::string local_84 = SOCFile::ToLower(filename);
	if (local_84.find(".pvm") != std::string::npos)
	{
		wsprintfA(local_190m, "SYSTEM_PS3\\%s", filename);
	}
	else
	{
		wsprintfA(local_190m, "SYSTEM_PS3\\%s.PVM", filename);
	}
	bool local_191v = local_88->Open(local_190m, 1);
	if (!local_191v)
	{
		delete local_88;
		if (local_84.find(".pvm") != std::string::npos)
		{
			wsprintfA(local_190m, "SYSTEM\\%s", filename);
		}
		else
		{
			wsprintfA(local_190m, "SYSTEM\\%s.PVM", filename);
		}
		SOCFile *local_198i = new SOCFile();
		bool local_199 = local_198i->Open(local_190m, 1);
		if (!local_199)
		{
			___OutputDebugString("%s \xef\xbe\x82\xef\xbe\xaa\xef\xbe\x82\xef\xbf\x9d\xef\xbe\x82\xef\xbf\x82\xef\xbe\x82\xef\xbe\xa9\xef\xbe\x82\xef\xbf\xa8\xef\xbe\x82\xef\xbf\x9c\xef\xbe\x82\xef\xbe\xb9\xef\xbe\x82\xef\xbf\xb1\n", filename);
			delete local_198i;
			return -1;
		}
		delete local_198i;
	}
	else
	{
		delete local_88;
	}
	return FUN_00423e50(filename, texlist);
}

// FUNCTION: SADX 0x00502980
void texLoadTexturePvmFile(char *fname, struct NJS_TEXLIST *ptlo)
{
	char filename[300][28];
	struct NJS_TEXLIST texlist;
	int local_14g;
	struct NJS_TEXNAME *local_18g;
	int local_8g;

	if (strcmp(fname, "SS_MIZUGI") == 0)
	{
		___OutputDebugString("SS_MIZUGI\n");
	}
	if (ptlo == 0)
	{
		___OutputDebugString("%s %d : ptlo == 0\n", "..\\..\\src\\texture.cpp", 2908);
		return;
	}
	njSetPvmTextureList((int*)&texlist, (int*)texname_tex, (int)filename, 300);
	if (LoadPvmMEM(fname, &texlist) == -1)
	{
		return;
	}
	local_8g = ptlo->nbTexture;
	local_18g = ptlo->textures;
	for (local_14g = 0; local_14g < local_8g; local_14g++)
	{
		local_18g[local_14g].texaddr = texname_tex[local_14g].texaddr;
		local_18g[local_14g].attr = texname_tex[local_14g].attr;
	}
	FUN_004b6460(ptlo, fname);
}

// FUNCTION: SADX 0x00502a90
long LoadPvmMEM2(const char *filename, struct NJS_TEXLIST *texlist)
{
	___OutputDebugString("LoadPvmMEM2 - %s\n", filename);
	return FUN_00423e50(filename, texlist);
}
