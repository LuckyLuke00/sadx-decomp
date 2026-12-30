#include <stdio.h>
#include <stdlib.h>

#include "decls.h"
#include "../../advertise.h"

struct SWork
{
	struct task *field_0x0;
	int field_0x4;
	signed char field_0x8;
	short field_0xa;
	short field_0xc;
	const unsigned long *field_0x10;
	char field_0x14;
	struct task *field_0x18;
	struct task *field_0x1c;
	struct task *field_0x20;
	struct task *field_0x24;
	char field_0x28;
	char field_0x29;
	char field_0x2a;
	char field_0x2b;
	char field_0x2c;
	const char *field_0x30[2];
	char field_0x38[16];
	struct SAlMsgWin *field_0x48;
	char field_0x4c;
	int field_0x50;
	const unsigned long *field_0x54;
	char field_0x58;
	char field_0x59;
	char field_0x5a;
	char field_0x5b;
	struct SAlItem field_0x5c;
	const struct SAlItemInfo *field_0x60;
	struct SAlMsgWin field_0x64;
	int field_0x94;
	int field_0x98;
	float field_0x9c;
	float field_0xa0;
	char field_0xa4;
	char field_0xa5;
	char field_0xa6;
	int field_0xa8;
	int field_0xac;
	int field_0xb0;
	int field_0xb4;
	struct task *field_0xb8;
	struct task *field_0xbc;
	char field_0xc0;
	char field_0xc1;
	signed char field_0xc2;
	struct task *field_0xc4;
	struct task *field_0xc8;
	char field_0xcc;
};

void FUN_0044e4c0(struct SAlMsgWin *param_1, const char *param_2, int param_3, float param_4, float param_5, float param_6, float param_7, int param_8);
static void FItemDescSet(struct SWork *w, struct SAlItem *item);
static void FItemDescStop(struct SWork *w);

extern long NextBuyListChangeTime;
extern int gAlItemBuyNum;
// GLOBAL: SADX 0x05b2ca08
struct SAlItem gAlItemBuyList[32];
void FBuyListExec(struct SWork *w);

// FUNCTION: SADX 0x0046e600
static void FUN_0046e600(struct SWork *param_1, int param_2)
{
	param_1->field_0xc = param_2;
}

// FUNCTION: SADX 0x0046e610
static void FUN_0046e610(struct SWork *param_1)
{
	param_1->field_0xa = 0;
	param_1->field_0xc = 0;
}

// FUNCTION: SADX 0x0046e620
static void FUN_0046e620(struct SWork *param_1)
{
	if (param_1->field_0xa < param_1->field_0xc)
	{
		param_1->field_0xa++;
	}
	else if (param_1->field_0xa > param_1->field_0xc)
	{
		param_1->field_0xa--;
	}
}

// FUNCTION: SADX 0x0046e780
static void FUN_0046e780(struct SWork *param_1)
{
	param_1->field_0x29 = 0;
	param_1->field_0x2a = 0;
	param_1->field_0x2b = 0;
}

// FUNCTION: SADX 0x0046e790
static void FUN_0046e790(struct SWork *param_1)
{
	param_1->field_0x29 = 1;
}

// FUNCTION: SADX 0x0046e7a0
static void FUN_0046e7a0(struct SWork *param_1)
{
	param_1->field_0x2a = 1;
}

// FUNCTION: SADX 0x0046e7b0
static void FUN_0046e7b0(struct SWork *param_1)
{
	param_1->field_0x2b = 1;
}

// FUNCTION: SADX 0x0046e7c0
static void FUN_0046e7c0(struct SWork *param_1)
{
	param_1->field_0x2b = 0;
}

// FUNCTION: SADX 0x0046e7d0
static void FUN_0046e7d0(struct SWork *param_1)
{
	param_1->field_0x2c = 1;
}

// FUNCTION: SADX 0x0046e7e0
static void FUN_0046e7e0(struct SWork *param_1)
{
	param_1->field_0x2c = 0;
}

// FUNCTION: SADX 0x0046e7f0
static void FUN_0046e7f0(struct SWork *param_1, const char *param_2, long param_3)
{
	param_1->field_0x30[1] = param_2;
	param_1->field_0x30[0] = param_1->field_0x38;
	sprintf(param_1->field_0x38, "%d", param_3);
}

