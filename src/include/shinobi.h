// The Shinobi types that the shared declarations use, as Sega's headers define them.
#pragma once

// sg_xpt.h
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef signed short Sint16;
typedef unsigned long Uint32;
typedef signed long Sint32;
typedef float Float;
typedef void Void;
typedef Sint32 Bool;

// sg_gd.h
typedef struct GDS_FS_WORK GDFS_WORK;
typedef struct GDS_DCF GD_DCF;
typedef struct GDS_FS_LIF GDFS_LIF;
typedef struct GDS_FS_HANDLE
{
	GDFS_WORK *wk;
	Sint32 fid;
	Sint32 fad;
	Sint32 fsize;
	Sint32 fsctsize;
	Sint32 ofs;
	Sint32 trnsed;
	Sint32 rsize;
	Sint32 trsize;
	void (*rdendcb)(void *);
	void *rdcb_1st;
	void (*trendcb)(void *);
	void *trcb_1st;
	void (*errcb)(void *, Sint32);
	void *errcb_1st;
	Sint32 gdchn;
	volatile Sint32 gdchn_wait;
	Sint32 ex_errcode;
	Sint16 act;
	Sint16 trflag;
	Sint16 used;
	Sint16 tmode;
	Sint16 stat;
	Sint16 err;
} GDFS_HANDLE;
typedef GDFS_HANDLE *GDFS;
typedef struct GDS_FS_DIRREC_ENT
{
	Sint32 fad;
	Sint32 fsize;
	Uint8 flag;
	Uint8 sid;
	Sint8 fname[32];
	Sint8 pad[2];
} GDFS_DIRREC_ENT;
typedef struct GDS_FS_DIRREC_TBL
{
	Sint32 dir_num;
	Sint32 max_ent;
	Sint32 dir_fad;
	Sint32 pad;
	GDFS_DIRREC_ENT dirrec_tbl[1];
} GDFS_DIRREC_TBL;
typedef GDFS_DIRREC_TBL *GDFS_DIRREC;
struct GDS_FS_WORK
{
	Sint32 max_open;
	Sint32 pathtbl_fad;
	Sint32 pathtbl_size;
	GD_DCF *dcf;
	GDFS_DIRREC curdir;
	GDFS syshdl;
	GDFS hndtbl;
	volatile GDFS now_work;
	volatile Sint32 f_svr;
	void (*g_errcb)(void *, Sint32);
	void *g_errcb_1st;
	Sint32 gdc_ver;
	Sint32 errstat;
	Sint32 istray;
	Sint16 f_init;
	Sint16 daplayed;
	GDFS_LIF *liftbl;
	Uint32 sctbuf[1040];
	GDFS_HANDLE hndlist[1];
};

// sg_pdms.h
struct PDS_MOUSE_BUTTON
{
	Uint32 on;
	Uint32 off;
	Uint32 press;
	Uint32 release;
	Uint32 old;
	Uint8 connect;
	Uint8 opt;
	Uint8 reserved[2];
};
struct PDS_MOUSE_AXIS
{
	Uint8 over;
	Uint8 reserved;
	Sint16 x;
	Sint16 y;
	Sint16 z;
	Sint16 axis[5];
};

struct GJS_PRINTBUF
{
	Sint16 field_0x0;
	Sint16 field_0x2;
	Uint16 field_0x4;
	Uint32 field_0x8;
	const char *field_0xc;
};

// sg_pdvib.h
struct PDS_VIBPARAM
{
	Uint8 unit;
	Uint8 flag;
	Sint8 power;
	Uint8 freq;
	Uint8 inc;
	Uint8 reserved[3];
};

// sg_syrtc.h
typedef struct _SYS_RTC_DATE
{
	Uint16 year;
	Uint8 month;
	Uint8 day;
	Uint8 hour;
	Uint8 minute;
	Uint8 second;
	Uint8 dayofweek;
	Uint8 ageofmoon;
} SYS_RTC_DATE;

// sg_pdkbd.h: types.h has the layout.
struct PDS_KEYBOARD;

// C linkage: the exe has no exception frame in the functions that create an object here.
struct PDS_PERIPHERAL;
extern "C"
{
	void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf);
	void pdExitPeripheral(void);
	const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
	const PDS_MOUSE_BUTTON *pdMouseGetButton(Uint32 port);
	const PDS_MOUSE_AXIS *pdMouseGetAxis(Uint32 port);
	void pdMouseInit(void);
	void pdMouseExit(void);
	const PDS_KEYBOARD *pdKbdGetData(Uint32 port);
	void pdKbdInit(void);
	void pdKbdExit(void);
}
