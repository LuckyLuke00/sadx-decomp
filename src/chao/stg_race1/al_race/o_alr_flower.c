#include "decls.h"
extern struct obj object_al_hanap_hana2_1_hana2_1[];
extern struct obj object_al_hanaw_hana2_1_hana2_1[];

// GLOBAL: SADX 0x009c8adc
static struct TaskInfo ObjectTaskInfo;

struct FUN_00717570_0
{
	struct obj *field_0x0;
};

// FUNCTION: SADX 0x00717570
void ObjectAlrWhiteFlower(struct task *task_p)
{
	// GLOBAL: SADX 0x009c8af4
	static struct FUN_00717570_0 param = {object_al_hanaw_hana2_1_hana2_1};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x00717590
void ObjectAlrPurpleFlower(struct task *task_p)
{
	// GLOBAL: SADX 0x009c8af8
	static struct FUN_00717570_0 param = {object_al_hanap_hana2_1_hana2_1};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}
