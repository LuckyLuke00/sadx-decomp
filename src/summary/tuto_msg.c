#include "decls.h"
#include <string>
float MiTutoGetFade();
void MSG_LF(struct MSGC *msgc);
void FUN_007d21b0(...);
extern struct MISSION_TUTO_MSG MiTutoMsgData;
extern struct MSGC mission_msg;

// GLOBAL: SADX 0x0234f5cc
std::string g_mission_msg_buf;

extern void TutorialMsgTask(struct task *tp);
extern unsigned char mi_tuto_nowpage;

// FUNCTION: SADX 0x00495270
void ghDrawPvrSpriteS(short *pvrspr, int flag, float x, float y, float z, float sx, float sy)
{
	int var1;
	short *var2;
	var1 = 0;
	var2 = pvrspr + 1;
	if (var1 < pvrspr[0])
	{
		while (var1 < pvrspr[0])
		{
			ghDrawPvrTextureS(var2[0], x + (float)var2[1] * sx, y + (float)var2[2] * sy, z, sx, sy);
			var1++;
			var2 += 3;
		}
	}
}

// STUB: SADX 0x00495300
int ChgTutorialMsgPage(struct task *tp, int flag)
{
	return (int)0;
}

// FUNCTION: SADX 0x00495400
int GetTutoMsgPurposePage(struct task *tp)
{
	return *(unsigned short *)((char *)tp->twp->value.ptr + 2);
}

// FUNCTION: SADX 0x00495410
int GetTutoMsgPage(struct task *tp)
{
	return tp->awp->work.ul[2];
}

// FUNCTION: SADX 0x00495420
void SetTutoMsgNextPage(struct task *tp, int next_page)
{
	tp->awp->work.sl[3] = next_page;
}

// FUNCTION: SADX 0x00495430
int GetTutoMsgMode(struct task *tp)
{
	return tp->twp->mode;
}

// FUNCTION: SADX 0x00495440
void SetTutoMsgMode(struct task *tp, int mode)
{
	tp->twp->mode = (signed char)mode;
}

// FUNCTION: SADX 0x00495450
int GetTutoMsgStatus(struct task *tp)
{
	return tp->awp->work.ul[1];
}

// FUNCTION: SADX 0x00495460
unsigned char GetTutoNowPage()
{
	return mi_tuto_nowpage;
}

// STUB: SADX 0x00495470
void TutorialMsgTask(struct task *tp)
{
}

// STUB: SADX 0x00495530
void FUN_00495530(void)
{
}

// STUB: SADX 0x004955a0
void ReleaseTutorialBookTexture(int advplno)
{
}

// DIFF: code: the original loads the saved rounding mode one instruction earlier when it converts the alpha value.
// FUNCTION: SADX 0x00495830
void DisplayMissionTutoPage(unsigned char pageno, float scl)
{
	float var1 = MiTutoGetFade();
	struct MISSION_TUTO_PAGE *var2 = &MiTutoMsgData.data[pageno];
	char **var3 = var2->text;
	std::string tmp_buf;
	for (int var4 = 0; var4 < var2->line; var4++)
	{
		tmp_buf += var2->text[var4];
	}
	if (g_mission_msg_buf != tmp_buf)
	{
		MSG_Cls(&mission_msg);
		for (int var4 = 0; var4 < var2->line; var4++)
		{
			MSG_Puts(&mission_msg, *var3);
			MSG_LF(&mission_msg);
			var3++;
		}
		MSG_LoadTexture2(&mission_msg);
		g_mission_msg_buf = tmp_buf;
	}
	FUN_007d21b0(0);
	FUN_007d21b0(3);
	if (mission_msg.texlist.textures != NULL && mission_msg.texlist.nbTexture > 0)
	{
		union NJS_COLOR c;
		struct NJS_ARGB argb;
		struct NJS_SPRITE spr;
		if (var1 > 0.9f)
		{
			return;
		}
		unsigned int var5 = (unsigned int)((1.0f - var1) * 255.0f);
		if (var5 < 255)
		{
			c.color = FUN_004951c0((var5 << 24) | 0xffffff, 0xffffffff);
		}
		else
		{
			c.color = mission_msg.fc.color;
		}
		struct NJS_TEXANIM *var6 = (struct NJS_TEXANIM *)late_alloca(sizeof(struct NJS_TEXANIM));
		var6->cx = 0;
		var6->cy = 0;
		var6->sx = mission_msg.buf_width;
		var6->sy = mission_msg.buf_height;
		var6->u1 = 0;
		var6->v1 = 0;
		var6->u2 = 255;
		var6->v2 = mission_msg.buf_height;
		var6->texid = 0;
		var6->attr = 0;
		spr.p.x = ScreenRaitoX * 160.0f;
		spr.p.y = ScreenRaitoY * 100.0f;
		spr.sx = ScreenRaitoX;
		spr.sy = ScreenRaitoY * scl;
		spr.tlist = &mission_msg.texlist;
		spr.tanim = var6;
		argb.a = c.argb.a / 255.0f;
		argb.r = c.argb.r / 255.0f;
		argb.g = c.argb.g / 255.0f;
		argb.b = c.argb.b / 255.0f;
		___njSetConstantMaterial(&argb);
		late_DrawSprite2D(&spr, 0, -1.15f, 0x22, 0);
		argb.a = 0.0f;
		argb.r = 0.0f;
		argb.g = 0.0f;
		argb.b = 0.0f;
		___njSetConstantMaterial(&argb);
	}
	mi_tuto_nowpage = pageno;
}

// STUB: SADX 0x00495fd0
struct task *CreateTutorialMsgTask(int level, int advplno, struct NJS_POINT3 *pos)
{
	return (struct task *)0;
}
