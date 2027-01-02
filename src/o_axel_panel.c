#include "decls.h"

extern "C" double ceil(double param_1);
extern int DAT_05a7fb88;

// FUNCTION: SADX 0x008be3b0
void ObjectAxelPanel(struct task *tp)
{
	struct NJS_POINT3 v;
	struct Angle3 local_1cp;
	signed char local_9h;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		UNKNOWN_NO_CODE();
	}
	else if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x140005, "SCL_X IS FOR SPEED.");
		njPrintC(0x140006, "IF 0.0F OR LOWER,");
		njPrintC(0x140007, "IT'S ");
		njPrintF(0x190007, 14.0f, 2);
		njPrintC(0x210007, ".");
		njPrintC(0x140008, "SCL_Y IS FOR DISABLE TIME.");
		njPrintC(0x140009, "IF 0.0F OR LOWER,");
		njPrintC(0x14000a, "IT'S ");
		njPrintF(0x19000a, 60.0f, 2);
		njPrintC(0x21000a, ".");
		local_8g->counter.l = (unsigned long)&DAT_05a7fb88;
		dispAxelPanel(tp);
	}
	else
	{
		switch (local_8g->mode)
		{
		case 0:
			local_8g->mode = 1;
			local_8g->smode = 0xd;
			local_8g->counter.l = (unsigned long)&DAT_05a7fb88;
			tp->dest = FUN_0049e8b0;
			tp->disp = dispAxelPanel;
			CCL_Init(tp, cci_gap, 1, 4);
			if (local_8g->scl.x <= 0.0f)
			{
				local_8g->scl.x = 14.0f;
			}
			if (local_8g->scl.y <= 0.0f)
			{
				local_8g->scl.y = 60.0f;
			}
			break;
		case 1:
			dispAxelPanel(tp);
			if (local_8g->value.l > 0)
			{
				local_8g->value.l--;
			}
			if (FUN_004c39c0(tp) == 0)
			{
				if ((local_8g->cwp->flag & 1) != 0 && local_8g->cwp->hit_cwp->id == 0)
				{
					local_9h = local_8g->cwp->hit_cwp->mytask->twp->counter.b[0];
					if ((playertwp[local_9h]->flag & 1) != 0 && (local_8g->value.l == 0 || local_8g->smode != local_9h))
					{
						v.x = 0.0f;
						v.y = 0.0f;
						v.z = 0.0f;
						v.x = local_8g->scl.x;
						local_1cp.x = local_8g->ang.x;
						local_1cp.y = local_8g->ang.y;
						local_1cp.z = local_8g->ang.z;
						local_8g->value.l = (long)(float)ceil(local_8g->scl.y);
						SetVelocityAndRotationAndNoconTimeP((unsigned char)local_9h, &v, &local_1cp.x, local_8g->value.l);
						dsPlay_oneshot(0x2e2, 0, 0, 0);
						VibShot(local_9h, 4);
						local_8g->smode = local_9h;
						if (playertwp[local_9h]->counter.b[1] == 6)
						{
							SetE102DashPanelAccel(local_9h);
						}
					}
				}
				EntryColliList(local_8g);
			}
		}
	}
}

// FUNCTION: SADX 0x008be700
void dispAxelPanel(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (dsCheckViewV(&local_8->pos, 30.0f) == 0)
	{
		return;
	}
	if (loop_count == 0)
	{
		SetRegularTexture();
		njPushMatrix(0);
		njTranslateV(0, &local_8->pos);
		if (local_8->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_8->ang.z);
		}
		if (local_8->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8->ang.x);
		}
		UNKNOWN_ROTATE_Y_MACRO(0, local_8->ang.y + 0x8000);
		FUN_004a88c0((struct NJS_ACTION *)local_8->counter.l, (local_8->timer.f));
		njPopMatrix(1);
	}
	if (FUN_004c39c0(tp) == 0 && ChkPause() == 0)
	{
		if ((local_8->timer.f += 1.0f) >= (unsigned int)*(int *)((char *)*(int *)((char *)local_8->counter.l + 4) + 4))
		{
			local_8->timer.f = 0.0f;
		}
	}
}
