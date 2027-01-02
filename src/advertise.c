#include "decls.h"
#include <math.h>
#include <new>
#include <windows.h>
#include "advertise.h"
extern struct taskwk *gpCharTwp;
// GLOBAL: SADX 0x05cd2804
static std::string DAT_05cd2804;
extern unsigned long gu32GameCnt;
extern struct NJS_TEXLIST texlist_map_icon;
extern Angle DAT_05cd2858;
extern struct NJS_TEXLIST texlist_pause;
extern struct NJS_TEXANIM anim_pause[];
extern float ScreenRaitoY;
extern long ulGlobalMode;
void FUN_0057cd30(void *param_1);
void late_DrawMap();
long InitMap();
void FUN_0057cf20();
extern struct NJS_TEXANIM DAT_02605a28;
void dsDrawSprite2D(NJS_SPRITE *sp, int n, float pri, unsigned long atr);
long LoadMapSS(unsigned short act);
long LoadMapEC(unsigned short act);
long LoadMapECH(unsigned short act);
long LoadMapMR(unsigned short act);
long LoadMapPAST(unsigned short act);
void DestroyMapSS(unsigned short act);
void DestroyMapEC(unsigned short act);
void DestroyMapECH(unsigned short act);
void DestroyMapMR(unsigned short act);
void DestroyMapPAST(unsigned short act);
void late_SetFunc(void (*fnc)(void *), void *arg, float zprio, int flgs);
void PopDrawTexture(Magic::RenderCore::Texture *param_1);
int dsPlay_oneshot(int tone, int id, int pri, int volofs);
int InitLBOn();
void DrawLBOn();
void DestroyLBOn();
extern struct NJS_TEXLIST texlist_mission;
extern unsigned char MapMode;

extern class SOCAudio *StaffRollBGM;
void FUN_004b5e70(Magic::RenderCore::Texture **param_1);
extern Magic::RenderCore::Texture *g_GameCreditsBGTex;
extern Magic::RenderCore::Texture *g_GameLogoTex;
extern Magic::RenderCore::Texture *g_CreditsBKTex;

extern std::vector<std::wstring> Gamelines;
extern unsigned int _st_d3d_height_;
extern unsigned int PicAlphaGame;
extern unsigned int BackAlphaGame;
extern int DAT_05b42a90;
extern int BGM_MUTE;
extern struct NJS_TEXNAME DAT_026057c0[];
std::wstring trim2(const std::wstring& param_1);
std::vector<std::wstring, std::allocator<std::wstring> > FUN_005ebc40(const std::wstring& param_1, const std::wstring& param_2, bool param_3);
void FUN_004b23e0(Magic::RenderCore::Texture**, char*, unsigned long, const char*, int);
long getMissionID(long cno, long stg);
void displayMission(struct task *tp);
void endDisplayMission(struct task *tp);

// GLOBAL: SADX 0x05cd2834
std::vector<std::wstring>::iterator DAT_05cd2834;

// GLOBAL: SADX 0x05cd2824
static float lineX;
// GLOBAL: SADX 0x05cd2854
static float linePic;
// GLOBAL: SADX 0x02605538
int LbPageOn = 1;
// GLOBAL: SADX 0x0260553c
static bool blLogoPic = true;
// GLOBAL: SADX 0x0260553d
static bool blclPictimeOn = true;
// GLOBAL: SADX 0x0260553e
static unsigned char LBOnChange = 2;
// GLOBAL: SADX 0x0260553f
static unsigned char LBOnSLRnk = 1;

extern struct NJS_TEXNAME texname_mission[];
long getMissionID(long cno, long stg);
void endDisplayMission(struct task *tp);

extern struct NJS_TEXANIM DAT_026057ac;

// FUNCTION: SADX 0x00577e40
int InitStaff2()
{
	SOCFile* local_448 = new SOCFile;
	int local_440i = 0;
	if (local_448->Open(".\\system\\SonicADV_Socstaff.bin", 1))
	{
		local_440i = local_448->GetSize();
		local_448->Seek(0, 0);
	}
	else
	{
		delete local_448;
		local_448 = 0;
		return 0;
	}
	wchar_t* local_44cm = new wchar_t[(local_440i + 2) / 2];
	wchar_t* local_444j = 0;
	local_444j = local_44cm;
	unsigned long local_450h = 0;
	bool local_451g = local_448->Read(local_444j, local_440i, &local_450h);
	if (!local_451g)
	{
		delete local_448;
		local_448 = 0;
		delete[] local_44cm;
		return 0;
	}
	UnknowTochar((char*)local_44cm, local_440i);
	local_44cm[local_440i / 2] = 0;
	Gamelines = FUN_005ebc40(local_44cm + 1, L"\n", true);
	unsigned int local_458h;
	for (local_458h = 0; local_458h < Gamelines.size(); local_458h = local_458h + 1)
	{
		Gamelines[local_458h] = trim2(Gamelines[local_458h]);
	}
	DAT_05cd2834 = Gamelines.begin() + 426;
	int local_45c = 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Patch"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"LITTLE STONE SOFTWARE"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Jeff Astor"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Peter Bratcher"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Adam Hooley"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Ben Watson"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Sean Workman"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"SEGA OF EUROPE"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"*ASSOCIATE PRODUCER"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Jessica Padkin"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"*PROJECT LEAD"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Andrew Sparks"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"*FUNCTIONALITY QA LEAD"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Christopher Dadswell"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"*SENIOR TESTER"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Wing-Pui Chung"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"*TESTER"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L"Finlay Milligan"), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	Gamelines.insert(DAT_05cd2834 + local_45c, 1, L""), local_45c = local_45c + 1;
	delete local_448;
	delete[] local_44cm;
	lineX = _st_d3d_height_;
	linePic = _st_d3d_height_;
	PicAlphaGame = -1;
	BackAlphaGame = 0;
	if (g_GameCreditsBGTex == 0)
	{
		SOCFileStream local_464;
		if (local_464.ReadFile("system\\DC\\Credits_BG.dds"))
		{
			g_GameCreditsBGTex = new Magic::RenderCore::Texture;
			g_GameCreditsBGTex->Load(local_464.GetBuffer(), 1, local_464.GetSize(), 0, 1, 0);
		}
	}
	if (g_GameLogoTex == 0)
	{
		SOCFileStream local_46c;
		switch (DAT_05b42a90)
		{
		case 2:
		case 3:
		case 4:
		case 5:
			if (local_46c.ReadFile("system\\LeaderBoards\\Credits_Logo_e.dds"))
			{
				g_GameLogoTex = new Magic::RenderCore::Texture;
				g_GameLogoTex->Load(local_46c.GetBuffer(), 1, local_46c.GetSize(), 0, 1, 0);
			}
			break;
		default:
			if (local_46c.ReadFile("system\\LeaderBoards\\Credits_Logo.dds"))
			{
				g_GameLogoTex = new Magic::RenderCore::Texture;
				g_GameLogoTex->Load(local_46c.GetBuffer(), 1, local_46c.GetSize(), 0, 1, 0);
			}
			break;
		}
	}
	if (g_CreditsBKTex == 0)
	{
		SOCFileStream local_474;
		if (local_474.ReadFile("system\\LeaderBoards\\Border_S.dds"))
		{
			g_CreditsBKTex = new Magic::RenderCore::Texture;
			g_CreditsBKTex->Load(local_474.GetBuffer(), 1, local_474.GetSize(), 0, 1, 0);
			FUN_004b23e0(&g_CreditsBKTex, local_474.GetBuffer(), local_474.GetSize(), "system_LeaderBoards_Border_S", 1);
		}
	}
	blLogoPic = true;
	blclPictimeOn = true;
	if (StaffRollBGM != 0)
	{
		((SOCAudio*)StaffRollBGM)->Open("SoundData\\BGM\\WMA\\title.adx");
		((SOCAudio*)StaffRollBGM)->Play((float)(BGM_MUTE ? -1000000 : -420), 1);
	}
	return 1;
}

// FUNCTION: SADX 0x00579960
void FinalizeStaff2(struct MSGC *pMsgc, int *pSmode, int *pSel)
{
	if (StaffRollBGM != 0)
	{
		StaffRollBGM->Stop();
		StaffRollBGM->SOCAudio::~SOCAudio();
	}
	MSG_Close(pMsgc);
	MSG_ReleaseTexture2();
	dsPlay_oneshot(3, 0, 0, 0);
	*pSmode = 14;
	*pSel = 3;
	PopDrawTexture(g_GameCreditsBGTex);
	delete g_GameCreditsBGTex;
	g_GameCreditsBGTex = 0;
	PopDrawTexture(g_GameLogoTex);
	delete g_GameLogoTex;
	g_GameLogoTex = 0;
	FUN_004b5e70(&g_CreditsBKTex);
	PopDrawTexture(g_CreditsBKTex);
	delete g_CreditsBKTex;
	g_CreditsBKTex = 0;
	DisplayTask();
	SpLoopOnlyDisplay();
}

// FUNCTION: SADX 0x00579ab0
void late_displayMission(struct task *tp)
{
	float local_40;
	struct NJS_ARGB argb;
	struct taskwk *local_2ci;
	struct NJS_SPRITE spr;

	local_2ci = tp->twp;
	if (score_display < 0)
	{
		return;
	}
	if (local_2ci == 0)
	{
		return;
	}
	if (gu32loop_count > 6)
	{
		gu32loop_count = 6;
	}
	switch (local_2ci->mode)
	{
	case 0:
		local_2ci->scl.x = 0.0f;
		local_2ci->scl.y = 0.0f;
		local_2ci->scl.z = 1.0f;
		local_2ci->mode = 1;
		break;
	case 1:
		local_2ci->scl.x = gu32loop_count * 0.05f + local_2ci->scl.x;
		if (local_2ci->scl.x > 1.0f)
		{
			local_2ci->scl.x = 1.0f;
		}
		if (local_2ci->scl.x >= 1.0f)
		{
			local_2ci->scl.x = 1.0f;
			local_2ci->mode = 2;
		}
		break;
	case 2:
		local_2ci->scl.y = gu32loop_count * 0.05f + local_2ci->scl.y;
		if (local_2ci->scl.y > 1.0f)
		{
			local_2ci->scl.y = 1.0f;
		}
		if (local_2ci->scl.y >= 1.0f)
		{
			local_2ci->scl.y = 1.0f;
			local_2ci->mode = 3;
		}
		break;
	case 3:
		if (tp->twp->wtimer < gu32loop_count)
		{
			tp->twp->wtimer = 0;
		}
		else
		{
			tp->twp->wtimer = tp->twp->wtimer - gu32loop_count;
		}
		if (tp->twp->wtimer == 0)
		{
			tp->twp->mode = 4;
		}
		break;
	case 4:
		local_2ci->scl.z -= gu32loop_count * 0.025f;
		if (local_2ci->scl.z < 0.0f)
		{
			local_2ci->scl.z = 0.0f;
		}
		if (local_2ci->scl.z <= 0.0f)
		{
			FreeTask(tp);
			return;
		}
	}
	if (loop_count != 0)
	{
		return;
	}
	___njSetPerspective(0x31c7);
	spr.tlist = &texlist_mission;
	spr.tanim = &DAT_026057ac;
	spr.sx = local_2ci->scl.x * ScreenRaitoX;
	spr.sy = local_2ci->scl.y * ScreenRaitoY;
	spr.p.x = local_2ci->pos.x * ScreenRaitoX;
	spr.p.y = local_2ci->pos.y * ScreenRaitoY;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	___njSetTexture(&texlist_mission);
	argb.a = local_2ci->scl.z;
	argb.r = 1.0f;
	argb.g = 1.0f;
	argb.b = 1.0f;
	___njSetConstantMaterial(&argb);
	local_40 = -1.0f;
	if (local_40 >= -3.0f && local_40 < 12048.0f)
	{
		local_40 += 22048.0f;
	}
	late_DrawSprite2D(&spr, 0, local_40, 0x22, 4);
	argb.a = 0.0f;
	argb.r = 0.0f;
	argb.g = 0.0f;
	argb.b = 0.0f;
	___njSetConstantMaterial(&argb);
	___njSetPerspective(perspective_value);
}

// FUNCTION: SADX 0x00579e00
void InitDisplayStart()
{
	long local_14;
	long local_10;
	struct task *local_ci;
	int local_8g;

	local_8g = (ssStageNumber << 8 | ssActNumber) >> 8;
	local_10 = GetPlayerNumber();
	___njFogDisable();
	if (local_8g > 0 && local_8g <= 0xe && (local_8g != 8 || ulGlobalMode != 9 || DAT_05cd14e1 != 1) && (local_8g != 5 || local_10 != 2) && (local_8g != 1 || local_10 != 2))
	{
		local_14 = getMissionID(local_10, local_8g);
		if (local_14 < 0)
		{
			return;
		}
		if (Language == 0)
		{
			texlist_mission.textures = &texname_mission[local_14];
		}
		else
		{
			texlist_mission.textures = &DAT_026057c0[local_14];
		}
		texlist_mission.nbTexture = 1;
		NeonuLoadTexture(&texlist_mission);
		local_ci = CreateElementalTask(2, 6, displayMission);
		local_ci->twp->mode = 0;
		local_ci->twp->counter.b[1] = local_10;
		local_ci->twp->wtimer = 0x78;
		local_ci->twp->pos.x = 320.0f;
		local_ci->twp->pos.y = 360.0;
		local_ci->dest = endDisplayMission;
	}
}

// FUNCTION: SADX 0x00579f50
long getMissionID(long cno, long stg)
{
	int local_8;

	if (CheckEmblemofStageClear(SaveData, cno, stg, 0) != 0)
	{
		local_8 = -1;
		return local_8;
	}
	switch (cno)
	{
	default:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			switch (stg)
			{
			case 1:
				local_8 = 0x2b;
				break;
			case 6:
			case 9:
				local_8 = 0x2f;
				break;
			case 8:
				local_8 = 0x2d;
				break;
			case 4:
				local_8 = 0x2c;
				break;
			case 7:
			case 0xa:
				local_8 = 0x2e;
				break;
			default:
				local_8 = 2;
			}
		}
		else if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			local_8 = 1;
		}
		else
		{
			if (gu8flgPlayingMetalSonic != 0)
			{
				local_8 = 0;
				break;
			}
			switch (stg)
			{
			case 1:
				local_8 = 0x15;
				break;
			case 2:
				local_8 = 0x12;
				break;
			case 5:
				local_8 = 0x16;
				break;
			case 7:
				local_8 = 0x17;
				break;
			case 8:
				local_8 = 0x14;
				break;
			case 9:
				local_8 = 0x13;
				break;
			case 0xa:
				local_8 = 0x18;
				break;
			default:
				local_8 = 0;
			}
		}
		break;
	case 2:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			switch (stg)
			{
			case 4:
				local_8 = 0x1e;
				break;
			default:
				local_8 = 5;
			}
		}
		else if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			switch (stg)
			{
			case 4:
				local_8 = 0x1d;
				break;
			default:
				local_8 = 4;
			}
		}
		else
		{
			switch (stg)
			{
			case 2:
				local_8 = 0x19;
				break;
			case 9:
				local_8 = 0x1a;
				break;
			case 8:
				local_8 = 0x1b;
				break;
			case 4:
				local_8 = 0x1c;
				break;
			default:
				local_8 = 3;
			}
		}
		break;
	case 3:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			switch (stg)
			{
			case 6:
				local_8 = 0x30;
				break;
			default:
				local_8 = 8;
			}
		}
		else if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			local_8 = 7;
		}
		else
		{
			local_8 = 6;
		}
		break;
	case 5:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			switch (stg)
			{
			case 0xc:
				local_8 = 0x31;
				break;
			case 0xa:
				local_8 = 0x32;
				break;
			default:
				local_8 = 0xb;
			}
		}
		else if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			local_8 = 0xa;
		}
		else
		{
			local_8 = 9;
		}
		break;
	case 6:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			switch (stg)
			{
			case 0xa:
				local_8 = 0x21;
				break;
			case 1:
				local_8 = 0x24;
				break;
			case 5:
				local_8 = 0x27;
				break;
			case 0xc:
				local_8 = 0x2a;
				break;
			default:
				local_8 = 0xe;
			}
		}
		else if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			switch (stg)
			{
			case 0xa:
				local_8 = 0x20;
				break;
			case 1:
				local_8 = 0x23;
				break;
			case 5:
				local_8 = 0x26;
				break;
			case 0xc:
				local_8 = 0x29;
				break;
			default:
				local_8 = 0xd;
			}
		}
		else
		{
			switch (stg)
			{
			case 0xa:
				local_8 = 0x1f;
				break;
			case 1:
				local_8 = 0x22;
				break;
			case 5:
				local_8 = 0x25;
				break;
			case 0xc:
				local_8 = 0x28;
				break;
			default:
				local_8 = 0xc;
			}
		}
		break;
	case 7:
		if (CheckEmblemofStageClear(SaveData, cno, stg, 1) != 0)
		{
			local_8 = 0x11;
			break;
		}
		if (CheckEmblemofStageClear(SaveData, cno, stg, 2) != 0)
		{
			local_8 = 0x10;
			break;
		}
		local_8 = 0xf;
	}
	return local_8;
}

