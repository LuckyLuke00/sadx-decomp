#include "decls.h"

// GLOBAL: SADX 0x02618868
static unsigned char stageact_tbl[79][2];
extern short PlayableCharacterNumber;
extern signed char DAT_05cda17d;

// GLOBAL: SADX 0x05cda180
static short mode;

// FUNCTION: SADX 0x0059bfd0
short SelectPlayer()
{
	GetSwitchData();
	LoopTask();
	if (FUN_004c39c0(0) != 0)
	{
		GenocideTask();
		return -2;
	}
	return mode;
}

// FUNCTION: SADX 0x0059c000
void SelectPlayerInit()
{
	InitMemory();
	InitTask();
	CreateElementalTask(2, 1, SelectPlayerManager);
	PadReadOff();
	mode = 0;
	PlayableCharacterNumber = 6;
}

// FUNCTION: SADX 0x0059c040
void SelectPlayerManager(struct task *tp)
{
	short local_38g;
	int local_34l;
	int local_30j;
	int local_2cg;
	int local_28;
	unsigned short local_24;
	signed char local_1d;
	struct taskwk *local_1cm;
	short local_18;
	short local_14[6];

	local_1d = 0;
	local_18 = 0;
	local_14[0] = 0x1a;
	local_14[1] = 0x16;
	local_14[2] = 0x1e;
	local_14[3] = 0xa;
	local_14[4] = 0x16;
	local_14[5] = 0;
	local_1cm = tp->twp;
	switch (local_1cm->mode)
	{
	case 0:
		InitFadeIn();
		local_1cm->mode = 1;
	case 1:
		if (FadeIn() == 0)
		{
			NeonuLoadTexture(&texlist_selectplayer);
			local_1cm->mode = 2;
			local_24 = ssStageNumber << 8 | ssActNumber;
			ucSelectedStage = local_24 >> 8;
			DAT_05cda17d = local_24 & 0xff;
			___njSetBackColor(0xff000040, 0xff100060, 0xff002078);
		}
		else
		{
			return;
		}
		break;
	case 2:
		local_18 = FadeIn();
		LoopTaskC(tp);
		DisplaySelectedCharacter(tp);
		if (local_18 != 0)
		{
			local_1cm->mode = 3;
			PadReadOn();
		}
		break;
	case 3:
		if ((swdatae[0] & advance_button) != 0)
		{
			local_1cm->mode = 6;
			SetPlayerNumberForGame(nset_player[local_1cm->smode]);
			SetStageNumber(ucSelectedStage, DAT_05cda17d);
			InitFadeOut();
		}
		else if ((swdatae[0] & 0x400) != 0)
		{
			local_1cm->smode--;
		}
		else if ((swdatae[0] & 2) != 0)
		{
			local_1cm->smode++;
		}
		if (local_1cm->smode >= PlayableCharacterNumber)
		{
			local_1cm->smode = 0;
		}
		else if (local_1cm->smode < 0)
		{
			local_1cm->smode = (signed char)PlayableCharacterNumber - 1;
		}
		DisplaySelectedCharacter(tp);
		if ((swdatae[0] & 0x20) != 0)
		{
			local_1cm->timer.b[0]++;
		}
		else if ((swdatae[0] & 0x10) != 0)
		{
			local_1cm->timer.b[0]--;
		}
		else if ((swdatae[0] & 0x40) != 0)
		{
			local_1cm->timer.b[0] -= 0x1c;
			if (local_1cm->timer.b[0] < 0)
			{
				local_1cm->timer.b[0] += 0x54;
				if (local_1cm->timer.b[0] >= 0x4f)
				{
					local_1cm->timer.b[0] -= 0x1c;
				}
			}
		}
		else if ((swdatae[0] & 0x80) != 0)
		{
			local_1cm->timer.b[0] += 0x1c;
			if (local_1cm->timer.b[0] >= 0x4f)
			{
				local_1cm->timer.b[0] -= 0x54;
				if (local_1cm->timer.b[0] < 0)
				{
					local_1cm->timer.b[0] += 0x1c;
				}
			}
		}
		if (local_1cm->timer.b[0] >= 0x4f)
		{
			local_1cm->timer.b[0] = 0;
		}
		else if (local_1cm->timer.b[0] < 0)
		{
			local_1cm->timer.b[0] = 0x4e;
		}
		ucSelectedStage = stageact_tbl[local_1cm->timer.b[0]][0];
		DAT_05cda17d = stageact_tbl[local_1cm->timer.b[0]][1];
		break;
	case 6:
		local_18 = FadeOut();
		PadReadOff();
		if (local_18 != 0)
		{
			local_1cm->mode = 7;
			mode = 1;
			late_ReleaseTexture(&texlist_selectplayer);
			GenocideTask();
			return;
		}
		DisplaySelectedCharacter(tp);
		break;
	case 7:
		mode = 1;
		late_ReleaseTexture(&texlist_selectplayer);
		GenocideTask();
		return;
	}
	local_2cg = 2;
	local_28 = 1;
	for (local_30j = 0; local_30j < 0x4f; local_30j++)
	{
		if (local_30j == local_1cm->timer.b[0])
		{
			local_34l = local_2cg - 1 << 0x10 | local_28;
			njPrintColor(0xffe04054);
			njPrintC(local_34l, "@");
			njPrintColor(0xffc0c0c0);
		}
		local_34l = local_2cg << 0x10 | local_28;
		local_38g = stageact_tbl[local_30j][0] << 8;
		local_38g |= stageact_tbl[local_30j][1];
		FUN_005b5aa0(local_34l, (unsigned short)local_38g);
		local_28++;
		if (local_28 > 0x1c)
		{
			local_28 = 1;
			local_2cg += 0xc;
		}
	}
}

// FUNCTION: SADX 0x0059c4e0
void DisplaySelectedCharacter(struct task *tp)
{
	struct NJS_SPRITE local_2c;
	int local_8g;

	local_2c.tlist = &texlist_selectplayer;
	local_2c.tanim = anim_selectplayer;
	___njSetTexture(local_2c.tlist);
	local_8g = tp->twp->smode;
	local_2c.sx = 0.5f;
	local_2c.sy = 0.5f;
	local_2c.p.x = 540.0f;
	local_2c.p.y = 360.0;
	njPrintColor(0xffd0b072);
	njPrintC(0x19001b, "<-X        B->");
	njPrintColor(0xffc0c0c0);
	njPrintC(0x1c001b, nset_player_name[local_8g]);
}
