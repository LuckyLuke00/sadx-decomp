#include "decls.h"
extern struct obj object_sunabo_sb_iwa_sb_iwa[];
extern struct obj object_sunabo_sd_sdzo_sd_sdzo[];
extern struct obj object_sunabo_sd_srock_sd_srock[];
// GLOBAL: SADX 0x00a0a958
static struct TaskInfo ObjectTaskInfo;

struct FUN_007e76a0_0
{
	struct obj *field_0x0;
};

// FUNCTION: SADX 0x007e76a0
void ObjectSnakeStatue(struct task *task_p)
{
	// GLOBAL: SADX 0x00a0a970
	static struct FUN_007e76a0_0 param = {object_sunabo_sd_sdzo_sd_sdzo};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x007e76c0
void ObjectRock(struct task *task_p)
{
	// GLOBAL: SADX 0x00a0a974
	static struct FUN_007e76a0_0 param = {object_sunabo_sd_srock_sd_srock};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x007e76e0
void ObjectRockyHead(struct task *task_p)
{
	// GLOBAL: SADX 0x00a0a978
	static struct FUN_007e76a0_0 param = {object_sunabo_sb_iwa_sb_iwa};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}
