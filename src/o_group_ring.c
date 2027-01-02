#include "decls.h"

// FUNCTION: SADX 0x008c9620
void ObjectGroupRing(struct task *tp)
{
	int local_4c;
	struct NJS_POINT3 local_48g;
	struct Angle3 local_3ci;
	struct task *local_30;
	struct taskwk *local_2cj;
	signed char local_25;
	int local_24s;
	struct NJS_POINT3 local_20h;
	struct Angle3 local_14m;

	local_2cj = tp->twp;
	local_14m.x = 0;
	local_14m.y = 0;
	local_14m.z = 0;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	switch (local_2cj->mode)
	{
	case 0:
		tp->dest = (void (*)( task *))FUN_008b9f60;
		for (local_24s = 0; local_24s < (int)local_2cj->scl.x + 1; local_24s++)
		{
			switch ((int)local_2cj->scl.z)
			{
			case 0:
				FUN_008c9ae0(&local_20h, local_2cj, local_24s);
				break;
			case 1:
				if (local_24s == 0)
				{
					continue;
				}
				FUN_008c9c00(&local_20h, local_2cj, local_24s);
			}
			if (FUN_004c39c0(tp) != 0)
			{
				FUN_008c9960(&local_20h, &local_14m);
			}
			if (FUN_004c39c0(tp) == 0)
			{
				local_25 = GetUserFlag(tp);
				if ((local_25 & 1 << local_24s) == 0)
				{
					local_30 = CreateChildTask(2, Ring, tp);
					if (local_30 != 0)
					{
						local_30->twp->timer.b[0] = 1 << local_24s;
						local_30->twp->pos.x = local_20h.x;
						local_30->twp->pos.y = local_20h.y;
						local_30->twp->pos.z = local_20h.z;
						local_30->twp->ang.x = local_14m.x;
						local_30->twp->ang.y = local_14m.y;
						local_30->twp->ang.z = local_14m.z;
					}
				}
			}
		}
		if (FUN_004c39c0(tp) == 0)
		{
			local_2cj->mode = 1;
		}
		if (FUN_004c39c0(tp) != 0)
		{
			njPrintC(0x110013, "<- NUM MAX 7");
			njPrintC(0x110014, "<- DISTANCE");
			njPrintC(0x110015, "<-PATTERN 0:RETU 1:CIRCLE");
		}
		return;
	case 1:
		if (FUN_004c39c0(tp) == 0)
		{
			LoopTaskC(tp);
			if (FUN_008c9a60(tp))
			{
				UNKNOWN_NO_CODE();
			}
			if (!FUN_008c9a00(tp))
			{
				local_2cj->mode = 3;
			}
		}
		if (FUN_004c39c0(tp) != 0)
		{
			local_3ci.x = 0;
			local_3ci.y = 0;
			local_3ci.z = 0;
			for (local_4c = 0; local_4c < (int)local_2cj->scl.x + 1; local_4c++)
			{
				switch ((int)local_2cj->scl.z)
				{
				case 0:
					FUN_008c9ae0(&local_48g, local_2cj, local_4c);
					break;
				case 1:
					if (local_4c == 0)
					{
						continue;
					}
					FUN_008c9c00(&local_48g, local_2cj, local_4c);
				}
				FUN_008c9960(&local_48g, &local_3ci);
			}
		}
		break;
	case 3:
		local_2cj->mode = 4;
		return;
	case 4:
		FreeTask(tp);
	}
}
