#pragma once

// FUNCTION: SADX 0x00494750
inline void calcvsyncsyoriochi()
{
	if (vsync_syoriOchiTaisakuFlgRq != 0)
	{
		gu32loop_count = loop_count = (vsync_syoriOchi / vsync_const + 1) * loop_const;
	}
	else
	{
		loop_count = 0;
		gu32loop_count = 1;
	}
	if (loop_count > 6 && GB_demomode == 0)
	{
		loop_count = 6;
		gu32loop_count = 6;
	}
}
