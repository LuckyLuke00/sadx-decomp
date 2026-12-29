#include "decls.h"
extern float aquarium_bottom_y;
extern long aquarium_sequence_flag;

// FUNCTION: SADX 0x008a2970
void InitAquariumSequence()
{
	aquarium_bottom_y = -80.0;
	aquarium_sequence_flag = 0;
	CreateElementalTask(6, 3, ObjShelterBtsuimen);
	CreateElementalTask(2, 3, ObjShelterAquarium);
	CreateElementalTask(2, 3, ObjShelterSenmanager);
	CreateElementalTask(6, 3, ObjShelterColsuimen);
	CreateUkidoor();
}
