#include "decls.h"
void ___dsDrawObject(struct obj *obj);
long SetObjectTexture();
extern int loop_count;
extern struct obj **___ADV01C_OBJECTS;

// FUNCTION: SADX 0x0069f1f0
void ContainerDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	SetObjectTexture();
	___dsDrawObject(*(struct obj **)((char *)___ADV01C_OBJECTS + 0x50));
	njPopMatrix(1);
}

// STUB: SADX 0x0069f240
void ObjectECBoosterContainer(struct task *tp)
{
}
