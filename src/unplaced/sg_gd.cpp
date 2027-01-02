#include "decls.h"
extern "C" int stOpenFile(const char *param_1);
int stGetFileSize(int *param_1);
void stInitFile(unsigned int param_1);
void stFinishFile(void);
extern "C" void FUN_00435910(const char *param_1);


// DIFF: code: the game keeps zero in a register for the test and the result.
// FUNCTION: SADX 0x004310d0
GDFS gdFsOpen(const char *fname, GDFS_DIRREC gf_dirrec)
{
	GDFS var1;
	Sint32 var2;
	Sint32 var3;

	var1 = _sg_gd_gdfs_work_->hndtbl;
	for (var2 = 0; var2 != _sg_gd_gdfs_work_->max_open; var2++)
	{
		if (var1->used == 0)
		{
			var3 = stOpenFile(fname);
			if (var3 == 0)
			{
				return NULL;
			}
			var1->wk = (GDFS_WORK *)var3;
			var1->used = 1;
			var1->fad = 0;
			var1->fsize = stGetFileSize((int *)var3);
			var1->fsctsize = (var1->fsize + 2047) / 2048;
			return var1;
		}
		var1++;
	}
	return NULL;
}

// FUNCTION: SADX 0x00431150
Sint32 gdFsRead(GDFS gdfs, Sint32 nsct, void *buf)
{
	Sint32 var1;

	if (gdfs != NULL && buf != NULL && gdfs->used != 0)
	{
		var1 = nsct * 2048;
		stReadFile((int)gdfs->wk, (int)buf, gdfs->ofs, var1);
		gdfs->ofs += var1;
		if (gdfs->fsize < gdfs->ofs)
		{
			gdfs->ofs = gdfs->fsize;
		}
		return 0;
	}
	return -10;
}

// FUNCTION: SADX 0x004311a0
Bool gdFsGetFileSctSize(GDFS gdfs, Sint32 *fsctsize)
{
	if (gdfs != NULL && gdfs->used != 0)
	{
		*fsctsize = gdfs->fsctsize;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004311d0
void gdFsExecServer(void)
{
	Sint32 var1 = _sg_gd_gdfs_work_->f_svr;

	if (var1 == 0)
	{
		return;
	}
	switch (var1)
	{
	case 1:
		_sg_gd_gdfs_work_->istray = 0;
		break;
	}
}

// FUNCTION: SADX 0x004311f0
void gdHandleInit(GDFS param_1)
{
	if (param_1 != NULL)
	{
		param_1->wk = NULL;
		param_1->fid = 0;
		param_1->fad = 0;
		param_1->fsize = 0;
		param_1->fsctsize = 0;
		param_1->ofs = 0;
		param_1->trnsed = 0;
		param_1->rsize = 0;
		param_1->trsize = 0;
		param_1->rdendcb = NULL;
		param_1->rdcb_1st = NULL;
		param_1->trendcb = NULL;
		param_1->trcb_1st = NULL;
		param_1->errcb = NULL;
		param_1->errcb_1st = NULL;
		param_1->gdchn = 0;
		param_1->gdchn_wait = 0;
		param_1->ex_errcode = 0;
		param_1->act = 0;
		param_1->trflag = 0;
		param_1->used = 0;
		param_1->tmode = 0;
		param_1->stat = 0;
		param_1->err = -27;
	}
}

// FUNCTION: SADX 0x00431240
void gdFsClose(GDFS gdfs)
{
	if (gdfs != NULL)
	{
		if (gdfs->used != 0)
		{
			stCloseFile((int)gdfs->wk);
		}
		gdHandleInit(gdfs);
	}
}

// FUNCTION: SADX 0x00431270
Sint32 gdFsInit(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf)
{
	GDFS_DIRREC var1;
	GDFS var2;
	Sint32 var3;
	Sint32 var5;
	GDFS_DIRREC_ENT *var4;

	stInitFile(max_open);
	var1 = (GDFS_DIRREC)dirbuf;
	_sg_gd_gdfs_work_ = (GDFS_WORK *)gdfs_work;
	_sg_gd_gdfs_work_->max_open = max_open;
	_sg_gd_gdfs_work_->pathtbl_fad = 0;
	_sg_gd_gdfs_work_->pathtbl_size = 0;
	_sg_gd_gdfs_work_->dcf = NULL;
	_sg_gd_gdfs_work_->curdir = var1;
	_sg_gd_gdfs_work_->syshdl = NULL;
	_sg_gd_gdfs_work_->hndtbl = _sg_gd_gdfs_work_->hndlist;
	_sg_gd_gdfs_work_->now_work = NULL;
	_sg_gd_gdfs_work_->f_svr = 0;
	_sg_gd_gdfs_work_->g_errcb = NULL;
	_sg_gd_gdfs_work_->g_errcb_1st = NULL;
	_sg_gd_gdfs_work_->gdc_ver = 0;
	_sg_gd_gdfs_work_->errstat = 0;
	_sg_gd_gdfs_work_->istray = 0;
	_sg_gd_gdfs_work_->f_init = 1;
	_sg_gd_gdfs_work_->daplayed = 0;
	_sg_gd_gdfs_work_->liftbl = NULL;
	var2 = _sg_gd_gdfs_work_->hndtbl;
	for (var3 = 0; var3 != max_open; var3++)
	{
		gdHandleInit(var2);
		var2++;
	}
	if (var1 != NULL)
	{
		var1->dir_num = 0;
		var1->max_ent = max_dirent;
		var1->dir_fad = 0;
		var1->pad = 0;
	}
	var4 = var1->dirrec_tbl;
	var5 = var1->max_ent;
	for (var3 = 0; var3 != var5; var3++)
	{
		var4->fad = 0;
		var4->fsize = 0;
		var4->flag = 0;
		var4->sid = 0;
		var4->fname[0] = 0;
		var4->pad[0] = 0;
		var4->pad[1] = 0;
		var4++;
	}
	FUN_00435910("\\");
	var1 = _sg_gd_gdfs_work_->curdir;
	var4 = var1->dirrec_tbl;
	var5 = var1->max_ent;
	for (var3 = 0; var3 != var5; var3++)
	{
		var4->fad = 0;
		var4->fsize = 0;
		var4->flag = 0;
		var4->sid = 0;
		var4->fname[0] = 0;
		var4->pad[0] = 0;
		var4->pad[1] = 0;
		var4++;
	}
	njEntryWaitVSyncFunc(gdFsExecServer);
	return 0;
}

// FUNCTION: SADX 0x00431410
void gdFsFinish(void)
{
	GDFS var1;
	Sint32 var2;
	Sint32 var3;

	var1 = _sg_gd_gdfs_work_->hndtbl;
	var3 = _sg_gd_gdfs_work_->max_open;
	for (var2 = 0; var2 != var3; var2++)
	{
		gdFsClose(var1);
		var1++;
	}
	_sg_gd_gdfs_work_ = NULL;
	stFinishFile();
	njDeleteWaitVSyncFunc(gdFsExecServer);
}