// FUNCTION: SADX 0x0046e810
static void FUN_0046e810(struct SWork *param_1)
{
	param_1->field_0x30[1] = 0;
	param_1->field_0x30[0] = 0;
}

// FUNCTION: SADX 0x0046e820
static void FUN_0046e820(struct SWork *param_1)
{
	param_1->field_0x48 = (struct SAlMsgWin *)CAlloc(1, sizeof(struct SAlMsgWin));
	if (param_1->field_0x48 != 0)
	{
		AlMsgWinCreate(param_1->field_0x48);
		AlMsgWinSetPos(param_1->field_0x48, ScreenRaitoX * 40.0, ScreenRaitoY * 368.0, -1.0f);
		AlMsgWinSetSize(param_1->field_0x48, ScreenRaitoX * 382.0, ScreenRaitoX * 50.0);
		AlMsgWinOpen(param_1->field_0x48);
	}
}

// FUNCTION: SADX 0x0046e8d0
static void FUN_0046e8d0(struct SWork *param_1)
{
	if (param_1->field_0x48 != 0)
	{
		AlMsgWinDelete(param_1->field_0x48);
		Free(param_1->field_0x48);
		param_1->field_0x48 = 0;
	}
}

// FUNCTION: SADX 0x0046e910
static void FUN_0046e910(struct SWork *param_1)
{
	if (param_1->field_0x48 != 0)
	{
		AlMsgWinExec(param_1->field_0x48);
	}
}

// FUNCTION: SADX 0x0046e920
static void FUN_0046e920(struct SWork *param_1, const char *param_2, int param_3)
{
	AlMsgFontColorSet(0, 0xffffffff);
	FUN_0044e4c0(param_1->field_0x48, param_2, param_3, 0.0f, 0.0f, ScreenRaitoX, ScreenRaitoY, 0);
}

// FUNCTION: SADX 0x0046e970
static void FUN_0046e970(struct SWork *param_1, const char *param_2)
{
	FUN_0046e920(param_1, param_2, Language == 0);
}

// FUNCTION: SADX 0x0046e990
static void FUN_0046e990(struct SWork *param_1, int param_2)
{
	FUN_0046e970(param_1, (const char *)param_1->field_0x10 + param_1->field_0x10[param_2]);
}

// FUNCTION: SADX 0x0046e9a0
static void FUN_0046e9a0(struct SWork *param_1)
{
	AlMsgWinWaitCont(param_1->field_0x48);
}

// FUNCTION: SADX 0x0046e9b0
static void FUN_0046e9b0(struct SWork *param_1)
{
	AlMsgWinWaitClose(param_1->field_0x48);
}

// FUNCTION: SADX 0x0046e9c0
static int FUN_0046e9c0(struct SWork *param_1)
{
	return AlMsgWinGetStatus(param_1->field_0x48) == 0;
}

// FUNCTION: SADX 0x0046e9e0
static void FUN_0046e9e0(struct SWork *param_1)
{
	ALO_RingWinCreate(ScreenRaitoX * 640.0, ScreenRaitoY * 68.0, 0);
	param_1->field_0x4c = 0;
	param_1->field_0x50 = 30;
}

// FUNCTION: SADX 0x0046ea30
static void FUN_0046ea30(struct SWork *param_1)
{
	ALO_RingWinDelete();
}

// FUNCTION: SADX 0x0046ea40
static void FUN_0046ea40(struct SWork *param_1)
{
	param_1->field_0x4c = 1;
}

// FUNCTION: SADX 0x0046ea50
static void FUN_0046ea50(struct SWork *param_1)
{
	param_1->field_0x4c = 0;
}

// FUNCTION: SADX 0x0046ea70
static void FUN_0046ea70(long param_1)
{
	ALO_RingWinAdd(param_1);
}

// FUNCTION: SADX 0x0046ea80
static void FRingExec(struct SWork *w)
{
	if (w->field_0x4c)
	{
		if (--w->field_0x50 < 0)
		{
			w->field_0x50 = 0;
		}
	}
	else
	{
		if (++w->field_0x50 > 30)
		{
			w->field_0x50 = 30;
		}
	}
	ALO_RingWinSetPos(w->field_0x50 * w->field_0x50 / 4 + 608, 68.0f, 2);
}

