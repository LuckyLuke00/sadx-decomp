#include "decls.h"
#include "advertise.h"
extern int msgc_texcnt;
extern struct NJS_TEXNAME msgc_texname[32];
extern struct NJS_TEXLIST msgc_texlist[32];
int FUN_004c2610(int param_1);
void FUN_004c2a30(struct MSGC *param_1, char *param_2);
extern char EventMsgBuf[327680];
extern struct MSGC *pMsgDVD;
extern int pause_flg;
extern struct PDS_PERIPHERAL *per[8];
extern unsigned char *pSOC_ascii24_fntE;
extern unsigned char *pSOC_kanji24_fnt;
extern long Language;
struct BMPLANG {
	const unsigned char *transtable;
	const char *pitchdata;
	const char *bmpdata;
	const char *sbmpdata;
	unsigned char shifton;
	unsigned char shiftoff;
};
// GLOBAL: SADX 0x025d5978
static struct BMPLANG DAT_025d5978[6];
extern void MSG_ThreadMainMessages(char **message);
extern struct thread *TH_Create(void *func, void *pParam, unsigned int stack_size);
void FUN_004c2fa0(struct MSGC *param_1, int param_2);
void TH_Wait();
extern int msgdispcnt;
extern int loop_count;
extern struct MSGC *msgdispflag[4];
extern char evMessageOn;
int FUN_004c1800(const unsigned char *param_1);
void MSG_Putc(struct MSGC *msgc, int c);

extern char mainMessageFlag;
int FPpCalcProp(const unsigned char *patt);
void *MSG_Font(int c);
// GLOBAL: SADX 0x05b42e20
char EventMsgBuf[0x50000] = {0};

// GLOBAL: SADX 0x05b92e20
struct MSGC *pMsgDVD = 0;

// FUNCTION: SADX 0x004c16c0
void FontInitialLoading()
{
	int local_8;

	LoadFileWithMalloc("fontdata0.bin", (void **)&kanji24_fnt);
	LoadFileWithMalloc("fontdata1.bin", (void **)&ascii24_fntE);
	LoadFileWithMalloc("SOC_fontdata0.bin", (void **)&pSOC_kanji24_fnt);
	LoadFileWithMalloc("SOC_fontdata1.bin", (void **)&pSOC_ascii24_fntE);
	for (local_8 = 0; local_8 < 6; local_8++)
	{
		DAT_025d5978[local_8].sbmpdata = (const char *)kanji24_fnt;
		DAT_025d5978[local_8].bmpdata = (const char *)ascii24_fntE;
	}
	for (local_8 = 0; local_8 < 0xe0; local_8++)
	{
		ascii24_pE[local_8] = FPpCalcProp((unsigned char *)MSG_Font(local_8 + 0x20));
	}
}

// FUNCTION: SADX 0x004c1790
int FPpCalcProp(const unsigned char *patt)
{
	int local_8;

	local_8 = FUN_004c1800(patt + 2);
	if (local_8 > 0)
	{
		local_8 += 0x10;
	}
	else
	{
		local_8 = FUN_004c1800(patt + 1);
		if (local_8 > 0)
		{
			local_8 += 8;
		}
		else
		{
			local_8 = FUN_004c1800(patt);
			if (local_8 > 0)
			{
			}
			else
			{
				local_8 = 0xc;
			}
		}
	}
	return local_8;
}

// FUNCTION: SADX 0x004c1800
int FUN_004c1800(const unsigned char *param_1)
{
	int local_8g;
	int local_cj;
	unsigned char local_11l;
	int local_10;

	local_cj = 0;
	for (local_8g = 0; local_8g < 0x18; local_8g++)
	{
		local_10 = 0;
		local_11l = *param_1;
		param_1 += 3;
		while (local_11l)
		{
			local_11l <<= 1;
			local_10++;
		}
		if (local_cj < local_10)
		{
			local_cj = local_10;
		}
	}
	return local_cj;
}

