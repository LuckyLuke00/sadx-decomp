#include "decls.h"
extern struct obj g_TailsObj;
extern struct obj *g_TailsOrgObj_p;
extern struct obj _object_tr1_s_t1_body_s_t1_body[1];
extern struct obj g_SonicObj;
extern struct obj *g_SonicOrgObj_p;

// FUNCTION: SADX 0x0079bb60
void FUN_0079bb60(void)
{
	((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling->sibling = &g_SonicObj;
}

// FUNCTION: SADX 0x0079bb80
void FUN_0079bb80(void)
{
	((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling->sibling = (struct obj *)g_SonicOrgObj_p;
}

// FUNCTION: SADX 0x0079bba0
void FUN_0079bba0()
{
	g_TailsObj.model = 0;
	g_TailsObj.child = ((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling->child;
	g_TailsObj.sibling = ((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling->sibling;
	g_TailsOrgObj_p = ((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling;
	((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling = &g_TailsObj;
}

// FUNCTION: SADX 0x0079bbf0
void FUN_0079bbf0(void)
{
	((struct obj *)_object_tr1_s_t1_body_s_t1_body[0].child)->sibling->sibling = g_TailsOrgObj_p;
}
