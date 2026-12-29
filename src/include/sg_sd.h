// The sound functions that the game calls, as Sega's header declares them.
#pragma once

enum SDE_ERR
{
	SDE_ERR_NOTHING = 0x00000000
};
typedef enum SDE_ERR SDE_ERR;

enum SDE_HOST_CMD_FLUSH_MODE
{
	SDE_HOST_CMD_FLUSH_MODE_NORMAL,
	SDE_HOST_CMD_FLUSH_MODE_FORCE,
	SDE_HOST_CMD_FLUSH_MODE_FORCE_ALL
};
typedef enum SDE_HOST_CMD_FLUSH_MODE SDE_HOST_CMD_FLUSH_MODE;

extern "C"
{
	SDE_ERR sdSysHostCmdBufFlush(const SDE_HOST_CMD_FLUSH_MODE mode);
	SDE_ERR sdSysServer(Void);
	SDE_ERR sdSndSetFxPrg(const Sint8 new_fx_prg_num, const Sint8 new_fx_out_num);
}
