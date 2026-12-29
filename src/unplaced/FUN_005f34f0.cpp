#include "decls.h"
#include "../advertise.h"
#include <stdlib.h>
#include <string.h>

// FUNCTION: SADX 0x005f37e0
void FUN_005f37e0(struct TitleMenuWk *wkp)
{
	signed char cs[5];
	signed char local_5i = 0;
	signed char local_cj[3];
	cs[local_5i] = -1;
	switch (wkp->SubMode)
	{
	case 0:
		wkp->SubMode = (TitleMenuSbMdEnum)1;
	case 1:
		if (Magic::Base::App::Get("NextMode"))
		{
		if (FUN_00405f00()->GetActiveController()->IsPress(FUN_00405f00()->GetEnterButtonAssign()) ||
			 FUN_00405f00()->GetActiveController()->IsPress(SOCController::BTN_START))
		{
			if ((int)Magic::Base::App::Get("NextMode") == -1)
				exit(1);
			if ((int)Magic::Base::App::Get("NextMode") == 1)
				CharSelAdvaModeProcedure((AdvaModeEnum)8);
			else
				CmnAdvaModeProcedure((AdvaModeEnum)(int)Magic::Base::App::Get("NextMode"));
			wkp->SubMode = (TitleMenuSbMdEnum)6;
		}
		}
		if (Magic::Base::App::Get("PreMode") && FUN_00405f00()->GetActiveController()->IsPress(FUN_00405f00()->FUN_00424a80()))
		{
			CmnAdvaModeProcedure((AdvaModeEnum)(int)Magic::Base::App::Get("PreMode"));
			wkp->SubMode = (TitleMenuSbMdEnum)6;
		}
		if (GetStatAdvaBGM() == 5)
		{
			if (GetDialogNoKeyTime() >= 480)
			{
				SaveData[0].lastPlayer = 0;
				AvaExtractFile();
				SAVDAT = SaveData[0];
				wkp->SubMode = (TitleMenuSbMdEnum)3;
			}
		}
		else
			SetDialogNoKeyTime(0);
		break;
	case 2:
	{
		signed char local_19 = GetDialogStat();
		if (local_19 >= 0)
		{
			switch (local_19)
			{
			case 0:
				CharSelAdvaModeProcedure((AdvaModeEnum)3);
				DAT_05cd14e1 = 0;
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			case 1:
				CharSelAdvaModeProcedure((AdvaModeEnum)9);
				DAT_05cd14e1 = 1;
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			case 2:
				CmnAdvaModeProcedure(wkp->NextModeSub);
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			default:
				wkp->SubMode = (TitleMenuSbMdEnum)5;
				break;
			}
		}
		else if (GetStatAdvaBGM() == 5)
		{
			if (GetDialogNoKeyTime() >= 480)
				wkp->SubMode = (TitleMenuSbMdEnum)3;
		}
		else
			SetDialogNoKeyTime(0);
		break;
	}
	case 3:
		if (CloseDialog())
		{
			wkp->Cnt = 0;
			wkp->SubMode = (TitleMenuSbMdEnum)4;
		}
		break;
	case 4:
		if (wkp->Cnt++ >= 20)
		{
			*(int *)((char *)SeqTp->awp + 0x10) = 107;
			CmnAdvaModeProcedure((AdvaModeEnum)0);
			wkp->SubMode = (TitleMenuSbMdEnum)6;
		}
		break;
	case 5:
		if (AvaGetPutiEnable())
			AdvaOpenDialogCsrLet((DiaTypeEnum)3, (signed char)wkp->SelMenu, cs);
		else
			AdvaOpenDialogCsrLet((DiaTypeEnum)3, (signed char)wkp->SelMenu, cs);
		wkp->SubMode = (TitleMenuSbMdEnum)1;
		break;
	}
}

