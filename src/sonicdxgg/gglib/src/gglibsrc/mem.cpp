#include "decls.h"

class vdpClass
{
	unsigned char vdpReg[16];
	int vCounter;

public:
	virtual ~vdpClass();
};

class memClass : public vdpClass
{
	int id;
	int comId;
	int allocMemFlag;
	int romAreaType;
	unsigned long romSize;
	unsigned short romBankSize;
	unsigned char *totalMem;
	unsigned char *mem;
	unsigned char *workMem;
	unsigned char *_workMem;
	unsigned char *backUpMem;
	unsigned char *vram;
	unsigned char cram[64];
	unsigned char vdpPortAccessData;
	unsigned char vramReadData;
	int vdpPortAccessMode;
	int vdpDataPortAccessMode;
	unsigned short vdpDataPortAccessAddress;
	unsigned char bankControlData[4];
	void *snd;
	void *comport;
	int irqFlag;
	int irq_state;
	unsigned char ioData[256];

public:
	void setVCounter(int param_1);
};

// FUNCTION: SADX 0x0091b2d0
void __fastcall FUN_0091b2d0(int param_1)
{
	if (*(int *)(param_1 + 0x20) != 0)
	{
		if (*(int *)(param_1 + 0x30) != 0)
		{
			delete *(void **)(param_1 + 0x30);
			*(int *)(param_1 + 0x30) = 0;
		}
		*(int *)(param_1 + 0x20) = 0;
	}
}

// FUNCTION: SADX 0x0091b5f0
void memClass::setVCounter(int param_1)
{
	ioData[0x7e] = param_1;
}