// FUNCTION: SADX 0x0057a4e0
void displayMission(struct task *tp)
{
	___njFogDisable();
	late_SetFunc((void (*)(void *))late_displayMission, tp, 22047.998f, 1);
	___njFogEnable();
}

// FUNCTION: SADX 0x0057a510
void endDisplayMission(struct task *tp)
{
	late_ReleaseTexture(&texlist_mission);
}

// FUNCTION: SADX 0x0057a530
void InitDisplayResult()
{
	long local_14;
	long local_10;
	struct task *local_ci;
	int local_8g;

	local_8g = (ssStageNumber << 8 | ssActNumber) >> 8;
	local_10 = GetPlayerNumber();
	if (local_8g != 0 && local_8g <= 0xe)
	{
		local_14 = getMissionID(local_10, local_8g);
		if (local_14 < 0)
		{
			return;
		}
		if (Language == 0)
		{
			texlist_mission.textures = &texname_mission[local_14];
		}
		else
		{
			texlist_mission.textures = &DAT_026057c0[local_14];
		}
		texlist_mission.nbTexture = 1;
		NeonuLoadTexture(&texlist_mission);
		local_ci = CreateElementalTask(2, 6, late_displayMission);
		local_ci->twp->mode = 0;
		local_ci->twp->counter.b[1] = (signed char)local_10;
		local_ci->twp->wtimer = (unsigned short)(gu32loop_count * 72.0f);
		local_ci->twp->pos.x = 320.0f;
		local_ci->twp->pos.y = 240.0f;
		local_ci->dest = endDisplayMission;
	}
}

// FUNCTION: SADX 0x0057a660
void InitDisplayGoal()
{
	pdVibMxStop(0);
}

// FUNCTION: SADX 0x0057a670
void DisplayPress(struct task *tp)
{
	late_SetFunc((void (*)(void *))late_DisplayPress, tp, 22047.998f, 1);
}

// FUNCTION: SADX 0x0057a6a0
void late_DisplayPress(struct task *tp)
{
	struct NJS_ARGB local_3c;
	struct NJS_SPRITE local_2c;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (local_8g == 0)
	{
		return;
	}
	if (texlist_pressstart.textures->texaddr == 0)
	{
		return;
	}
	___njSetPerspective(0x31c7);
	local_2c.tlist = &texlist_pressstart;
	local_2c.tanim = &DAT_02605a28;
	local_2c.sy = 1.0f;
	if ((unsigned char)FUN_0040ae00() != 0)
	{
		local_2c.sx = 1.0f;
		local_2c.p.x = 471.0f;
	}
	else if (Language == 0)
	{
		local_2c.sx = 1.5f;
		local_2c.p.x = 481.0f;
	}
	else
	{
		local_2c.sx = 1.0f;
		local_2c.p.x = 461.0f;
	}
	local_2c.p.y = 63.0f;
	local_2c.p.x *= ScreenRaitoX;
	local_2c.p.y *= ScreenRaitoX;
	local_2c.sx *= ScreenRaitoX;
	local_2c.sy *= ScreenRaitoX;
	local_8g->wtimer += 0x400;
	local_8g->scl.z = njSin(local_8g->wtimer) * 0.5f + 0.5f;
	___njSetTexture(&texlist_pressstart);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	local_3c.a = local_8g->scl.z;
	local_3c.r = 1.0f;
	local_3c.g = 1.0f;
	local_3c.b = 1.0f;
	___njSetConstantMaterial(&local_3c);
	dsDrawSprite2D(&local_2c, 0, -1.0f, 0x22);
	local_3c.a = 0.0f;
	local_3c.r = 0.0f;
	local_3c.g = 0.0f;
	local_3c.b = 0.0f;
	___njSetConstantMaterial(&local_3c);
	___njSetPerspective(perspective_value);
}

// FUNCTION: SADX 0x0057a860
void printPauseTexture(enum PAUSE_TEXTURE_ID id, struct NJS_POINT3 *pos, struct NJS_POINT2 *scl)
{
	struct NJS_SPRITE sprite;
	float local_2cg;

	sprite.tlist = &texlist_pause;
	sprite.tanim = anim_pause;
	sprite.p.x = pos->x * ScreenRaitoX;
	sprite.p.y = pos->y * ScreenRaitoY;
	sprite.sx = scl->x * ScreenRaitoX;
	sprite.sy = scl->y * ScreenRaitoY;
	sprite.p.z = -1.0001f;
	local_2cg = sprite.p.z;
	if (local_2cg >= -3.0f && local_2cg < 12048.0f)
	{
		local_2cg = local_2cg + 22048.0f;
	}
	late_DrawSprite2D(&sprite, id, local_2cg, 0x22, 4);
}

// FUNCTION: SADX 0x0057a920
void printPause(float ofsy)
{
	NJS_POINT2 local_20;
	NJS_POINT3 local_18;
	PAUSE_TEXTURE_ID local_8g;

	local_18.x = 192.0f;
	local_18.y = 72.0f;
	local_18.z = 11.0f;
	local_20.x = 1.0f;
	local_20.y = 1.0f;
	UNKNOWN_CONSTANT_MATERIAL_MACRO(1.0f, 1.0f, 1.0f, 1.0f);
	local_18.y += ofsy;
	if (ulGlobalMode == 10)
	{
		local_8g = PAUSE_TEX_NPA_MISSION;
		local_18.y -= 58.0;
	}
	else if (ulGlobalMode == 9)
	{
		local_8g = PAUSE_TEX_NPA_TRIAL;
		local_18.y -= 56.0;
	}
	else
	{
		local_8g = PAUSE_TEX_NPA_ADVENTURE;
		local_18.y -= 55.0;
	}
	printPauseTexture(local_8g, &local_18, &local_20);
}

// FUNCTION: SADX 0x0057aa00
void FUN_0057aa00(enum PAUSE_TEXTURE_ID param_1, long param_2, long param_3)
{
	printMenu2(param_1, 0xf0, param_2 + 0xf0, param_3);
}

// FUNCTION: SADX 0x0057aa30
void printMenu2(enum PAUSE_TEXTURE_ID id, long pos_x, long pos_y, long flag)
{
	struct NJS_POINT2 _scl;
	struct NJS_POINT3 _pos;

	if (flag != 0)
	{
		_scl.x = 1.5;
		_scl.y = 1.5;
		_pos.x = (float)pos_x + -16.0 + 8.0;
		_pos.y = (float)pos_y + -8.0 + 8.0;
	}
	else
	{
		_scl.x = 1.25;
		_scl.y = 1.0;
		_pos.x = (float)pos_x + 8.0;
		_pos.y = (float)pos_y + 8.0;
	}
	printPauseTexture(PAUSE_TEX_NBUTTON_KAGE, &_pos, &_scl);
	SetMaterial(1.0, 1.0, 1.0, 1.0);
	if (flag != 0)
	{
		_pos.x = (float)pos_x + -16.0;
		_pos.y = (float)pos_y + -8.0;
	}
	else
	{
		_pos.x = (float)pos_x;
		_pos.y = (float)pos_y;
	}
	SetMaterial(1.0, 0.6f, 0.6f, 1.0);
	printPauseTexture(PAUSE_TEX_NBUTTON_ITA, &_pos, &_scl);
	SetMaterial(1.0, 1.0, 1.0, 1.0);
	if (flag != 0)
	{
		_pos.x = (float)pos_x + -16.0;
		_pos.y = (float)pos_y + -8.0 + 2.0;
		_scl.x = 1.5;
		_scl.y = 1.5;
	}
	else
	{
		long local_24;
		long local_20;

		local_20 = pos_x + 0x10;
		_pos.x = (float)local_20;
		local_24 = pos_y + 2;
		_pos.y = (float)local_24;
		_scl.y = 1.0;
		_scl.x = _scl.y;
	}
	printPauseTexture(id, &_pos, &_scl);
	SetMaterial(1.0, 1.0, 1.0, 1.0);
	if (flag != 0)
	{
		SetMaterial(1.0, 1.0, 1.0, njSin(gu32GameCnt << 0xb));
		_pos.x = (float)pos_x + -16.0;
		_pos.y = (float)pos_y + -8.0;
		printPauseTexture(PAUSE_TEX_NBUTTON_WAKU, &_pos, &_scl);
		SetMaterial(1.0, 1.0, 1.0, 1.0);
	}
}

extern struct ButtonInfo buttoninfo_E[17];
extern struct ButtonInfo DAT_02604f78[17];
extern struct ButtonInfo DAT_02605088[17];
extern struct ButtonInfo DAT_02605198[17];
extern struct ButtonInfo DAT_026052a8[17];
extern struct ButtonInfo DAT_026053b8[17];

