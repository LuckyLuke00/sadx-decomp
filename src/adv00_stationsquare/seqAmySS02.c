#include "decls.h"

// FUNCTION: SADX 0x00680420
void mainAmySS02(int seqno)
{
	switch (seqno)
	{
		case 0:
			if (SeqCheckStage(0x1a, 3))
			{
				SeqEvent(0x6d);
				SeqNext();
				return;
			}
			break;
		case 1:
			SeqSetFlag(0x146);
			SeqSetFlag(0x147);
			SeqSetFlag(0x14d);
			SeqSetFlag(0x153);
			SeqSave();
			SeqNext();
			return;
		case 2:
			SetEntranceNumber(0);
			SeqChangeStage(0x21, 0);
			SeqEndSection();
			SeqNext();
			return;
	}
}
