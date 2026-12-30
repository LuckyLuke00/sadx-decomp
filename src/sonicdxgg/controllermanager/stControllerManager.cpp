#include "decls.h"
extern int DAT_00a443c4;


class stController
{
public:
	enum ePort
	{
		PORT_ALL = -2,
		PORT_NONE = -1
	};
	enum ePortMask
	{
		PORT_MASK_NONE = 0
	};

private:
	char field_0x0[0x25e4];
};

class stControllerManager : public stController
{
public:
	enum eOwner
	{
		OWNER_ALL = -2,
		OWNER_NONE = -1,
		OWNER_CARE_NMB = 8
	};

	static enum stController::ePortMask GetPortMask(enum eOwner owner);
	static enum eOwner GetOwner(enum stController::ePort port);

private:
	struct sOwner
	{
		long portNmb;
		enum stController::ePortMask portMask;
		char bsFilter[0x40];
	};

	struct sAllocater
	{
		enum eOwner portOwner[8];
		struct sOwner owner[8];
	};

	struct sParam
	{
		struct sAllocater allocater;
		void *softResetCallBackP;
		void *disconnectCallBackP;
	};

	struct sParam param;

	static class stControllerManager *instanceP;
	static class stControllerManager *GetInstance();
};

// GLOBAL: SADX 0x060e3ae8
class stControllerManager *stControllerManager::instanceP;

// FUNCTION: SADX 0x00903b10
void __fastcall FUN_00903b10(int *param_1)
{
	*param_1 = (int)&DAT_00a443c4;
	FUN_009086f0(param_1);
}

// FUNCTION: SADX 0x00903ba0
class stControllerManager *stControllerManager::GetInstance()
{
	return instanceP;
}

// FUNCTION: SADX 0x00903c50
enum stController::ePortMask stControllerManager::GetPortMask(enum eOwner param_1)
{
	class stControllerManager *var1 = GetInstance();

	if (var1 != 0 && param_1 >= 0 && param_1 < OWNER_CARE_NMB)
	{
		return var1->param.allocater.owner[param_1].portMask;
	}
	return PORT_MASK_NONE;
}

// FUNCTION: SADX 0x00903c70
enum stControllerManager::eOwner stControllerManager::GetOwner(enum stController::ePort param_1)
{
	class stControllerManager *var1 = GetInstance();

	if (var1 != 0 && param_1 >= 0 && param_1 < OWNER_CARE_NMB)
	{
		return var1->param.allocater.portOwner[param_1];
	}
	return OWNER_NONE;
}
