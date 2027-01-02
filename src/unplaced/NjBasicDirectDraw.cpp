#include "decls.h"
#include "../advertise.h"
extern void (**_nj_basic_df_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);
extern void (**_nj_basic_df_cm_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);

// FUNCTION: SADX 0x004211b0
void _njDirectDrawModel(struct NJS_MODEL *param_1)
{
	struct NJS_POINT3 *var1;
	struct NJS_POINT3 *var2;
	struct NJS_MESHSET *var3;
	struct NJS_MATERIAL *var4;
	void (*var5)(void);
	void (***var6)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);
	int var7;
	int var8;
	int var9;
	unsigned long var10;
	struct FUN_004350b0_2 *var11;

	var10 = _nj_basic_attr_;
	if ((var10 & 6) != 0)
	{
		_njDrawModel(param_1);
		return;
	}
	stPreCalcMatrix();
	stSetMatrixLocalToCamera();
	var1 = param_1->points;
	var2 = param_1->normals;
	var3 = param_1->meshsets;
	var4 = param_1->mats;
	var7 = 0x3fff;
	var5 = (void (*)(void))_nj_material_callback_;
	if ((var10 & 0x10) != 0)
	{
		var6 = _nj_basic_df_cm_;
	}
	else
	{
		var6 = _nj_basic_df_;
	}
	for (var8 = param_1->nbMeshset; var8 != 0; var8--, var3++)
	{
		if (var7 != (var3->type_matId & 0x3fff))
		{
			var7 = var3->type_matId & 0x3fff;
			_njSetMaterial(&var4[var7]);
			if (var5 != NULL)
			{
				var5();
			}
			g_pSOCRender->ShaderSet();
			g_pSOCRender->SetDeviceShader(false);
			g_pSOCRender->CommitDeviceShader(false);
		}
		var11 = (struct FUN_004350b0_2 *)var3->ext;
		if (var11 != NULL)
		{
			if (var11->field_0x8 != 0)
			{
				g_pSOCRender->SetFVF(var11->field_0x8);
				switch (var11->field_0x14)
				{
				case 4:
					var11->field_0xc->SetPrimitiveType(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_LIST);
					g_pRenderDevice->DrawPrimitive(SOCGetInputLayout(var11->field_0x8), var11->field_0xc, var11->field_0x20, var11->field_0x24 * 3, 0, 0, 0);
					break;
				case 5:
					var11->field_0xc->SetPrimitiveType(Magic::RenderCore::VertexBuffer::PT_TRIANGLE_STRIP);
					g_pRenderDevice->DrawPrimitive(SOCGetInputLayout(var11->field_0x8), var11->field_0xc, var11->field_0x20, var11->field_0x24 + 2, 0, 0, 0);
					break;
				}
				g_pSOCRender->UnsetDeviceShader(false);
			}
		}
		else
		{
			var9 = 0;
			if (var3->vertuv != NULL)
			{
				var9 += 1;
			}
			if (var3->vertcolor != NULL)
			{
				var9 += 2;
			}
			if (var2 != NULL)
			{
				var9 += 4;
			}
			var6[var9][var3->type_matId >> 14](var3, var1, var2);
		}
	}
	stResetMatrix();
}

// FUNCTION: SADX 0x00421370
void njDrawObject(NJS_OBJECT *param_1)
{
	_njBeginModel();
	_njTransformObject(param_1, _njDirectDrawModel);
	_njEndModel();
}

// FUNCTION: SADX 0x00421390
void njDrawModel(NJS_MODEL *param_1)
{
	_njBeginModel();
	_njDirectDrawModel(param_1);
	_njEndModel();
}
