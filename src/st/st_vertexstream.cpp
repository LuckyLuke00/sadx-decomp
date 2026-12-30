#include "decls.h"
#include "../advertise.h"
void *_SOCMalloc(unsigned int param_1, const char *param_2, int param_3);
void _SOCFree(void *param_1, const char *param_2, int param_3);
int SOCGetVertexSize(int param_1);
class Magic::RenderCore::InputLayout *SOCGetInputLayout(int param_1);
extern class Magic::RenderCore::RenderDevice *g_pRenderDevice;

struct FUN_00433e60_0
{
	unsigned int field_0x0;
	unsigned int field_0x4;
	unsigned long field_0x8;
	int field_0xc;
};

struct _sSTVERTEXSTREAM
{
	Magic::RenderCore::VertexBuffer *field_0x0;
	unsigned int field_0x4;
	unsigned int field_0x8;
	unsigned int field_0xc;
	unsigned long field_0x10;
	FUN_00433e60_0 *field_0x14;
	int field_0x18;
	const char *field_0x1c;
	int field_0x20;
};

// GLOBAL: SADX 0x00956e50
static const int DAT_00956e50[4] = { 0, 0, 1, 2 };

// FUNCTION: SADX 0x00433e60
void stVSCreate(struct _sSTVERTEXSTREAM *param_1, unsigned int param_2, unsigned int param_3, unsigned long param_4, const char *param_5)
{
	unsigned int var1;

	if (param_1 != 0)
	{
		param_2 *= 2;
		param_1->field_0x4 = param_2 * param_3;
		param_1->field_0x8 = param_1->field_0x4;
		param_1->field_0xc = param_3;
		param_1->field_0x10 = param_4;
		param_1->field_0x0 = new Magic::RenderCore::VertexBuffer();
		param_1->field_0x0->Load(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP, 0, param_2, SOCGetVertexSize(param_4), 0);
		param_1->field_0x14 = (FUN_00433e60_0 *)_SOCMalloc(param_2 * sizeof(FUN_00433e60_0), "..\\src\\st\\st_vertexstream.cpp", 51);
		param_1->field_0x18 = 0;
		for (var1 = 0; var1 != param_2; var1++)
		{
			param_1->field_0x14[var1].field_0x0 = 0;
			param_1->field_0x14[var1].field_0x4 = 0;
		}
		param_1->field_0x1c = param_5;
		param_1->field_0x20 = 0;
	}
}

// FUNCTION: SADX 0x00433f40
void stVSRelease(struct _sSTVERTEXSTREAM *param_1)
{
	if (param_1 != 0)
	{
		if (param_1->field_0x0 != 0)
		{
			delete param_1->field_0x0;
			param_1->field_0x0 = 0;
		}
		if (param_1->field_0x14 != 0)
		{
			_SOCFree(param_1->field_0x14, "..\\src\\st\\st_vertexstream.cpp", 91);
			param_1->field_0x14 = 0;
		}
	}
}

// FUNCTION: SADX 0x00433f80
void stVSReady(struct _sSTVERTEXSTREAM *param_1)
{
	g_pSOCRender->SetFVF(param_1->field_0x10);
}

// FUNCTION: SADX 0x00433fa0
void *stVSLock(struct _sSTVERTEXSTREAM *param_1, unsigned int param_2, unsigned long param_3)
{
	void *local_8 = 0;
	unsigned int var1 = param_1->field_0x8;
	unsigned int var2 = param_1->field_0x4;
	unsigned int var3 = param_1->field_0xc;
	unsigned int var4 = var3 * param_2;
	int var5 = var4 < var1 ? 3 : 1;
	if (var4 >= var1)
	{
		var1 = var2;
	}
	unsigned int local_c = var2 - var1;
	param_1->field_0x8 = var1 - var4;
	FUN_00433e60_0 *var6 = &param_1->field_0x14[param_1->field_0x18];
	var6->field_0x0 = local_c / var3;
	var6->field_0x4 = param_2 - 2;
	var6->field_0x8 = param_3;
	param_1->field_0x18++;
	param_1->field_0x0->Lock(&local_8, local_c, var4, var5);
	return local_8;
}

// FUNCTION: SADX 0x00434020
void *stVSLockList(struct _sSTVERTEXSTREAM *param_1, unsigned int param_2, unsigned long param_3)
{
	void *local_8 = 0;
	unsigned int var1 = param_1->field_0x8;
	unsigned int var2 = param_1->field_0x4;
	unsigned int var3 = param_1->field_0xc;
	unsigned int var4 = var3 * param_2;
	int var5 = var4 < var1 ? 3 : 1;
	if (var4 >= var1)
	{
		var1 = var2;
	}
	unsigned int local_c = var2 - var1;
	param_1->field_0x8 = var1 - var4;
	FUN_00433e60_0 *var6 = &param_1->field_0x14[param_1->field_0x18];
	var6->field_0x0 = local_c / var3;
	var6->field_0x4 = param_2 / 3;
	var6->field_0x8 = param_3;
	param_1->field_0x18++;
	param_1->field_0x0->Lock(&local_8, local_c, var4, var5);
	return local_8;
}

// FUNCTION: SADX 0x004340a0
void stVSUnlock(struct _sSTVERTEXSTREAM *param_1)
{
	param_1->field_0x0->Unlock();
}

// FUNCTION: SADX 0x004340b0
void stVSDraw(struct _sSTVERTEXSTREAM *param_1)
{
	int var1;
	FUN_00433e60_0 *var2;

	g_pSOCRender->ShaderSet();
	g_pSOCRender->SetDeviceShader(false);
	g_pSOCRender->CommitDeviceShader(false);
	for (var1 = param_1->field_0x18, var2 = param_1->field_0x14; var1 != 0; var1--, var2++)
	{
		g_pRenderDevice->FUN_009206c0(2, DAT_00956e50[var2->field_0x8]);
		param_1->field_0x0->SetPrimitiveType(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP);
		g_pRenderDevice->DrawPrimitive(SOCGetInputLayout(param_1->field_0x10), param_1->field_0x0, var2->field_0x0, var2->field_0x4 + 2, 0, 0, 0);
	}
	g_pSOCRender->UnsetDeviceShader(false);
	param_1->field_0x18 = 0;
}

// FUNCTION: SADX 0x00434170
void stVSDrawList(struct _sSTVERTEXSTREAM *param_1)
{
	int var1;
	FUN_00433e60_0 *var2;

	g_pSOCRender->ShaderSet();
	g_pSOCRender->SetDeviceShader(false);
	g_pSOCRender->CommitDeviceShader(false);
	for (var1 = param_1->field_0x18, var2 = param_1->field_0x14; var1 != 0; var1--, var2++)
	{
		g_pRenderDevice->FUN_009206c0(2, DAT_00956e50[var2->field_0x8]);
		param_1->field_0x0->SetPrimitiveType(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_LIST);
		g_pRenderDevice->DrawPrimitive(SOCGetInputLayout(param_1->field_0x10), param_1->field_0x0, var2->field_0x0, var2->field_0x4 * 3, 0, 0, 0);
	}
	g_pSOCRender->UnsetDeviceShader(false);
	param_1->field_0x18 = 0;
}