// FUNCTION: SADX 0x004c1870
struct MSGC *MSG_Open(struct MSGC *msgc, int x, int y, int width, int height, unsigned long globalindex)
{
	int local_2cg;
	int local_14h;
	int local_ci;
	int local_28;
	int local_8g;
	int local_10m;
	unsigned char *local_18;
	int local_20o;
	void *local_24;
	int local_1ci;

	local_2cg = ((width + 0xff) / 0x100) << 8;
	local_14h = ((height + 0xff) / 0x100) << 8;
	local_1ci = 0;
	if (local_2cg > 0x400)
	{
		local_2cg = 0x400;
	}
	if (local_14h > 0x200)
	{
		local_14h = 0x200;
	}
	local_ci = local_2cg;
	local_8g = local_14h;
	if (local_ci < 0x100)
	{
		local_ci = 0x100;
	}
	if (local_8g < 0x100)
	{
		local_8g = 0x100;
	}
	local_28 = local_ci;
	local_10m = local_8g;
	msgc->buf_width2 = local_28;
	msgc->buf_height2 = local_10m;
	local_18 = (unsigned char *)EventMsgBuf;
	if (((unsigned int)EventMsgBuf & 0x1f) == 0)
	{
		local_18 = (unsigned char *)EventMsgBuf;
	}
	else
	{
		local_18 = (unsigned char *)((unsigned int)(EventMsgBuf + 0x20) & ~0x1f);
	}
	local_20o = local_28 * local_10m * 2;
	local_24 = MAlloc(local_20o);
	if (local_24 == 0)
	{
		if (local_18 + local_20o < (unsigned char *)&pMsgDVD)
		{
			local_24 = local_18;
		}
		else
		{
			local_24 = 0;
		}
	}
	msgc->kind = 0;
	msgc->x = x;
	msgc->y = y;
	msgc->width = width;
	msgc->height = height;
	msgc->buf_width = local_2cg;
	msgc->buf_height = local_14h;
	msgc->lx = 0;
	msgc->ly = 0;
	msgc->sx = 2;
	msgc->sy = 4;
	msgc->color = 0xffff;
	msgc->fc.color = 0xffffffff;
	msgc->bc.color = 0;
	msgc->bitmap = local_24;
	msgc->globalindex = globalindex;
	msgc->texlist.textures = 0;
	msgc->msgc_flag = 0;
	msgc->scale = 1.0f;
	MSG_Cls(msgc);
	return msgc;
}

// FUNCTION: SADX 0x004c1a60
void MSG_LoadTexture(struct MSGC *msgc)
{
	msgc->msgc_flag |= 2;
}

// FUNCTION: SADX 0x004c1a80
void MSG_LoadTexture2(struct MSGC *msgc)
{
	struct NJS_TEXINFO texinfo;

	if (msgc->bitmap == 0)
	{
		return;
	}
	if (msgc->texlist.textures != 0)
	{
		if (msgc->bitmap != 0)
		{
			njReLoadTextureNumG(msgc->globalindex, msgc->bitmap, 0x40800000, 0);
			msgc->msgc_flag &= ~2;
		}
	}
	else
	{
		if (msgc->bitmap != 0)
		{
			njSetTextureInfo(&texinfo, (Uint16 *)msgc->bitmap, 0x902, msgc->buf_width2, msgc->buf_height2);
			njSetTextureName(&msgc->texname, &texinfo, msgc->globalindex, 0x40800000);
		}
		msgc->texlist.textures = &msgc->texname;
		msgc->texlist.nbTexture = 1;
		if (NeonuLoadTexture(&msgc->texlist) < 0)
		{
			msgc->texlist.textures = 0;
		}
		else
		{
			msgc->msgc_flag &= ~2;
		}
	}
}

// FUNCTION: SADX 0x004c1b70
void MSG_CloseRequest(struct MSGC *msgc)
{
	if (msgc == 0)
	{
		msgc_texcnt = 0;
	}
	else
	{
		if (msgc_texcnt >= 32)
		{
			___OutputDebugString("MSGC_Close:?????????????\n");
		}
		msgc_texname[msgc_texcnt] = msgc->texname;
		msgc_texlist[msgc_texcnt] = msgc->texlist;
		msgc_texlist[msgc_texcnt].textures = &msgc_texname[msgc_texcnt];
		msgc_texcnt++;
	}
}

