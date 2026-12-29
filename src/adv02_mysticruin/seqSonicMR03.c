#include "decls.h"
extern struct SEQUENCE *pCurSequence;

// FUNCTION: SADX 0x006aafb0
void mainSonicMR03(int seqno)
{
	switch (seqno)
	{
	case 0:
		pCurSequence->emerald = 2;
		SeqSave();
		SeqNext();
		break;
	case 1:
		if (SeqCheckStage(0x21, 0))
		{
			SeqSetFlag(0x9a);
			SeqNext();
		}
		break;
	case 2:
		SeqEvent(0x16);
		SeqNext();
		break;
	case 3:
		if (SeqCheckStage(0x21, 1) && SeqCheckNextStage(5, 0))
		{
			SeqEndSection();
			SeqNext();
		}
		break;
	}
}
