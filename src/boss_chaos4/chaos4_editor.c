#include "decls.h"
extern unsigned char tube_num;
extern unsigned char hamon_num;

// FUNCTION: SADX 0x006f0320
void TubeCounterInit()
{
	hamon_num = 0;
	tube_num = 0;
}

// FUNCTION: SADX 0x006f0330
void TubeCountUp()
{
	tube_num++;
}

// FUNCTION: SADX 0x006f0340
void TubeCountDown()
{
	tube_num--;
}

// FUNCTION: SADX 0x006f0350
int TubeCountGet()
{
	return tube_num;
}

// FUNCTION: SADX 0x006f0360
void HamonCountUp()
{
	hamon_num++;
}

// FUNCTION: SADX 0x006f0370
void HamonCountDown()
{
	hamon_num--;
}

// FUNCTION: SADX 0x006f0380
int HamonCountGet()
{
	return hamon_num;
}