// FUNCTION: SADX 0x0046eae0
static const char *FUN_0046eae0(struct SWork *param_1, const struct SAlItemInfo *param_2)
{
	const char *var1 = 0;

	if (param_2 != 0 && param_2->mName >= 0)
	{
		var1 = (const char *)param_1->field_0x54 + param_1->field_0x54[param_2->mName];
	}
	return var1;
}

// FUNCTION: SADX 0x0046eb00
static const char *FUN_0046eb00(struct SWork *param_1, const struct SAlItemInfo *param_2)
{
	const char *var1 = 0;

	if (param_2 != 0 && param_2->mExpl >= 0)
	{
		var1 = (const char *)param_1->field_0x54 + param_1->field_0x54[param_2->mExpl];
	}
	return var1;
}

// FUNCTION: SADX 0x0046eb20
static void FUN_0046eb20(struct SWork *param_1, int param_2)
{
	param_1->field_0x59 = 1;
	param_1->field_0x5b = 0;
	param_1->field_0x5a = param_2;
}

// FUNCTION: SADX 0x0046eb30
static void FItemDescStop(struct SWork *w)
{
	if (w->field_0x5b)
	{
		AlMsgWinDelete(&w->field_0x64);
		w->field_0x5b = 0;
	}
	w->field_0x59 = 0;
}

// FUNCTION: SADX 0x0046eb50
static void FUN_0046eb50(struct SWork *param_1)
{
	if (param_1->field_0x59)
	{
		FItemDescStop(param_1);
	}
}

// FUNCTION: SADX 0x0046eb60
static void FItemDescSet(struct SWork *w, struct SAlItem *item)
{
	w->field_0x5c.mCategory = item->mCategory;
	w->field_0x5c.mId = item->mId;
	w->field_0x60 = AlItemGetInfo(item);
	w->field_0x94 = 0;
	w->field_0x98 = 0;
	w->field_0x9c = 1.0f;
	w->field_0xa0 = 0.0f;
	if (w->field_0x5b)
	{
		AlMsgWinDelete(&w->field_0x64);
		w->field_0x5b = 0;
	}
	if (FUN_0046eb00(w, w->field_0x60) != 0)
	{
		AlMsgWinCreate(&w->field_0x64);
		AlMsgWinSetPos(&w->field_0x64, ScreenRaitoX * 352.0, ScreenRaitoY * 274.0, -1.0f);
		AlMsgWinSetSize(&w->field_0x64, ScreenRaitoX * 240.0, ScreenRaitoY * 50.0);
		AlMsgWinOpen(&w->field_0x64);
		AlMsgFontColorSet(0, 0xff);
		FUN_0044e4c0(&w->field_0x64, FUN_0046eb00(w, w->field_0x60), Language == 0, 0.0f, 0.0f, ScreenRaitoX, ScreenRaitoY, 0);
		w->field_0x5b = 1;
	}
}

// FUNCTION: SADX 0x0046f5b0
static void FItemDescExec(struct SWork *w)
{
	if (w->field_0x59)
	{
		if (per[0]->on & 0x200)
		{
			w->field_0x94 += per[0]->y1 << 8 >> 8;
			w->field_0x98 += per[0]->x1 << 8 >> 8;
			w->field_0x9c += (per[0]->l - per[0]->r << 8 >> 8) * 0.00013f;
			if (w->field_0x9c < 1.0f)
			{
				w->field_0x9c = 1.0f;
			}
			if (w->field_0x9c > 3.0f)
			{
				w->field_0x9c = 3.0f;
			}
		}
		else
		{
			w->field_0x94 = 0;
			w->field_0x98 += 0x100;
			w->field_0x9c = 1.0f;
		}
		switch (w->field_0x5c.mCategory)
		{
		case 2:
			w->field_0xa0 += 0.07f;
			if (w->field_0xa0 >= pMotionMinimalWait[w->field_0x5c.mId]->nbFrame)
			{
				w->field_0xa0 = 0.0f;
			}
			break;
		}
		if (w->field_0x5b)
		{
			AlMsgWinExec(&w->field_0x64);
		}
	}
}

