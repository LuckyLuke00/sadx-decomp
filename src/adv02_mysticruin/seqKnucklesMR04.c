#include "decls.h"
extern unsigned char seqVars[512];
extern long movie_num;

// FUNCTION: SADX 0x006aa4e0
void mainKnucklesMR04(int seqno)
{
	switch (seqno)
	{
	case 0:
		if (SeqCheckStage(0x21, 1))
		{
			SeqEvent(0x9d);
			SeqNext();
			return;
		}
		break;
	case 1:
		movie_num = (seqVars[74] != 0) - 1 & 3;
		ChangeStageWithFadeOut(0x21, 1);
		SetChangeGameMode(1);
		SeqEndSection();
		SeqNext();
		return;
	}
}
