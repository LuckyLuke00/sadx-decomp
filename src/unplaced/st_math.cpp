#include "decls.h"
#include "../advertise.h"
extern class SOCRender *g_pSOCRender;

// GLOBAL: SADX 0x01c6e760
float _st_d3d_unitmatrix_[16] = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};

// STUB: SADX 0x0042b570
void stSetMatrixLocalToCamera(void)
{
}

// FUNCTION: SADX 0x0042b590
void stResetMatrix(void)
{
	g_pSOCRender->SetWorldMatrix(_st_d3d_unitmatrix_);
}