// FUNCTION: SADX 0x0046f6e0
void __fastcall FUN_0046f6e0(int param_1)
{
	*(int *)param_1 = 0;
	*(int *)(param_1 + 4) = 0;
	*(int *)(param_1 + 8) = 0;
	*(int *)(param_1 + 0xc) = 0;
	*(int *)(param_1 + 0x10) = 0;
	*(int *)(param_1 + 0x14) = 0;
	*(int *)(param_1 + 0x18) = 0;
	*(int *)(param_1 + 0x1c) = 0;
}

// STUB: SADX 0x0046f700
void FUN_0046f700(int param_1, int param_2)
{
}

// FUNCTION: SADX 0x0046f9e0
void FUN_0046f9e0(int param_1, int param_2)
{
	gAlItemBuyList[gAlItemBuyNum].mCategory = param_1;
	gAlItemBuyList[gAlItemBuyNum].mId = param_2;
	gAlItemBuyNum++;
}

// FUNCTION: SADX 0x0046ff30
static void FBuyListSetItemDesc(struct SWork *w)
{
	FItemDescSet(w, &gAlItemBuyList[w->field_0xa8]);
	FUN_0046e7f0(w, FUN_0046eae0(w, w->field_0x60), w->field_0x60->mPriceBuy);
}

// FUNCTION: SADX 0x0046ff70
static void FUN_0046ff70(struct SWork *param_1)
{
	param_1->field_0xa4 = 1;
	param_1->field_0xa5 = 0;
	param_1->field_0xa8 = 0;
	param_1->field_0xac = 0;
	param_1->field_0xb0 = 0;
	FUN_0046eb20(param_1, 0);
	FBuyListSetItemDesc(param_1);
	FUN_0046e990(param_1, 16);
}

// FUNCTION: SADX 0x0046ffb0
static void FUN_0046ffb0(struct SWork *param_1)
{
	FItemDescStop(param_1);
	param_1->field_0xa4 = 0;
}

// FUNCTION: SADX 0x0046ffd0
static void FUN_0046ffd0(struct SWork *param_1)
{
	FUN_0046ffb0(param_1);
}

// FUNCTION: SADX 0x00470bc0
static void FUN_00470bc0(struct SAlItem *param_1)
{
	param_1->mCategory = AL_GetHoldingItemCategory();
	param_1->mId = AL_GetHoldingItemKind();
}

// FUNCTION: SADX 0x00470bd0
static void FSellListStart(struct SWork *w)
{
	FUN_0046eb20(w, 1);
	w->field_0xc0 = 1;
	w->field_0xc1 = 0;
	{
		struct SAlItem item;

		FUN_00470bc0(&item);
		FItemDescSet(w, &item);
		FUN_0046e7f0(w, FUN_0046eae0(w, w->field_0x60), w->field_0x60->mPriceSell);
	}
	FUN_0046e990(w, 10);
	FUN_0046e9a0(w);
}

// FUNCTION: SADX 0x00470c30
static void FSellListStop(struct SWork *w)
{
	FItemDescStop(w);
	w->field_0xc0 = 0;
	FreeTask(w->field_0xc4);
	w->field_0xc4 = 0;
	FreeTask(w->field_0xc8);
	w->field_0xc8 = 0;
}

// FUNCTION: SADX 0x00470c70
static void FUN_00470c70(struct SWork *param_1)
{
	if (param_1->field_0xc0)
	{
		FSellListStop(param_1);
	}
}

