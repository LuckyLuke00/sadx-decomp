#include "decls.h"

// GLOBAL: SADX 0x031e2aa0
static struct cloud_scroll main_cloud;

// GLOBAL: SADX 0x031e2ad0
static struct cloud_scroll main_cloud2;

extern struct task *CEcCloud_gP;
extern struct cloudtbl *main_cloudtbl;
extern struct cloudtbl *main_cloudtbl2;

// STUB: SADX 0x007dcb80
void SetCloudScroll(struct cloud_scroll *scroll)
{
}

// FUNCTION: SADX 0x007dd000
void CEcCloud_Stop()
{
	if (CEcCloud_gP != 0)
	{
		FreeTask(CEcCloud_gP);
		CEcCloud_gP = 0;
		Free(main_cloudtbl);
		Free(main_cloudtbl2);
	}
}

// FUNCTION: SADX 0x007dd190
void CEcCloud_Start(float scale, int num)
{
	if (CEcCloud_gP == 0)
	{
		CEcCloud_gP = CreateElementalTask(2, 5, EggCarrierCloud);
		base_scale = scale;
		main_cloudnum = num;
		main_cloudtbl = (struct cloudtbl *)MAlloc(num * 0x2c);
		main_cloud.tbl = (struct cloudtbl *)main_cloudtbl;
		main_cloud.numtbl = main_cloudnum;
		main_cloudtbl2 = (struct cloudtbl *)MAlloc(main_cloudnum * sizeof(struct cloudtbl));
		main_cloud2.tbl = (struct cloudtbl *)main_cloudtbl2;
		main_cloud2.numtbl = main_cloudnum;
	}
}