// FUNCTION: SADX 0x0057ac80
signed char PauseNext(signed char sel)
{
	unsigned short bAct;

	bAct = 0;
	DAT_05cd2804 += " ";
	GetPauseMenuActive(&bAct);
	while (sel++ < 8)
	{
		if ((bAct & 1 << sel) != 0)
		{
			return sel;
		}
	}
	sel = -1;
	while (sel++ < 8)
	{
		if ((bAct & 1 << sel) != 0)
		{
			return sel;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0057ad20
unsigned char GetPauseMenuActive(unsigned short *menu)
{
	unsigned char local_5i = 0;
	unsigned short local_cg = 0;

	local_cg |= 1;
	local_5i++;
	local_cg |= 8;
	local_5i++;
	if ((ssStageNumber < 0x1a || ssStageNumber > 0x22) && (ssStageNumber < 0x27 || ssStageNumber > 0x29) && GetNumPlayer() > 0)
	{
		local_cg |= 2;
		local_5i++;
	}
	if (FUN_0057cc20())
	{
		local_cg |= 0x10;
		local_5i++;
	}
	if (ulGlobalMode == 10)
	{
		local_cg |= 0x40;
		local_5i++;
	}
	local_cg |= 0x80;
	local_5i++;
	*menu = local_cg;
	return local_5i;
}

// FUNCTION: SADX 0x0057ae10
signed char PausePrev(signed char sel)
{
	unsigned short bAct;

	bAct = 0;
	GetPauseMenuActive(&bAct);
	while (sel-- >= 0)
	{
		if ((bAct & 1 << sel) != 0)
		{
			return sel;
		}
	}
	sel = 8;
	while (sel-- >= 0)
	{
		if ((bAct & 1 << sel) != 0)
		{
			return sel;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0057ae90
void DisplayPauseMenu(unsigned short sel)
{
	int local_248i;
	unsigned char local_249p = 0;
	unsigned short bAct = 0;
	enum PAUSE_TEXTURE_ID tex;

	local_249p = GetPauseMenuActive(&bAct);
	{
		SOCFileStream local_25c;

		switch (DAT_05b42a90)
		{
		case 5:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips_I.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_264;

				if (local_264.ReadFile("system\\Tips_DDS\\PauseTips_I.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_264.GetBuffer(), 1, local_264.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_26c;

				if (local_26c.ReadFile("system\\Tips_DDS\\PauseTips2_I.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_26c.GetBuffer(), 1, local_26c.GetSize(), 0, 1, 0);
				}
			}
			break;
		case 4:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips_G.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_274;

				if (local_274.ReadFile("system\\Tips_DDS\\PauseTips_G.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_274.GetBuffer(), 1, local_274.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_27c;

				if (local_27c.ReadFile("system\\Tips_DDS\\PauseTips2_G.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_27c.GetBuffer(), 1, local_27c.GetSize(), 0, 1, 0);
				}
			}
			break;
		case 3:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips_S.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_284;

				if (local_284.ReadFile("system\\Tips_DDS\\PauseTips_S.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_284.GetBuffer(), 1, local_284.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_28c;

				if (local_28c.ReadFile("system\\Tips_DDS\\PauseTips2_S.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_28c.GetBuffer(), 1, local_28c.GetSize(), 0, 1, 0);
				}
			}
			break;
		case 2:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips_F.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_294;

				if (local_294.ReadFile("system\\Tips_DDS\\PauseTips_F.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_294.GetBuffer(), 1, local_294.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_29c;

				if (local_29c.ReadFile("system\\Tips_DDS\\PauseTips2_F.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_29c.GetBuffer(), 1, local_29c.GetSize(), 0, 1, 0);
				}
			}
			break;
		case 0:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips_J.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_2a4;

				if (local_2a4.ReadFile("system\\Tips_DDS\\PauseTips_J.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_2a4.GetBuffer(), 1, local_2a4.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_2ac;

				if (local_2ac.ReadFile("system\\Tips_DDS\\PauseTips2_J.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_2ac.GetBuffer(), 1, local_2ac.GetSize(), 0, 1, 0);
				}
			}
			break;
		default:
			if (!g_MenuTipsTex2)
			{
				if (local_25c.ReadFile("system\\Tips_DDS\\Tips.dds"))
				{
					g_MenuTipsTex2 = new Magic::RenderCore::Texture;
					g_MenuTipsTex2->Load(local_25c.GetBuffer(), 1, local_25c.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex)
			{
				SOCFileStream local_2b4;

				if (local_2b4.ReadFile("system\\Tips_DDS\\PauseTips.dds"))
				{
					g_PauseTipsTex = new Magic::RenderCore::Texture;
					g_PauseTipsTex->Load(local_2b4.GetBuffer(), 1, local_2b4.GetSize(), 0, 1, 0);
				}
			}
			if (!g_PauseTipsTex2)
			{
				SOCFileStream local_2bc;

				if (local_2bc.ReadFile("system\\Tips_DDS\\PauseTips2.dds"))
				{
					g_PauseTipsTex2 = new Magic::RenderCore::Texture;
					g_PauseTipsTex2->Load(local_2bc.GetBuffer(), 1, local_2bc.GetSize(), 0, 1, 0);
				}
			}
			break;
		}
	}
	switch (DAT_05b42a90)
	{
	case 5:
		texinfo = DAT_026053b8;
		break;
	case 4:
		texinfo = DAT_02605088;
		break;
	case 3:
		texinfo = DAT_02605198;
		break;
	case 2:
		texinfo = DAT_026052a8;
		break;
	case 0:
		texinfo = DAT_02604f78;
		break;
	default:
		texinfo = buttoninfo_E;
		break;
	}
	if (!g_LoadingTipOnTex)
	{
		SOCFileStream local_2c4;

		switch (DAT_05b42a90)
		{
		case 2:
		case 3:
		case 4:
		case 5:
				if (local_2c4.ReadFile("system\\LeaderBoards\\Leader_load_e4.dds"))
				{
					g_LoadingTipOnTex = new Magic::RenderCore::Texture;
					g_LoadingTipOnTex->Load(local_2c4.GetBuffer(), 1, local_2c4.GetSize(), 0, 1, 0);
				}
			break;
		default:
				if (local_2c4.ReadFile("system\\LeaderBoards\\Leader_load.dds"))
				{
					g_LoadingTipOnTex = new Magic::RenderCore::Texture;
					g_LoadingTipOnTex->Load(local_2c4.GetBuffer(), 1, local_2c4.GetSize(), 0, 1, 0);
				}
			break;
		}
	}
	{
		float local_2c8;
		struct NJS_POINT3 _pos;
		struct NJS_POINT2 _scl;
		float local_2e0;
		float local_2e4h;
		float local_2e8;

		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		___njSetTexture(&texlist_pause);
		_pos.x = 208.0f;
		_pos.y = 240.0 - (local_249p < 4 ? 100.0f : 140.0f) - 58.0 + 54.0 - 49.0;
		_scl.x = 14.0f;
		_scl.y = local_249p > 5 ? 23.2f : (local_249p < 4 ? 11.5f : 17.5f);
		switch (local_249p)
		{
		case 2:
			local_2c8 = 72.0f;
			local_2e4h = -36.0f;
			break;
		case 3:
			local_2c8 = 48.0f;
			local_2e4h = -128.0f;
			_scl.y -= 2.0;
			break;
		case 4:
			local_2c8 = 60.0f;
			local_2e4h = -103.0f;
			_pos.y += 70.0;
			_scl.y -= 6.0;
			break;
		case 5:
			local_2c8 = 40.0f;
			local_2e4h = -142.0f;
			_pos.y = 85.0f;
			_scl.y = 14.0f;
			break;
		case 6:
			local_2c8 = 40.0f;
			local_2e4h = -142.0f;
			_pos.y = 85.0f;
			_scl.y = 16.0f;
			break;
		case 7:
			local_2c8 = 40.0f;
			local_2e4h = -142.0f;
			_pos.y = 85.0f;
			_scl.y = 19.0f;
			break;
		case 8:
			local_2c8 = 40.0f;
			local_2e4h = -153.0f;
			_scl.y = 22.0f;
			break;
		case 9:
			local_2c8 = 40.0f;
			local_2e4h = -156.0f;
			break;
		default:
			return;
		}
		local_2e4h -= 40.0;
		SetMaterial(0.5f, 0.0f, 0.0f, 1.0f);
		printPauseTexture(PAUSE_TEX_NSS_B_NAKA, &_pos, &_scl);
		SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
		if (local_249p == 6)
			printPause(21.0f);
		else if (local_249p == 7)
			printPause(21.0f);
		else if (local_249p == 5)
			printPause(21.0f);
		else
			printPause(local_249p < 4 ? 35.0f : 59.0f);
		local_248i = 4;
		do
		{
			if (bAct & (1 << local_248i))
			{
				local_2e4h += 40.0;
				switch (local_248i)
				{
				case 0:
					tex = PAUSE_TEX_NPA_SAIKAI;
					break;
				case 1:
					tex = PAUSE_TEX_NPA_RESTART;
					break;
				case 3:
					tex = PAUSE_TEX_NPA_STOP;
					break;
				case 4:
					tex = PAUSE_TEX_MAP;
					break;
				case 6:
					tex = PAUSE_TEX_MISSION;
					break;
				case 7:
					tex = PAUSE_TEX_NPA_HELP;
					break;
				}
				FUN_0057aa00(tex, local_2e4h, sel == local_248i);
			}
			local_248i++;
			if (local_248i >= 8)
				local_248i = 0;
		} while (local_248i != 4);
		local_2e8 = _st_d3d_width_ / 920.0;
		local_2e0 = _st_d3d_height_ / 690.0;
		if (g_PauseTipsTex)
		{
			switch (sel)
			{
			case 1:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.0f, 0.8984375f, 0.05078125f, -1);
				break;
			case 3:
				DrawTexture(0.0 * local_2e8, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.4921875f, 0.8984375f, 0.54296875f, -1);
				break;
			case 4:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.1640625f, 0.8984375f, 0.21484375f, -1);
				break;
			case 5:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.109375f, 0.8984375f, 0.16015625f, -1);
				break;
			case 6:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.21875f, 0.8984375f, 0.26953125f, -1);
				break;
			case 7:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.2734375f, 0.8984375f, 0.32421875f, -1);
				break;
			case 0:
				DrawTexture(local_2e8 * 0.0, local_2e0 * 500.0, local_2e8 * 920.0, local_2e0 * 52.0, 0.01f, g_PauseTipsTex, 0.0f, 0.0546875f, 0.8984375f, 0.10546875f, -1);
				break;
			}
		}
	}
	DrawButtonACBB();
}

// FUNCTION: SADX 0x0057cc20
int FUN_0057cc20()
{
	unsigned short local_cg;
	unsigned short local_8g;

	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
	case 0x21:
		if (local_cg > 2)
		{
			return 0;
		}
		break;
	case 0x1a:
	case 0x1b:
	case 0x1c:
		if (local_cg > 5)
		{
			return 0;
		}
		break;
	case 0x22:
		if (local_cg > 1)
		{
			return 0;
		}
		break;
	case 0x1d:
	case 0x1e:
	case 0x1f:
		if (local_cg > 5)
		{
			return 0;
		}
		break;
	case 0x20:
		if (local_cg > 5)
		{
			return 0;
		}
		break;
	default:
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0057cd00
void MapDispOn()
{
	if (MapMode == 0)
	{
		MapMode = 1;
	}
}

// FUNCTION: SADX 0x0057cd20
void FUN_0057cd20()
{
	MapMode = 0;
}

extern short DAT_00956b1c[13];
extern const int DAT_0098fa18[17];
extern const int DAT_0098fa5c[7];
extern struct DialogPrmType DAT_0098fa78;
extern unsigned int _st_d3d_width_;
extern unsigned int _st_d3d_height_;
extern short DAT_01c6e868[13];
extern struct NJS_TEXLIST texlist_ava_dlg;
extern const char* DAT_02606b1c[6];
extern const char* DAT_02606b34[6];
extern const char* DAT_02606b4c[6];
extern const char* DAT_02606b64[5];
extern const char* DAT_02606b78[5];
extern const char* DAT_02606b8c[5];
extern const char* DAT_02606ba0[5];
extern class SOCRender *g_pSOCRender;
extern struct _GUID DAT_05ad9654;
extern Magic::RenderCore::Texture* ButtonTex;
extern int YesNoDialog;
extern long Language;
extern int DAT_05b42a90;
extern char evMessageOn;
extern unsigned long SWDATAE[4];
extern Magic::RenderCore::Texture* g_GameTex;
extern Magic::RenderCore::Texture* DAT_05cd2704;
extern Magic::RenderCore::Texture* DAT_05cd2708;
extern Magic::RenderCore::Texture* g_GameTutoTex1;
extern Magic::RenderCore::Texture* g_GameTutoTex2;
extern Magic::RenderCore::Texture* g_GameTutoTex3;
extern Magic::RenderCore::Texture* g_GameTutoTex4;
extern Magic::RenderCore::Texture* g_GameTutoTex5;
extern Magic::RenderCore::Texture* g_GameTutoTex6;
extern Magic::RenderCore::Texture* g_GameTutoTex7;
extern Magic::RenderCore::Texture* g_GameTutoTex8;
extern Magic::RenderCore::Texture* g_GameTutoTex9;
extern struct ButtonInfo *texinfo;
extern Magic::RenderCore::Texture* g_PauseTipsTex;
extern Magic::RenderCore::Texture* g_MenuTipsTex2;
extern Magic::RenderCore::Texture* g_PauseTipsTex2;
extern Magic::RenderCore::Texture* g_GameCreditsBGTex;
extern Magic::RenderCore::Texture* g_GameLogoTex;
extern Magic::RenderCore::Texture* g_CreditsBKTex;
extern Magic::RenderCore::Texture* g_GameDemoTex;
extern unsigned char DAT_05cd2767;
extern int OverAllOn;
extern int FriendAllOn;
extern int MyScoreAllOn;
extern int GetMyScoreOn;
extern unsigned char LBOnMode;
extern unsigned char LBOnWDRnk;
extern int OnSelected;
extern int firstRankOn;
extern int lastRankOn;
extern int GetMyFriendOn;
extern bool g_bUsePreMode;
extern int g_preMode;
extern int g_howToPlayPlayerID;
// GLOBAL: SADX 0x05cd27f4
std::vector<std::wstring> Gamelines;
// GLOBAL: SADX 0x05cd2820
std::list<LBOnData>::iterator ItOnData;
// GLOBAL: SADX 0x026054e8
struct _GUID DAT_026054e8 = {0x11111111, 0x1111, 0x1111, {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11}};
// GLOBAL: SADX 0x05cd26f0
struct _GUID DAT_05cd26f0;
// GLOBAL: SADX 0x05cd2828
std::list<LBOnData> lstOnData;

bool FUN_0040ae00();
void DrawStringWZ(int, int, const wchar_t*, int, float, float);
void FUN_004b23e0(Magic::RenderCore::Texture**, char*, unsigned long, const char*, int);
void clearBTP();
void FinalizeStaff2(struct MSGC*, int*, int*);
int FUN_00583720();
extern struct LBOnTexture Ontexinfo_E[];
extern struct LBOnTexture Ontexinfo_J[];
extern struct LBOnTexture Ontexinfo_G[];
extern struct LBOnTexture Ontexinfo_S[];
extern struct LBOnTexture Ontexinfo_F[];
extern struct LBOnTexture Ontexinfo_I[];
extern Magic::RenderCore::Texture* g_BGOnTex;
extern Magic::RenderCore::Texture* g_LoadingTipOnTex;
extern Magic::RenderCore::Texture* g_LBOnInfoTex;
extern Magic::RenderCore::Texture* g_LBOnTitleTex;
extern bool g_bShowCursorOn;
extern bool blNoFriendsOn;
extern bool g_bWildOperationOn;
extern int g_ShowTimeOn;
void DrawStringW(int, int, const wchar_t*, int, float);
void DrawButtonAVXCBB();

void DrawTexture(int, int, int, int, float, Magic::RenderCore::Texture*, float, float, float, float, int);
void RenderTexture(int, int, int, int, float, Magic::RenderCore::Texture*, float, float, float, float, int);

// FUNCTION: SADX 0x0057cd30
void FUN_0057cd30(void *param_1)
{
	late_DrawMap();
}

// FUNCTION: SADX 0x0057cd40
int DisplayMap()
{
	if (MapMode == 2 && (SWDATAE[0] & 2) != 0)
	{
		dsPlay_oneshot(3, 0, 0, 0);
		MapMode = 3;
	}
	switch (MapMode)
	{
	case 0:
		return 0;
	case 1:
		if (InitMap() == 0)
		{
			MapMode = 0;
			return 0;
		}
		MapMode = 2;
		break;
	case 2:
		late_SetFunc(FUN_0057cd30, NULL, 22047.998f, 1);
		break;
	case 3:
		FUN_0057cf20();
		MapMode = 0;
		return 2;
	}
	return 1;
}

// FUNCTION: SADX 0x0057ce00
long InitMap()
{
	unsigned short local_cg;
	unsigned short local_8g;

	ghInitPvrTexture();
	FUN_007d21b0(3);
	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
	case 0x21:
		if (LoadMapMR(local_cg) == 0)
		{
			return 0;
		}
		break;
	case 0x1a:
	case 0x1b:
	case 0x1c:
		if (LoadMapSS(local_cg) == 0)
		{
			return 0;
		}
		break;
	case 0x22:
		if (LoadMapPAST(local_cg) == 0)
		{
			return 0;
		}
		break;
	case 0x1d:
	case 0x1e:
	case 0x1f:
		if (LoadMapEC(local_cg) == 0)
		{
			return 0;
		}
		break;
	case 0x20:
		if (LoadMapECH(local_cg) == 0)
		{
			return 0;
		}
		break;
	default:
		return 0;
	}
	texLoadTexturePvmFile("map_icon", &texlist_map_icon);
	return 1;
}

// FUNCTION: SADX 0x0057cf20
void FUN_0057cf20()
{
	unsigned short local_cg;
	unsigned short local_8g;

	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
	case 0x21:
		DestroyMapMR(local_cg);
		break;
	case 0x1a:
	case 0x1b:
	case 0x1c:
		DestroyMapSS(local_cg);
		break;
	case 0x22:
		DestroyMapPAST(local_cg);
		break;
	case 0x1d:
	case 0x1e:
	case 0x1f:
		DestroyMapEC(local_cg);
		break;
	case 0x20:
		DestroyMapECH(local_cg);
		break;
	default:
		return;
	}
	late_ReleaseTexture(&texlist_map_icon);
}

// FUNCTION: SADX 0x0057d000
void late_DrawMap()
{
	unsigned short local_8g;
	unsigned short local_cg;

	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
		case 0x21:
			DrawMapMR(local_cg, &gpCharTwp->pos);
			break;
		case 0x1a:
		case 0x1b:
		case 0x1c:
			DrawMapSS(local_cg, &gpCharTwp->pos);
			break;
		case 0x22:
			DrawMapPAST(local_cg, &gpCharTwp->pos);
			break;
		case 0x1d:
		case 0x1e:
		case 0x1f:
			DrawMapEC(local_cg, &gpCharTwp->pos);
			break;
		case 0x20:
			DrawMapECH(local_cg, &gpCharTwp->pos);
			break;
	}
}

extern int DAT_05cd285c;
extern int DAT_05cd2860;

// FUNCTION: SADX 0x0057d100
void DrawCharMark(float mx, float my)
{
	int no;
	float local_10;
	float local_cj;

	___njSetTexture(&texlist_map_icon);
	ghSetPvrTexMaterial(0xffffffff);
	local_10 = (float)njSin(DAT_05cd2858);
	local_cj = (float)fabs(local_10) + 0.699999988079071;
	DAT_05cd2858 = DAT_05cd2858 + 0x38e;
	if (DAT_05cd2858 >= 0x10000)
	{
		DAT_05cd2858 = 0;
	}
	switch (GetPlayerNumber())
	{
		case 0:
			no = 0;
			break;
		case 2:
			no = 1;
			break;
		case 3:
			no = 2;
			break;
		case 5:
			no = 3;
			break;
		case 6:
			no = 4;
			break;
		case 7:
			no = 5;
			break;
	}
	ghDrawPvrTextureS(no | 0x4000000, mx, my, 1.0, local_cj, local_cj);
}

// FUNCTION: SADX 0x0057d220
int cameramodechange(int sw)
{
	struct NJS_POINT3 _pos;
	float local_24;
	float local_20;
	struct NJS_POINT2 _scl;
	local_24 = _st_d3d_width_ / 920.0;
	local_20 = _st_d3d_height_ / 690.0;
	switch (sw)
	{
	case 0:
		if (DAT_05cd2860 == 0)
			break;
		_pos.x = 112.0;
		_pos.y = 224.0;
		_scl.x = 26.0;
		_scl.y = 4.0;
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		SetMaterial(0.5, 0.0, 0.0, 1.0);
		printPauseTexture(PAUSE_TEX_NSS_B_NAKA, &_pos, &_scl);
		SetMaterial(1.0, 1.0, 1.0, 1.0);
		printMenu2(PAUSE_TEX_CAMERA, 0x90, 0xf0, DAT_05cd285c == 0);
		printMenu2(PAUSE_TEX_FREECAMERA, 0x150, 0xf0, DAT_05cd285c);
		ResetMaterial();
		DrawButtonACBB();
		if (SWDATAE[0] & 0x40)
		{
			if (DAT_05cd285c != 0)
			{
				dsPlay_oneshot(1, 0, 0, 0);
				DAT_05cd285c = 0;
			}
		}
		else if (SWDATAE[0] & 0x80)
		{
			if (DAT_05cd285c == 0)
			{
				dsPlay_oneshot(1, 0, 0, 0);
				DAT_05cd285c = 1;
			}
		}
		if (IsSOCAVAPress(0, 2) != 0)
		{
			dsPlay_oneshot(3, 0, 0, 0);
			DAT_05cd2860 = 0;
		}
		else if (IsSOCAVAPress(0, 4) != 0 || IsSOCAVAPress(0, 8) != 0)
		{
			dsPlay_oneshot(3, 0, 0, 0);
			SetFreeCamera(DAT_05cd285c);
			DAT_05cd2860 = 0;
		}
		DisplayTask();
		SpLoopOnlyDisplay();
		return 1;
		break;
	case 1:
		if (DAT_05cd2860 == 0)
		{
			DAT_05cd2860 = 1;
			DAT_05cd285c = GetFreeCamera();
		}
		break;
	case 2:
		DAT_05cd2860 = 0;
		break;
	}
	return 0;
}

// DIFF: frame: the original frame has 12 more bytes; their source is unknown.
// FUNCTION: SADX 0x0057d490
int padconfig(int sw)
{
	// GLOBAL: SADX 0x05cd2908
	static int DAT_05cd2908;
	// GLOBAL: SADX 0x05cd2904
	static int DAT_05cd2904;
	// GLOBAL: SADX 0x05cd2900
	static int DAT_05cd2900;
	// GLOBAL: SADX 0x05cd28b8
	static struct MSGC DAT_05cd28b8;
	// GLOBAL: SADX 0x05cd2880
	static int DAT_05cd2880[13];
	// GLOBAL: SADX 0x05cd287c
	static int DAT_05cd287c;
	// GLOBAL: SADX 0x05cd2878
	static struct task *DAT_05cd2878;
	int local_22ci;
	const PDS_PERIPHERAL *local_230;
	NJS_POINT3 local_23cv;
	unsigned long local_240g;
	NJS_POINT2 local_248j;
	unsigned long local_24cp;
	char local_26cj[32];
	float local_270k;
	int local_274u;
	int local_2f8w[32];
	float local_2fcj;
	int local_300l;
	char local_320j[32];
	local_2fcj = (float)(_st_d3d_width_ / 920.0);
	local_270k = (float)(_st_d3d_height_ / 690.0);
	switch (sw)
	{
	case 0:
		if (!DAT_05cd2908)
			break;
		switch (DAT_05cd2904)
		{
		case 0:
			___njColorBlendingMode(0, 8);
			___njColorBlendingMode(1, 6);
			SetMaterial(0.5f, 0.0f, 0.0f, 1.0f);
			local_23cv.x = 220.0f;
			local_23cv.y = 54.0f;
			local_248j.x = 12.5f;
			local_248j.y = 21.5f;
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA, &local_23cv, &local_248j);
			for (local_22ci = 0; local_22ci < 7; ++local_22ci)
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_PAD_R), 236, (long)(local_22ci * 40.0 + 70.0), DAT_05cd2900 == local_22ci);
			printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_PAD_L), 236, (long)(local_22ci * 40.0 + 70.0), DAT_05cd2900 == local_22ci);
			if (IsSOCAVAPress(0, 4) || IsSOCAVAPress(0, 8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3, 0, 0, 0);
				if (DAT_05cd2900 == 7)
					DAT_05cd2904 = 9;
				else
					DAT_05cd2904 = 1;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else
			{
				if (IsSOCAVAPress(0, 2))
				{
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					dsPlay_oneshot(3, 0, 0, 0);
					DAT_05cd2908 = 0;
					DisplayTask();
					SpLoopOnlyDisplay();
					break;
				}
				else
					MSG_Disp(&DAT_05cd28b8);
			}
			if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1, 0, 0, 0);
				++DAT_05cd2900;
				if (DAT_05cd2900 + 45 > 52)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1, 0, 0, 0);
				--DAT_05cd2900;
				if (DAT_05cd2900 + 45 < 45)
					DAT_05cd2900 = 7;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 1:
			MSG_Open(&DAT_05cd28b8, 64, 220, 512, 56, 0xd0000020);
			DAT_05cd28b8.bc.argb.a = 0x80;
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606ba0[Language]);
			MSG_LoadTexture2(&DAT_05cd28b8);
			DAT_05cd2904 = 2;
			for (local_22ci = 0; local_22ci < 13; ++local_22ci)
				DAT_05cd2880[local_22ci] = DAT_01c6e868[local_22ci];
			DAT_05cd287c = -2;
		case 2:
			MSG_Disp(&DAT_05cd28b8);
			DisplayTask();
			SpLoopOnlyDisplay();
			if (KeyGetPress(41))
				break;
			local_230 = pdGetPeripheral(0);
			if (DAT_05cd287c == -2)
			{
				if (local_230->on)
					break;
				else
					DAT_05cd287c = -1;
			}
			local_240g = 0;
			local_24cp = 0;
			if (!local_240g)
				local_240g = local_24cp;
			if (local_240g > 0)
			{
				DAT_05cd287c = local_240g - 1;
				DAT_05cd2904 = 3;
			}
			break;
		case 3:
			MSG_Cls(&DAT_05cd28b8);
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606b8c[Language]);
			MSG_LoadTexture(&DAT_05cd28b8);
		case 10:
			if (!Language)
				texLoadTexturePvmFile("ava_dlg", &texlist_ava_dlg);
			else
				texLoadTexturePvmFile("ava_dlg_e", &texlist_ava_dlg);
			texLoadTexturePvmFile("adv_window", &texlist_adv_window);
			texLoadTexturePvmFile("ava_csr", &texlist_ava_csr);
			DAT_05cd2878 = SetDialogTask();
			OpenDialog(&DAT_0098fa78, 0);
			YesNoDialog = 1;
			DAT_05cd2904 = 4;
		case 4:
			MSG_Disp(&DAT_05cd28b8);
			DialogExec();
			DisplayTask();
			SpLoopOnlyDisplay();
			switch (GetDialogStat())
			{
			case 0:
				DAT_05cd2904 = 5;
				break;
			case 1:
				DAT_05cd2904 = 6;
				break;
			}
			break;
		case 5:
    if (DAT_05cd2900 == 7) {
        for (local_22ci = 0; local_22ci < 13; ++local_22ci)
            DAT_05cd2880[local_22ci] = DAT_00956b1c[local_22ci];
    } else {
        for (local_22ci = 0; local_22ci < 13; ++local_22ci) {
            if (DAT_05cd2880[local_22ci] == DAT_05cd287c)
                DAT_05cd2880[local_22ci] = -1;
        }
        DAT_05cd2880[DAT_0098fa5c[DAT_05cd2900]] = DAT_05cd287c;
    }
    for (local_22ci = 0; local_22ci < 13; ++local_22ci)
        DAT_01c6e868[local_22ci] = (short)DAT_05cd2880[local_22ci];
    for (local_22ci = 0; local_22ci < 32; ++local_22ci)
        local_2f8w[local_22ci] = -1;
    for (local_22ci = 0; local_22ci < 13; ++local_22ci) {
        if (DAT_05cd2880[local_22ci] >= 0) {
            for (local_300l = 0; local_300l < 17; ++local_300l) {
                if (DAT_0098fa18[local_300l] == local_22ci) {
                    local_2f8w[DAT_05cd2880[local_22ci]] = local_300l + 1;
                    break;
                }
            }
        }
    }
    {
        SOCIniFile local_354;
        local_354.OpenFile(".\\sonicDX.ini");
        local_354.SetString("sonicDX", "padconfig", "pad_user");
        local_274u = 32;
        for (local_22ci = 31; local_22ci >= 0; --local_22ci) {
            if (local_2f8w[local_22ci] != -1)
                break;
            --local_274u;
        }
        wsprintfA(local_320j, "%d", local_274u);
        local_354.SetString("pad_user", "buttons", local_320j);
        for (local_22ci = 0; local_22ci < local_274u; ++local_22ci) {
            wsprintfA(local_320j, "pad%d", local_22ci);
            wsprintfA(local_26cj, "%d", local_2f8w[local_22ci]);
            local_354.SetString("pad_user", local_320j, local_26cj);
        }
    }
		case 6:
			MSG_Disp(&DAT_05cd28b8);
			DialogExec();
			DisplayTask();
			SpLoopOnlyDisplay();
			DAT_05cd2904 = 7;
			break;
		case 7:
			FreeDialogTask();
			MSG_Close(&DAT_05cd28b8);
			MSG_Disp(0);
			MSG_ReleaseTexture2();
			YesNoDialog = 0;
			late_ReleaseTexture(&texlist_ava_dlg);
			late_ReleaseTexture(&texlist_adv_window);
			late_ReleaseTexture(&texlist_ava_csr);
			DAT_05cd2904 = 0;
			MSG_Open(&DAT_05cd28b8, 64, 420, 512, 56, 0xd0000020);
			DAT_05cd28b8.bc.argb.a = 0x80;
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606b78[Language]);
			MSG_LoadTexture2(&DAT_05cd28b8);
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 8:
			MSG_Close(&DAT_05cd28b8);
			MSG_Disp(0);
			MSG_ReleaseTexture2();
			MSG_Open(&DAT_05cd28b8, 64, 420, 512, 56, 0xd0000020);
			DAT_05cd28b8.bc.argb.a = 0x80;
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606b78[Language]);
			MSG_LoadTexture2(&DAT_05cd28b8);
			DAT_05cd2904 = 0;
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 9:
			MSG_Open(&DAT_05cd28b8, 64, 220, 512, 56, 0xd0000020);
			DAT_05cd28b8.bc.argb.a = 0x80;
			DAT_05cd28b8.sx = 0;
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606b64[Language]);
			MSG_LoadTexture(&DAT_05cd28b8);
			DAT_05cd2904 = 10;
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 11:
			DAT_05cd2904 = 25;
			break;
		case 0xc:
{
	int local_358r;
	float local_35cr;
	bool local_35dh;
	bool local_35es;
	float local_364m;
	float local_368i;
	float local_36c;
	bool local_36du;
    if (DAT_05cd2767 != 1) {
        local_35es = false;
        local_35dh = false;
        local_35cr = FUN_00405f00()->GetActiveController()->GetValue(SOCController::AXIS_LX);
        local_364m = FUN_00405f00()->GetActiveController()->GetValue(SOCController::AXIS_LY);
        if (local_35cr) {
            if (local_35cr < -0.5 || local_35cr > 0.5) {
                local_368i = Magic::MATH::Math::AngleUniform<float>(atanf(local_364m / local_35cr));
                local_36c = DAT_0098fa14 * local_368i;
                if (local_36c <= 10.0 || local_36c >= 350.0) {
                    local_35es = true;
                } else if (local_36c >= 170.0 || local_36c <= 190.0) {
                    local_35dh = true;
                }
            }
        } else {
            if (local_35cr < -0.5) {
                local_35es = true;
            } else if (local_35cr > 0.5) {
                local_35dh = true;
            }
        }
        if (DAT_05cd2767 != 1) {
            local_36du = false;
            if ((SWDATAE[0] & 0x40) && !local_36du) {
                dsPlay_oneshot(1, 0, 0, 0);
                OnSelected = 0;
                --LBOnWDRnk;
                OverAllOn = 0;
                FriendAllOn = 0;
                MyScoreAllOn = 0;
                LbPageOn = 1;
                if (LBOnWDRnk >= 0xff) {
                    LBOnWDRnk = 17;
                }
                if (LBOnChange == 2) {
                    GetMyScoreOn = 0;
                }
                lstOnData.clear();
                firstRankOn = 0;
                lastRankOn = 0;
                if (!LBOnChange) {
                    GetMyFriendOn = 0;
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                } else if (LBOnChange) {
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                }
                local_36du = true;
                ItOnData = lstOnData.begin();
            }
            if ((SWDATAE[0] & 0x80) && !local_36du) {
                dsPlay_oneshot(1, 0, 0, 0);
                OnSelected = 0;
                ++LBOnWDRnk;
                OverAllOn = 0;
                FriendAllOn = 0;
                MyScoreAllOn = 0;
                LbPageOn = 1;
                if (LBOnWDRnk >= 18) {
                    LBOnWDRnk = 0;
                }
                if (LBOnChange == 2) {
                    GetMyScoreOn = 0;
                }
                lstOnData.clear();
                firstRankOn = 0;
                lastRankOn = 0;
                if (!LBOnChange) {
                    GetMyFriendOn = 0;
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                } else if (LBOnChange) {
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                }
                local_36du = true;
                ItOnData = lstOnData.begin();
            }
            if ((SWDATAE[0] & 0x400) && !local_36du) {
                dsPlay_oneshot(3, 0, 0, 0);
                OnSelected = 0;
                ++LBOnChange;
                OverAllOn = 0;
                FriendAllOn = 0;
                MyScoreAllOn = 0;
                LbPageOn = 1;
                if (LBOnChange > 2) {
                    LBOnChange = 0;
                } else if (LBOnChange == 2) {
                    GetMyScoreOn = 0;
                }
                lstOnData.clear();
                firstRankOn = 0;
                lastRankOn = 0;
                if (!LBOnChange) {
                    GetMyFriendOn = 0;
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                } else if (LBOnChange) {
                    FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
                }
                local_36du = true;
                ItOnData = lstOnData.begin();
            }
            if ((SWDATAE[0] & 4) && !local_36du)
                local_36du = true;
        }
    }
    local_358r = FUN_00583720();
    if (!local_358r || local_358r == 2) {
        LBOnMode = 0;
        OnSelected = 0;
        OverAllOn = 0;
        LbPageOn = 1;
        firstRankOn = 0;
        lastRankOn = 0;
        DAT_05cd2904 = 11;
    }
    break;
}
		case 0xd:
    if (!FUN_0040ae00()) {
        SOCFileStream local_374;
        switch (DAT_05b42a90) {
        case 5: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2_it.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        case 4: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2_de.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        case 3: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2_es.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        case 2: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2_fr.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        case 0: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2_J.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        default: {
            if (local_374.ReadFile("system\\Unlock\\TrialGame2.dds")) {
                g_GameDemoTex = new Magic::RenderCore::Texture;
                g_GameDemoTex->Load(local_374.GetBuffer(), 1,
                    local_374.GetSize(), 0, 1, 0);
            }
            break;
        }
        }
        DAT_05cd2904 = 0x18;
        DAT_05cd2900 = 0;
    } else {
        DAT_05cd2908 = 0;
    }
    DisplayTask();
    SpLoopOnlyDisplay();
    break;

		case 0xe:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			local_23cv.x = 208.0f;
			local_23cv.y = 85.0f;
			local_248j.x = 14.0f;
			local_248j.y = 16.0f;
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			printPause(0.0f);
			local_22ci = 0;
			printMenu2(GetFreeCamera() ? PAUSE_TEX_FREECAMERA : PAUSE_TEX_CAMERA,0xf0,0x62,!DAT_05cd2900);
			for (local_22ci = 1; local_22ci < 4; local_22ci++)
			{
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_LB_BACK),0xf0,(long)(50.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			}
			printMenu2(PAUSE_TEX_LB_BACK,0xf0,(long)(50.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			DrawButtonACBB();
			switch(DAT_05cd2900)
			{
			case 0:
			DrawTexture(0, (int)(local_270k * 500.0), (int)(local_2fcj * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.109375f, 0.8984375f, 0.16015625f, -1);
				break;
			case 1:
			DrawTexture(0, (int)(local_270k * 500.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.0546875f, 0.8984375f, 0.10546875f, -1);
				break;
			case 2:
			DrawTexture(0, (int)(local_270k * 500.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.109375f, 0.8984375f, 0.16015625f, -1);
				break;
			case 3:
			DrawTexture(0, (int)(local_270k * 500.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.1640625f, 0.8984375f, 0.21484375f, -1);
				break;
			default:
			DrawTexture(0, (int)(local_270k * 500.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.21875f, 0.8984375f, 0.26953125f, -1);
			}
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch(DAT_05cd2900)
				{
				case 0:
					cameramodechange(1);
					DAT_05cd2904 = 0x17;
					break;
				case 1:
					
    {
        SOCFileStream local_37c;
            if (local_37c.ReadFile(DAT_02606b4c[DAT_05b42a90])) {
            char* local_384 = local_37c.GetBuffer();
            unsigned long local_380 = local_37c.GetSize();
            g_GameTex = new Magic::RenderCore::Texture;
            FUN_004b23e0(&g_GameTex, local_384, local_380,
                DAT_02606b4c[DAT_05b42a90], DAT_05b42a90);
            g_GameTex->Load(local_384, 1, local_380, 0, 1, 0);
        }
            if (local_37c.ReadFile(DAT_02606b34[DAT_05b42a90])) {
            char* local_38cj = local_37c.GetBuffer();
            unsigned long local_388g = local_37c.GetSize();
            DAT_05cd2704 = new Magic::RenderCore::Texture;
            FUN_004b23e0(&DAT_05cd2704, local_38cj, local_388g,
                DAT_02606b34[DAT_05b42a90], DAT_05b42a90);
            DAT_05cd2704->Load(local_38cj, 1, local_388g, 0, 1, 0);
        }
            if (local_37c.ReadFile(DAT_02606b1c[DAT_05b42a90])) {
            char* local_394w = local_37c.GetBuffer();
            unsigned long local_390l = local_37c.GetSize();
            DAT_05cd2708 = new Magic::RenderCore::Texture;
            FUN_004b23e0(&DAT_05cd2708, local_394w, local_390l,
                DAT_02606b1c[DAT_05b42a90], DAT_05b42a90);
            DAT_05cd2708->Load(local_394w, 1, local_390l, 0, 1, 0);
        }
        DAT_05cd2904 = 0x10;
        DAT_05cd2900 = 0;
    }
    break;
				case 2:
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 0;
					break;
				case 3:
					InitStaff2();
					DAT_05cd2904 = 0x12;
					DAT_05cd2900 = 0;
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DisplayTask();
					SpLoopOnlyDisplay();
					DAT_05cd2908 = 0;
					return 1;
				}
			
			}
			else if (IsSOCAVAPress(0,2))
			{
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2908 = 0;
				DAT_05cd2900 = 0;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x16 > 0x1a)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x16 < 0x16)
					DAT_05cd2900 = 4;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 0xf:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			local_23cv.x = 208.0f;
			local_23cv.y = 85.0f;
			local_248j.x = 14.0f;
			local_248j.y = 18.9f;
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			printPause(21.0f);
			for (local_22ci = 0; local_22ci < 6; local_22ci++)
			{
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_LB_T_SONIC),0xf0,(long)(40.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			}
			printMenu2(PAUSE_TEX_LB_BACK,0xf0,(long)(40.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			DrawButtonACBB();
			switch(DAT_05cd2900)
			{
			case 0:
			DrawTexture(0, 0x182, (int)(local_2fcj * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.65625f, 0.8984375f, 0.70703125f, -1);
				break;
			case 1:
			DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.7109375f, 0.8984375f, 0.76171875f, -1);
				break;
			case 2:
			DrawTexture(0, 0x182, (int)(local_2fcj * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.765625f, 0.8984375f, 0.81640625f, -1);
				break;
			case 3:
			DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.8203125f, 0.8984375f, 0.87109375f, -1);
				break;
			case 4:
			DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.875f, 0.8984375f, 0.92578125f, -1);
				break;
			case 5:
			DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.9296875f, 0.8984375f, 0.98046875f, -1);
				break;
			default:
			DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.21875f, 0.8984375f, 0.26953125f, -1);
			}
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch(DAT_05cd2900)
				{
				case 0:
					DAT_05cd2900 = 0;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 0;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				case 1:
					DAT_05cd2900 = 1;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 1;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				case 2:
					DAT_05cd2900 = 2;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 2;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				case 3:
					DAT_05cd2900 = 3;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 3;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				case 4:
					DAT_05cd2900 = 4;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 4;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				case 5:
					DAT_05cd2900 = 5;
					g_bUsePreMode = 1;
					g_preMode = ulGlobalMode;
					ulGlobalMode = 0x2b;
					g_howToPlayPlayerID = 5;
					setBtpToBtp_Pre();
					clearBTP();
					g_pSOCRender->SetSkipPresent(3);
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DAT_05cd2904 = 0xe;
					DAT_05cd2900 = 1;
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2904 = 0xe;
				DAT_05cd2900 = 1;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x19 > 0x1f)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x19 < 0x19)
					DAT_05cd2900 = 6;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 0x10:
{
	Magic::RenderCore::Texture *local_39cj;
	float local_3a0m;
	float local_3a4x;
			local_39cj = g_GameTex;
			if (DAT_05ad9654 == DAT_05cd26f0)
			{
				local_39cj = DAT_05cd2708;
			}
			else if (DAT_05ad9654 == DAT_026054e8)
			{
				local_39cj = g_GameTex;
			}
			else
			{
				local_39cj = DAT_05cd2704;
			}
			if (local_39cj)
			{
				local_3a0m = (float)(_st_d3d_width_ / 640.0);
				local_3a4x = (float)(_st_d3d_height_ / 480.0);
			DrawTexture(0, 0, (int)(local_3a0m * 640.0), (int)(local_3a4x * 480.0), 0.01f, local_39cj, 0.0f, 0.0f, 0.8984375f, 0.6738281f, -1);
			DrawTexture((int)(local_3a0m * 360.0), (int)((460.0 - texinfo[2].Height) * local_3a4x), (int)(texinfo[2].Windth * local_3a0m), (int)(texinfo[2].Height * local_3a4x), 0.01f, ButtonTex, texinfo[2].PosX / 512.0, texinfo[2].PosY / 512.0, (texinfo[2].PosX + texinfo[2].Windth) / 512.0, (texinfo[2].PosY + texinfo[2].Height) / 512.0, -1);
			DrawTexture((int)((340.0 - texinfo[13].Windth) * local_3a0m), (int)((460.0 - texinfo[2].Height) * local_3a4x), (int)(texinfo[13].Windth * local_3a0m), (int)(texinfo[13].Height * local_3a4x), 0.01f, ButtonTex, texinfo[13].PosX / 512.0, texinfo[13].PosY / 512.0, (texinfo[13].PosX + texinfo[13].Windth) / 512.0, (texinfo[13].PosY + texinfo[13].Height) / 512.0, -1);
			}
			if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2904 = 0xe;
				DAT_05cd2900 = 1;
				DisplayTask();
				SpLoopOnlyDisplay();
				PopDrawTexture(g_GameTex);
				PopDrawTexture(DAT_05cd2704);
				PopDrawTexture(DAT_05cd2708);
				FUN_004b5e70(&g_GameTex);
				FUN_004b5e70(&DAT_05cd2704);
				FUN_004b5e70(&DAT_05cd2708);
				delete g_GameTex;
				g_GameTex = 0;
				delete DAT_05cd2704;
				DAT_05cd2704 = 0;
				delete DAT_05cd2708;
				DAT_05cd2708 = 0;
				break;
			}
			break;
		}
		case 0x11:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			local_23cv.x = 208.0f;
			local_23cv.y = 85.0f;
			local_248j.x = 14.0f;
			local_248j.y = 9.0f;
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			printPause(0.0f);
			for (local_22ci = 0; local_22ci < 2; local_22ci++)
			{
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_LB_S_RUMBLE),0xf0,(long)(40.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			}
			printMenu2(PAUSE_TEX_LB_BACK,0xf0,(long)(40.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			DrawButtonACBB();
			switch (DAT_05cd2900)
			{
			case 0:
				DrawTexture(0, (int)(local_270k * 393.0), (int)(local_2fcj * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.546875f, 0.8984375f, 0.59765625f, -1);
				break;
			case 1:
				DrawTexture(0, (int)(local_270k * 393.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex, 0.0f, 0.6015625f, 0.8984375f, 0.65234375f, -1);
				break;
			default:
				DrawTexture(0, (int)(local_270k * 393.0), (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.21875f, 0.8984375f, 0.26953125f, -1);
				break;
			}
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch (DAT_05cd2900)
				{
				case 0:
					if (gu8Vibration)
					{
						DAT_05cd2900 = 0;
					}
					else
					{
						DAT_05cd2900 = 1;
					}
					DAT_05cd2904 = 0x13;
					break;
				case 1:
					if (!AvaGetOnseiSettei())
					{
						DAT_05cd2900 = 0;
					}
					else
					{
						DAT_05cd2900 = 1;
					}
					DAT_05cd2904 = 0x15;
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DAT_05cd2904 = 0xe;
					DAT_05cd2900 = 3;
					DisplayTask();
					SpLoopOnlyDisplay();
					break;
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2904 = 0xe;
				DAT_05cd2900 = 2;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x1f > 0x21)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x1f < 0x1f)
					DAT_05cd2900 = 2;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 0x12:
{
	// GLOBAL: SADX 0x02606b18
	static bool DAT_02606b18 = true;
	int local_3a8g;
	float local_3acq;
	float local_3b0o;
	unsigned int local_3b4x;
	const wchar_t *local_3b8n;
	int local_3bcr;
	int local_3c0x;
	float local_3c4;
	float local_3c8o;
			local_3b0o = (float)(_st_d3d_width_ / 920.0);
			local_3acq = (float)(_st_d3d_height_ / 690.0);
			RenderTexture(0, 0, (int)((local_3b0o * 920.0) + 1.0f), (int)(local_3acq * 690.0), 0.02f, g_GameCreditsBGTex, 0.0f, 0.0f, 0.89453125f, 0.67285156f, -1);
			local_3a8g = (int)((Gamelines.size() * 52) * UNKNOWN_DOUBLE_MACRO(local_3acq));
			if (lineX + 640.0 > -local_3a8g)
			{
				for (local_3b4x = 0; local_3b4x < Gamelines.size(); local_3b4x++)
				{
					local_3b8n = (const wchar_t *)Gamelines[local_3b4x].c_str();
					local_3bcr = 0;
					local_3c0x = 0;
					if (*local_3b8n == 0x2a)
					{
						GetTextSize(local_3b8n + 1,local_3bcr,local_3c0x);
					}
					else
					{
						GetTextSize(local_3b8n,local_3bcr,local_3c0x);
					}
					local_3c8o = floorf((float)((int)(local_3b4x - 1) * 32.0 + 20.0) * ScreenRaitoY + lineX);
					local_3c4 = floorf((float)((_st_d3d_width_ - local_3bcr) / 2.0));
					if (!*local_3b8n)
					{
						DAT_02606b18 = false;
						continue;
					}
					else if (!DAT_02606b18 && local_3b4x)
					{
						if (local_3c8o + 19.0 < 0.0)
						{
							DAT_02606b18 = true;
							continue;
						}
						if (*local_3b8n == 0x2a)
						{
							if (local_3c8o > 0.0 && UNKNOWN_DOUBLE_MACRO(_st_d3d_height_) > local_3c8o)
							{
								DrawStringWZ((int)local_3c4,(int)local_3c8o,local_3b8n + 1,0xffffff80,1.0f,0.02f);
							}
						}
						else if (local_3c8o > 0.0 && UNKNOWN_DOUBLE_MACRO(_st_d3d_height_) > local_3c8o)
						{
							DrawStringWZ((int)local_3c4,(int)local_3c8o,local_3b8n,0xffffffff,1.0f,0.02f);
						}
						DAT_02606b18 = true;
					}
					else
					{
						if (local_3c8o + 19.0 < 0.0)
						{
							DAT_02606b18 = true;
							continue;
						}
						if (*local_3b8n == 0x2a)
						{
							if (local_3c8o > 0.0 && UNKNOWN_DOUBLE_MACRO(_st_d3d_height_) > local_3c8o)
							{
								DrawStringWZ((int)local_3c4,(int)local_3c8o,local_3b8n + 1,0xffffff80,1.0f,0.02f);
							}
						}
						else if (local_3c8o > 0.0 && UNKNOWN_DOUBLE_MACRO(_st_d3d_height_) > local_3c8o)
						{
							DrawStringWZ((int)local_3c4,(int)local_3c8o,local_3b8n,0xffffffff,1.0f,0.02f);
						}
						DAT_02606b18 = true;
					}
				}
			}
			if (lineX + 640.0 < -local_3a8g)
			{
				DrawTexture((int)((_st_d3d_width_ - local_3b0o * 415.0) / 2.0), (int)linePic, (int)(local_3b0o * 415.0), (int)(local_3acq * 270.0), 0.02f, g_GameLogoTex, 0.0f, 0.0f, 0.8105469f, 0.52734375f, PicAlphaGame);
				if (blLogoPic)
				{
					if ((_st_d3d_height_ - local_3acq * 270.0) / 2.0 < linePic)
					{
						linePic -= 2.0;
					}
					if ((_st_d3d_height_ - local_3acq * 270.0) / 2.0 > linePic)
					{
						linePic = (_st_d3d_height_ - local_3acq * 270.0) / 2.0;
					}
				}
				if ((_st_d3d_height_ - local_3acq * 270.0) / 2.0 == linePic)
				{
					blLogoPic = false;
					// GLOBAL: SADX 0x05cd2874
					// $S1
					// GLOBAL: SADX 0x05cd2870
					static int DAT_05cd2870 = FUN_0041a800()->TimeGetTime();
					// GLOBAL: SADX 0x05cd286c
					static int DAT_05cd286c = FUN_0041a800()->TimeGetTime();
					// GLOBAL: SADX 0x05cd2868
					static int DAT_05cd2868;
					if (blclPictimeOn)
					{
						DAT_05cd2870 = FUN_0041a800()->TimeGetTime();
						blclPictimeOn = false;
						DAT_05cd286c = FUN_0041a800()->TimeGetTime();
					}
					if (DAT_05cd2870)
					{
						DAT_05cd2868 = FUN_0041a800()->TimeGetTime() - DAT_05cd2870;
						if (DAT_05cd2868 >= 5000)
						{
							FinalizeStaff2(&DAT_05cd28b8,&DAT_05cd2904,&DAT_05cd2900);
							break;
						}
						if (DAT_05cd2868 >= 3000)
						{
							DrawTexture(0, 0, (int)(local_3b0o * 960.0), (int)(local_3acq * 690.0), 0.0f, 0, 0.0f, 0.0f, 1.0f, 1.0f, BackAlphaGame);
							if (DAT_05cd286c)
							{
								if (FUN_0041a800()->TimeGetTime() - DAT_05cd286c >= 13)
								{
									if (PicAlphaGame != 0xffffff)
									{
										PicAlphaGame -= 0x2000000;
									}
									if (BackAlphaGame != -0x1000000)
									{
										BackAlphaGame += 0x2000000;
									}
									if (!BackAlphaGame)
									{
										BackAlphaGame = -0x1000000;
									}
									if (PicAlphaGame == -1)
									{
										PicAlphaGame = 0xffffff;
									}
									DAT_05cd286c = FUN_0041a800()->TimeGetTime();
								}
							}
						}
					}
				}
			}
			lineX = floorf((float)(lineX - 8.0));
			switch(DAT_05b42a90)
			{
			case 5:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 64.0), 0.01f, g_CreditsBKTex, 0.0f, 0.37304688f, 0.8984375f, 0.49804688f, -1);
				break;
			case 4:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 64.0), 0.01f, g_CreditsBKTex, 0.0f, 0.5f, 0.8984375f, 0.625f, -1);
				break;
			case 3:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 64.0), 0.01f, g_CreditsBKTex, 0.0f, 0.625f, 0.8984375f, 0.75f, -1);
				break;
			case 2:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 64.0), 0.01f, g_CreditsBKTex, 0.0f, 0.25f, 0.8984375f, 0.375f, -1);
				break;
			case 0:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 65.0), 0.01f, g_CreditsBKTex, 0.0f, 0.125f, 0.8984375f, 0.25195312f, -1);
				break;
			default:
			DrawTexture(0, (int)(local_3acq * 629.0), (int)(local_3b0o * 920.0), (int)(local_3acq * 64.0), 0.01f, g_CreditsBKTex, 0.0f, 0.0f, 0.8984375f, 0.125f, -1);
				break;
}
			if (IsSOCAVAPress(0,2))
			{
				FinalizeStaff2(&DAT_05cd28b8,&DAT_05cd2904,&DAT_05cd2900);
				break;
			}
			break;
		}
		case 0x13:
{
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			local_23cv.x = 112.0f;
			local_23cv.y = 224.0f;
			local_248j.x = 26.0f;
			local_248j.y = 4.0f;
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			for (local_22ci = 0; local_22ci < 2; local_22ci++)
			{
				switch (local_22ci)
				{
				case 0:
					printMenu2(PAUSE_TEX_LB_S_ON,0x90,0xf0,DAT_05cd2900 == local_22ci);
					break;
				case 1:
					printMenu2(PAUSE_TEX_LB_S_OFF,0x150,0xf0,DAT_05cd2900 == local_22ci);
					break;
				}
			}
			ResetMaterial();
			DrawButtonACBB();
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				switch (DAT_05cd2900)
				{
				case 0:
					gu8Vibration = 1;
					FUN_00405f00()->GetActiveController()->Vib(30000,30000,500.0);
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 0;
					dsPlay_oneshot(3,0,0,0);
					break;
				case 1:
					gu8Vibration = 0;
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 0;
					dsPlay_oneshot(3,0,0,0);
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					dsPlay_oneshot(3,0,0,0);
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 0;
					DisplayTask();
					SpLoopOnlyDisplay();
					break;
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2904 = 0x11;
				DAT_05cd2900 = 0;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x80)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x22 > 0x23)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x40)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x22 < 0x22)
					DAT_05cd2900 = 1;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		}
		case 0x14:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			local_23cv.x = 207.0f;
			local_23cv.y = 54.0f;
			local_248j.x = 14.0f;
			local_248j.y = 21.5f;
			for (local_22ci = 0; local_22ci < 4; local_22ci++)
			{
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_LB_S_ENGLISH),0xf0,(long)(40.0 * local_22ci + 70.0 + 100.0),DAT_05cd2900 == local_22ci);
			}
			printMenu2(PAUSE_TEX_LB_BACK,0xf0,(long)(40.0 * local_22ci + 70.0 + 100.0),DAT_05cd2900 == local_22ci);
			DrawButtonACBB();
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch(DAT_05cd2900)
				{
				case 0:
					AvaSetTextSettei(1);
					DAT_05cd2908 = 0;
					break;
				case 1:
					AvaSetTextSettei(2);
					DAT_05cd2908 = 0;
					break;
				case 2:
					AvaSetTextSettei(4);
					DAT_05cd2908 = 0;
					break;
				case 3:
					AvaSetTextSettei(3);
					DAT_05cd2908 = 0;
					break;
				case 4:
					AvaSetTextSettei(0);
					DAT_05cd2908 = 0;
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DAT_05cd2908 = 0;
					DisplayTask();
					SpLoopOnlyDisplay();
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2908 = 0;
				DAT_05cd2900 = 0;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x24 > 0x29)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x24 < 0x24)
					DAT_05cd2900 = 4;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 0x15:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			local_23cv.x = 112.0f;
			local_23cv.y = 224.0f;
			local_248j.x = 26.0f;
			local_248j.y = 4.0f;
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			for (local_22ci = 0; local_22ci < 2; local_22ci++)
			{
				switch (local_22ci)
				{
				case 0:
					printMenu2(PAUSE_TEX_LB_S_AND,0x90,0xf0,DAT_05cd2900 == local_22ci);
					break;
				case 1:
					printMenu2(PAUSE_TEX_LB_S_ONLY,0x150,0xf0,DAT_05cd2900 == local_22ci);
					break;
				}
			}
			ResetMaterial();
			DrawButtonACBB();
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch (DAT_05cd2900)
				{
				case 0:
					AvaSetOnseiSettei(0);
					evMessageOn = AvaGetOnseiSettei() ? 0 : 1;
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 1;
					break;
				case 1:
					AvaSetOnseiSettei(1);
					evMessageOn = AvaGetOnseiSettei() ? 0 : 1;
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 1;
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DAT_05cd2904 = 0x11;
					DAT_05cd2900 = 1;
					DisplayTask();
					SpLoopOnlyDisplay();
					break;
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2904 = 0x11;
				DAT_05cd2900 = 1;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x80)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x29 > 0x2a)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x40)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x29 < 0x29)
					DAT_05cd2900 = 1;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		case 0x16:
{
	// GLOBAL: SADX 0x05cd2864
	static int DAT_05cd2864;
	int local_3ccg;
	float local_3d0i;
	float local_3d4y;
			local_3d4y = (float)(_st_d3d_width_ / 920.0);
			local_3d0i = (float)(_st_d3d_height_ / 690.0);
			local_3ccg = 2;
			if (IsSOCAVAPress(0,2))
			{
				if (DAT_05cd2864 <= 0)
				{
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					dsPlay_oneshot(3,0,0,0);
					DAT_05cd2904 = 0xf;
					DisplayTask();
					SpLoopOnlyDisplay();
					PopDrawTexture(g_GameTutoTex1);
					delete g_GameTutoTex1;
					g_GameTutoTex1 = 0;
					PopDrawTexture(g_GameTutoTex2);
					delete g_GameTutoTex2;
					g_GameTutoTex2 = 0;
					PopDrawTexture(g_GameTutoTex3);
					delete g_GameTutoTex3;
					g_GameTutoTex3 = 0;
					PopDrawTexture(g_GameTutoTex4);
					delete g_GameTutoTex4;
					g_GameTutoTex4 = 0;
					PopDrawTexture(g_GameTutoTex5);
					delete g_GameTutoTex5;
					g_GameTutoTex5 = 0;
					PopDrawTexture(g_GameTutoTex6);
					delete g_GameTutoTex6;
					g_GameTutoTex6 = 0;
					PopDrawTexture(g_GameTutoTex7);
					delete g_GameTutoTex7;
					g_GameTutoTex7 = 0;
					if (g_GameTutoTex8)
					{
						PopDrawTexture(g_GameTutoTex8);
						delete g_GameTutoTex8;
						g_GameTutoTex8 = 0;
					}
					if (g_GameTutoTex9)
					{
						PopDrawTexture(g_GameTutoTex9);
						delete g_GameTutoTex9;
						g_GameTutoTex9 = 0;
					}
					DAT_05cd2864 = 0;
				}
				else
				{
					dsPlay_oneshot(3,0,0,0);
					DAT_05cd2864--;
				}
			}
			break;
		}
		case 0x17:
			if (cameramodechange(0) != 1)
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				DAT_05cd2904 = 0xe;
				DisplayTask();
				SpLoopOnlyDisplay();
			}
			break;
		case 0x18:
{
			if (g_GameDemoTex)
			{
				DrawTexture(0, 0, 0x280, 0x1e0, 0.01f, g_GameDemoTex, 0.0f, 0.0f, 0.8984375f, 0.6738281f, -1);
				DrawButtonXUBB();
			}
			if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2908 = 0;
				DAT_05cd2900 = 0;
				DisplayTask();
				SpLoopOnlyDisplay();
				PopDrawTexture(g_GameDemoTex);
				delete g_GameDemoTex;
				g_GameDemoTex = 0;
				break;
			}
			if (FUN_00405f00()->GetActiveController()->IsPress(SOCController::BTN_X))
			{
				UNKNOWN_NO_CODE();
			}
			break;
		}
		case 0x19:
			___njColorBlendingMode(0,8);
			___njColorBlendingMode(1,6);
			SetMaterial(0.5f,0.0f,0.0f,1.0f);
			local_23cv.x = 208.0f;
			local_23cv.y = 85.0f;
			local_248j.x = 14.0f;
			local_248j.y = 9.0f;
			printPauseTexture(PAUSE_TEX_NSS_B_NAKA,&local_23cv,&local_248j);
			SetMaterial(1.0f,1.0f,1.0f,1.0f);
			printPause(21.0f);
			for (local_22ci = 0; local_22ci < 3; local_22ci++)
			{
				printMenu2((PAUSE_TEXTURE_ID)(local_22ci + PAUSE_TEX_LB_WEEKLY),0xf0,(long)(40.0 * local_22ci + 70.0 - 7.0 + 42.0 - 7.0),DAT_05cd2900 == local_22ci);
			}
			DrawButtonACBB();
			switch (DAT_05cd2900)
			{
			case 0:
				DrawTexture(0, 0x182, (int)(local_2fcj * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex2, 0.0f, 0.0f, 0.8984375f, 0.05078125f, -1);
				break;
			case 1:
				DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_PauseTipsTex2, 0.0f, 0.0546875f, 0.8984375f, 0.10546875f, -1);
				break;
			default:
				DrawTexture(0, 0x182, (int)(local_270k * 920.0), (int)(local_270k * 52.0), 0.01f, g_MenuTipsTex2, 0.0f, 0.21875f, 0.8984375f, 0.26953125f, -1);
				break;
			}
			if (IsSOCAVAPress(0,4) || IsSOCAVAPress(0,8))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				switch (DAT_05cd2900)
				{
				case 0:
					LBOnMode = 1;
					LBOnSLRnk = 1;
					LBOnChange = 2;
					LBOnWDRnk = 0;
					OnSelected = 0;
					firstRankOn = 0;
					lastRankOn = 0;
					DAT_05cd2904 = 0xc;
					break;
				case 1:
					LBOnMode = 1;
					LBOnSLRnk = 0;
					LBOnChange = 2;
					LBOnWDRnk = 0;
					firstRankOn = 0;
					lastRankOn = 0;
					OnSelected = 0;
					DAT_05cd2904 = 0xc;
					break;
				default:
					MSG_Close(&DAT_05cd28b8);
					MSG_ReleaseTexture2();
					DAT_05cd2908 = 0;
					break;
				}
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (IsSOCAVAPress(0,2))
			{
				MSG_Close(&DAT_05cd28b8);
				MSG_ReleaseTexture2();
				dsPlay_oneshot(3,0,0,0);
				DAT_05cd2908 = 0;
				DAT_05cd2900 = 0;
				DisplayTask();
				SpLoopOnlyDisplay();
				break;
			}
			else if (SWDATAE[0] & 0x20)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900++;
				if (DAT_05cd2900 + 0x13 > 0x15)
					DAT_05cd2900 = 0;
			}
			if (SWDATAE[0] & 0x10)
			{
				dsPlay_oneshot(1,0,0,0);
				DAT_05cd2900--;
				if (DAT_05cd2900 + 0x13 < 0x13)
					DAT_05cd2900 = 2;
			}
			DisplayTask();
			SpLoopOnlyDisplay();
			break;
		}
		return 1;
		break;
	case 1:
		if (!DAT_05cd2908)
		{
			DAT_05cd2908 = 1;
			DAT_05cd2904 = 0;
			DAT_05cd2900 = 0;
			MSG_Open(&DAT_05cd28b8, 64, 420, 512, 56, 0xd0000020);
			DAT_05cd28b8.bc.argb.a = 0x80;
			MSG_Puts(&DAT_05cd28b8, (char *)DAT_02606b78[Language]);
			MSG_LoadTexture2(&DAT_05cd28b8);
		}
		break;
	case 2:
		DAT_05cd2908 = 0;
		break;
	case 3:
		if (!DAT_05cd2908)
		{
			DAT_05cd2908 = 1;
			DAT_05cd2904 = 11;
			DAT_05cd2900 = 0;
		}
		break;
	case 4:
		if (!DAT_05cd2908)
		{
			DAT_05cd2908 = 1;
			DAT_05cd2904 = 13;
			DAT_05cd2900 = 0;
		}
		break;
	case 5:
		if (!DAT_05cd2908)
		{
			DAT_05cd2908 = 1;
			DAT_05cd2904 = 14;
			DAT_05cd2900 = 0;
		}
	}
	return 0;
}

