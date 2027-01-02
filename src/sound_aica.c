#include "decls.h"
#include "sg_sd.h"
#include <windows.h>
#include <string.h>
extern int slEventBossName;
extern int fx_depth_old;
extern int fx_depth;
extern unsigned char DAT_05b3ea08;
extern int vol_save[];
extern struct taskwk *camera_twp;
int FUN_004aee80(int param_1, int param_2);
extern int nextvoice_pt;
extern int DAT_025adbd0;
int FUN_004ae8c0(struct MDHANDLE *, char *);
extern void *sndmemory;
extern int DAT_05b3e464;
extern int snd_pause;
extern int snd_pause_dolby;
extern short ssStageNumber;
extern short ssActNumber;
void FUN_004afe30(void);

extern struct _SEcallbuf sebuf[20];
extern struct taskwk *gpDolbyTask[20];
extern int SeVoice_Switch;
extern struct MDHANDLE *bankhandle[16];
extern unsigned char gu8overlap_se[20][2];
extern char SonicCDDrive[260];
bool FUN_004ab0b0();
void FUN_004ade40();
bool FUN_004ab120(int param_1, int param_2);
void FUN_004ae9c0(int param_1, int param_2);

// FUNCTION: SADX 0x004ade40
void FUN_004ade40()
{
	int local_8;

	snd_pause = 0;
	snd_pause_dolby = 0;
	FUN_004ab0b0();
	nextvoice_pt = 0;
	for (local_8 = 0; local_8 < 20; local_8++)
	{
		sebuf[local_8].timer = 0;
	}
	InitOverlapSE(1);
}

// FUNCTION: SADX 0x004adea0
void dsLoadStageSound()
{
	short local_8g;
	unsigned int local_cg;

	snd_pause = 0;
	snd_pause_dolby = 0;
	local_8g = (short)(((ssStageNumber << 8) | (short)ssActNumber) >> 8);
	switch ((unsigned short)local_8g)
	{
	case 0:
		SetBankDir(0x24);
		break;
	case 1:
		SetBankDir(0);
		break;
	case 2:
		SetBankDir(0x38);
		break;
	case 3:
		SetBankDir(0x37);
		break;
	case 4:
		SetBankDir(0x26);
		break;
	case 5:
		SetBankDir(0x21);
		break;
	case 6:
		SetBankDir(0x34);
		break;
	case 7:
		SetBankDir(0x29);
		break;
	case 8:
		SetBankDir(0x28);
		break;
	case 9:
		SetBankDir(0x18);
		local_cg = GetPlayerNumber();
		switch (local_cg)
		{
		case 0:
			SetBankDir(1);
			if (gu8flgPlayingMetalSonic)
			{
				SetBankDir(0x3e);
			}
			else
			{
				if (!Speech)
				{
					SetBankDir(0x3b);
				}
				else
				{
					SetBankDir(0x3c);
				}
			}
			break;
		case 2:
			if (gu8flgPlayingMetalSonic)
			{
				SetBankDir(0x3e);
			}
			else
			{
				SetBankDir(1);
			}
			if (!Speech)
			{
				SetBankDir(0x3b);
			}
			else
			{
				SetBankDir(0x3c);
			}
			break;
		case 3:
			SetBankDir(0x31);
			if (!Speech)
			{
				SetBankDir(0x45);
				SetBankDir(0x39);
			}
			else
			{
				SetBankDir(0x46);
				SetBankDir(0x3a);
			}
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		default:
			SetBankDir(0x1a);
			if (gu8flgPlayingMetalSonic)
			{
				SetBankDir(0x3e);
			}
			else
			{
				if (!Speech)
				{
					SetBankDir(0x3b);
				}
				else
				{
					SetBankDir(0x3c);
				}
			}
			break;
		}
		goto local_20;
	case 0xa:
		SetBankDir(0x25);
		break;
	case 0xc:
		SetBankDir(0x27);
		break;
	case 0xf:
		SetBankDir(0x1b);
		break;
	case 0x10:
		SetBankDir(0x1c);
		break;
	case 0x11:
		SetBankDir(0x1d);
		break;
	case 0x12:
		SetBankDir(0x1e);
		break;
	case 0x13:
		SetBankDir(0x20);
		break;
	case 0x14:
		SetBankDir(0x2a);
		break;
	case 0x15:
		SetBankDir(0x2b);
		break;
	case 0x16:
		SetBankDir(0x2c);
		break;
	case 0x18:
		SetBankDir(0x22);
		break;
	case 0x19:
		SetBankDir(0x23);
		break;
	case 0x1a:
	case 0x1b:
	case 0x1c:
		SetBankDir(0x36);
		break;
	case 0x1d:
	case 0x1e:
	case 0x1f:
	case 0x20:
		SetBankDir(0x24);
		break;
	case 0x21:
	case 0x22:
		SetBankDir(0x2d);
		break;
	case 0x27:
	case 0x28:
	case 0x29:
	case 0x2a:
		SetBankDir(0x3d);
		dsLoadCharacterVoice();
		goto local_20;
		break;
	case 0x23:
		SetBankDir(0x17);
		break;
	case 0x24:
	case 0x25:
		SetBankDir(0x33);
		break;
	case 0x26:
		SetBankDir(0x32);
		break;
	default:
		SetBankDir(0x21);
		break;
	}
	local_cg = GetPlayerNumber();
	switch (local_cg)
	{
	case 0:
		if (gu8flgPlayingMetalSonic)
		{
			SetBankDir(0x3e);
		}
		else
		{
			SetBankDir(1);
		}
		if (!Speech)
		{
			SetBankDir(0x47);
			break;
		}
		else
		{
			SetBankDir(0x48);
			break;
		}
	case 2:
		SetBankDir(1);
		if (!Speech)
		{
			SetBankDir(0x47);
		}
		else
		{
			SetBankDir(0x48);
		}
		break;
	case 3:
		SetBankDir(0x31);
		if (!Speech)
		{
			SetBankDir(0x45);
		}
		else
		{
			SetBankDir(0x46);
		}
		break;
	case 5:
		SetBankDir(0x2e);
		if (!Speech)
		{
			SetBankDir(0x3f);
		}
		else
		{
			SetBankDir(0x40);
		}
		break;
	case 6:
		SetBankDir(0x30);
		if (0 == Speech)
		{
			SetBankDir(0x43);
		}
		else
		{
			SetBankDir(0x44);
		}
		break;
	case 7:
		SetBankDir(0x2f);
		if (!Speech)
		{
			SetBankDir(0x41);
		}
		else
		{
			SetBankDir(0x42);
		}
		break;
	default:
		if (gu8flgPlayingMetalSonic)
		{
			SetBankDir(0x3e);
		}
		else
		{
			SetBankDir(1);
		}
		if (!Speech)
		{
			SetBankDir(0x47);
			break;
		}
		else
		{
			SetBankDir(0x48);
		}
		break;
	}
local_20:
	FUN_004afe30();
	dsStop_all();
}