// FUNCTION: SADX 0x00470e10
static void FSellListExec(struct SWork *w)
{
	struct ALK_SWINDOW_TABLE swindow;
	char a[128];

	if (w->field_0xc0 == 0)
	{
		return;
	}
	switch (w->field_0xc1)
	{
	case 0:
		if (FUN_0046e9c0(w))
		{
			swindow.select_color = 0xffee6400;
			swindow.checkID = &w->field_0xc2;
			w->field_0xc2 = -1;
			w->field_0xc4 = ALK_SelectWindowCreate(w->field_0x0, 0, &kWinTable_SellListSelect[0], &swindow);
			w->field_0xc8 = ALK_SelectWindowCreate(w->field_0x0, 1, &kWinTable_SellListSelect[1], &swindow);
			AlMsgStrEmbed(a, (const char *)w->field_0x10 + w->field_0x10[25], w->field_0x30);
			FUN_0046e970(w, a);
			w->field_0xc1 = 1;
		}
		break;
	case 1:
		UNKNOWN_NO_CODE();
	default:
		if (per[0]->on & 0x200)
		{
			break;
		}
		if (w->field_0xc2 < 0)
		{
			w->field_0xc2 = 1;
		}
		if ((SWDATAE[0] & 0x10) && w->field_0xc2 == 1)
		{
			w->field_0xc2 = 0;
			dsPlay_oneshot(1, 0, 0, 0);
		}
		if ((SWDATAE[0] & 0x20) && w->field_0xc2 == 0)
		{
			w->field_0xc2 = 1;
			dsPlay_oneshot(1, 0, 0, 0);
		}
		if (IsSOCAVAPress(0, 0xc))
		{
			switch (w->field_0xc2)
			{
			case 0:
				AL_ClearItemSaveInfo((struct ITEM_SAVE_INFO *)AL_GetHoldingItemSaveInfo());
				AL_ClearHoldingItemInfo();
				FUN_0046ea70(w->field_0x60->mPriceSell);
				FUN_0046e990(w, 26);
				break;
			case 1:
				FUN_0046e990(w, 14);
				break;
			}
			w->field_0x4 = 12;
			dsPlay_oneshot(0x25f, 0, 0, 0);
		}
		else if (IsSOCAVAPress(0, 0x402))
		{
			FUN_0046e990(w, 14);
			w->field_0x4 = 12;
			dsPlay_oneshot(0x262, 0, 0, 0);
		}
		break;
	}
}

// FUNCTION: SADX 0x00471020
static void FUN_00471020(struct SWork *param_1)
{
	FUN_0046ffd0(param_1);
	FUN_00470c70(param_1);
	FUN_0046eb50(param_1);
	FUN_0046ea30(param_1);
	FUN_0046e8d0(param_1);
	FUN_0044c4b0((void *)param_1->field_0x54);
	FUN_0044c4b0((void *)param_1->field_0x10);
}