// STUB: SADX 0x00582af0
void __fastcall FUN_00582af0(int param_1)
{
}

// FUNCTION: SADX 0x00582b10
int InitLBOn()
{
	SOCFileStream fileStream;

	if (fileStream.ReadFile("system\\LeaderBoards\\BG.dds"))
	{
		g_BGOnTex = new Magic::RenderCore::Texture;
		g_BGOnTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 2, 1, 0);
	}
	switch (DAT_05b42a90)
	{
		case 0:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 5:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1_it.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2_it.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 4:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1_de.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2_de.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 3:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1_es.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2_es.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 2:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1_fr.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2_fr.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		default:
			if (fileStream.ReadFile("system\\LeaderBoards\\Text1.dds"))
			{
				g_LBOnInfoTex = new Magic::RenderCore::Texture;
				g_LBOnInfoTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			if (fileStream.ReadFile("system\\LeaderBoards\\Text2.dds"))
			{
				g_LBOnTitleTex = new Magic::RenderCore::Texture;
				g_LBOnTitleTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
	}
	OverAllOn = 0;
	GetMyScoreOn = 0;
	LBOnChange = 2;
	LBOnWDRnk = 0;
	if (g_bWildOperationOn == 0)
		FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, 2);
	ItOnData = lstOnData.begin();
	blNoFriendsOn = 0;
	LbPageOn = 1;
	g_bShowCursorOn = 1;
	g_ShowTimeOn = FUN_0041a800()->TimeGetTime();
	return 1;
}

