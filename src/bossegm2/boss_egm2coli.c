#include "decls.h"

// GLOBAL: SADX 0x027dbbd0
static struct CCL_INFO colli_info[20];

extern struct NJS_POINT3 coli_pos[1];
extern float base_matrix[16];

// FUNCTION: SADX 0x006c9a30
void Egm2ColisionInit(struct task *tp)
{
	CCL_Init(tp, (struct CCL_INFO *)&colli_info, 0x14, 3);
	SET_COLLI_RANGE(tp->twp->cwp, 150.0);
}

// FUNCTION: SADX 0x006c9b50
float (*Egm2BaseMatrix())[16]
{
	return &base_matrix;
}

// FUNCTION: SADX 0x006c9d00
struct NJS_POINT3 *Egm2CollisionPos(unsigned char no)
{
	return &coli_pos[no];
}
