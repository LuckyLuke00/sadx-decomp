#include "decls.h"
void SeqSetFlag(long no);

// FUNCTION: SADX 0x006aae80
void initSonicMR05()
{
	SeqSetTime(1);
}

// FUNCTION: SADX 0x006aae90
void mainSonicMR05(int seqno)
{
	switch (seqno)
	{
		case 0:
			SeqSetFlag(0x9d);
			SeqNext();
			return;
		case 1:
			if (SeqCheckStage(0x21, 2))
			{
				SeqEvent(0x23);
				SeqNext();
				return;
			}
			break;
		case 2:
			SeqSave();
			SeqNext();
			return;
		case 3:
			if (SeqCheckNextStage(0xa, 0))
			{
				SeqEndSection();
				SeqNext();
				return;
			}
			break;
	}
}