// FUNCTION: SADX 0x00583720
int FUN_00583720()
{
	if (LBOnMode == 2 && (SWDATAE[0] & 2) != 0)
	{
		dsPlay_oneshot(3, 0, 0, 0);
		LBOnMode = 3;
	}
	switch (LBOnMode)
	{
	case 0:
		return 0;
	case 1:
		if (InitLBOn() == 0)
		{
			LBOnMode = 0;
			return 0;
		}
		LBOnMode = 2;
		break;
	case 2:
		DrawLBOn();
		break;
	case 3:
		DestroyLBOn();
		LBOnMode = 0;
		return 2;
	}
	return 1;
}

// FUNCTION: SADX 0x005837c0
void DrawLBOn()
{
	float local_6cv = 0.0f;
	float local_30g = -18.0f;
	float local_68t = _st_d3d_width_ / 920.0;
	float local_64m = _st_d3d_height_ / 690.0;
	int local_2c = 0;
	if (FUN_0041a800()->TimeGetTime() - g_ShowTimeOn >= 500)
	{
		g_bShowCursorOn = !g_bShowCursorOn;
		g_ShowTimeOn = FUN_0041a800()->TimeGetTime();
	}
	DrawTexture(0, 0, 640, 480, 0.9f, g_BGOnTex, 0.0f, 0.0f, 0.8984375f, 0.6738281f, -1);
	struct LBOnTexture *local_44 = 0;
	float local_40 = 0.0f;
	float local_3cl = 0.0f;
	float local_38i = 0.0f;
	float local_4cgr = 0.0f;
	float local_50r = 0.0f;
	float local_60j = 0.0f;
	float local_48j = 0.0f;
	float local_5cs = 0.0f;
	switch (DAT_05b42a90)
	{
		case 5:
			local_44 = Ontexinfo_I;
			break;
		case 4:
			local_44 = Ontexinfo_G;
			break;
		case 3:
			local_44 = Ontexinfo_S;
			break;
		case 2:
			local_44 = Ontexinfo_F;
			break;
		case 0:
			local_44 = Ontexinfo_J;
			break;
		default:
			local_44 = Ontexinfo_E;
			break;
	}
	if (LBOnSLRnk == 1)
	{
		DrawTexture((int)(local_68t * 43.0), (int)(local_64m * 22.0 - local_64m * 12.0), (int)(local_44[1].Windth * local_68t), (int)(local_44[1].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[1].PosX / 1024.0), (float)(local_44[1].PosY / 1024.0), (float)((local_44[1].PosX + local_44[1].Windth) / 1024.0), (float)((local_44[1].PosY + local_44[1].Height) / 1024.0), -1);
		switch (LBOnChange)
		{
			case 0:
				DrawTexture((int)(local_44[1].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[20].Windth * local_68t), (int)(local_44[20].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[20].PosX / 1024.0), (float)(local_44[20].PosY / 1024.0), (float)((local_44[20].PosX + local_44[20].Windth) / 1024.0), (float)((local_44[20].PosY + local_44[20].Height) / 1024.0), -1);
				break;
			case 1:
				DrawTexture((int)(local_44[1].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[21].Windth * local_68t), (int)(local_44[21].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[21].PosX / 1024.0), (float)(local_44[21].PosY / 1024.0), (float)((local_44[21].PosX + local_44[21].Windth) / 1024.0), (float)((local_44[21].PosY + local_44[21].Height) / 1024.0), -1);
				break;
			case 2:
				DrawTexture((int)(local_44[1].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[22].Windth * local_68t), (int)(local_44[22].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[22].PosX / 1024.0), (float)(local_44[22].PosY / 1024.0), (float)((local_44[22].PosX + local_44[22].Windth) / 1024.0), (float)((local_44[22].PosY + local_44[22].Height) / 1024.0), -1);
				break;
		}
	}
	else
	{
		DrawTexture((int)(local_68t * 43.0), (int)(local_64m * 22.0 - local_64m * 12.0), (int)(local_44[0].Windth * local_68t), (int)(local_44[0].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[0].PosX / 1024.0), (float)(local_44[0].PosY / 1024.0), (float)((local_44[0].PosX + local_44[0].Windth) / 1024.0), (float)((local_44[0].PosY + local_44[0].Height) / 1024.0), -1);
		switch (LBOnChange)
		{
			case 0:
				DrawTexture((int)(local_44[0].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[20].Windth * local_68t), (int)(local_44[20].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[20].PosX / 1024.0), (float)(local_44[20].PosY / 1024.0), (float)((local_44[20].PosX + local_44[20].Windth) / 1024.0), (float)((local_44[20].PosY + local_44[20].Height) / 1024.0), -1);
				break;
			case 1:
				DrawTexture((int)(local_44[0].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[21].Windth * local_68t), (int)(local_44[21].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[21].PosX / 1024.0), (float)(local_44[21].PosY / 1024.0), (float)((local_44[21].PosX + local_44[21].Windth) / 1024.0), (float)((local_44[21].PosY + local_44[21].Height) / 1024.0), -1);
				break;
			case 2:
				DrawTexture((int)(local_44[0].Windth * local_68t + 13.0 + 26.0), (int)(local_64m * 36.0 - local_64m * -5.0), (int)(local_44[22].Windth * local_68t), (int)(local_44[22].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[22].PosX / 1024.0), (float)(local_44[22].PosY / 1024.0), (float)((local_44[22].PosX + local_44[22].Windth) / 1024.0), (float)((local_44[22].PosY + local_44[22].Height) / 1024.0), -1);
				break;
		}
	}
	if (g_bShowCursorOn != 0)
	{
		DrawTexture((int)(local_68t * 79.0), (int)(local_64m * 109.0), (int)(local_44[30].Windth * local_68t), (int)(local_44[30].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[30].PosX / 1024.0), (float)(local_44[30].PosY / 1024.0), (float)((local_44[30].PosX + local_44[30].Windth) / 1024.0), (float)((local_44[30].PosY + local_44[30].Height) / 1024.0), -1);
		DrawTexture((int)(local_68t * 800.0), (int)(local_64m * 109.0), (int)(local_44[31].Windth * local_68t), (int)(local_44[31].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[31].PosX / 1024.0), (float)(local_44[31].PosY / 1024.0), (float)((local_44[31].PosX + local_44[31].Windth) / 1024.0), (float)((local_44[31].PosY + local_44[31].Height) / 1024.0), -1);
	}
	switch (LBOnWDRnk)
	{
		case 0:
			DrawTexture((int)((920.0 - local_44[2].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[2].Windth * local_68t), (int)(local_44[2].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[2].PosX / 1024.0), (float)(local_44[2].PosY / 1024.0), (float)((local_44[2].PosX + local_44[2].Windth) / 1024.0), (float)((local_44[2].PosY + local_44[2].Height) / 1024.0), -1);
			break;
		case 1:
			DrawTexture((int)((920.0 - local_44[3].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[3].Windth * local_68t), (int)(local_44[3].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[3].PosX / 1024.0), (float)(local_44[3].PosY / 1024.0), (float)((local_44[3].PosX + local_44[3].Windth) / 1024.0), (float)((local_44[3].PosY + local_44[3].Height) / 1024.0), -1);
			break;
		case 15:
			DrawTexture((int)((920.0 - local_44[4].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[4].Windth * local_68t), (int)(local_44[4].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[4].PosX / 1024.0), (float)(local_44[4].PosY / 1024.0), (float)((local_44[4].PosX + local_44[4].Windth) / 1024.0), (float)((local_44[4].PosY + local_44[4].Height) / 1024.0), -1);
			break;
		case 5:
			DrawTexture((int)((920.0 - local_44[5].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[5].Windth * local_68t), (int)(local_44[5].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[5].PosX / 1024.0), (float)(local_44[5].PosY / 1024.0), (float)((local_44[5].PosX + local_44[5].Windth) / 1024.0), (float)((local_44[5].PosY + local_44[5].Height) / 1024.0), -1);
			break;
		case 12:
			DrawTexture((int)((920.0 - local_44[6].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[6].Windth * local_68t), (int)(local_44[6].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[6].PosX / 1024.0), (float)(local_44[6].PosY / 1024.0), (float)((local_44[6].PosX + local_44[6].Windth) / 1024.0), (float)((local_44[6].PosY + local_44[6].Height) / 1024.0), -1);
			break;
		case 7:
			DrawTexture((int)((920.0 - local_44[7].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[7].Windth * local_68t), (int)(local_44[7].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[7].PosX / 1024.0), (float)(local_44[7].PosY / 1024.0), (float)((local_44[7].PosX + local_44[7].Windth) / 1024.0), (float)((local_44[7].PosY + local_44[7].Height) / 1024.0), -1);
			break;
		case 9:
			DrawTexture((int)((_st_d3d_width_ - local_44[9].Windth * local_68t) / 2.0), (int)(local_64m * 104.0), (int)(local_44[9].Windth * local_68t), (int)(local_44[9].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[9].PosX / 1024.0), (float)(local_44[9].PosY / 1024.0), (float)((local_44[9].PosX + local_44[9].Windth) / 1024.0), (float)((local_44[9].PosY + local_44[9].Height) / 1024.0), -1);
			break;
		case 16:
			DrawTexture((int)((920.0 - local_44[10].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[10].Windth * local_68t), (int)(local_44[10].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[10].PosX / 1024.0), (float)(local_44[10].PosY / 1024.0), (float)((local_44[10].PosX + local_44[10].Windth) / 1024.0), (float)((local_44[10].PosY + local_44[10].Height) / 1024.0), -1);
			break;
		case 13:
			DrawTexture((int)((920.0 - local_44[11].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[11].Windth * local_68t), (int)(local_44[11].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[11].PosX / 1024.0), (float)(local_44[11].PosY / 1024.0), (float)((local_44[11].PosX + local_44[11].Windth) / 1024.0), (float)((local_44[11].PosY + local_44[11].Height) / 1024.0), -1);
			break;
		case 4:
			DrawTexture((int)((920.0 - local_44[12].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[12].Windth * local_68t), (int)(local_44[12].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[12].PosX / 1024.0), (float)(local_44[12].PosY / 1024.0), (float)((local_44[12].PosX + local_44[12].Windth) / 1024.0), (float)((local_44[12].PosY + local_44[12].Height) / 1024.0), -1);
			break;
		case 14:
			DrawTexture((int)((920.0 - local_44[13].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[13].Windth * local_68t), (int)(local_44[13].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[13].PosX / 1024.0), (float)(local_44[13].PosY / 1024.0), (float)((local_44[13].PosX + local_44[13].Windth) / 1024.0), (float)((local_44[13].PosY + local_44[13].Height) / 1024.0), -1);
			break;
		case 8:
			DrawTexture((int)((920.0 - local_44[14].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[14].Windth * local_68t), (int)(local_44[14].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[14].PosX / 1024.0), (float)(local_44[14].PosY / 1024.0), (float)((local_44[14].PosX + local_44[14].Windth) / 1024.0), (float)((local_44[14].PosY + local_44[14].Height) / 1024.0), -1);
			break;
		case 6:
			DrawTexture((int)((920.0 - local_44[15].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[15].Windth * local_68t), (int)(local_44[15].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[15].PosX / 1024.0), (float)(local_44[15].PosY / 1024.0), (float)((local_44[15].PosX + local_44[15].Windth) / 1024.0), (float)((local_44[15].PosY + local_44[15].Height) / 1024.0), -1);
			break;
		case 11:
			DrawTexture((int)((920.0 - local_44[16].Windth) / 2.0 * local_68t - 10.0), (int)(local_64m * 104.0), (int)(local_44[16].Windth * local_68t), (int)(local_44[16].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[16].PosX / 1024.0), (float)(local_44[16].PosY / 1024.0), (float)((local_44[16].PosX + local_44[16].Windth) / 1024.0), (float)((local_44[16].PosY + local_44[16].Height) / 1024.0), -1);
			break;
		case 3:
			DrawTexture((int)((920.0 - local_44[17].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[17].Windth * local_68t), (int)(local_44[17].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[17].PosX / 1024.0), (float)(local_44[17].PosY / 1024.0), (float)((local_44[17].PosX + local_44[17].Windth) / 1024.0), (float)((local_44[17].PosY + local_44[17].Height) / 1024.0), -1);
			break;
		case 17:
			DrawTexture((int)((920.0 - local_44[18].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[18].Windth * local_68t), (int)(local_44[18].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[18].PosX / 1024.0), (float)(local_44[18].PosY / 1024.0), (float)((local_44[18].PosX + local_44[18].Windth) / 1024.0), (float)((local_44[18].PosY + local_44[18].Height) / 1024.0), -1);
			break;
		case 10:
			DrawTexture((int)((920.0 - local_44[19].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[19].Windth * local_68t), (int)(local_44[19].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[19].PosX / 1024.0), (float)(local_44[19].PosY / 1024.0), (float)((local_44[19].PosX + local_44[19].Windth) / 1024.0), (float)((local_44[19].PosY + local_44[19].Height) / 1024.0), -1);
			break;
		case 2:
			DrawTexture((int)((920.0 - local_44[8].Windth) / 2.0 * local_68t), (int)(local_64m * 104.0), (int)(local_44[8].Windth * local_68t), (int)(local_44[8].Height * local_64m), 0.01f, g_LBOnInfoTex, (float)(local_44[8].PosX / 1024.0), (float)(local_44[8].PosY / 1024.0), (float)((local_44[8].PosX + local_44[8].Windth) / 1024.0), (float)((local_44[8].PosY + local_44[8].Height) / 1024.0), -1);
			break;
	}
	DrawTexture((int)(local_68t * 50.0 + local_68t * 10.0 + local_40 * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[26].Windth * local_68t), (int)(local_44[26].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[26].PosX / 1024.0), (float)(local_44[26].PosY / 1024.0), (float)((local_44[26].PosX + local_44[26].Windth + 3.0) / 1024.0), (float)((local_44[26].PosY + local_44[26].Height) / 1024.0), -1);
	DrawTexture((int)(local_68t * 233.0 - 25.0 + 8.0 + local_3cl * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[24].Windth * local_68t), (int)(local_44[24].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[24].PosX / 1024.0), (float)(local_44[24].PosY / 1024.0), (float)((local_44[24].PosX + local_44[24].Windth) / 1024.0), (float)((local_44[24].PosY + local_44[24].Height) / 1024.0), -1);
	if (LBOnWDRnk == 11 || LBOnWDRnk == 12)
	{
		DrawTexture((int)(local_68t * 561.0 + 10.0 + 2.0 - 8.0 + 4.0 + local_50r * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[28].Windth * local_68t), (int)(local_44[28].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[28].PosX / 1024.0), (float)(local_44[28].PosY / 1024.0), (float)((local_44[28].PosX + local_44[28].Windth + 5.0) / 1024.0), (float)((local_44[28].PosY + local_44[28].Height) / 1024.0), -1);
		DrawTexture((int)(local_68t * 772.0 - 16.0 + local_48j * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[25].Windth * local_68t), (int)(local_44[25].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[25].PosX / 1024.0), (float)(local_44[25].PosY / 1024.0), (float)((local_44[25].PosX + local_44[25].Windth) / 1024.0), (float)((local_44[25].PosY + local_44[25].Height) / 1024.0), -1);
	}
	else if (LBOnWDRnk == 15 || LBOnWDRnk == 17 || LBOnWDRnk == 16 || LBOnWDRnk == 14)
	{
		DrawTexture((int)(local_68t * 561.0 + 10.0 + 2.0 + local_60j * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[25].Windth * local_68t), (int)(local_44[25].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[25].PosX / 1024.0), (float)(local_44[25].PosY / 1024.0), (float)((local_44[25].PosX + local_44[25].Windth) / 1024.0), (float)((local_44[25].PosY + local_44[25].Height) / 1024.0), -1);
	}
	else if (LBOnWDRnk == 13)
	{
		DrawTexture((int)(local_68t * 561.0 + 10.0 + 2.0 + 13.0 - 4.0 + local_38i * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[27].Windth * local_68t), (int)(local_44[27].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[27].PosX / 1024.0), (float)(local_44[27].PosY / 1024.0), (float)((local_44[27].PosX + local_44[27].Windth + 5.0) / 1024.0), (float)((local_44[27].PosY + local_44[27].Height) / 1024.0), -1);
	}
	else
	{
		DrawTexture((int)(local_68t * 561.0 + 10.0 + 2.0 + 13.0 - 4.0 + local_4cgr * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[27].Windth * local_68t), (int)(local_44[27].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[27].PosX / 1024.0), (float)(local_44[27].PosY / 1024.0), (float)((local_44[27].PosX + local_44[27].Windth + 5.0) / 1024.0), (float)((local_44[27].PosY + local_44[27].Height) / 1024.0), -1);
		DrawTexture((int)(local_68t * 772.0 - 16.0 + local_48j * local_68t), (int)(local_64m * 188.0 - 5.0 - 5.0 - local_64m * 5.0), (int)(local_44[25].Windth * local_68t), (int)(local_44[25].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[25].PosX / 1024.0), (float)(local_44[25].PosY / 1024.0), (float)((local_44[25].PosX + local_44[25].Windth) / 1024.0), (float)((local_44[25].PosY + local_44[25].Height) / 1024.0), -1);
	}
	wchar_t num[16] = {0};
	if (LBOnChange == 1)
		swprintf(num, 16, L"%d", OverAllOn);
	else if (LBOnChange == 0)
		swprintf(num, 16, L"%d", FriendAllOn);
	else
		swprintf(num, 16, L"%d", OverAllOn);
	wchar_t *local_54n = num;
	int local_34o = 0;
	int local_58i = 0;
	GetTextSize(local_54n, local_34o, local_58i);
	DrawStringW((int)(local_68t * 603.0 - local_34o - local_68t * 170.0), (int)(local_64m * 610.0 + 6.0 - 12.0 + 1.0), local_54n, -1, 1.0f);
	DrawTexture((int)(local_68t * 461.0), (int)(local_64m * 624.0 - 15.0 + 1.0 - local_64m * 11.0), (int)(local_44[23].Windth * local_68t), (int)(local_44[23].Height * local_64m), 0.01f, g_LBOnTitleTex, (float)(local_44[23].PosX / 1024.0), (float)(local_44[23].PosY / 1024.0), (float)((local_44[23].PosX + local_44[23].Windth) / 1024.0), (float)((local_44[23].PosY + local_44[23].Height) / 1024.0), -1);
	DrawButtonAVXCBB();
	if (DAT_05cd2767 != 1)
	{
		if ((SWDATAE[0] & 0x10) && (LbPageOn != 1 || OnSelected != 0))
		{
			dsPlay_oneshot(1, 0, 0, 0);
			if (--OnSelected < 0)
			{
				LbPageOn--;
				OnSelected = 9;
				if (LbPageOn <= 0)
					LbPageOn = 1;
				if (LBOnChange != 0 && LbPageOn >= 1)
				{
					lstOnData.clear();
					local_2c = 1;
					DAT_05cd2767 = 1;
				}
				else if (LBOnChange == 0 && LbPageOn > 1)
					ItOnData--;
			}
			else
				ItOnData--;
		}
		if (SWDATAE[0] & 0x20)
		{
			int local_70 = 0;
			if (LBOnChange == 0)
				local_70 = FriendAllOn;
			else
				local_70 = OverAllOn;
			if ((LbPageOn - 1) * 10 + 1 + OnSelected <= local_70)
			{
				OnSelected++;
				if (OnSelected >= lstOnData.size() && lstOnData.size() < 10)
					OnSelected--;
				else if ((LbPageOn - 1) * 10 + 1 + OnSelected > local_70)
					OnSelected--;
				else if (OnSelected > 9 && LBOnChange != 0)
				{
					dsPlay_oneshot(1, 0, 0, 0);
					OnSelected = 0;
					lstOnData.clear();
					local_2c = 2;
					DAT_05cd2767 = 1;
					LbPageOn++;
				}
				else if (ItOnData != lstOnData.end() && LBOnChange == 0 && OnSelected > 9)
				{
					dsPlay_oneshot(1, 0, 0, 0);
					LbPageOn++;
					ItOnData++;
				}
				else if (ItOnData != lstOnData.end())
				{
					dsPlay_oneshot(1, 0, 0, 0);
					ItOnData++;
				}
			}
		}
	}
	if (DAT_05cd2767 != 0)
	{
		switch (DAT_05b42a90)
		{
			case 5:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.171875f, 0.82128906f, 0.20800781f, -1);
				break;
			case 4:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.34472656f, 0.82128906f, 0.38085938f, -1);
				break;
			case 3:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.51660156f, 0.82128906f, 0.5527344f, -1);
				break;
			case 2:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.0f, 0.82128906f, 0.036132812f, -1);
				break;
			case 0:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.171875f, 0.82128906f, 0.20800781f, -1);
				break;
			default:
				DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.0f, 0.82128906f, 0.038085938f, -1);
		}
	}
	else
	{
		if (lstOnData.empty())
		{
			switch (LBOnChange)
			{
				case 0:
					switch (DAT_05b42a90)
					{
					case 5:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.21484375f, 0.82128906f, 0.25097656f, -1);
						break;
					case 4:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.3876953f, 0.82128906f, 0.42382812f, -1);
						break;
					case 3:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.5595703f, 0.82128906f, 0.5957031f, -1);
						break;
					case 2:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.04296875f, 0.82128906f, 0.07910156f, -1);
						break;
					case 0:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.21484375f, 0.82128906f, 0.25097656f, -1);
						break;
					default:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.04296875f, 0.82128906f, 0.07910156f, -1);
					}
					break;
				case 1:
					switch (DAT_05b42a90)
					{
					case 5:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.30078125f, 0.82128906f, 0.33691406f, -1);
						break;
					case 4:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.4736328f, 0.82128906f, 0.5097656f, -1);
						break;
					case 3:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.6455078f, 0.82128906f, 0.6816406f, -1);
						break;
					case 2:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.12890625f, 0.82128906f, 0.16503906f, -1);
						break;
					case 0:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.30078125f, 0.82128906f, 0.33691406f, -1);
						break;
					default:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.12890625f, 0.82128906f, 0.16503906f, -1);
					}
					break;
				case 2:
					switch (DAT_05b42a90)
					{
					case 5:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.2578125f, 0.82128906f, 0.2939453f, -1);
						break;
					case 4:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.43066406f, 0.82128906f, 0.46679688f, -1);
						break;
					case 3:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.60253906f, 0.82128906f, 0.6386719f, -1);
						break;
					case 2:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.0859375f, 0.82128906f, 0.12207031f, -1);
						break;
					case 0:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.2578125f, 0.82128906f, 0.2939453f, -1);
						break;
					default:
						DrawTexture((int)(local_68t * 42.0), (int)(local_64m * 242.0 - 9.0), (int)(local_68t * 841.0), (int)(local_64m * 37.0), 0.01f, g_LoadingTipOnTex, 0.0f, 0.0859375f, 0.82128906f, 0.12207031f, -1);
					}
					break;
			}
		}
		else
		{
			std::list<LBOnData>::iterator local_74 = lstOnData.begin();
			int local_78i = 0;
			for (; local_78i < 10; local_74++, local_78i++)
			{
				if (local_74 == lstOnData.end())
					break;
				int local_80g = 0;
				int local_84j = 0;
				wchar_t *local_7cg = (*local_74).strRank;
				GetTextSize(local_7cg, local_80g, local_84j);
				DrawStringW((int)(local_68t * 129.0 + (local_68t * 100.0 - local_80g * 1.4f) - local_68t * 90.0), (int)((local_78i * 17 + 224.0f + local_78i * 20) * local_64m - 9.0 + 10.3f - 4.0), local_7cg, -1, 1.2f);
				DrawStringW((int)(local_68t * 225.0 - 13.0), (int)((local_78i * 17 + 224.0f + local_78i * 20) * local_64m - 9.0 + 10.3f - 4.0), (*local_74).strGameRtag, -1, 1.2f);
				if (LBOnWDRnk == 15 || LBOnWDRnk == 17 || LBOnWDRnk == 16 || LBOnWDRnk == 14 || LBOnWDRnk == 12 || LBOnWDRnk == 11)
				{
					int local_90s = 0;
					int local_8ck = 0;
					wchar_t *local_88q = (*local_74).strData;
					GetTextSize(local_88q, local_90s, local_8ck);
					DrawStringW((int)(local_68t * 580.0 - local_68t * 20.0 + (local_68t * 120.0 - local_90s * 1.4f)), (int)((local_78i * 17 + 224.0f + local_78i * 20) * local_64m - 9.0 + 10.3f - 4.0), local_88q, -1, 1.2f);
				}
				else
					DrawStringW((int)(local_68t * 580.0 - local_68t * 20.0), (int)((local_78i * 17 + 224.0f + local_78i * 20) * local_64m - 9.0 + 10.3f - 4.0), (*local_74).strData, -1, 1.2f);
				if (LBOnWDRnk != 13 && LBOnWDRnk != 15 && LBOnWDRnk != 17 && LBOnWDRnk != 16 && LBOnWDRnk != 14)
				{
					wchar_t *local_98j = (*local_74).strScore;
					int local_94p = 0;
					int local_9cj = 0;
					GetTextSize(local_98j, local_94p, local_9cj);
					DrawStringW((int)(local_68t * 760.0 - local_68t * 10.0 + (local_68t * 120.0 - local_94p * 1.4f) - local_68t * 20.0), (int)((local_78i * 17 + 224.0f + local_78i * 20) * local_64m - 9.0 + 10.3f - 4.0), local_98j, -1, 1.2f);
				}
			}
			DrawTexture((int)(local_68t * 42.0), (int)((OnSelected * 17 + OnSelected * 20 + 242) * local_64m - 9.0 - 4.0), (int)(local_68t * 838.0), (int)(local_64m * 34.0), 0.01f, g_BGOnTex, 0.0f, 0.68359375f, 0.818359375f, 0.71875f, -1);
		}
	}
	if (local_2c != 0)
		FUN_005b5aa0(LBOnSLRnk, LBOnChange, LBOnWDRnk, (unsigned char)local_2c);
}

