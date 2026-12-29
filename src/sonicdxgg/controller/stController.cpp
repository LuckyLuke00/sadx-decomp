#include "decls.h"
#include <string.h>
class stController
{
	struct sEquipment
	{
		int buttons;
		long stickNmb;
	};

	struct sController
	{
		struct sEquipment equipment;
		char condition[0x164];
	};

	struct sStatusPrimary
	{
		bool hardReset;
		struct sController controller[8];
	};

	struct sStatusPrimary statusPrimary[2];
	static class stController *instanceP;

	void ConnectionStatusCheck();
	void ConnectionChangeCheck();
	void FUN_00908890(int param_1);
	void FUN_009088c0(int param_1);
	void FUN_009088f0();
	virtual bool FUN_00908d90(int param_1) = 0;
	virtual bool FUN_00908dc0(int param_1, struct sEquipment &param_2) = 0;

public:
	static class stController *FUN_00908780();
};

// GLOBAL: SADX 0x060ee554
class stController *stController::instanceP;

// STUB: SADX 0x009086f0
void __fastcall FUN_009086f0(int *param_1)
{
}

// FUNCTION: SADX 0x00908780
class stController *stController::FUN_00908780()
{
	return instanceP;
}

// STUB: SADX 0x00908790
char FUN_00908790(int param_1)
{
	return (char)0;
}

// FUNCTION: SADX 0x00908890
void stController::FUN_00908890(int param_1)
{
	if (param_1 >= 0 && param_1 < 8)
	{
		FUN_00908dc0(param_1, statusPrimary[0].controller[param_1].equipment);
	}
}

// FUNCTION: SADX 0x009088c0
void stController::FUN_009088c0(int param_1)
{
	if (param_1 >= 0 && param_1 < 8)
	{
		struct sEquipment *var1 = &statusPrimary[0].controller[param_1].equipment;
		var1->buttons = 0;
		var1->stickNmb = 0;
	}
}

// FUNCTION: SADX 0x009088f0
void stController::FUN_009088f0()
{
	statusPrimary[1] = statusPrimary[0];
}

// FUNCTION: SADX 0x00908a90
void stController::ConnectionStatusCheck()
{
	for (int var1 = 0; var1 < 8; var1++)
	{
		if (statusPrimary[0].controller[var1].condition[0])
		{
			FUN_00908890(var1);
		}
		else
		{
			FUN_009088c0(var1);
		}
	}
}

// FUNCTION: SADX 0x00908ad0
void stController::ConnectionChangeCheck()
{
	for (int var1 = 0; var1 < 8; var1++)
	{
		if (!statusPrimary[1].controller[var1].condition[0])
		{
			if (statusPrimary[0].controller[var1].condition[0])
			{
				FUN_00908890(var1);
			}
		}
		else if (!statusPrimary[0].controller[var1].condition[0])
		{
			FUN_009088c0(var1);
		}
	}
}
