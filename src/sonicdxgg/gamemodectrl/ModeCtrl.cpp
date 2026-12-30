#include "decls.h"
void FUN_007f25b0();
void MainBGM_Play();
void MainBGM_Stop();

class TModeCtrl
{
public:
	enum eMode
	{
		MODE_ADVERTISE = 0,
		MODE_GAMEGEAR = 1,
		MODE_EXPLAIN = 2,
		MODE_EXIT = 3,
		MODE_GAMEGEAR2P = 4,
		MODE_NUM = 5,
		MODE_INIT = 6
	};

	static class TModeCtrl *GetInstance();
	static void GG_BGM_Play();
	static void GG_BGM_Stop();
	void SetNextMode(enum eMode next);

private:
	void ModeExitExecOrder();

	char field_0x0[0x24];
	enum eMode Mode;
	enum eMode NextMode;

	static class TModeCtrl *Instance;
	static long BgmPlay;
};

// GLOBAL: SADX 0x060e3d60
class TModeCtrl *TModeCtrl::Instance;

// GLOBAL: SADX 0x060e3d64
long TModeCtrl::BgmPlay;

// FUNCTION: SADX 0x00904010
class TModeCtrl *TModeCtrl::GetInstance()
{
	return Instance;
}

// FUNCTION: SADX 0x009041e0
void TModeCtrl::GG_BGM_Play()
{
	if (BgmPlay == 0)
	{
		MainBGM_Play();
		BgmPlay = 1;
	}
}

// FUNCTION: SADX 0x00904200
void TModeCtrl::GG_BGM_Stop()
{
	MainBGM_Stop();
	BgmPlay = 0;
}

// FUNCTION: SADX 0x00904210
void TModeCtrl::ModeExitExecOrder()
{
	FUN_007f25b0();
	SetGameLoop(1);
}

// FUNCTION: SADX 0x00904220
void TModeCtrl::SetNextMode(enum eMode param_1)
{
	NextMode = param_1;
}
