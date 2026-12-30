#include "decls.h"
extern float (*bubble_matrix)[16];
extern float bubble_set_num_ofs;

// STUB: SADX 0x008c67b0
void CreateBubble()
{
}

// STUB: SADX 0x008c6970
void DisplayBubble()
{
}

// STUB: SADX 0x008c6aa0
void setChaosBubble(struct taskwk *twp, struct chaoswk *cwp, struct BUBBLE_DATA *tbl)
{
}

// FUNCTION: SADX 0x008c6ba0
void deleteBubbleChaos()
{
	Free(bubble_matrix);
}

// FUNCTION: SADX 0x008c6bc0
void ChaosBubbleAdd(float num)
{
	bubble_set_num_ofs = num;
}
