#include "decls.h"
extern struct ripple_source rs_buf[];

// FUNCTION: SADX 0x008018f0
void CreateRippleSource25(struct task *tp, float pp_x, float pp_z, float start_rad, float end_rad, float scl)
{
	struct taskwk *var1 = tp->twp;
	int var2 = (int)var1->counter.l;
	if ((unsigned)var2 < 0x1e)
	{
		var1->counter.l = var2 + 1;
		struct ripple_source *var3 = &rs_buf[var2];
		var3->sx = pp_x;
		var3->sz = pp_z;
		var3->scl = scl;
		var3->rad = start_rad * 436.90668f;
		var3->rad0 = end_rad * 436.90668f;
		var3->count = 200.0f;
	}
}