// FUNCTION: SADX 0x004710b0
void FExec(struct SWork *w)
{
	switch (w->field_0x4)
	{
	case 0:
		w->field_0x14 = 1;
		w->field_0x10 = AlMsgStrLoad("ChaoDX_Message_BlackMarket");
		w->field_0x54 = AlMsgStrLoad("ChaoDX_Message_Item");
		FUN_0046e810(w);
		FUN_0046e610(w);
		FUN_0046e780(w);
		FUN_0046e790(w);
		FUN_0046e7a0(w);
		FUN_0046e820(w);
		FUN_0046e9e0(w);
		FUN_0046e990(w, 3);
		FUN_0046e9a0(w);
		FUN_0046e990(w, 4);
		FUN_0046e9a0(w);
		FUN_0046e990(w, 5);
		w->field_0x4 = 2;
		w->field_0xcc = 0;
		break;
	case 2:
		w->field_0xa6 = 0;
		if (NextBuyListChangeTime <= ulGlobalTimer)
		{
			FBuyListUpdate();
			w->field_0xa6 = 1;
		}
		if (NextBuyListChangeTime <= ulGlobalTimer || NextBuyListChangeTime > ulGlobalTimer + 60 * 60 * 7)
		{
			NextBuyListChangeTime = ulGlobalTimer + 60 * 60 * 3 + (float)(rand() * 3.0517578125e-05) * (60 * 60 * 4);
		}
		w->field_0x4 = 3;
		break;
	case 3:
		if (FUN_0046e9c0(w))
		{
			struct task *var1 = ALK_BaseWindowCreate(w->field_0x0, &kBaseWindow, &kBaseButton);
			struct ALK_WINDOW_TABLE window = kSelectWindow;
			struct ALK_SWINDOW_TABLE swindow = kSelectSWindow;

			w->field_0x18 = var1;
			w->field_0x8 = -1;
			swindow.checkID = &w->field_0x8;
			w->field_0x1c = ALK_SelectWindowCreate(w->field_0x0, 0, &window, &swindow);
			window.posY += window.sizeY + 10.0;
			w->field_0x20 = ALK_SelectWindowCreate(w->field_0x0, 1, &window, &swindow);
			window.posY += window.sizeY + 10.0;
			w->field_0x24 = ALK_SelectWindowCreate(w->field_0x0, 2, &window, &swindow);
			w->field_0x28 = 1;
			w->field_0x4 = 4;
		}
		break;
	case 4:
		w->field_0x8 = 0;
		w->field_0x4 = 5;
		break;
	case 5:
		if (w->field_0x8 > 0 && (SWDATAE[0] & 0x10))
		{
			w->field_0x8--;
			dsPlay_oneshot(1, 0, 0, 0);
		}
		if (w->field_0x8 < 2 && (SWDATAE[0] & 0x20))
		{
			w->field_0x8++;
			dsPlay_oneshot(1, 0, 0, 0);
		}
		if (SWDATAE[0] & 0xc)
		{
			w->field_0x4 = 6;
			dsPlay_oneshot(0x25f, 0, 0, 0);
		}
		else if (SWDATAE[0] & 2)
		{
			if (w->field_0x8 == 2)
			{
				w->field_0x4 = 6;
			}
			else
			{
				w->field_0x8 = 2;
			}
			dsPlay_oneshot(0x262, 0, 0, 0);
		}
		break;
	case 6:
		FreeTask(w->field_0x18);
		FreeTask(w->field_0x1c);
		FreeTask(w->field_0x20);
		FreeTask(w->field_0x24);
		w->field_0x28 = 0;
		switch (w->field_0x8)
		{
		case 0:
			w->field_0x4 = gAlItemBuyNum != 0 ? 7 : 3;
			break;
		case 1:
			if (AL_GetHoldingItemCategory() < 0)
			{
				FUN_0046e990(w, 6);
				FUN_0046e9a0(w);
				FUN_0046e990(w, 7);
				FUN_0046e9b0(w);
				w->field_0x4 = 3;
			}
			else
			{
				w->field_0x4 = 10;
			}
			break;
		case 2:
			if (FUN_0046e5a0() < 130 && w->field_0xa6)
			{
				FUN_0046e990(w, 8);
				FUN_0046e9a0(w);
				if (*((const char *)w->field_0x10 + w->field_0x10[9]) != 0)
				{
					FUN_0046e990(w, 9);
					FUN_0046e9a0(w);
				}
			}
			FUN_0046e990(w, 15);
			FUN_0046e9b0(w);
			w->field_0x4 = 14;
			break;
		}
		break;
	case 7:
		FUN_0046e7b0(w);
		FUN_0046ea40(w);
		FUN_0046ff70(w);
		FUN_0046e600(w, 0x40);
		w->field_0x4 = 8;
		break;
	case 9:
		FUN_0046ffb0(w);
		FUN_0046ea50(w);
		FUN_0046e7c0(w);
		FUN_0046e600(w, 0);
		w->field_0x4 = 3;
		break;
	case 10:
	{
		struct SAlItem local_84;
		const struct SAlItemInfo *var1;

		FUN_00470bc0(&local_84);
		var1 = AlItemGetInfo(&local_84);
		if (var1 != 0 && var1->mPriceSell > 0)
		{
			FUN_0046e7d0(w);
			FUN_0046ea40(w);
			FSellListStart(w);
			w->field_0x4 = 11;
		}
		else
		{
			FUN_0046eb20(w, 1);
			FItemDescSet(w, &local_84);
			FUN_0046e810(w);
			FUN_0046e990(w, 24);
			FUN_0046e9b0(w);
			w->field_0x4 = 13;
		}
		break;
	}
	case 12:
		FSellListStop(w);
		FUN_0046ea50(w);
		FUN_0046e7e0(w);
		w->field_0x4 = 3;
		break;
	case 13:
		if (FUN_0046e9c0(w))
		{
			FItemDescStop(w);
			w->field_0x4 = 3;
		}
		break;
	case 14:
		if (FUN_0046e9c0(w))
		{
			w->field_0x14 = 0;
			w->field_0x4 = 15;
		}
		break;
	}
	FUN_0046e620(w);
	FRingExec(w);
	FUN_0046e910(w);
	FItemDescExec(w);
	FBuyListExec(w);
	FSellListExec(w);
}

// FUNCTION: SADX 0x00471630
void AlgKinderBlDest(struct task *tp)
{
	struct SWork *var1 = (struct SWork *)tp->awp;

	FUN_00471020(var1);
	Free(var1);
	tp->awp = 0;
}

// FUNCTION: SADX 0x00471aa0
long AL_BlackmarketMenuOver(struct task *tp)
{
	if (tp->awp != 0 && tp->awp->work.ul[1] == 0xf)
	{
		return 1;
	}
	return 0;
}