// FUNCTION: SADX 0x004ae460
void StopBankSound(int bank)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].tone != -1 && sebuf[local_8].banknum == bank)
		{
			StopPCM(local_8);
			sebuf[local_8].timer = 0;
			sebuf[local_8].id = 0;
			sebuf[local_8].mode = 0;
			sebuf[local_8].tone = -1;
			gpDolbyTask[local_8] = 0;
		}
	}
}

// FUNCTION: SADX 0x004ae500
int SetBankDir(int num)
{
	int local_8g;
	struct MDHANDLE *local_118g;
	char local_114[264];

	if (num >= 0x7b)
	{
		return 0;
	}
	if (IsSoundSystem() && SeVoice_Switch)
	{
		for (local_8g = 0; local_8g < allsedata[num].datasize; local_8g++)
		{
			if (bankhandle[((struct bankdata *)allsedata[num].data)[local_8g].banknum])
			{
				wsprintfA(local_114, "%sSoundData\\SE\\%s.dat", "SYSTEM\\", allsedata[num].data[local_8g].bankfilename);
				if (!_stricmp(local_114, *(char **)((char *)bankhandle[allsedata[num].data[local_8g].banknum] + 0x10)))
				{
					continue;
				}
				wsprintfA(local_114, "%sSoundData\\SE\\%s.dat", SonicCDDrive, allsedata[num].data[local_8g].bankfilename);
				if (!_stricmp(local_114, *(char **)((char *)bankhandle[allsedata[num].data[local_8g].banknum] + 0x10)))
				{
					continue;
				}
			}
			if (bankhandle[allsedata[num].data[local_8g].banknum])
			{
				StopBankSound(allsedata[num].data[local_8g].banknum);
				MDHeaderClose(bankhandle[allsedata[num].data[local_8g].banknum]);
				bankhandle[allsedata[num].data[local_8g].banknum] = 0;
			}
			if (*allsedata[num].data[local_8g].bankfilename)
			{
				wsprintfA(local_114, "%sSoundData\\SE\\%s.dat", SonicCDDrive, allsedata[num].data[local_8g].bankfilename);
				local_118g = MDHeaderOpen(local_114, 1);
				bankhandle[allsedata[num].data[local_8g].banknum] = local_118g;
				if (!local_118g)
				{
					wsprintfA(local_114, "%sSoundData\\SE\\%s.dat", "SYSTEM\\", allsedata[num].data[local_8g].bankfilename);
					bankhandle[allsedata[num].data[local_8g].banknum] = MDHeaderOpen(local_114, 1);
				}
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004ae7b0
void IsndPlay(long bank_num, long list_num, long priority, long handleno)
{
	makesndfilename((int)bank_num, (int)list_num);
	PlayPCM((int)handleno, (void *)sndmemory, DAT_05b3e464, 2, 0);
}

// FUNCTION: SADX 0x004ae7f0
void makesndfilename(int bk, int li)
{
	char local_114[264];
	int local_8g;

	wsprintfA(local_114, "B%02d_00_%02d.wav", bk, li);
	if (bankhandle[bk])
	{
		local_8g = FUN_004ae8c0(bankhandle[bk], local_114);
		sndmemory = *(void **)((char *)bankhandle[bk] + 0x20 + local_8g * 0xc);
		if (sndmemory)
		{
			DAT_05b3e464 = *(int *)((char *)bankhandle[bk] + 0x24 + local_8g * 0xc);
		}
		else
		{
			DAT_05b3e464 = 0;
		}
	}
	else
	{
		sndmemory = 0;
		DAT_05b3e464 = 0;
	}
}

// FUNCTION: SADX 0x004ae8c0
int FUN_004ae8c0(struct MDHANDLE *param_1, char *param_2)
{
	int local_8;

	if (!param_1)
	{
		return -1;
	}
	for (local_8 = 0; local_8 < *(int *)((char *)param_1 + 0x18); local_8++)
	{
		if (!_stricmp(*(char **)((char *)param_1 + 0x1c + local_8 * 0xc) + 3, param_2 + 3))
		{
			return local_8;
		}
	}
	return -1;
}

// FUNCTION: SADX 0x004ae920
void IsndStop(long handleno)
{
	StopPCM(handleno);
}

// FUNCTION: SADX 0x004ae940
void IsndVolume(int vol, int handleno)
{
	if (vol <= -100 && (sebuf[handleno].mode & 0x4000) != 0)
	{
		Set3DPositionPCM(handleno, 0.0f, 5000.0f, 0.0f);
	}
	SetVolumePCM(handleno, vol);
}

// FUNCTION: SADX 0x004ae9a0
void IsndPitch(int pitch, int handleno)
{
	SetPanPCM(handleno, pitch);
}

// FUNCTION: SADX 0x004aea00
int dsPlay_oneshot(int tone, int id, int pri, int volofs)
{
	int local_8;

	local_8 = dsCheckHandle(pri, tone);
	if (local_8 < 0)
	{
		return -1;
	}
	sebuf[local_8].timer = 0x78;
	sebuf[local_8].pri = -1;
	sebuf[local_8].id = id;
	sebuf[local_8].mode = 0x11;
	sebuf[local_8].tone = tone;
	sebuf[local_8].angle = 0;
	sebuf[local_8].vol = volofs;
	sebuf[local_8].volmax = 0;
	sebuf[local_8].pitch = 0;
	sebuf[local_8].pos.x = 0.0f;
	sebuf[local_8].pos.y = 0.0f;
	sebuf[local_8].pos.z = 0.0f;
	if (tone == 7)
	{
		sebuf[local_8].mode = 0x801;
		sebuf[local_8].angle = DAT_025adbd0;
		DAT_025adbd0 = -DAT_025adbd0;
	}
	return 1;
}

// FUNCTION: SADX 0x004aeb20
int dsCheckHandle(int pri, int tone)
{
	int local_10;
	int local_ci;
	int local_8g;

	local_10 = -1;
	local_ci = 0x13;
	local_8g = nextvoice_pt;
	while (local_10 < 0 && local_ci > 0)
	{
		if (sebuf[local_8g].timer == 0)
		{
			local_10 = local_8g;
		}
		if (sebuf[local_8g].pri <= pri)
		{
			local_10 = local_8g;
		}
		local_8g++;
		if (local_8g >= 0x13)
		{
			local_8g = 0;
		}
		local_ci--;
	}
	if (local_10 != -1)
	{
		nextvoice_pt = local_10 + 1;
		if (nextvoice_pt >= 0x14)
		{
			nextvoice_pt = 0;
		}
	}
	return local_10;
}

// FUNCTION: SADX 0x004aebd0
int dsPlay_oneshot_v(int tone, int id, int pri, int volofs, float x, float y, float z)
{
	int local_8g;
	int local_cj;
	int local_10m;
	float local_20o;
	float local_18;
	float local_14;
	float local_1ci;

	local_cj = 0;
	local_10m = 0xc8;
	if (local_10m >= 0 && camera_twp)
	{
		local_20o = x - camera_twp->pos.x;
		local_14 = y - camera_twp->pos.y;
		local_18 = z - camera_twp->pos.z;
		local_1ci = (float)local_10m;
		local_1ci = local_1ci * local_1ci;
		if (local_1ci * local_1ci < (float)(local_18 * local_18 + (local_14 * local_14 + local_20o * local_20o)))
		{
			return -1;
		}
		local_cj = local_cj | 0x1000;
	}
	local_8g = FUN_004aee80(tone, id);
	if (local_8g >= 0)
	{
		local_cj = sebuf[local_8g].mode & 1;
	}
	else
	{
		local_8g = dsCheckHandle(pri, tone);
		if (local_8g < 0)
		{
			return -1;
		}
		local_cj = local_cj | 1;
	}
	sebuf[local_8g].timer = 0x78;
	sebuf[local_8g].pri = -1;
	sebuf[local_8g].id = id;
	sebuf[local_8g].mode = local_cj | 0x10 | 0x100;
	sebuf[local_8g].tone = tone;
	sebuf[local_8g].angle = 0;
	sebuf[local_8g].vol = volofs;
	sebuf[local_8g].volmax = volofs;
	sebuf[local_8g].pitch = 0;
	sebuf[local_8g].pos.x = x;
	sebuf[local_8g].pos.y = y;
	sebuf[local_8g].pos.z = z;
	return local_8g;
}

// FUNCTION: SADX 0x004aed90
int dsPlay_iloop(int tone, int id, int pri, int volofs)
{
	int local_8;

	local_8 = dsCheckHandle(pri, tone);
	if (local_8 < 0)
	{
		return -1;
	}
	sebuf[local_8].timer = -1;
	sebuf[local_8].pri = pri;
	sebuf[local_8].id = id;
	sebuf[local_8].mode = 0x11;
	sebuf[local_8].tone = tone;
	sebuf[local_8].angle = 0;
	sebuf[local_8].vol = volofs;
	sebuf[local_8].volmax = 0;
	sebuf[local_8].pitch = 0;
	sebuf[local_8].pos.x = 0.0f;
	sebuf[local_8].pos.y = 0.0f;
	sebuf[local_8].pos.z = 0.0f;
	return 1;
}

// FUNCTION: SADX 0x004aee80
int FUN_004aee80(int param_1, int param_2)
{
	int local_cg;
	int local_8g;

	local_8g = -1;
	for (local_cg = 0; local_cg < 0x13; local_cg++)
	{
		if (sebuf[local_cg].id == param_2 && sebuf[local_cg].tone == param_1)
		{
			local_8g = local_cg;
		}
	}
	return local_8g;
}

// FUNCTION: SADX 0x004aeee0
int dsPlay_timer(int tone, int id, int pri, int volofs, int timer)
{
	int local_cg;
	int local_8g;

	local_8g = FUN_004aee80(tone, id);
	if (local_8g >= 0)
	{
		local_cg = sebuf[local_8g].mode & 1;
	}
	else
	{
		local_8g = dsCheckHandle(pri, tone);
		if (local_8g < 0)
		{
			return -1;
		}
		local_cg = 1;
	}
	sebuf[local_8g].timer = timer + 1;
	sebuf[local_8g].pri = pri;
	sebuf[local_8g].id = id;
	sebuf[local_8g].mode = local_cg | 0x10;
	sebuf[local_8g].tone = tone;
	sebuf[local_8g].angle = 0;
	sebuf[local_8g].vol = volofs;
	sebuf[local_8g].volmax = 0;
	sebuf[local_8g].pitch = 0;
	sebuf[local_8g].pos.x = 0.0f;
	sebuf[local_8g].pos.y = 0.0f;
	sebuf[local_8g].pos.z = 0.0f;
	return 1;
}

// FUNCTION: SADX 0x004af000
int dsPlay_timer_v(int tone, int id, int pri, int volofs, int timer, float x, float y, float z)
{
	int local_20;
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	int local_ci;
	int local_8g;

	local_8g = 0;
	local_ci = 0xc8;
	if (local_ci >= 0)
	{
		local_1c = x - camera_twp->pos.x;
		local_10 = y - camera_twp->pos.y;
		local_14 = z - camera_twp->pos.z;
		local_18 = local_ci;
		local_18 *= local_18;
		if (local_18 * local_18 < (float)(local_14 * local_14 + (local_10 * local_10 + local_1c * local_1c)))
		{
			return -1;
		}
		local_8g |= 0x1000;
	}
	local_20 = FUN_004aee80(tone, id);
	if (local_20 >= 0)
	{
		local_8g = sebuf[local_20].mode & 1;
	}
	else
	{
		local_20 = dsCheckHandle(pri, tone);
		if (local_20 < 0)
		{
			return -1;
		}
		local_8g |= 1;
	}
	sebuf[local_20].timer = timer + 1;
	sebuf[local_20].pri = pri;
	sebuf[local_20].id = id;
	sebuf[local_20].mode = local_8g | 0x10 | 0x100 | 0x20;
	sebuf[local_20].tone = tone;
	sebuf[local_20].angle = 0;
	sebuf[local_20].vol = volofs;
	sebuf[local_20].volmax = volofs;
	sebuf[local_20].pitch = 0;
	sebuf[local_20].pos.x = x;
	sebuf[local_20].pos.y = y;
	sebuf[local_20].pos.z = z;
	return 0;
}

// STUB: SADX 0x004af1c0
int dsPlay_timer_vq(int tone, int id, int pri, int volofs, int timer, float x, float y, float z, float rad)
{
	return (int)0;
}

// FUNCTION: SADX 0x004af360
int dsStop_num(int tone)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].tone == tone)
		{
			sebuf[local_8].timer = 0;
			sebuf[local_8].mode |= 0x10;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af3c0
int dsStop_id(int id)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].id == id)
		{
			sebuf[local_8].timer = 0;
			sebuf[local_8].mode |= 0x10;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af420
int dsVolume_id(int id, int vol)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].id == id)
		{
			sebuf[local_8].vol = vol;
			sebuf[local_8].mode &= 0xfffffeff;
			sebuf[local_8].mode |= 0x200;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af4a0
int dsPan_id(int id, int pan)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].id == id)
		{
			sebuf[local_8].angle = pan;
			sebuf[local_8].mode &= 0xfffffbff;
			sebuf[local_8].mode |= 0x800;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af520
int dsPitch_id(int id, int pitch)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].id == id)
		{
			sebuf[local_8].pitch = pitch;
			sebuf[local_8].mode = sebuf[local_8].mode | 0x2000;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af590
int dsPause_all()
{
	int local_8;

	snd_pause = -1;
	snd_pause_dolby = -1;
	for (local_8 = 0; local_8 < 20; local_8++)
	{
		IsndVolume(-127, local_8);
	}
	FUN_005b5aa0();
	wmapause();
	return 0;
}

// FUNCTION: SADX 0x004af5e0
int dsRelease_all()
{
	int local_8;

	snd_pause = 0;
	snd_pause_dolby = 0;
	for (local_8 = 0; local_8 < 20; local_8++)
	{
		IsndVolume(vol_save[local_8], local_8);
	}
	FUN_005b5aa0();
	wmaresume();
	return 0;
}

// FUNCTION: SADX 0x004af640
int dsPauseSndOnly()
{
	int local_8;

	snd_pause = -1;
	snd_pause_dolby = -1;
	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (sebuf[local_8].tone != 3 && sebuf[local_8].tone != 1 && sebuf[local_8].tone != 2)
		{
			IsndVolume(-127, local_8);
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004af6c0
int dsStop_all()
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		sebuf[local_8].timer = 0;
		sebuf[local_8].mode = sebuf[local_8].mode | 0x10;
		IsndStop(local_8);
		gpDolbyTask[local_8] = 0;
	}
	return 0;
}

// FUNCTION: SADX 0x004af730
int FUN_004af730(int param_1, int param_2)
{
	int local_8;

	local_8 = FUN_004aee80(param_1, param_2);
	if (local_8 < 0)
	{
		return 0;
	}
	if (sebuf[local_8].mode & 1)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004af780
void InitOverlapSE(unsigned char ini)
{
	if (DAT_05b3ea08++ > 3)
	{
		memset(gu8overlap_se, 0, sizeof(gu8overlap_se));
		DAT_05b3ea08 = 0;
	}
	if (ini == 1)
	{
		memset(gu8overlap_se, 0, sizeof(gu8overlap_se));
	}
}

// FUNCTION: SADX 0x004af7e0
void dsSoundServer()
{
	struct _SEcallbuf *local_10l = sebuf;
	int local_18x;
	int *local_14u = vol_save;
	int local_ci = 0;
	int local_8g;
	int *local_20k;
	int local_1cg;
	int local_24;

	if (snd_pause == 0)
	{
		InitOverlapSE(0);
		for (local_8g = 0; local_8g < 20; local_8g++)
		{
			if (local_10l->mode & 1)
			{
				if (local_10l->tone > 0x568)
				{
					Serif_Play(local_10l->tone + 0x159);
					local_10l->mode &= ~0x10;
					local_10l->timer = 0;
				}
				else
				{
					local_1cg = 0;
					local_18x = 0;
					local_20k = banktbl;
					while (*local_20k >= 0 || local_1cg != 0)
					{
						if (local_10l->tone > *local_20k)
						{
							local_1cg = *local_20k;
							local_20k++;
							local_18x = *local_20k;
							break;
						}
						local_20k += 2;
					}
					if (dsEVboss(local_10l->tone))
					{
						local_18x = (local_18x == 6) + (local_18x == 3) * 4;
					}
					if (local_1cg != 0)
					{
						local_ci = IsPlayOk(local_10l->tone);
						if (local_ci)
						{
							makesndfilename(local_18x, local_10l->tone - local_1cg - 1);
							local_10l->banknum = local_18x;
						}
					}
					else
					{
						local_ci = IsPlayOk(local_10l->tone);
						if (local_ci)
						{
							makesndfilename(0, local_10l->tone);
							local_10l->banknum = 0;
						}
					}
					if (local_ci)
					{
						if (local_10l->mode & 0x4000)
						{
							Load3DPCM(local_8g, (void *)sndmemory, DAT_05b3e464, 2);
							Set3DMinMaxPCM(local_8g, 10.0f, 500.0f);
						}
						else
						{
							LoadPCM(local_8g, (void *)sndmemory, DAT_05b3e464, 2);
						}
						if (!(local_10l->mode & 0x4000))
						{
							if (local_10l->mode & 0x100)
							{
								*local_14u = dsGetVolume(local_8g);
							}
							else if (local_10l->mode & 0x200)
							{
								*local_14u = local_10l->vol;
							}
							else
							{
								*local_14u = 0;
							}
							IsndVolume(*local_14u, local_8g);
						}
						if (local_10l->mode & 0x800)
						{
							IsndPitch(local_10l->angle, local_8g);
						}
						if (local_10l->mode & 0x2000)
						{
							FUN_004ae9c0(local_10l->pitch, local_8g);
						}
						FUN_004ab120(local_8g, 0);
					}
				}
				local_10l->mode &= ~1;
			}
			else
			{
				if (local_10l->timer > 0)
				{
					if (!(local_10l->mode & 0x4000))
					{
						if ((local_10l->mode & 2) || (local_10l->mode & 0x20))
						{
							if (local_10l->mode & 0x100)
							{
								local_24 = dsGetVolume(local_8g);
								if (*local_14u != local_24)
								{
									IsndVolume(local_24, local_8g);
									*local_14u = local_24;
								}
							}
							local_10l->mode &= ~2;
						}
						if (local_10l->mode & 0x200)
						{
							local_24 = local_10l->vol;
							if (*local_14u != local_24)
							{
								IsndVolume(local_24, local_8g);
								*local_14u = local_24;
							}
						}
					}
					if (local_10l->mode & 0x800)
					{
						IsndPitch(local_10l->angle, local_8g);
						local_10l->mode &= ~0x800;
					}
					if (local_10l->mode & 0x2000)
					{
						FUN_004ae9c0(local_10l->pitch, local_8g);
						local_10l->mode &= ~0x2000;
					}
					local_10l->timer = local_10l->timer - 1;
				}
				if (local_10l->timer == 0)
				{
					if (local_10l->mode & 0x10)
					{
						IsndStop(local_8g);
					}
					local_10l->timer = 0;
					local_10l->id = 0;
					local_10l->mode = 0;
					local_10l->tone = -1;
					gpDolbyTask[local_8g] = 0;
				}
			}
			local_10l++;
			local_14u++;
		}
		if (snd_pause_dolby == 0)
		{
			dsDolbySound();
		}
	}
}

// FUNCTION: SADX 0x004afc60
int dsGetVolume(int ii)
{
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	long local_ci;
	float local_8g;

	if (camera_twp != 0)
	{
		local_1c = sebuf[ii].pos.x - camera_twp->pos.x;
		local_8g = sebuf[ii].pos.y - camera_twp->pos.y;
		local_14 = sebuf[ii].pos.z - camera_twp->pos.z;
		local_1c *= local_1c;
		local_8g *= local_8g;
		local_14 *= local_14;
		local_18 = local_1c + local_8g + local_14;
	}
	else
	{
		local_18 = 0.0f;
	}
	if (local_18 < 400.0f)
	{
		local_ci = 0;
	}
	else
	{
		local_18 = njSqrt(local_18);
		local_10 = (local_18 - 20.0f) / 580.0f;
		if (local_10 < 0.0f)
		{
			local_10 = 0.0f;
		}
		local_10 *= 127.0f;
		local_ci = (long)(0.0f - local_10);
	}
	local_ci += sebuf[ii].vol;
	if (local_ci < -0x7f)
	{
		local_ci = -0x7f;
	}
	if (local_ci > sebuf[ii].volmax)
	{
		local_ci = sebuf[ii].volmax;
	}
	return local_ci;
}

// FUNCTION: SADX 0x004afda0
long IsPlayOk(int tone)
{
	int local_8;

	local_8 = 0;
	do
	{
		if (gu8overlap_se[local_8][0] == 0)
		{
			gu8overlap_se[local_8][0] = (signed char)tone;
			return 1;
		}
		if (gu8overlap_se[local_8][0] == tone)
		{
			gu8overlap_se[local_8][1]++;
			if (gu8overlap_se[local_8][1] >= 3)
			{
				return 0;
			}
			else
			{
				return 1;
			}
		}
	} while (local_8++ < 0x14);
	return 1;
}

// FUNCTION: SADX 0x004afe30
void FUN_004afe30(void)
{
	sdSndSetFxPrg(0, 0);
	fx_depth_old = 0xfffffffa;
	fx_depth = fx_depth_old;
}

// FUNCTION: SADX 0x004afe60
void dsSetFxAny(int depth)
{
	fx_depth = depth;
}

// FUNCTION: SADX 0x004afe70
void dsLoadCharacterVoice()
{
	long local_8;

	local_8 = GetPlayerNumber();
	switch (local_8)
	{
	case 3:
		if (Speech == 0)
		{
			SetBankDir(0x45);
		}
		else
		{
			SetBankDir(0x46);
		}
		return;
	case 5:
		if (Speech == 0)
		{
			SetBankDir(0x3f);
		}
		else
		{
			SetBankDir(0x40);
		}
		return;
	case 6:
		if (Speech == 0)
		{
			SetBankDir(0x43);
		}
		else
		{
			SetBankDir(0x44);
		}
		return;
	case 7:
		if (Speech == 0)
		{
			SetBankDir(0x41);
		}
		else
		{
			SetBankDir(0x42);
		}
		return;
	}
	if (Speech == 0)
	{
		SetBankDir(0x47);
		return;
	}
	SetBankDir(0x48);
}

// FUNCTION: SADX 0x004aff60
int dsEVboss(int tone)
{
	if (slEventBossName < 0)
	{
		return 0;
	}
	if (playertwp[1] != 0)
	{
		switch (slEventBossName)
		{
		case 0:
			if (tone > 0x2f9 && tone < 0x30b)
			{
				return 1;
			}
			if (tone > 0x4c5 && tone < 0x4e6)
			{
				return 1;
			}
			break;
		case 3:
			if (tone > 0x30b && tone < 0x31b)
			{
				return 1;
			}
			if (tone > 0x4e6 && tone < 0x4fe)
			{
				return 1;
			}
			break;
		case 6:
			if (tone > 0x335 && tone < 0x348)
			{
				return 1;
			}
			if (tone > 0x510 && tone < 0x51d)
			{
				return 1;
			}
			break;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004b0050
void dsLoadEVBossSound()
{
	switch (slEventBossName)
	{
	case 0:
		if (Speech == 0)
		{
			SetBankDir(0x15);
		}
		else
		{
			SetBankDir(0x16);
		}
		break;
	case 3:
		if (Speech == 0)
		{
			SetBankDir(0x12);
			break;
		}
		else
		{
			SetBankDir(0x13);
			break;
		}
	case 6:
		if (Speech == 0)
		{
			SetBankDir(0xf);
			break;
			break;
		}
		SetBankDir(0x10);
	}
}

// FUNCTION: SADX 0x004b00e0
void dsReloadEVBossSound()
{
	int local_8;

	local_8 = ((short)ssStageNumber << 8 | (short)ssActNumber) >> 8;
	switch (local_8)
	{
		case 0x1d:
		case 0x1e:
		case 0x1f:
		case 0x20:
			SetBankDir(0x11);
			break;
		case 0x21:
		case 0x22:
			SetBankDir(0x14);
			break;
	}
}

// FUNCTION: SADX 0x004b0150
void TempEraseSound()
{
	dsStop_all();
	sdSysHostCmdBufFlush(SDE_HOST_CMD_FLUSH_MODE_FORCE_ALL);
}

// FUNCTION: SADX 0x004b0170
void EraseDolbyCtrl(struct taskwk *twp)
{
	int local_8;

	for (local_8 = 0; local_8 < 20; local_8++)
	{
		if (gpDolbyTask[local_8] == twp)
		{
			gpDolbyTask[local_8] = 0;
			IsndStop(local_8);
		}
	}
}

// FUNCTION: SADX 0x004b01c0
void dsPlay_oneshot_Dolby(int tone, int id, int pri, int volofs, int time, struct taskwk *pTaskwk)
{
	struct _SEcallbuf *local_cg;
	int local_8g;

	if (pTaskwk == 0)
	{
		return;
	}
	local_8g = dsCheckHandle(pri, tone);
	if (local_8g < 0)
	{
		return;
	}
	local_cg = &sebuf[local_8g];
	local_cg->timer = time;
	local_cg->pri = -1;
	local_cg->id = id;
	local_cg->mode = 0x111;
	if (Get3Dmode() != 0)
	{
		local_cg->mode = local_cg->mode | 0x4000;
	}
	else
	{
		local_cg->mode = local_cg->mode | 0x20;
	}
	local_cg->tone = tone;
	local_cg->angle = 0;
	local_cg->vol = volofs;
	local_cg->volmax = volofs;
	local_cg->pitch = 0;
	local_cg->pos.x = pTaskwk->pos.x;
	local_cg->pos.y = pTaskwk->pos.y;
	local_cg->pos.z = pTaskwk->pos.z;
	gpDolbyTask[local_8g] = pTaskwk;
}

// FUNCTION: SADX 0x004b02c0
void dsPlay_Dolby_time(int tone, int id, int pri, int volofs, int time, struct taskwk *pTaskwk)
{
	struct _SEcallbuf *local_10;
	int local_ci;
	int local_8g;

	local_8g = 0;
	if (pTaskwk == 0)
	{
		return;
	}
	local_ci = FUN_004aee80(tone, id);
	if (local_ci >= 0)
	{
		local_8g = sebuf[local_ci].mode & 1;
	}
	else
	{
		local_ci = dsCheckHandle(pri, tone);
		if (local_ci < 0)
		{
			return;
		}
		local_8g |= 1;
	}
	local_10 = &sebuf[local_ci];
	local_10->timer = time + 1;
	local_10->pri = pri;
	local_10->id = id;
	local_10->mode = local_8g | 0x10 | 0x100;
	if (Get3Dmode() != 0)
	{
		local_10->mode |= 0x4000;
	}
	else
	{
		local_10->mode |= 0x20;
	}
	local_10->tone = tone;
	local_10->angle = 0;
	local_10->vol = volofs;
	local_10->volmax = volofs;
	local_10->pitch = 0;
	local_10->pos.x = pTaskwk->pos.x;
	local_10->pos.y = pTaskwk->pos.y;
	local_10->pos.z = pTaskwk->pos.z;
	gpDolbyTask[local_ci] = pTaskwk;
}

// STUB: SADX 0x004b0400
void dsPlay_Dolby_timer_vq(int tone, int id, int pri, int volofs, int timer, float rad, struct taskwk *pTaskwk)
{
}

// FUNCTION: SADX 0x004b0600
void dsDolbySound()
{
	struct NJS_POINT3 pos;
	struct taskwk *local_18;
	struct taskwk **local_14;
	int local_10;
	unsigned int local_ci;
	struct taskwk *local_8g;

	local_10 = (long)sebuf;
	local_14 = gpDolbyTask;
	if (camera_twp == 0)
	{
		return;
	}
	for (local_ci = 0; local_ci < 0x14; local_ci++)
	{
		if (*(int *)((char *)local_10 + 0xc) == 0 || (*(int *)((char *)local_10 + 0xc) & 0x4000) == 0 || *local_14 == 0)
		{
			*local_14 = 0;
			local_10 += 0x38;
			local_14++;
			continue;
		}
		local_18 = playertwp[0];
		local_8g = *local_14;
		pos.x = local_18->pos.x - local_8g->pos.x;
		pos.y = local_18->pos.y - local_8g->pos.y;
		pos.z = local_18->pos.z - local_8g->pos.z;
		njPushMatrix(0);
		njUnitMatrix(0);
		if (-camera_twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-camera_twp->ang.y);
		}
		njCalcPoint(0, &pos, &pos);
		njPopMatrix(1);
		pos.x = -pos.x;
		pos.x /= 10.0f;
		pos.y /= 10.0f;
		pos.z /= 10.0f;
		Set3DPositionPCM(local_ci, pos.x, pos.y, pos.z);
		local_10 += 0x38;
		local_14++;
	}
}
