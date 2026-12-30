#include "decls.h"
#include "../advertise.h"
extern int DAT_05b422ec;
extern Magic::RenderCore::Texture *MenuBackTex;
extern Magic::RenderCore::Texture *ExitTipsTex;
extern Magic::RenderCore::Texture *MenuTipsTex;

// DIFF: frame: the original frame has 40 more bytes; their source is unknown.
// FUNCTION: SADX 0x004b0aa0
void LoadGameDDS()
{
	if (!ExitTipsTex)
	{
		SOCFileStream local_1a4;

		if (local_1a4.ReadFile("system\\Tips_DDS\\BackTips.dds"))
		{
			ExitTipsTex = new Magic::RenderCore::Texture;
			ExitTipsTex->Load(local_1a4.GetBuffer(), 1, local_1a4.GetSize(), 0, 1, 0);
		}
	}
	if (!MenuBackTex)
	{
		SOCFileStream local_1ac;

		if (!FUN_0040ae00())
		{
			if (local_1ac.ReadFile("system\\DC\\AVA_TITLE_BACK2_E.dds"))
			{
				MenuBackTex = new Magic::RenderCore::Texture;
				MenuBackTex->Load(local_1ac.GetBuffer(), 1, local_1ac.GetSize(), 0, 1, 0);
			}
		}
		else
		{
			MenuBackTex = 0;
		}
	}
	if (!MenuTipsTex)
	{
		SOCFileStream local_1b4;

		switch (DAT_05b42a90)
		{
		case 5:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips_I.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		case 4:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips_G.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		case 3:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips_S.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		case 2:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips_F.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		case 0:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips_J.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		default:
			if (local_1b4.ReadFile("system\\Tips_DDS\\Tips.dds"))
			{
				MenuTipsTex = new Magic::RenderCore::Texture;
				MenuTipsTex->Load(local_1b4.GetBuffer(), 1, local_1b4.GetSize(), 0, 1, 0);
			}
			break;
		}
	}
	static int DAT_05b422ec = Language;
	if (!ButtonTex)
	{
		SOCFileStream local_1bc;

		switch (DAT_05b42a90)
		{
		case 5:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button_it.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button_it", DAT_05b42a90);
			}
			break;
		case 4:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button_de.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button_de", DAT_05b42a90);
			}
			break;
		case 3:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button_es.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button_es", DAT_05b42a90);
			}
			break;
		case 2:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button_fr.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button_fr", DAT_05b42a90);
			}
			break;
		case 0:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button_J.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button_it", DAT_05b42a90);
			}
			break;
		default:
			if (local_1bc.ReadFile("system\\Tips_DDS\\Button.dds"))
			{
				ButtonTex = new Magic::RenderCore::Texture;
				ButtonTex->Load(local_1bc.GetBuffer(), 1, local_1bc.GetSize(), 0, 1, 0);
				FUN_004b23e0(&ButtonTex, local_1bc.GetBuffer(), local_1bc.GetSize(), "system_Tips_DDS_Button", DAT_05b42a90);
			}
			break;
		}
	}
}
