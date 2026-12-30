#include "decls.h"
extern unsigned char AvaLoadingMode;
extern struct GH_FONT_INFO StaffRollFontInfo[];

// FUNCTION: SADX 0x0059bc90
void AvaExitDispLoading()
{
	if (AvaLoadingMode == 1)
	{
		ghReleaseFontTexture(StaffRollFontInfo);
	}
	AvaLoadingMode = 0;
}