// STUB: SADX 0x00587710
void DestroyLBOn()
{
}

// FUNCTION: SADX 0x00587960
void DrawButtonACBB()
{
	if (texinfo != 0)
	{
		float local_cj = _st_d3d_width_ / 920.0;
		float local_8g = _st_d3d_height_ / 690.0;
		DrawTexture((int)(local_cj * 334.0), (int)(local_8g * 619.0), (int)(texinfo[0].Windth * local_cj), (int)(texinfo[0].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[0].PosX / 512.0), (float)(texinfo[0].PosY / 512.0), (float)((texinfo[0].PosX + texinfo[0].Windth) / 512.0), (float)((texinfo[0].PosY + texinfo[0].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 374.0), (int)(local_8g * 619.0), (int)(texinfo[4].Windth * local_cj), (int)(texinfo[4].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[4].PosX / 512.0), (float)(texinfo[4].PosY / 512.0), (float)((texinfo[4].PosX + texinfo[4].Windth) / 512.0), (float)((texinfo[4].PosY + texinfo[4].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 490.0), (int)(local_8g * 619.0), (int)(texinfo[2].Windth * local_cj), (int)(texinfo[2].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[2].PosX / 512.0), (float)(texinfo[2].PosY / 512.0), (float)((texinfo[2].PosX + texinfo[2].Windth) / 512.0), (float)((texinfo[2].PosY + texinfo[2].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 530.0), (int)(local_8g * 619.0), (int)(texinfo[13].Windth * local_cj), (int)(texinfo[13].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[13].PosX / 512.0), (float)(texinfo[13].PosY / 512.0), (float)((texinfo[13].PosX + texinfo[13].Windth) / 512.0), (float)((texinfo[13].PosY + texinfo[13].Height) / 512.0), -1);
	}
}

// FUNCTION: SADX 0x00587d10
void DrawButtonXUBB()
{
	if (texinfo != 0)
	{
		float local_cj = _st_d3d_width_ / 920.0;
		float local_8g = _st_d3d_height_ / 690.0;
		DrawTexture((int)(local_cj * 270.0 + 14.0), (int)(local_8g * 636.0 - 12.0 + 30.0), (int)(texinfo[3].Windth * local_cj), (int)(texinfo[3].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[3].PosX / 512.0), (float)(texinfo[3].PosY / 512.0), (float)((texinfo[3].PosX + texinfo[3].Windth) / 512.0), (float)((texinfo[3].PosY + texinfo[3].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 310.0 + 14.0), (int)(local_8g * 636.0 - 12.0 + 30.0), (int)(texinfo[8].Windth * local_cj), (int)(texinfo[8].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[8].PosX / 512.0), (float)(texinfo[8].PosY / 512.0), (float)((texinfo[8].PosX + texinfo[8].Windth) / 512.0), (float)((texinfo[8].PosY + texinfo[8].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 530.0), (int)(local_8g * 636.0 - 12.0 + 30.0), (int)(texinfo[2].Windth * local_cj), (int)(texinfo[2].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[2].PosX / 512.0), (float)(texinfo[2].PosY / 512.0), (float)((texinfo[2].PosX + texinfo[2].Windth) / 512.0), (float)((texinfo[2].PosY + texinfo[2].Height) / 512.0), -1);
		DrawTexture((int)(local_cj * 570.0), (int)(local_8g * 636.0 - 12.0 + 30.0), (int)(texinfo[13].Windth * local_cj), (int)(texinfo[13].Height * local_8g), 0.01f, ButtonTex, (float)(texinfo[13].PosX / 512.0), (float)(texinfo[13].PosY / 512.0), (float)((texinfo[13].PosX + texinfo[13].Windth) / 512.0), (float)((texinfo[13].PosY + texinfo[13].Height) / 512.0), -1);
	}
}

// STUB: SADX 0x00588920
int FUN_00588920(struct NJS_POINT3 *param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00588a30
void FUN_00588a30(int param_1)
{
}

// STUB: SADX 0x00588db0
void FUN_00588db0(struct obj *param_1, int param_2)
{
}

// STUB: SADX 0x00589b70
void FUN_00589b70(void *param_1, int param_2, int param_3, short param_4)
{
}

// STUB: SADX 0x0058a490
void FUN_0058a490(int param_1, int param_2, int param_3)
{
}

// FUNCTION: SADX 0x0058a640
unsigned short * FUN_0058a640(unsigned short *param_1, unsigned short *param_2, unsigned short *param_3)
{
	for (; param_1 != param_2; param_1 = param_1 + 1)
	{
		if (*param_1 == *param_3)
			break;
	}
	return param_1;
}

// STUB: SADX 0x0058a670
void FUN_0058a670(void *param_1, void *param_2)
{
}
