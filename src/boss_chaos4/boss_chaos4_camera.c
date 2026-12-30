#include "decls.h"
void chaos4_camera(struct _OBJ_CAMERAPARAM *pParam);
extern long water_angle_y;
void start_demo_camera_water(struct _OBJ_CAMERAPARAM *pParam);
extern float offset_y;
void start_demo_camera(struct _OBJ_CAMERAPARAM *pParam);
void CameraSetEventCameraFunc(void (*fnCamera)(struct _OBJ_CAMERAPARAM *), unsigned char ucAdjustType, signed char scCameraDirect);
extern int loop_count;
extern struct NJS_TEXLIST texlist_chaos4_object;
extern struct obj object_c4_s_sora_hare_s_sora_hare[];
extern struct NJS_POINT3 *look_pos;

// FUNCTION: SADX 0x006ee2b0
void Chaos4CameraLookMe(struct NJS_POINT3 *pos)
{
	look_pos = pos;
}

// STUB: SADX 0x006ee2c0
void chaos4_camera_angle_y_adjust()
{
}

// FUNCTION: SADX 0x006ee390
void Dsp_Air()
{
	if (loop_count == 0)
	{
		___njSetTexture(&texlist_chaos4_object);
		Tmit_MaterialInit();
		njPushMatrix(0);
		___dsDrawObject(object_c4_s_sora_hare_s_sora_hare);
		njPopMatrix(1);
	}
}

// STUB: SADX 0x006ee590
void start_demo_camera(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x006ee630
void start_demo_camera_water(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x006ee8e0
void Chaos4StartDemoCameraSet()
{
	offset_y = 0.0f;
	CameraSetEventCameraFunc(start_demo_camera, 0, 2);
}

// FUNCTION: SADX 0x006ee900
void Chaos4StartDemoCameraSet2()
{
	water_angle_y = 0x1555;
	CameraSetEventCameraFunc(start_demo_camera_water, 0, 2);
}

// STUB: SADX 0x006eeac0
void chaos4_camera(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x006eeb40
void Chaos4_CameraTestSet(struct NJS_POINT3 *cam_int_pos)
{
}