// FUNCTION: SADX 0x004c1c10
void MSG_CloseRequestCls()
{
	MSG_CloseRequest(0);
}

// FUNCTION: SADX 0x004c1c20
void MSG_ReleaseTexture2()
{
	int local_20;
	for (local_20 = 0; local_20 < msgc_texcnt; local_20++)
	{
		if (msgc_texlist[local_20].textures != 0)
		{
			__try
			{
				late_ReleaseTexture(&msgc_texlist[local_20]);
				msgc_texlist[local_20].textures = 0;
				msgc_texlist[local_20].nbTexture = 0;
			}
			__except (1)
			{
				UNKNOWN_NO_CODE();
			}
		}
	}
	msgc_texcnt = 0;
}

// FUNCTION: SADX 0x004c1cf0
void MSG_Close(struct MSGC *msgc)
{
	if (msgc->texlist.textures != NULL)
	{
		MSG_CloseRequest(msgc);
	}
	if (msgc->bitmap != NULL)
	{
		if (msgc->bitmap < EventMsgBuf || msgc->bitmap >= EventMsgBuf + sizeof(EventMsgBuf))
		{
			Free(msgc->bitmap);
		}
		msgc->bitmap = NULL;
	}
}

// FUNCTION: SADX 0x004c1d50
void MSG_Disp(struct MSGC *msgc)
{
	if (msgc == 0)
	{
		msgdispcnt = 0;
		return;
	}
	if (msgdispcnt >= 4)
	{
		return;
	}
	if (msgc->kind == 1 && evMessageOn == 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	msgdispflag[msgdispcnt] = msgc;
	msgdispcnt = msgdispcnt + 1;
}

// DIFF: code: the original has one more statement without code of its own, and its place is unknown.
// FUNCTION: SADX 0x004c1dc0
void MSG_Disp2()
{
	struct NJS_TEXANIM *local_44;
	struct MSGC *local_40;
	struct NJS_ARGB local_3cl;
	struct NJS_SPRITE local_2c;
	int local_8g;

	g_pSOCRender->FUN_007f25a0(1);
	perspective_value = ds_GetPerspective();
	FUN_00422560(7);
	njSetZUpdateMode(0);
	___njSetPerspective(0x31c7);
	for (local_8g = msgdispcnt - 1; local_8g >= 0; local_8g--)
	{
		local_40 = msgdispflag[local_8g];
		if (local_40 == 0)
		{
			break;
		}
		if (local_40->kind == 2)
		{
			ghDefaultBlendingMode();
		}
		else
		{
			___njColorBlendingMode(0, 8);
			___njColorBlendingMode(1, 6);
		}
		if (local_40->bc.argb.a != 0)
		{
			if (local_40->kind == 2)
			{
				ghSetPvrTexVertexColor(local_40->bc.color, local_40->bc.color, local_40->bc.color, local_40->bc.color);
				DrawShadowWindow((local_40->x), (local_40->y), 10.0f, (local_40->width + 4) * local_40->scale, (local_40->height + 4) * local_40->scale);
			}
			else if (local_40->kind == 3)
			{
				ds_DrawBoxFill2D(0.0f * ScreenRaitoX, (local_40->y - 4) * ScreenRaitoY, (float)(local_40->scale * 640.0f) * ScreenRaitoX, (float)(local_40->y + (local_40->height + 4) * local_40->scale) * ScreenRaitoY, -1.2f, local_40->bc.color);
			}
			else
			{
				ds_DrawBoxFill2D(0.0f * ScreenRaitoX, (local_40->y - 4) * ScreenRaitoY, (float)(local_40->scale * 640.0f) * ScreenRaitoX, (float)(local_40->y + (local_40->height + 4) * local_40->scale) * ScreenRaitoY, -1.2f, local_40->bc.color);
			}
		}
		if ((local_40->msgc_flag & 2) != 0)
		{
			MSG_LoadTexture2(local_40);
		}
		if (local_40->texlist.textures != 0)
		{
			local_44 = (struct NJS_TEXANIM *)late_alloca(0x14);
			local_44->texid = 0;
			local_44->cx = 0;
			local_44->cy = 0;
			local_44->sy = local_40->buf_height;
			local_44->sx = local_40->buf_width;
			local_44->u1 = 0;
			local_44->v1 = 0;
			local_44->u2 = 0xff;
			local_44->v2 = 0xff;
			local_44->attr = 0;
			local_2c.tanim = local_44;
			local_2c.p.x = local_40->x;
			local_2c.p.y = local_40->y;
			local_2c.sx = local_40->scale;
			local_2c.sy = local_40->scale;
			local_2c.tlist = &local_40->texlist;
			local_3cl.a = local_40->fc.argb.a / 255.0f;
			local_3cl.r = local_40->fc.argb.r / 255.0f;
			local_3cl.g = local_40->fc.argb.g / 255.0f;
			local_3cl.b = local_40->fc.argb.b / 255.0f;
			___njSetConstantMaterial(&local_3cl);
			CalcScreenRaito_SPR2D_CR(&local_2c);
			HR_NJS_SPRITE[0].sx = local_2c.sx * ScreenRaitoX;
			HR_NJS_SPRITE[0].sy = local_2c.sy * ScreenRaitoY;
			late_DrawSprite2D(HR_NJS_SPRITE, 0, 22046.9f, 0x22, 0);
			local_3cl.a = 0.0f;
			local_3cl.r = 0.0f;
			local_3cl.g = 0.0f;
			local_3cl.b = 0.0f;
			___njSetConstantMaterial(&local_3cl);
		}
	}
	if (perspective_value != 0)
	{
		___njSetPerspective(perspective_value);
	}
	FUN_00422560(1);
	njSetZUpdateMode(1);
	msgdispcnt = 0;
	DialogJimakuEnd();
	g_pSOCRender->FUN_007f25a0(0);
}

// FUNCTION: SADX 0x004c22f0
void MSG_Cls(struct MSGC *msgc)
{
	unsigned short *local_8g;
	int local_cg;

	if (0 != msgc->bitmap)
	{
		local_8g = (unsigned short *)msgc->bitmap;
		for (local_cg = 0; local_cg < (msgc->buf_width2 * msgc->buf_height2); local_cg++)
		{
			*local_8g = 0;
			local_8g++;
		}
	}
	msgc->ly = 0;
	msgc->lx = 0;
	msgc->msgc_flag |= 1;
	pause_flg = 1;
	TH_Wait();
	pause_flg = 0;
}

// FUNCTION: SADX 0x004c2390
void *MSG_Font(int c)
{
	int local_14;
	int local_10;
	int local_ci;
	int local_8g;

	local_ci = DAT_025d5978[Language].shifton & 0xff;
	local_8g = DAT_025d5978[Language].shiftoff & 0xff;
	if (c < 0x100)
	{
		if (c > local_8g)
		{
			c -= local_8g - local_ci;
		}
		c -= 0x20;
		if (c < 0)
		{
			c = 0;
		}
		if (DAT_025d5978[Language].transtable != 0)
		{
			c = DAT_025d5978[Language].transtable[c] - 0x20;
		}
		return (void *)(&DAT_025d5978[Language].bmpdata[c * 0x58 + 0xb10]);
	}
	else
	{
		if (DAT_025d5978[Language].sbmpdata != 0)
		{
			local_10 = ((c >> 8) & 0xff);
			local_14 = (int)(c & 0xff);
			local_10 = local_10 - 0x81;
			if (local_14 <= 0x7e)
			{
				local_14 -= 0x40;
			}
			else
			{
				local_14 = local_14 - 0x41;
			}
			c = local_10 * 0xbc + local_14;
			return (void *)(&DAT_025d5978[Language].sbmpdata[c * 0x58 + 0x10]);
		}
		else
		{
			return (void *)DAT_025d5978[Language].bmpdata;
		}
	}
}

// FUNCTION: SADX 0x004c24e0
void *SOCMSG_Font(int c)
{
	int local_ci;
	int local_10m;
	int local_14;
	int local_8g;

	local_ci = DAT_025d5978[Language].shifton & 0xff;
	local_8g = DAT_025d5978[Language].shiftoff & 0xff;
	if (c < 0x100)
	{
		if (c > local_8g)
		{
			c -= local_8g - local_ci;
		}
		c -= 0x20;
		if (c < 0)
		{
			c = 0;
		}
		if (DAT_025d5978[Language].transtable != 0)
		{
			c = DAT_025d5978[Language].transtable[c] - 0x20;
		}
		return (void *)(pSOC_ascii24_fntE + 0x9000 + c * 0x480);
	}
	else
	{
		if (DAT_025d5978[Language].sbmpdata != 0)
		{
			local_10m = ((c >> 8) & 0xff);
			local_14 = (int)(c & 0xff);
			local_10m = local_10m - 0x81;
			if (local_14 <= 0x7e)
			{
				local_14 -= 0x40;
			}
			else
			{
				local_14 = local_14 - 0x41;
			}
			c = local_10m * 0xbc + local_14;
			return (void *)(c * 0x480 + pSOC_kanji24_fnt);
		}
		else
		{
			return (void *)pSOC_ascii24_fntE;
		}
	}
}

// FUNCTION: SADX 0x004c2610
int FUN_004c2610(int param_1)
{
	int local_cg;
	int local_8g;

	local_cg = DAT_025d5978[Language].shifton & 0xff;
	local_8g = DAT_025d5978[Language].shiftoff & 0xff;
	if (param_1 < 0x100)
	{
		if (param_1 > local_8g)
		{
			param_1 -= local_8g - local_cg;
		}
		if (DAT_025d5978[Language].transtable != 0)
		{
			param_1 = DAT_025d5978[Language].transtable[param_1 - 0x20];
		}
		return DAT_025d5978[Language].pitchdata[param_1 - 0x20] + 1;
	}
	else
	{
		return 0x18;
	}
}

// FUNCTION: SADX 0x004c26c0
void MSG_LF(struct MSGC *msgc)
{
	msgc->lx = 0;
	msgc->ly += msgc->sy + 0x18;
}

// FUNCTION: SADX 0x004c2940
void MSG_Puts(struct MSGC *msgc, char *str)
{
	int local_18;
	int local_ci;
	int local_14;
	int local_10;
	int local_8g;

	if (*str == 9)
	{
		MSG_PutsCenter(msgc, str + 1);
	}
	else if (*str == 7)
	{
		MSG_PutsBlockCenter(msgc, str + 1);
	}
	else
	{
		local_10 = 0;
		local_8g = 0;
		local_18 = DAT_025d5978[Language].shifton & 0xff;
		local_ci = DAT_025d5978[Language].shiftoff & 0xff;
		while ((local_14 = *(unsigned char *)str++) != 0)
		{
			if (local_14 >= local_18 && local_14 <= local_ci)
			{
				local_14 = (local_14 << 8) | *(unsigned char *)str;
				str++;
			}
			MSG_Putc(msgc, local_14);
		}
	}
}

// STUB: SADX 0x004c2a30
void FUN_004c2a30(struct MSGC *param_1, char *param_2)
{
}

// STUB: SADX 0x004c2ad0
void MSG_PutsCenter(struct MSGC *msgc, char *str)
{
}

// STUB: SADX 0x004c2be0
void MSG_PutsBlockCenter(struct MSGC *msgc, char *str)
{
}

// FUNCTION: SADX 0x004c2d60
void MSG_WinFadeIn(struct MSGC *msgc)
{
	int local_8g;
	int local_cg;

	msgc->bc.argb.a = 0;
	msgc->fc.argb.a = 0;
	local_8g = 0xa;
	for (; local_8g != 0; local_8g--)
	{
		msgc->bc.argb.a = FUN_004c2e10(msgc->bc.argb.a + 0xc);
		MSG_Disp(msgc);
		TH_Wait();
	}
	msgc->bc.argb.a = 0x80;
	local_cg = 0xa;
	for (; local_cg != 0; local_cg--)
	{
		msgc->fc.argb.a = FUN_004c2e10(msgc->fc.argb.a + 0x18);
		MSG_Disp(msgc);
		TH_Wait();
	}
	msgc->fc.argb.a = 0xff;
}

// FUNCTION: SADX 0x004c2e10
int FUN_004c2e10(int param_1)
{
	if (param_1 < 0)
	{
		param_1 = 0;
	}
	if (param_1 > 0xff)
	{
		param_1 = 0xff;
	}
	return param_1;
}

// FUNCTION: SADX 0x004c2e40
void MSG_WinFadeOut(struct MSGC *msgc)
{
	int local_8g;
	int local_cg;

	local_8g = 0xa;
	for (; local_8g != 0; local_8g--)
	{
		msgc->fc.argb.a = FUN_004c2e10(msgc->fc.argb.a - 0x18);
		MSG_Disp(msgc);
		TH_Wait();
	}
	msgc->fc.argb.a = 0;
	local_cg = 0xa;
	for (; local_cg != 0; local_cg--)
	{
		msgc->bc.argb.a = FUN_004c2e10(msgc->bc.argb.a - 0xc);
		MSG_Disp(msgc);
		TH_Wait();
	}
	msgc->bc.argb.a = 0;
	FUN_004c2fa0(msgc, 2);
}

// FUNCTION: SADX 0x004c2ef0
void MSG_FadeIn(struct MSGC *msgc)
{
	int local_8;

	for (local_8 = 8; local_8 != 0; local_8--)
	{
		msgc->fc.argb.a = FUN_004c2e10(msgc->fc.argb.a + 0x20);
		MSG_Disp(msgc);
		TH_Wait();
	}
}

// FUNCTION: SADX 0x004c2f40
void MSG_FadeOut(struct MSGC *msgc)
{
	int local_8;

	for (local_8 = 8; local_8 != 0; local_8--)
	{
		msgc->fc.argb.a = FUN_004c2e10(msgc->fc.argb.a - 0x20);
		MSG_Disp(msgc);
		TH_Wait();
	}
	FUN_004c2fa0(msgc, 2);
}

// FUNCTION: SADX 0x004c2fa0
void FUN_004c2fa0(struct MSGC *param_1, int param_2)
{
	int local_8;
	for (local_8 = param_2; local_8 != 0; local_8 = local_8 + -1)
	{
		MSG_Disp(param_1);
		TH_Wait();
	}
}

// FUNCTION: SADX 0x004c2fe0
void MSG_WaitC(struct MSGC *msgc, int time)
{
	int local_8;
	for (local_8 = time; local_8 != 0; local_8 = local_8 + -1)
	{
		MSG_Disp(msgc);
		TH_Wait();
		if ((per[0]->press & 2) != 0)
		{
			break;
		}
	}
}

// FUNCTION: SADX 0x004c3030
struct MSGC *NH_MSG_OpenMain(struct MSGC *msgc)
{
	return NH_MSG_Open(msgc, 0x46, 0x180, 0x1f4, 0x34, 0xd0000004, (char *)EventMsgBuf);
}

// STUB: SADX 0x004c3060
void MSG_ThreadMainMessages(char * *message)
{
}

// FUNCTION: SADX 0x004c3150
void MSG_MainMessages(char **message)
{
	mainMessageFlag = 1;
	TH_Create(MSG_ThreadMainMessages, message, 0);
}

// FUNCTION: SADX 0x004c3170
int MSG_CheckMainMessage()
{
	return mainMessageFlag;
}

// STUB: SADX 0x004c3180
struct MSGC *NH_MSG_Open(struct MSGC *msgc, int x, int y, int width, int height, unsigned long globalindex, char *buf)
{
	return (struct MSGC *)0;
}

// FUNCTION: SADX 0x004c3310
void NH_MSG_Close(struct MSGC *msgc)
{
	MSG_CloseRequest(msgc);
	msgc->bitmap = 0;
}
