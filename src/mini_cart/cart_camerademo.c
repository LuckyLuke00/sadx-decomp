#include "decls.h"
extern struct NJS_POINT3 DAT_060e0178;
extern short ssActNumber;
extern long data_ele[6];
extern struct NJS_POINT3 (*CartCamDemoLine)[20][2];
extern struct CAM_ANYPARAM CamAnyParam;
extern long Cart_demo_flag;
long CartRacePrepareRace();

// FUNCTION: SADX 0x007e4f80
void cartCameraDemoCheckrer(struct task *tp)
{
	if (Cart_demo_flag == 0)
	{
		FreeTask(tp);
		CartRacePrepareRace();
	}
}

// FUNCTION: SADX 0x007e4fa0
void SetCartCameraDemo()
{
	short var1 = ssActNumber;
	int var2 = var1 & 0xff;
	CreateElementalTask(2, 3, cartCameraDemoCheckrer);
	CameraSetEventCamera(0x31, 0);
	long var3 = OpenCartSplineData(CartCamDemoLine[var2], data_ele[var2]);
	Cart_demo_flag = 1;
	CamAnyParam.camAnyTmpSint32[0] = (long)&DAT_060e0178;
	CamAnyParam.camAnyTmpSint32[1] = var3 - 0x3c;
}
