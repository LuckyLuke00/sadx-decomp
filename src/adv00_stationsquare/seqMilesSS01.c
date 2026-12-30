#include "decls.h"
extern short ssStageNumber;
extern short ssActNumber;

// FUNCTION: SADX 0x00680ae0
void mainMilesSS01(int seqno)
{
	switch (seqno)
	{
	case 0:
		if (((ssStageNumber << 8) | ssActNumber) == 0x1a03)
		{
			SeqEvent(0x30);
			SeqNext();
			return;
		}
		break;
	case 1:
		SeqChangeStage(1, 1);
		SeqSetFlag(0xc1);
		SeqSetFlag(0xca);
		SeqSetFlag(0xdc);
		SeqSetFlag(0x53);
		SeqNext();
		return;
	case 2:
		if (SeqCheckClearAction(1) && SeqCheckStage(0x1a, 4))
		{
			SeqEvent(0x32);
			SeqNext();
			return;
		}
		break;
	case 3:
		SeqCheckNextStage(0x21, 0);
		SeqEndSection();
		SeqNext();
		return;
	}
}
