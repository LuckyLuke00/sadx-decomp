#include "decls.h"
#include <math.h>
#include "../advertise.h"

static void FUN_00434610(void);

// FUNCTION: SADX 0x00434580
void stFogEnable(void)
{
	if (_st_fog_enable_ == 0)
	{
		_st_fog_enable_ = 1;
		if (_st_fog_support_)
		{
			g_pSOCRender->SetFogEnable(true);
		}
	}
}

// FUNCTION: SADX 0x004345b0
void stFogDisable(void)
{
	if (_st_fog_enable_ != 0)
	{
		_st_fog_enable_ = 0;
		if (_st_fog_support_)
		{
			g_pSOCRender->SetFogEnable(false);
		}
	}
}

// FUNCTION: SADX 0x004345e0
void stFogColor(unsigned long param_1)
{
	param_1 = param_1 & 0xffffff;
	if (_st_fog_color_ != param_1)
	{
		_st_fog_color_ = param_1;
		if (_st_fog_support_)
		{
			g_pSOCRender->SetFogColor(param_1);
		}
	}
}

// DIFF: code: the game keeps two differences in registers across the first branch.
// FUNCTION: SADX 0x00434610
static void FUN_00434610(void)
{
	float var1 = _st_fog_range_[_st_fog_range_start_];
	float var2 = _st_fog_range_[_st_fog_range_end_];
	float var3 = _st_fog_density_start_;
	float var4 = _st_fog_density_end_;
	float var5 = var4 - var3;
	float var6 = var2 - var1;

	if (_st_fog_support_)
	{
		if (0.9f > var4)
		{
			if (var5 > 1.0f)
			{
				if (0.5f <= var3)
				{
					g_pSOCRender->SetFogType(3);
					g_pSOCRender->SetFogStart(0.0f);
					g_pSOCRender->SetFogEnd(100.0f);
				}
				else
				{
					g_pSOCRender->SetFogType(2);
					var3 = (var4 + var3) * 0.5;
					var1 = (var2 + var1) * 0.5;
					g_pSOCRender->SetFogDensity(1.0f / var1 * sqrt(log(1.0 - var3) * -1.0));
				}
			}
			else
			{
				float var7;
				float var8;

				if (var3 < 0.3f)
				{
					var7 = 65534.0f;
					var8 = 65535.0f;
				}
				else if (0.3f < var3 && var3 < 0.6f)
				{
					var7 = 0.0f;
					var8 = 32767.0f;
				}
				else
				{
					var7 = 0.0f;
					var8 = 100.0f;
				}
				g_pSOCRender->SetFogType(3);
				g_pSOCRender->SetFogStart(var7);
				g_pSOCRender->SetFogEnd(var8);
			}
		}
		else
		{
			float var9;
			float var10;

			if (var5 > 0.0f)
			{
				float var6 = var6 / var5;
				var9 = (0.0f - var3) * var6 + var1;
				var10 = (1.0f - var4) * var6 + var2;
			}
			else if (var3 < 0.3f)
			{
				var9 = 65534.0f;
				var10 = 65535.0f;
			}
			else if (0.3f < var3 && var3 < 0.6f)
			{
				var9 = 0.0f;
				var10 = 32767.0f;
			}
			else
			{
				var9 = 0.0f;
				var10 = 100.0f;
			}
			if (var9 < 0.0f)
			{
				var9 = 0.0f;
			}
			if (65535.0f < var10)
			{
				var10 = 65535.0f;
			}
			g_pSOCRender->SetFogType(3);
			g_pSOCRender->SetFogStart(var9);
			g_pSOCRender->SetFogEnd(var10);
		}
	}
	else
	{
		if (0.9f > var4)
		{
			if (var5 > 1.0f)
			{
				if (0.5f <= var3)
				{
					_st_fog_emu_depth_ = 0.3f;
				}
				else
				{
					_st_fog_emu_depth_ = 1.0f;
				}
			}
			else if (var3 < 0.3f)
			{
				_st_fog_emu_depth_ = 1.0f;
			}
			else if (0.3f < var3 && var3 < 0.6f)
			{
				_st_fog_emu_depth_ = 0.6f;
			}
			else
			{
				_st_fog_emu_depth_ = 0.3f;
			}
		}
		else
		{
			if (var5 > 0.0f)
			{
				var6 = var6 / var5;
				var2 = (1.0f - var4) * var6 + var2;
				if (100.0f > var2)
				{
					_st_fog_emu_depth_ = 0.3f;
				}
				else
				{
					_st_fog_emu_depth_ = 1.0f;
				}
			}
			else if (var3 < 0.3f)
			{
				_st_fog_emu_depth_ = 1.0f;
			}
			else if (0.3f < var3 && var3 < 0.6f)
			{
				_st_fog_emu_depth_ = 0.6f;
			}
			else
			{
				_st_fog_emu_depth_ = 0.3f;
			}
		}
	}
}

// FUNCTION: SADX 0x00434a30
void stFogDensity(unsigned long param_1)
{
	int var1;
	float var2;
	float var3;

	var2 = (float)(1 << (param_1 & 0xff));
	var3 = (float)(param_1 & 0xff00) / 65536.0;
	var2 = 1.0f / (var2 * var3);
	for (var1 = 0; var1 != 128; var1++)
	{
		var3 = _st_fog_range_base_[var1] * var2;
		if (1.52587890625e-05f < var3)
		{
			_st_fog_range_[var1] = 1.0f / var3;
		}
		else
		{
			_st_fog_range_[var1] = 65536.0f;
		}
	}
	FUN_00434610();
}

// FUNCTION: SADX 0x00434ad0
void stSetFogTable(float *param_1)
{
	int var1;
	int var2;
	int var3;

	var2 = 126;
	for (var1 = 0; var1 != 126; var1++)
	{
		if (param_1[var1] != 1.0f)
		{
			var2 = var1;
			break;
		}
	}
	var3 = var2 + 1;
	for (var1 = 126; var1 != var2; var1--)
	{
		if (param_1[var1] != 0.0f)
		{
			var3 = var1 + 1;
			break;
		}
	}
	_st_fog_range_start_ = var3;
	_st_fog_range_end_ = var2;
	_st_fog_density_start_ = param_1[var3];
	_st_fog_density_end_ = param_1[var2];
	FUN_00434610();
}

// FUNCTION: SADX 0x00434b50
void stFogInit(void)
{
	int var1;

	_st_fog_enable_ = 0;
	g_pSOCRender->SetFogEnable(false);
	_st_fog_support_ = 1;
	g_pSOCRender->SetFogColor(0xffffff);
	g_pSOCRender->SetFogType(3);
	g_pSOCRender->SetFogStart(0.0f);
	g_pSOCRender->SetFogEnd(65535.0f);
	_st_fog_color_ = 0xffffff;
	_st_fog_range_start_ = 126;
	_st_fog_range_end_ = 127;
	var1 = 0;
	while (var1 != 128)
	{
		_st_fog_range_base_[var1] = pow(2.0, (double)((var1 >> 4) & 0xf)) * ((var1 & 0xf) + 16.0) * 0.0625;
		var1++;
	}
	stFogDensity(0x8010);
}
