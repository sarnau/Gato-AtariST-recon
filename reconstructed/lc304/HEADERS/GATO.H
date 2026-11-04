/*
 * gato.h - types, functions and globals of GATO.PRG (Atari ST, 1986),
 * exported from the Ghidra project by tools/ghidra_header.py.
 *
 * Addresses are Ghidra addresses: TEXT is loaded at 0x10000, so subtract
 * 0x10000 for the offsets used in FORMATS.md and MECHANICS.md.
 * int is 32 bits (Lattice C). ldiv/lmul/ulmul take their operands in D0/D1;
 * vdi()/aes() take the parameter block in A0 using a custom calling convention.
 */

#ifndef GATO_H
#define GATO_H

#ifndef true
#define true 1
#define false 0
#endif

/* ---- Types ---- */

typedef unsigned char    bool;
typedef unsigned char    byte;
typedef unsigned int    dword;
typedef char    int8_t;
typedef char    sbyte;
typedef unsigned char    uchar;
typedef unsigned int    uint;
typedef unsigned long    ulong;
typedef unsigned short    ushort;
typedef unsigned short    word;
typedef struct OBJECT OBJECT, *POBJECT;

typedef struct TEDINFO TEDINFO, *PTEDINFO;

#define Initmous (0)
#define Ssbrk (1)
#define Physbase (2)
#define Logbase (3)
#define Getrez (4)
#define Setscreen (5)
#define Setpalette (6)
#define Setcolor (7)
#define Floprd (8)
#define Flopwr (9)
#define Flopfmt (10)
#define Midiws (12)
#define Mfpint (13)
#define Iorec (14)
#define Rsconf (15)
#define Keytbl (16)
#define Random (17)
#define Protobt (18)
#define Flopver (19)
#define Scrdmp (20)
#define Cursconf (21)
#define Settime (22)
#define Gettime (23)
#define Bioskeys (24)
#define Ikbdws (25)
#define Jdisint (26)
#define Jenabint (27)
#define Giaccess (28)
#define Offgibit (29)
#define Ongibit (30)
#define Xbtimer (31)
#define Dosound (32)
#define Setprt (33)
#define Kbdvbase (34)
#define Kbrate (35)
#define Prtblk (36)
#define Vsync (37)
#define Supexec (38)
#define Puntaes (39)
#define Blitmode (64)
typedef int XBIOS_FN;

#define ALL_WHITE (0)
#define S_AND_D (1)
#define S_AND_NOTD (2)
#define S_ONLY (3)
#define NOTS_AND_D (4)
#define D_ONLY (5)
#define S_XOR_D (6)
#define S_OR_D (7)
#define NOT_SORD (8)
#define NOT_SXORD (9)
#define NOT_D (10)
#define S_OR_NOTD (11)
#define NOT_S (12)
#define NOTS_OR_D (13)
#define NOT_SANDD (14)
#define ALL_BLACK (15)
typedef int VDI_LOGIC_OP;

typedef struct AESPB AESPB, *PAESPB;

#define R_TREE (0)
#define R_OBJECT (1)
#define R_TEDINFO (2)
#define R_ICONBLK (3)
#define R_BITBLK (4)
#define R_STRING (5)
#define R_IMAGEDATA (6)
#define R_OBSPEC (7)
#define R_TEPTEXT (8)
#define R_TEPTMPLT (9)
#define R_TEPVALID (10)
#define R_IBPMASK (11)
#define R_IBPDATA (12)
#define R_IBPTEXT (13)
#define R_BIPDATA (14)
#define R_FRSTR (15)
#define R_FRIMG (16)
typedef int RSRC_TYPE;

#define SOLID (1)
#define LONGDASH (2)
#define DOT (3)
#define DASHDOT (4)
#define DASH (5)
#define DASH2DOT (6)
#define USERLINE (7)
typedef int VDI_LINE_STYLE;

#define TXT_NORMAL (0)
#define TXT_THICKENED (1)
#define TXT_LIGHT (2)
#define TXT_SKEWED (4)
#define TXT_UNDERLINED (8)
#define TXT_OUTLINED (16)
#define TXT_SHADOWED (32)
typedef int VDI_TEXT_EFFECT;

typedef struct MFORM MFORM, *PMFORM;

#define PAT_SHADE_1 (1)
#define PAT_SHADE_2 (2)
#define PAT_SHADE_3 (3)
#define PAT_SHADE_4 (4)
#define PAT_SHADE_5 (5)
#define PAT_SHADE_6 (6)
#define PAT_SHADE_7 (7)
#define PAT_SHADE_8 (8)
#define PAT_BRICK (9)
#define PAT_DIAGONAL_BRICK (10)
#define PAT_GRASS (11)
#define PAT_TREES (12)
#define PAT_DASHED_CROSS (13)
#define PAT_COBBLESTONE (14)
#define PAT_SAND (15)
#define PAT_ROUGH_WEAVE (16)
#define PAT_QUILT (17)
#define PAT_PATTERNED_CROSS (18)
#define PAT_BALLS (19)
#define PAT_VERTICAL_SCALES (20)
#define PAT_DIAGONAL_SCALES (21)
#define PAT_CHECKER (22)
#define PAT_FILLED_DIAMOND (23)
#define PAT_HERRINGBONE (24)
typedef int VDI_FILL_STYLE;

typedef struct VDIPB VDIPB, *PVDIPB;

#define Pterm0 (0)
#define Cconin (1)
#define Cconout (2)
#define Cauxin (3)
#define Cauxout (4)
#define Cprnout (5)
#define Crawio (6)
#define Crawcin (7)
#define Cnecin (8)
#define Cconws (9)
#define Cconrs (10)
#define Cconis (11)
#define Dsetdrv (14)
#define Cconos (16)
#define Cprnos (17)
#define Cauxis (18)
#define Cauxos (19)
#define Dgetdrv (25)
#define Fsetdta (26)
#define Super (32)
#define Tgetdate (42)
#define Tsetdate (43)
#define Tgettime (44)
#define Tsettime (45)
#define Fgetdta (47)
#define Sversion (48)
#define Ptermres (49)
#define Dfree (54)
#define Dcreate (57)
#define Ddelete (58)
#define Dsetpath (59)
#define Fcreate (60)
#define Fopen (61)
#define Fclose (62)
#define Fread (63)
#define Fwrite (64)
#define Fdelete (65)
#define Fseek (66)
#define Fattrib (67)
#define Fdup (69)
#define Fforce (70)
#define Dgetpath (71)
#define Malloc (72)
#define Mfree (73)
#define Mshrink (74)
#define Pexec (75)
#define Pterm (76)
#define Fsfirst (78)
#define Fsnext (79)
#define Frename (86)
#define Fdatime (87)
typedef int GEMDOS_FN;

#define ARROW (0)
#define TEXT_CRSR (1)
#define HOURGLASS (2)
#define POINT_HAND (3)
#define FLAT_HAND (4)
#define THIN_CROSS (5)
#define THICK_CROSS (6)
#define OUTLN_CROSS (7)
#define USER_DEF (255)
#define M_OFF (256)
#define M_ON (257)
typedef int GRAF_MOUSE_FORM;

#define Getmpb (0)
#define Bconstat (1)
#define Bconin (2)
#define Bconout (3)
#define Rwabs (4)
#define Setexc (5)
#define Tickcal (6)
#define Getbpb (7)
#define Bcostat (8)
#define Mediach (9)
#define Drvmap (10)
#define Kbshift (11)
typedef int BIOS_FN;

typedef struct MFDB MFDB, *PMFDB;

#define END_UPDATE (0)
#define BEG_UPDATE (1)
#define END_MCTRL (2)
#define BEG_MCTRL (3)
typedef int WIND_UPDATE_MODE;

typedef struct BASEPAGE BASEPAGE, *PBASEPAGE;

#define FIS_HOLLOW (0)
#define FIS_SOLID (1)
#define FIS_PATTERN (2)
#define FIS_HATCH (3)
#define FIS_USER (4)
typedef int VDI_INTERIOR;

#define MD_REPLACE (1)
#define MD_TRANS (2)
#define MD_XOR (3)
#define MD_ERASE (4)
typedef int VDI_WRMODE;

#define FMD_START (0)
#define FMD_GROW (1)
#define FMD_SHRINK (2)
#define FMD_FINISH (3)
typedef int FMD_MODE;

#define _NONE (0)
#define _U (1)
#define _L (2)
#define _N (4)
#define _S (8)
#define _P (16)
#define _C (32)
#define _B (64)
#define _X (128)
typedef unsigned char CtypeFlags;

#define O_RDONLY (0)
#define O_WRONLY (1)
#define O_RDWR (2)
#define O_NDELAY (4)
#define O_APPEND (8)
#define O_SDRW (16)
#define O_SDW (32)
#define O_SDN (64)
#define O_PVT (128)
#define O_CREAT (256)
#define O_TRUNC (512)
#define O_EXCL (1024)
#define O_UNIQ (8192)
#define O_TEMP (16384)
#define O_RAW (32768)
typedef int OpenFlags;

typedef struct UFB UFB, *PUFB;

#define UFB_AP (8)
#define UFB_NT (16)
#define UFB_WA (32)
#define UFB_RA (64)
#define UFB_OP (128)
typedef unsigned char UfbFlags;

#define D_DISK (0)
#define D_CON (1)
#define D_PRN (2)
#define D_AUX (3)
#define D_NULL (4)
typedef unsigned char UfbType;

typedef struct DFILE DFILE, *PDFILE;

typedef struct DEVNAME DEVNAME, *PDEVNAME;

#define EOSERR (-1)
#define EPERM (1)
#define ENOENT (2)
#define ESRCH (3)
#define EINTR (4)
#define EIO (5)
#define ENXIO (6)
#define E2BIG (7)
#define ENOEXEC (8)
#define EBADF (9)
#define ECHILD (10)
#define EAGAIN (11)
#define ENOMEM (12)
#define EACCES (13)
#define EFAULT (14)
#define ENOTBLK (15)
#define EBUSY (16)
#define EEXIST (17)
#define EXDEV (18)
#define ENODEV (19)
#define ENOTDIR (20)
#define EISDIR (21)
#define EINVAL (22)
#define ENFILE (23)
#define EMFILE (24)
#define ENOTTY (25)
#define ETXTBSY (26)
#define EFBIG (27)
#define ENOSPC (28)
#define ESPIPE (29)
#define EROFS (30)
#define EMLINK (31)
#define EPIPE (32)
#define EDOM (33)
#define ERANGE (34)
typedef int Errno;

typedef struct FILE FILE, *PFILE;

#define _IO_NONE (0)
#define _IOREAD (1)
#define _IOWRT (2)
#define _IONBF (4)
#define _IOMYBUF (8)
#define _IOEOF (16)
#define _IOERR (32)
#define _IOLBF (64)
#define _IORW (128)
typedef unsigned char IoFlags;

#define SEEK_SET (0)
#define SEEK_CUR (1)
#define SEEK_END (2)
typedef int SeekWhence;

typedef struct EventRecord EventRecord, *PEventRecord;

#define nullEvent (0)
#define mouseDown (1)
#define keyDown (3)
#define updateEvt (6)
typedef unsigned short EventWhat;

typedef struct Point Point, *PPoint;

#define CURSOR_ARROW (0)
typedef unsigned short CursorState;

typedef struct Rect Rect, *PRect;

typedef struct Picture Picture, *PPicture;

typedef struct QDGlobals QDGlobals, *PQDGlobals;

typedef struct GrafPort GrafPort, *PGrafPort;

typedef struct Dialog Dialog, *PDialog;

#define fsAtMark (0)
#define fsFromStart (1)
#define fsFromLEOF (2)
#define fsFromMark (3)
typedef int PosMode;

#define UPDATE_NONE (0)
#define UPDATE_REQUESTED (1)
typedef int UpdateRequest;

typedef struct Menu Menu, *PMenu;

typedef struct MenuItem MenuItem, *PMenuItem;

#define MOUSE_RELEASED (0)
#define MOUSE_HELD (1)
typedef unsigned short MouseLatch;

#define inDesk (0)
#define inMenuBar (1)
#define inContent (3)
typedef int WindowPart;

#define MISSION_DESTROY (1)
#define MISSION_RESCUE (2)
#define MISSION_MINE (3)
typedef unsigned char MissionCategory;

#define SHIP_NONE (-1)
#define FR_AIYO_MARU (0)
#define FR_ASAHI_MARU (1)
#define FR_ASAKA_MARU (2)
#define FR_ASOSAN_MARU (3)
#define FR_AWATA_MARU (4)
#define FR_BUYU_MARU (5)
#define FR_FUJIKAWA_MAR (6)
#define FR_GOSHU_MARU (7)
#define FR_HAVRE_MARU (8)
#define FR_HIROKAWA_MAR (9)
#define FR_HORAI_MARU (10)
#define FR_KAGA_MARU (11)
#define FR_KIMIKAWA_MAR (12)
#define FR_KIMISHIMA_MA (13)
#define FR_KINUGAWA_MAR (14)
#define FR_KOBE_MARU (15)
#define FR_NAGARA_MARU (16)
#define FR_NAGOYO_MARU (17)
#define FR_NICHIYU_MARU (18)
#define FR_SAGARA_MARU (19)
#define FR_SANUKI_MARU (20)
#define FR_SHINKO_MARU (21)
#define FR_TAKCHICHO_MA (22)
#define FR_TAKAO_MARU (23)
#define FR_YAMAURA_MARU (24)
#define TK_GENYO_MARU (25)
#define TK_GOYO_MARU (26)
#define TK_HONAN_MARU (27)
#define TK_KOKUYO_MARU (28)
#define TK_KYOKUTO_MARU (29)
#define TK_NARUTO_MARU (30)
#define TK_TATEKAWA_MAR (31)
#define TK_TEIYO_MARU (32)
#define TK_TOHO_MARU (33)
#define TK_YOSHIDA_MARU (34)
#define TC_AYATOSAN (35)
#define TC_FUKU (36)
#define TC_KEISHO (37)
#define TC_SAKITO (38)
#define TC_YAMAYURI (39)
#define TC_KAMOI (40)
#define TC_TSUKINADA (41)
#define TC_SATURA (42)
#define TC_NOJIMA (43)
#define TC_IKUSHIMA (44)
#define PT_T14_538 (45)
#define PT_T38_241 (46)
#define PT_T14_541 (47)
#define PT_T14_543 (48)
#define PT_T38_245 (49)
#define PT_T14_551 (50)
#define PT_T38_253 (51)
#define PT_T14_554 (52)
#define PT_T14_839 (53)
#define PT_T14_843 (54)
#define PT_T38_256 (55)
#define PT_T38_258 (56)
#define PT_T38_261 (57)
#define PT_T14_844 (58)
#define PT_T38_264 (59)
#define PT_T14_846 (60)
#define PT_T14_553 (61)
#define PT_T38_271 (62)
#define PT_T14_848 (63)
#define PT_T14_555 (64)
#define DD_AKIGUMO (65)
#define DD_AKITSUKI (66)
#define DD_ARARE (67)
#define DD_ASAKAZE (68)
#define DD_HAKAKAZE (69)
#define DD_HAYANAMI (70)
#define DD_HUYO (71)
#define DD_IKAZUCHI (72)
#define DD_INADZUMA (73)
#define DD_KARUKAYA (74)
#define DD_KAZEGUMO (75)
#define DD_KISHINAMI (76)
#define DD_MINATSUKI (77)
#define DD_MINEKAZE (78)
#define DD_NOKAZE (79)
#define DD_NUMAKAZE (80)
#define DD_OKIKAZE (81)
#define DD_OOSHIO (82)
#define DD_SANAE (83)
#define DD_SAZANAMI (84)
#define DD_SHIKINAMI (85)
#define DD_TAMANAMI (86)
#define DD_TANIKAZE (87)
#define DD_UMIKAZE (88)
typedef int ShipName;

#define SHIP_NAME_COUNT 89

typedef struct Throttle Throttle, *PThrottle;

#define SHIP_UNARMED (0)
#define SHIP_ARMED (1)
typedef unsigned char ShipArmament;

#define CTRL_D (0x200004)
#define CTRL_V (0x2f0016)
#define CTRL_M (0x32000d)
#define CTRL_S (0x1f0013)
#define CTRL_L (0x26000c)
#define CTRL_T (0x140014)
#define CTRL_E (0x120005)
#define CTRL_R (0x130012)
#define CTRL_Q (0x100011)
#define CTRL_N (0x31000e)
typedef int CtrlKey;

typedef struct Flash Flash, *PFlash;

#define FLASH_OFF (1)
#define FLASH_ON (2)
typedef unsigned char FlashKind;

#define TENDER_AWAY (0)
#define TENDER_RESUPPLIED (1)
typedef unsigned char TenderVisit;

#define PLANES_UP (-1)
#define PLANES_CENTRE (0)
#define PLANES_DOWN (1)
typedef char DivePlanes;

typedef struct Sub Sub, *PSub;

typedef struct MineSlot MineSlot, *PMineSlot;

typedef struct TubePanel TubePanel, *PTubePanel;

typedef struct Dial Dial, *PDial;

typedef struct Periscope Periscope, *PPeriscope;

typedef struct Helm Helm, *PHelm;

#define RADAR_OFF (0)
#define RADAR_ON (1)
typedef unsigned char RadarPower;

typedef struct LevelGauge LevelGauge, *PLevelGauge;

typedef struct OxygenGauge OxygenGauge, *POxygenGauge;

typedef struct PowerPanel PowerPanel, *PPowerPanel;

typedef struct MissionHeader MissionHeader, *PMissionHeader;

typedef struct ShipSlot ShipSlot, *PShipSlot;

#define DOORS_CLOSED (0)
#define DOORS_OPEN (1)
typedef unsigned char TubeDoors;

typedef struct TubeSlot TubeSlot, *PTubeSlot;

#define PERISCOPE_DOWN (0)
#define PERISCOPE_UP (1)
typedef unsigned char PeriscopeState;

#define LOOK_AHEAD (0)
#define LOOK_STARBOARD (1)
#define LOOK_ASTERN (2)
#define LOOK_PORT (3)
typedef unsigned char PeriscopeDirection;

#define RUDDER_LEFT (-1)
#define RUDDER_CENTRE (0)
#define RUDDER_RIGHT (1)
typedef char Rudder;

#define PROP_ELECTRIC (0)
#define PROP_OFF (1)
#define PROP_DIESEL (2)
typedef unsigned char Propulsion;

#define PT_BOAT (0)
#define DESTROYER (1)
#define FREIGHTER (2)
#define TROOP_CARRIER (3)
#define TANKER (4)
#define SUB_TENDER (5)
typedef unsigned char ShipClass;

#define TUBE_IDLE (0)
#define TUBE_FIRED (1)
typedef unsigned char TubeActive;

#define LOAD_TORPEDO (0)
#define LOAD_MINE (1)
typedef unsigned char TubeLoad;

#define MAIN_SCREEN (0)
#define MAP_SCREEN (1)
typedef unsigned char MapScreen;

typedef struct SubSettings SubSettings, *PSubSettings;

#define SOUND_OFF (0)
#define SOUND_ON (1)
typedef unsigned char SoundSetting;

#define VIEW_NONE (-1)
#define VIEW_PT_000 (0)
#define VIEW_PT_030 (1)
#define VIEW_PT_060 (2)
#define VIEW_PT_090 (3)
#define VIEW_PT_120 (4)
#define VIEW_PT_150 (5)
#define VIEW_PT_180 (6)
#define VIEW_PT_210 (7)
#define VIEW_PT_240 (8)
#define VIEW_PT_270 (9)
#define VIEW_PT_300 (10)
#define VIEW_PT_330 (11)
#define VIEW_DESTROYER_000 (12)
#define VIEW_DESTROYER_030 (13)
#define VIEW_DESTROYER_060 (14)
#define VIEW_DESTROYER_090 (15)
#define VIEW_DESTROYER_120 (16)
#define VIEW_DESTROYER_150 (17)
#define VIEW_DESTROYER_180 (18)
#define VIEW_DESTROYER_210 (19)
#define VIEW_DESTROYER_240 (20)
#define VIEW_DESTROYER_270 (21)
#define VIEW_DESTROYER_300 (22)
#define VIEW_DESTROYER_330 (23)
#define VIEW_FREIGHTER_000 (24)
#define VIEW_FREIGHTER_030 (25)
#define VIEW_FREIGHTER_060 (26)
#define VIEW_FREIGHTER_090 (27)
#define VIEW_FREIGHTER_120 (28)
#define VIEW_FREIGHTER_150 (29)
#define VIEW_FREIGHTER_180 (30)
#define VIEW_FREIGHTER_210 (31)
#define VIEW_FREIGHTER_240 (32)
#define VIEW_FREIGHTER_270 (33)
#define VIEW_FREIGHTER_300 (34)
#define VIEW_FREIGHTER_330 (35)
#define VIEW_TROOP_CARRIER_000 (36)
#define VIEW_TROOP_CARRIER_030 (37)
#define VIEW_TROOP_CARRIER_060 (38)
#define VIEW_TROOP_CARRIER_090 (39)
#define VIEW_TROOP_CARRIER_120 (40)
#define VIEW_TROOP_CARRIER_150 (41)
#define VIEW_TROOP_CARRIER_180 (42)
#define VIEW_TROOP_CARRIER_210 (43)
#define VIEW_TROOP_CARRIER_240 (44)
#define VIEW_TROOP_CARRIER_270 (45)
#define VIEW_TROOP_CARRIER_300 (46)
#define VIEW_TROOP_CARRIER_330 (47)
#define VIEW_TANKER_000 (48)
#define VIEW_TANKER_030 (49)
#define VIEW_TANKER_060 (50)
#define VIEW_TANKER_090 (51)
#define VIEW_TANKER_120 (52)
#define VIEW_TANKER_150 (53)
#define VIEW_TANKER_180 (54)
#define VIEW_TANKER_210 (55)
#define VIEW_TANKER_240 (56)
#define VIEW_TANKER_270 (57)
#define VIEW_TANKER_300 (58)
#define VIEW_TANKER_330 (59)
#define VIEW_SUB_TENDER_000 (60)
#define VIEW_SUB_TENDER_030 (61)
#define VIEW_SUB_TENDER_060 (62)
#define VIEW_SUB_TENDER_090 (63)
#define VIEW_SUB_TENDER_120 (64)
#define VIEW_SUB_TENDER_150 (65)
#define VIEW_SUB_TENDER_180 (66)
#define VIEW_SUB_TENDER_210 (67)
#define VIEW_SUB_TENDER_240 (68)
#define VIEW_SUB_TENDER_270 (69)
#define VIEW_SUB_TENDER_300 (70)
#define VIEW_SUB_TENDER_330 (71)
#define VIEW_ISLAND_Q2 (72)
#define VIEW_ISLAND_Q4 (73)
#define VIEW_ISLAND_Q5 (74)
#define VIEW_ISLAND_Q6 (75)
#define VIEW_ISLAND_Q9 (76)
#define VIEW_ISLAND_Q10 (77)
#define VIEW_ISLAND_Q11 (78)
#define VIEW_ISLAND_Q13 (79)
#define VIEW_ISLAND_Q14 (80)
#define VIEW_ISLAND_Q16 (81)
#define VIEW_ISLAND_Q18 (82)
#define VIEW_ISLAND_Q19 (83)
#define VIEW_PICTURE_COUNT (84)
typedef int ViewPicture;

#define CHART_ISLAND_Q2 (0)
#define CHART_ISLAND_Q4 (1)
#define CHART_ISLAND_Q5 (3)
#define CHART_ISLAND_Q6 (5)
#define CHART_ISLAND_Q9 (6)
#define CHART_ISLAND_Q10 (8)
#define CHART_ISLAND_Q11 (9)
#define CHART_ISLAND_Q13 (10)
#define CHART_ISLAND_Q14 (13)
#define CHART_ISLAND_Q16 (14)
#define CHART_ISLAND_Q18 (15)
#define CHART_ISLAND_Q19 (17)
#define CHART_PICTURE_COUNT (18)
typedef int ChartPicture;

#define SUB_LOST (0)
#define SUB_AFLOAT (3)
typedef unsigned char SubStatus;

#define SYS_PERISCOPE 0
#define SYS_CONTROL_ROOM 1
#define SYS_RADAR 2
#define SYS_SPEED_GAUGE 3
#define SYS_DEPTH_GAUGE 4
#define SYS_HEADING_GAUGE 5
#define SYS_AFT_TORPEDO 6
#define SYS_FORWARD_TORPEDO 7
#define SYS_RADIO 8
#define SYS_FUEL_TANK 9
#define SYS_BATTERY 10
#define SYS_ENGINE_ROOM 11
#define SYS_RUDDER 12
#define SYS_DIVE_PLANES 13
#define DAMAGE_SYSTEM_COUNT 14
typedef int DamageSystem;

#define SYSTEM_INTACT (0)
#define SYSTEM_DAMAGED (1)
typedef unsigned char DamageState;

typedef struct MissionProgress MissionProgress, *PMissionProgress;

#define TASK_IN_PROGRESS (0)
#define TASK_DONE (1)
typedef unsigned char TaskState;

#define TREE_ABOUT (0)
#define TREE_LEVEL (1)
#define TREE_EXTRA_MISSIONS (2)
#define TREE_ABOUT_3 (3)
#define TREE_ABOUT_4 (4)
#define TREE_ABOUT_5 (5)
#define TREE_ABOUT_6 (6)
#define TREE_CONFIRM (7)
#define TREE_QUIT (8)
#define TREE_LOAD_SAVE (9)
#define TREE_SUB_SETTINGS (10)
#define TREE_SHIP_SETTINGS (11)
#define TREE_LOADOUT (12)
typedef int DialogTree;

typedef struct ShipSettings ShipSettings, *PShipSettings;

#define TERRAIN_WATER (0)
#define TERRAIN_SHOAL (1)
#define TERRAIN_LAND (2)
typedef int Terrain;

typedef struct SubCondition SubCondition, *PSubCondition;

typedef struct GameStatus GameStatus, *PGameStatus;

#define RAPID_SUB_OFF (0)
#define RAPID_SUB_ON (1)
typedef unsigned char RapidSub;

#define NIGHT_TIME (0)
#define DAY_TIME (1)
typedef unsigned char Daytime;

#define GAME_RUNNING (0)
#define GAME_SUSPENDED (1)
typedef unsigned char GameRunState;

#define MENUS_DISABLED (0)
#define MENUS_ENABLED (1)
typedef unsigned char MenuLock;

#define LEVEL_0 (0)
#define LEVEL_1 (1)
#define LEVEL_2 (2)
#define LEVEL_3 (3)
#define LEVEL_4 (4)
#define LEVEL_5 (5)
#define LEVEL_6 (6)
#define LEVEL_7 (7)
#define LEVEL_8 (8)
#define LEVEL_9 (9)
typedef unsigned char GameLevel;

typedef struct GameState GameState, *PGameState;

#define HIT_DAMAGED (0)
#define HIT_SUNK (1)
typedef unsigned char HitResult;

#define MENU_NONE (-1)
#define MENU_DESK (0)
#define MENU_FILE (1)
#define MENU_GAME (2)
#define MENU_REPORTS (3)
#define MENU_SETTINGS (4)
#define MENU_MISSION (5)
#define MENU_SPECIAL (6)
typedef int MenuId;

typedef struct ShipListEntry ShipListEntry, *PShipListEntry;

#define COLOR_BLACK (0)
#define COLOR_WHITE (1)
#define COLOR_BLUE (2)
#define COLOR_RED (3)
typedef int GameColor;

#define VIEW_BRIDGE (0)
#define VIEW_PERISCOPE (1)
typedef unsigned char ViewKind;

#define PANEL_ZONE_NONE (-1)
#define PANEL_ZONE_TUBES (0)
#define PANEL_ZONE_THROTTLE (1)
#define PANEL_ZONE_HELM (2)
#define PANEL_ZONE_PERISCOPE (3)
#define PANEL_ZONE_POWER (4)
#define PANEL_ZONE_COUNT (5)
typedef int PanelZone;

struct OBJECT {
    short ob_next;
    short ob_head;
    short ob_tail;
    ushort ob_type;
    ushort ob_flags;
    ushort ob_state;
    void *ob_spec;
    short ob_x;
    short ob_y;
    short ob_width;
    short ob_height;
};

struct TEDINFO {
    char *te_ptext;
    char *te_ptmplt;
    char *te_pvalid;
    short te_font;
    short te_junk1;
    short te_just;
    short te_color;
    short te_junk2;
    short te_thickness;
    short te_txtlen;
    short te_tmplen;
};

struct AESPB {
    short *control;
    short *global;
    short *intin;
    short *intout;
    void **addrin;
    void **addrout;
};

struct MFORM {
    short mf_xhot;
    short mf_yhot;
    short mf_nplanes;
    short mf_fg;
    short mf_bg;
    short mf_mask[16];
    short mf_data[16];
};

struct VDIPB {
    short *contrl;
    short *intin;
    short *ptsin;
    short *intout;
    short *ptsout;
};

struct MFDB {
    void *fd_addr;
    short fd_w;
    short fd_h;
    short fd_wdwidth;
    short fd_stand;
    short fd_nplanes;
    short fd_r1;
    short fd_r2;
    short fd_r3;
};

struct BASEPAGE {
    void *p_lowtpa;
    void *p_hitpa;
    void *p_tbase;
    int p_tlen;
    void *p_dbase;
    int p_dlen;
    void *p_bbase;
    int p_blen;
    char *p_dta;
    void *p_parent;
    int p_resrvd0;
    char *p_env;
    char p_resrvd1[80];
    char p_cmdlin[128];
};

struct UFB {
    UfbFlags ufbflg;
    UfbType ufbtyp;
    struct DFILE *ufbfh;
};

struct DFILE {
    void *handler;
    int fh;
};

struct DEVNAME {
    UfbType type;
    char name[8];
};

struct FILE {
    char *_ptr;
    int _rcnt;
    int _wcnt;
    char *_base;
    IoFlags _flag;
    sbyte _file;
    int _size;
    char _cbuff;
    byte pad_0x17[1];
};

struct Point {
    short v;
    short h;
};

struct EventRecord {
    EventWhat what;
    int message;
    int when;
    struct Point where;
    short modifiers;
};

struct Rect {
    short top;
    short left;
    short bottom;
    short right;
};

struct Picture {
    uint size;
    int left;
    int top;
    int width;
    int height;
    struct Rect frame;
    void *data;
};

struct QDGlobals {
    byte pad_0x0[162];
    byte dkGray[8];
    byte ltGray[8];
    byte gray[8];
    byte black[8];
    byte white[8];
    struct GrafPort *thePort;
};

struct GrafPort {
    byte pad_0x0[18];
    struct Rect portRect;
    byte pad_0x1a[4];
    struct Rect clipRect;
    byte pad_0x26[16];
    struct Point pnLoc;
    byte pad_0x3a[60];
};

struct Dialog {
    byte data[0x76];
};

struct MenuItem {
    char *text;
    char *shortcut;
};

struct Menu {
    char title[12];
    struct Rect titleRect;
    struct MenuItem items[20];
    int disabled[20];
    int checked[20];
    int item_count;
};

struct Throttle {
    sbyte setting;
    sbyte shown;
};

struct Flash {
    FlashKind kind;
    byte count;
    struct Rect rect;
};

struct TubeSlot {
    TubeActive active;
    TubeLoad is_mine;
    short x10;
    short y10;
    byte pad_0x6[4];
    int heading;
    int run_time;
    int x;
    int y;
    byte pad_0x1a[12];
};

struct TubePanel {
    TubeDoors stern_open;
    TubeDoors bow_open;
    int torpedoes;
    struct TubeSlot tubes[11];
};

struct Helm {
    DivePlanes dive_planes;
    Rudder rudder;
};

struct PowerPanel {
    struct Rect buttons[3];
    byte pad_0x18[8];
    Propulsion mode;
    byte pad_0x21[1];
};

struct MissionHeader {
    char orders[256];
    byte required;
    bool accomplished;
    MissionCategory category;
    byte pad_0x103[1];
    byte target_quadrant;
    byte hours;
    byte ship_count;
    byte pad_0x107[1];
};

struct MineSlot {
    int timer;
    int x10;
    int y10;
};

struct ShipSlot {
    byte next_waypoint;
    byte pad_0x1[30];
    sbyte hit_points;
    byte waypoint_count;
    byte loop_waypoint;
    int waypoint_x[21];
    int waypoint_y[21];
    int x;
    int y;
    byte pad_0xd2[8];
    int course;
    short x10;
    short y10;
    short echo_x;
    short echo_y;
    short echo_timer;
    ShipClass ship_class;
    ShipArmament armed;
    ShipName name_index;
    int speed;
};

struct Dial {
    int needle_value;
    int shown_value;
    int max;
    int needle_length;
    int value;
    short y;
    short x;
    short text_y;
    short text_x;
    struct Rect text_rect;
    byte pad_0x24[2];
};

struct Periscope {
    struct Rect button;
    PeriscopeState up;
    PeriscopeDirection direction;
};

struct LevelGauge {
    int value;
    int shown_value;
    int low_level;
    struct Rect bar_rect;
    struct Rect lamp_rect;
    short text_y;
    short text_x;
};

struct OxygenGauge {
    int value;
    int shown_value;
    struct Rect lamp_rect;
};

struct Sub {
    byte mines;
    byte next_mine_slot;
    byte pad_0x2[72];
    struct MineSlot laid_mines[11];
    byte pad_0xce[16];
    struct TubePanel tube_panel;
    byte pad_0x286[28];
    struct Dial depth;
    struct Dial speed;
    struct Dial heading;
    struct Periscope periscope;
    struct Throttle throttle;
    struct Helm helm;
    byte pad_0x322[8];
    int radar_angle;
    int radar_drawn_angle;
    RadarPower radar_on;
    byte pad_0x333[1];
    struct LevelGauge battery;
    struct LevelGauge fuel;
    struct OxygenGauge oxygen;
    int x;
    int y;
    byte pad_0x38c[4];
    short x10;
    short y10;
    struct PowerPanel power;
    struct Flash power_flash;
    struct Flash damage_flash;
    struct MissionHeader mission;
    byte pad_0x4d2[4];
    struct ShipSlot ships[9];
};

struct SubSettings {
    byte acceleration;
    byte turn_rate;
    byte dive_rate;
    byte battery;
    byte fuel;
    byte oxygen;
    byte torpedo_speed;
    byte diesel_depth;
    byte unused_cb;
    byte hull_strength;
    byte unused_cd;
};

struct MissionProgress {
    int mission_clock; /* Mission clock in screen frames (TickCount), only for timed missions; 3600 frames per unit of the time limit. Not scaled by Rapid Sub, stopped while suspended */
    int destroy_done; /* Completed Destroy missions (Growler's Flag) */
    int rescue_done; /* Completed Rescue missions (Growler's Flag) */
    int mine_done; /* Completed Mine missions (Growler's Flag) */
    int mission_count; /* Ships sunk or mines laid in the current mission, compared with the number required */
    int tender_alert; /* Detection was caused by a ship near the tender, not by the sub: suppresses the XO's detection messages */
    TaskState task_done; /* Set when the mission's task succeeds (ships sunk, rescue made, mines laid); the mission completes on returning to allied waters */
    byte pad;
};

struct ShipSettings {
    byte turn_rate; /* Ship Settings > Turn Rate; stored and saved but never read */
    sbyte cruise_speed; /* 8/10/24 while the sub is undetected */
    byte battle_speed[5]; /* Per class (PT, Destroyer, Freighter, Troop, Tanker); only read by the Radar Operator's report */
    byte aggressive[5]; /* Per class, 0xFF = attacks a detected sub */
    byte hull_hardness[5]; /* Per class; hit damage scales with 7 - value */
};

struct SubCondition {
    int hull_damage; /* Hull damage; above 50 the sub is lost */
    int pressure_strain; /* Grows below depth 30000 until Hull Strength * 180 */
    int mine_slots_used; /* Highest mine slot (1-10) laid so far */
    int unused[7]; /* Never referenced; 0 in every save */
};

struct GameStatus {
    int alarm_cooldown; /* Counts down; the detection alarm sounds at most once per 240 */
    int detection; /* > 9000 detected; decays every tick */
    int attack_cooldown; /* 60 ticks between gunfire / depth-charge attempts */
    int last_known_x; /* Sub position (map / 10) when last detected */
    int last_known_y;
    int last_known_depth;
    int horizon_y; /* Line between sky and sea in the view */
    RapidSub rapid_sub; /* Special > Rapid Sub (time x 10); switched off while a ship has the sub spotted */
    SoundSetting sound_on; /* Settings > Sound */
    Daytime daytime; /* Settings > Day time / Night time; at night visual detection is halved */
    GameRunState suspended; /* Game > Suspend / Continue: while suspended the simulation, mission clock, window clicks and keys are ignored */
    MenuLock menus_enabled; /* MENUS_DISABLED while a ship has the sub spotted (Rapid Sub and some Settings/Mission items greyed out); MENUS_ENABLED again once detection drops below 14400. The saves hold 0 or 255; any non-zero value means enabled */
    sbyte time_scale; /* 1, or 10 with Rapid Sub */
    GameLevel level; /* Settings > Level, 0 (easiest) to 9 */
    TenderVisit tender_visit; /* TENDER_RESUPPLIED after a resupply until the sub is 1000 or more from the tender again, so each visit resupplies once */
    bool aground; /* Sub has run onto an island shoal */
    SubStatus sub_afloat; /* SUB_LOST ends the game (hull damage over 50, collision, island, oxygen, mine); mission_tick then offers to load a game or quit */
    DamageState damaged_systems[DAMAGE_SYSTEM_COUNT];
};

struct GameState {
    byte pad_0x0[242];
    struct Sub sub;
};

struct ShipListEntry {
    uint tonnage;
    byte pad_0x4[2];
    char name[12];
    byte pad_0x12[18];
    byte type;
    byte pad_0x25[1];
};

/* ---- Functions ---- */
/* 00010000 */ void ENTRY_POINT();
/* 000101c2 */ void _XCEXIT();
/* 000101c8 */ void open_vwork();
/* 00010224 */ void init_toolbox();
/* 00010502 */ void DrawMenuBar();
/* 00010758 */ int MenuSelect();
/* 0001077e */ void HiliteMenu();
/* 00010858 */ void EnableItem();
/* 00010888 */ void DisableItem();
/* 000108ba */ void CheckItem();
/* 00010954 */ void set_port_clip();
/* 0001099a */ void SetPort();
/* 000109b0 */ void GetPort();
/* 000109c6 */ void GlobalToLocal();
/* 000109f4 */ void InitCursor();
/* 00010a0a */ void HideCursor();
/* 00010a22 */ void ShowCursor();
/* 00010a3a */ void SetRect();
/* 00010a64 */ void InsetRect();
/* 00010aa4 */ void OffsetRect();
/* 00010ae4 */ bool PtInRect();
/* 00010b2e */ void EraseRect();
/* 00010bc2 */ void InvertRect();
/* 00010c42 */ void FillRect();
/* 00010cbc */ void set_write_mode();
/* 00010cda */ void set_line_width();
/* 00010cf8 */ void LineTo();
/* 00010d84 */ void MoveTo();
/* 00010da6 */ void Line();
/* 00010dd6 */ int TickCount();
/* 00010e12 */ void set_fill_color();
/* 00010e30 */ void set_line_color();
/* 00010e4e */ void DrawPicture();
/* 00010e6c */ void draw_metafile();
/* 000118a4 */ void load_gex_picture();
/* 000119fe */ void DrawString();
/* 00011a50 */ void DrawChar();
/* 00011b16 */ void GetPen();
/* 00011b36 */ short swap16();
/* 00011b68 */ void swap_word_bytes();
/* 00011b9c */ int mirror_metafile_horizontally();
/* 00011e50 */ int metafile_bounds();
/* 000121e0 */ int load_resource_file();
/* 000121f4 */ GrafPort * NewPort();
/* 00012286 */ WindowPart FindWindow();
/* 000122b6 */ void draw_string_at_pen();
/* 000122ca */ void SetPt();
/* 000122e4 */ void FSOpen();
/* 00012304 */ void FSRead();
/* 00012322 */ void FSWrite();
/* 00012340 */ void FSClose();
/* 00012354 */ void SetFPos();
/* 000123a6 */ bool GetNextEvent();
/* 000124fe */ void track_menu_bar();
/* 000126c4 */ void pull_down_menu();
/* 00012bee */ void toggle_shifter_rez();
/* 00012c52 */ void load_neo_to_screen();
/* 00012d04 */ void load_neo();
/* 00012dbc */ void CopyBits();
/* 00012e54 */ void copy_mfdb_rects();
/* 00012ec0 */ void copy_mfdb();
/* 00012f30 */ void save_palette();
/* 00012f78 */ void restore_palette();
/* 00012fb8 */ Dialog * open_dialog();
/* 0001309a */ void do_dialog();
/* 0001310e */ void close_dialog();
/* 00013166 */ void main();
/* 000133fc */ void game_tick();
/* 00013542 */ void sub_update();
/* 00013766 */ void sub_speed();
/* 00013904 */ void sub_move_position();
/* 00013b72 */ void sub_turn();
/* 00013be2 */ void sub_oxygen();
/* 00013c68 */ void draw_oxygen_gauge();
/* 00013cea */ void draw_oxygen_bar();
/* 00013dc6 */ void sub_power();
/* 00013f80 */ void sub_depth();
/* 00014264 */ void torpedo_update();
/* 00014396 */ void mines_update();
/* 000145b0 */ GrafPort * create_and_set_port();
/* 000145fa */ void draw_round_gauge();
/* 0001465a */ void launch_torpedo();
/* 00014774 */ void draw_torpedo_count();
/* 000147ea */ void draw_periscope_direction_indicator();
/* 000148ec */ void draw_tube_panel();
/* 00014ba0 */ void draw_periscope_lamp();
/* 00014c40 */ void flash_button();
/* 00014cea */ void draw_power_buttons();
/* 00014d62 */ void draw_needle();
/* 00014e00 */ short isin();
/* 00014eb4 */ void radar_update();
/* 0001504a */ void radar_draw_scope();
/* 00015128 */ void update_ship_radar_echo();
/* 0001530a */ void handle_event();
/* 0001548a */ void ship_detect_sub();
/* 0001590e */ void draw_dot();
/* 00015946 */ void damage_subsystem();
/* 00015b0e */ void draw_damage_panel();
/* 00015f10 */ void ship_init();
/* 0001603e */ void ship_move();
/* 00016a4c */ short course_to();
/* 00016a90 */ int isqrt();
/* 00016b06 */ int distance();
/* 00016b52 */ int atan_sector();
/* 00016b9a */ int atan2_deg();
/* 00016ccc */ void copy_rect();
/* 00016cf0 */ void resolve_ship_contacts();
/* 000171fa */ void remove_mine();
/* 00017290 */ void draw_crosshair();
/* 00017432 */ void draw_dial_digits();
/* 0001748c */ void draw_level_readout();
/* 00017532 */ void reverse_string();
/* 00017576 */ void DrawNumber();
/* 000175e6 */ void draw_view_background();
/* 00017a08 */ void draw_control_panel();
/* 00017b34 */ void draw_helm_buttons();
/* 00017da8 */ void draw_throttle_knob();
/* 00017e28 */ void draw_sea();
/* 00017eae */ void lay_mine();
/* 00017fe8 */ void draw_tube_button();
/* 000180c8 */ void draw_mines_left();
/* 00018134 */ void redraw_mines_left();
/* 00018154 */ void draw_sky();
/* 0001829a */ void alert();
/* 000182e6 */ void init_sin_table();
/* 000185be */ void mission_tick();
/* 000189d2 */ void update_gauges();
/* 00018a80 */ void draw_dial_value();
/* 00018ae6 */ void draw_dial_needle();
/* 00018bb8 */ void update_level_readout();
/* 00018c22 */ void about_dialog();
/* 00018c5c */ int level_dialog();
/* 00018eee */ void show_target_book();
/* 00019346 */ void show_history();
/* 0001945e */ void mission_time_alert();
/* 000195c2 */ int show_text_page();
/* 0001972c */ void ask_date();
/* 00019af4 */ int parse_number();
/* 00019b54 */ void sub_settings_dialog();
/* 00019f52 */ void ship_settings_dialog();
/* 0001a366 */ void loadout_dialog();
/* 0001a5b8 */ Terrain island_at();
/* 0001a662 */ void draw_patrol_chart();
/* 0001b01e */ void draw_quadrant_chart();
/* 0001b7e4 */ void redraw_all();
/* 0001b8bc */ void redraw_port();
/* 0001bc72 */ bool save_load_dialog();
/* 0001bcf4 */ void quit_dialog();
/* 0001bd76 */ bool confirm_new_game();
/* 0001bde6 */ void save_game();
/* 0001beec */ void load_game();
/* 0001c2ae */ void show_sub_lost();
/* 0001c468 */ void ship_hit();
/* 0001d004 */ void init_ship_avoidance_island_rects();
/* 0001d21c */ void init_game_ui_state();
/* 0001db98 */ void init_tender();
/* 0001dc4e */ void init_menus();
/* 0001e1ca */ void load_ship_and_island_pictures();
/* 0001e64a */ void generate_mirrored_ship_views();
/* 0001e858 */ void copy_and_mirror_picture();
/* 0001e8d6 */ void open_and_read_allocated_file();
/* 0001e91e */ void unpack_picture();
/* 0001ea76 */ void close_file_and_free_buffer();
/* 0001ea96 */ void init_dialog_states();
/* 0001ef6a */ int level_passthrough_stub();
/* 0001ef6c */ void resupply_step_hook_stub();
/* 0001ef6e */ void swap_periscope_target_stub();
/* 0001ef70 */ void handle_content_click();
/* 0001f1dc */ void click_control_panel();
/* 0001f2b0 */ void handle_torpedo_panel_click();
/* 0001f4cc */ void handle_periscope_control_click();
/* 0001f670 */ void click_power_buttons();
/* 0001f772 */ void toggle_tube_load_from_click();
/* 0001f936 */ void click_rudder_planes();
/* 0001fa58 */ void set_throttle_from_click();
/* 0001fb28 */ void handle_ctrl_key();
/* 0001fcda */ void handle_game_key();
/* 000205e8 */ void plot_sub_on_chart();
/* 00020774 */ void show_captains_log();
/* 00020c20 */ void draw_log_frame();
/* 00020d0e */ void show_growlers_flag();
/* 00020f1c */ void handle_menu_command();
/* 000213ea */ void tender_resupply();
/* 00021610 */ void xo_report();
/* 00021aac */ void sonar_report();
/* 00021f4c */ void extra_missions_dialog();
/* 00021fce */ void start_mission();
/* 00022188 */ bool radio_message();
/* 00022244 */ void radio_message_page();
/* 000223be */ void radio_message_box();
/* 000224ae */ void morse_char();
/* 000225be */ uint extract_bit_field();
/* 000225e6 */ void read_mission_header();
/* 00022650 */ void load_mission();
/* 000226d4 */ void assign_ship_name();
/* 0002277c */ void release_names();
/* 000227b4 */ ShipClass ship_class_from_name_index();
/* 0002282a */ void read_ship_slot();
/* 000228b6 */ void radio_for_help();
/* 000228f2 */ void mission_complete();
/* 00022990 */ void morse_dot();
/* 00022a0c */ void morse_dash();
/* 00022a86 */ void play_sound();
/* 00022ad0 */ void collect_visible_ships();
/* 00022d68 */ void collect_visible_islands();
/* 0002300e */ void sort_periscope_targets_by_distance();
/* 0002310a */ void draw_periscope_view();
/* 0002361a */ void draw_periscope_mask_upper_left();
/* 00023c7c */ void draw_periscope_mask_lower_left();
/* 000242f8 */ void draw_periscope_mask_upper_right();
/* 0002499c */ void draw_periscope_mask_lower_right();
/* 000250d6 */ void _main();
/* 000252b2 */ int puts();
/* 00025344 */ int fputs();
/* 0002539e */ int setbuf();
/* 000253ee */ void exit();
/* 00025456 */ FILE * fopen();
/* 000254a8 */ FILE * freopen();
/* 000256b4 */ int fclose();
/* 00025722 */ int setnbf();
/* 0002578e */ void * malloc();
/* 000257d4 */ void * calloc();
/* 0002581a */ void free();
/* 00025842 */ int _filbf();
/* 00025964 */ int _flsbf();
/* 00025bc2 */ int _getbuf();
/* 00025c32 */ int rstmem();
/* 00025c6a */ int allmem();
/* 00025c72 */ int bldmem();
/* 00025cfa */ long sizmem();
/* 00025d0a */ void * getml();
/* 00025d20 */ void * _getml();
/* 00025e12 */ int rlsml();
/* 00025e2c */ int _rlsml();
/* 00025f82 */ UFB * chkufb();
/* 00025fd8 */ int open();
/* 00026234 */ int creat();
/* 00026266 */ int read();
/* 00026394 */ int write();
/* 00026558 */ long lseek();
/* 0002662c */ int close();
/* 00026678 */ int unlink();
/* 0002669c */ int remove();
/* 000266ae */ void _exit();
/* 000266c6 */ void * lsbrk();
/* 000266f8 */ void * sbrk();
/* 0002671c */ int rbrk();
/* 0002675e */ DFILE * dopen();
/* 00026918 */ DFILE * dcreat();
/* 0002697e */ int dclose();
/* 000269e0 */ int ddelete();
/* 00026a1e */ int dread();
/* 00026a5e */ int dwrite();
/* 00026aa2 */ long dseek();
/* 00026b06 */ long _file_io();
/* 00026b6e */ int _aux_read();
/* 00026b8c */ int _aux_write();
/* 00026bcc */ int _lst_write();
/* 00026c0c */ int _conread();
/* 00026cda */ int _conwrite();
/* 00026d44 */ int _nil_io();
/* 00026d5a */ DFILE * _dalloc();
/* 00026d96 */ void _dfree();
/* 00026da4 */ int toupper();
/* 00026dcc */ int _chreqi();
/* 00026e02 */ int _devmatch();
/* 00026efa */ char * strcat();
/* 00026f34 */ char * strncat();
/* 00026f82 */ long gemdosw();
/* 00026fca */ long gemdos();
/* 00027018 */ long bios();
/* 00027066 */ long xbios();
/* 000270b6 */ void movmem();
/* 000270de */ void setmem();
/* 000270f6 */ int ldiv();  /* call fixup lattice_ldiv */
/* 0002713a */ int lmul();  /* call fixup lattice_lmul */
/* 0002717e */ uint ulmul();  /* call fixup lattice_lmul */
/* 000271ae */ char * strcpy();
/* 000271d8 */ char * strncpy();
/* 00027216 */ int strcmp();
/* 0002725a */ int strlen();
/* 0002727e */ void v_opnvwk();
/* 000272ea */ void v_clsvwk();
/* 0002730e */ void v_clrwk();
/* 00027332 */ int vst_load_fonts();
/* 00027362 */ void vst_unload_fonts();
/* 0002738e */ void vs_clip();
/* 000273d2 */ void v_pline();
/* 0002740c */ void v_pmarker();
/* 00027446 */ void v_gtext();
/* 0002749a */ void v_fillarea();
/* 000274d4 */ void v_cellarray();
/* 0002753a */ void v_contourfill();
/* 00027574 */ void vr_recfl();
/* 000275ae */ void v_bar();
/* 000275ee */ void v_arc();
/* 0002764e */ void v_pieslice();
/* 000276ae */ void v_circle();
/* 000276f8 */ void v_ellarc();
/* 0002774a */ void v_ellpie();
/* 0002779c */ void v_ellipse();
/* 000277e0 */ void v_rbox();
/* 00027820 */ void v_rfbox();
/* 00027860 */ void v_justified();
/* 000278d2 */ int vswr_mode();
/* 00027902 */ void vs_color();
/* 00027948 */ int vsl_type();
/* 00027978 */ void vsl_udsty();
/* 000279a4 */ int vsl_width();
/* 000279d8 */ int vsl_color();
/* 00027a08 */ void vsl_ends();
/* 00027a3a */ int vsm_type();
/* 00027a6a */ int vsm_height();
/* 00027a9a */ int vsm_color();
/* 00027aca */ void vst_height();
/* 00027b20 */ int vst_point();
/* 00027b76 */ int vst_rotation();
/* 00027ba6 */ int vst_font();
/* 00027bd6 */ int vst_color();
/* 00027c06 */ int vst_effects();
/* 00027c36 */ void vst_alignment();
/* 00027c7e */ int vsf_interior();
/* 00027cae */ int vsf_style();
/* 00027cde */ int vsf_color();
/* 00027d0e */ int vsf_perimeter();
/* 00027d3e */ void vsf_udpat();
/* 00027d7e */ void vro_cpyfm();
/* 00027dcc */ void vrt_cpyfm();
/* 00027e34 */ void vr_trnfm();
/* 00027e64 */ void v_get_pixel();
/* 00027eae */ void vsc_form();
/* 00027ee8 */ void vex_timv();
/* 00027f28 */ void v_show_c();
/* 00027f54 */ void v_hide_c();
/* 00027f78 */ void vq_mouse();
/* 00027fba */ void vex_butv();
/* 00027ff2 */ void vex_motv();
/* 0002802a */ void vex_curv();
/* 00028062 */ void vq_key_s();
/* 00028096 */ void vq_extnd();
/* 000280f0 */ int vq_color();
/* 00028136 */ void vql_attributes();
/* 00028188 */ void vqm_attributes();
/* 000281da */ void vqf_attributes();
/* 00028212 */ void vqt_attributes();
/* 00028264 */ void vqt_extent();
/* 000282b6 */ int vqt_width();
/* 00028304 */ int vqt_name();
/* 00028354 */ void vq_cellarray();
/* 000283c0 */ void vqin_mode();
/* 000283fa */ void vqt_fontinfo();
/* 0002846a */ int appl_init();
/* 00028498 */ int appl_read();
/* 000284dc */ int appl_write();
/* 00028520 */ int appl_find();
/* 00028554 */ int appl_tplay();
/* 00028598 */ int appl_trecord();
/* 000285d6 */ int appl_exit();
/* 00028606 */ int objc_add();
/* 0002864a */ int objc_delete();
/* 00028688 */ int objc_draw();
/* 000286e4 */ int objc_find();
/* 00028734 */ int objc_offset();
/* 00028782 */ int objc_order();
/* 000287c6 */ int objc_edit();
/* 0002881e */ int objc_change();
/* 00028886 */ int form_do();
/* 000288c4 */ int form_dial();
/* 0002892c */ int form_alert();
/* 0002896a */ int form_error();
/* 000289a0 */ int form_center();
/* 000289f6 */ int graf_rubberbox();
/* 00028a4e */ int graf_dragbox();
/* 00028abe */ int graf_movebox();
/* 00028b12 */ int graf_growbox();
/* 00028b72 */ int graf_shrinkbox();
/* 00028bd2 */ int graf_watchbox();
/* 00028c1c */ int graf_slidebox();
/* 00028c66 */ int graf_handle();
/* 00028cb4 */ int graf_mouse();
/* 00028cf2 */ int graf_mkstate();
/* 00028d42 */ int wind_create();
/* 00028d90 */ int wind_open();
/* 00028dde */ int wind_close();
/* 00028e14 */ int wind_delete();
/* 00028e4a */ int wind_get();
/* 00028ea6 */ int wind_set();
/* 00028efa */ int wind_find();
/* 00028f36 */ int wind_update();
/* 00028f6c */ int wind_calc();
/* 00028fe2 */ int rsrc_load();
/* 00029018 */ int rsrc_free();
/* 00029046 */ int rsrc_gaddr();
/* 00029094 */ int rsrc_saddr();
/* 000290d8 */ int rsrc_obfix();
/* 00029116 */ short vdi();
/* 00029120 */ short aes();

/* ---- Globals ---- */
/* Atari system variables and shifter register. */
#define _vbclock (*(uint *)0x462L)
#define conterm (*(byte *)0x484L)
/* 0002912e */ extern VDIPB _VDIpb;
/* 00029142 */ extern AESPB _AESpb;
/* 0002915a */ extern short contrl[12];
/* 00029172 */ extern short intin[256];
/* 00029372 */ extern short ptsin[256];
/* 00029572 */ extern short intout[256];
/* 00029772 */ extern short ptsout[256];
/* 00029972 */ extern short global[15];
/* 0002999a */ extern char _iname[32];
/* 000299ba */ extern char _oname[32];
/* 000299da */ extern int _heap_start;
/* 000299de */ extern int _brk;
/* 000299e2 */ extern int _brk_left;
/* 000299ea */ extern int _OSERR;
/* 000299ee */ extern BASEPAGE * _basepage;
/* 000299f2 */ extern int port_count;
/* 000299f6 */ extern UpdateRequest update_pending;
/* 00029a6c */ extern int _heap_size;
/* 00029cde */ extern char save_name[6];
/* 00029ce4 */ extern char load_name[6];
/* 00029ee6 */ extern char rapid_sub_key[2];
/* 00029f4e */ extern byte unused_flag;
/* 00029f5c */ extern MenuId menu_game;
/* 00029f60 */ extern MenuId menu_reports;
/* 00029f64 */ extern MenuId menu_settings;
/* 00029f68 */ extern MenuId menu_mission;
/* 00029f6c */ extern MenuId menu_special;
/* 00029f70 */ extern Rect screen_rect;
/* 00029f78 */ extern Rect port_rects[9];
/* 00029fc0 */ extern MapScreen g_map_mode;
/* 00029fc1 */ extern ViewKind g_periscope_mode;
/* 00029fc4 */ extern byte snd_radar_ping[14];
/* 00029fd2 */ extern byte snd_gunfire[14];
/* 00029fe0 */ extern byte snd_torpedo_launch[14];
/* 00029fee */ extern byte snd_depth_charge[14];
/* 00029ffc */ extern byte snd_click[14];
/* 0002a00a */ extern byte snd_alarm[14];
/* 0002a018 */ extern byte snd_pressure[14];
/* 0002a026 */ extern byte snd_pump[14];
/* 0002a034 */ extern byte snd_explosion_1[14];
/* 0002a042 */ extern byte snd_explosion_2[14];
/* 0002a050 */ extern byte snd_morse_dash[14];
/* 0002a05e */ extern byte snd_morse_dot[14];
/* 0002a06c */ extern byte morse_table[44];
/* 0002a098 */ extern short atan_table[91];
/* 0002a5a2 */ extern DEVNAME _devtab[24];
/* 0002a69e */ extern char * _devnames;
/* 0002a6a2 */ extern byte _gemdos_args[176];
/* 0002a752 */ extern byte _bios_args[24];
/* 0002a76a */ extern byte _xbios_args[80];
/* 0002a7ba */ extern Errno errno;
/* 0002a7be */ extern int _bufsiz;
/* 0002a7c2 */ extern int _mpool;
/* 0002a7c6 */ extern int _mpool_units;
/* 0002a7ca */ extern int _mfree;
/* 0002a7ce */ extern int _mfree_units;
/* 0002a7d2 */ extern int _iomode;
/* 0002a7d6 */ extern CtypeFlags _ctype[257];
/* 0002a8da */ extern int _nufbs;
/* 0002a8de */ extern int _fmode;
/* 0002a8e2 */ extern ulong _stack_size;
/* 0002a8e6 */ extern short gl_hchar;
/* 0002a8e8 */ extern short gl_wbox;
/* 0002a8ea */ extern short gl_wchar;
/* 0002a8ec */ extern short gl_hbox;
/* 0002a8ee */ extern short phys_handle;
/* 0002a8f0 */ extern short vdi_handle;
/* 0002a90a */ extern short desk_x;
/* 0002a90c */ extern short desk_y;
/* 0002a90e */ extern short desk_h;
/* 0002a910 */ extern short desk_w;
/* 0002a91a */ extern CursorState cursor_state;
/* 0002a91c */ extern short unused_toolbox_word;
/* 0002ad36 */ extern short work_in[11];
/* 0002ad4c */ extern short work_out[57];
/* 0002add8 */ extern short psg_mixer;
/* 0002adda */ extern short level_choice;
/* 0002addc */ extern MouseLatch mouse_latch;
/* 0002ade0 */ extern QDGlobals * qd;
/* 0002ade4 */ extern GrafPort * screen_port;
/* 0002ade8 */ extern MFDB screen_mfdb;
/* 0002adfc */ extern MFDB menu_save_mfdb;
/* 0002ae10 */ extern Menu menus[9];
/* 0002ba28 */ extern int menu_count;
/* 0002ba2c */ extern GrafPort * port_list[8];
/* 0002ba4c */ extern MenuId menu_hit_menu;
/* 0002ba50 */ extern int menu_hit_item;
/* 0002ba54 */ extern short saved_palette[16];
/* 0002ba74 */ extern short dlg_x;
/* 0002ba76 */ extern short dlg_y;
/* 0002ba78 */ extern short dlg_h;
/* 0002ba7a */ extern short dlg_w;
/* 0002ba7c */ extern OBJECT * dlg_tree;
/* 0002ba80 */ extern SubCondition g_condition;
/* 0002baa8 */ extern GameStatus g_status;
/* 0002badc */ extern MissionProgress g_progress;
/* 0002bb04 */ extern ShipSettings g_ship_settings;
/* 0002cc96 */ extern int g_ship_dt;
/* 0002cc9a */ extern int g_dt;
/* 0002cc9e */ extern int g_last_tick;
/* 0002cca2 */ extern int g_dt_ticks;
/* 0002cca6 */ extern int radar_tick;
/* 0002ccaa */ extern int radar_last_tick;
/* 0002ccc3 */ extern SubSettings g_sub_settings;
/* 0002ccce */ extern byte mine_hit_reported;
/* 0002ccd0 */ extern Rect island_rects[12];
/* 0002cd30 */ extern short g_name_used[SHIP_NAME_COUNT];
/* 0002cde2 */ extern short g_date;
/* 0002cde4 */ extern MFDB pic_main_screen;
/* 0002cdf8 */ extern MFDB pic_title;
/* 0002ce0c */ extern MFDB pic_map_screen;
/* 0002ce20 */ extern MFDB back_screen;
/* 0002ce34 */ extern Rect panel_zones[PANEL_ZONE_COUNT];
/* 0002ce5c */ extern Rect island_chart_rects[12];
/* 0002ceec */ extern int island_quadrants[12];
/* 0002cf1c */ extern GrafPort * port_instruments;
/* 0002cf20 */ extern GrafPort * port_minichart;
/* 0002cf24 */ extern GrafPort * port_damage;
/* 0002cf28 */ extern GrafPort * port_view;
/* 0002cf2c */ extern GrafPort * port_panel;
/* 0002cf30 */ extern GrafPort * port_map;
/* 0002cf34 */ extern GrafPort * port_view_alt;
/* 0002cf38 */ extern GrafPort * port_mine_control;
/* 0002cf3c */ extern GrafPort * port_lower_right;
/* 0002cf40 */ extern Rect tube_rects[11];
/* 0002cf98 */ extern Rect stern_doors_rect;
/* 0002cfa0 */ extern Rect bow_doors_rect;
/* 0002cfa8 */ extern short sin_table[91];
/* 0002d05e */ extern Rect helm_up_rect;
/* 0002d066 */ extern Rect helm_left_rect;
/* 0002d06e */ extern Rect helm_right_rect;
/* 0002d076 */ extern Rect helm_down_rect;
/* 0002d07e */ extern Rect helm_centre_rect;
/* 0002d086 */ extern Rect helm_left_lit;
/* 0002d08e */ extern Rect helm_right_lit;
/* 0002d096 */ extern Rect helm_up_lit;
/* 0002d09e */ extern Rect helm_down_lit;
/* 0002d0a6 */ extern Rect helm_centre_lit;
/* 0002d0ae */ extern Rect lamp_lit;
/* 0002d0b6 */ extern Rect power_button_lit;
/* 0002d0be */ extern Rect door_button_lit;
/* 0002d0c6 */ extern Rect helm_left_unlit;
/* 0002d0ce */ extern Rect helm_right_unlit;
/* 0002d0d6 */ extern Rect helm_up_unlit;
/* 0002d0de */ extern Rect helm_down_unlit;
/* 0002d0e6 */ extern Rect helm_centre_unlit;
/* 0002d0ee */ extern Rect lamp_unlit;
/* 0002d0f6 */ extern Rect power_button_unlit;
/* 0002d0fe */ extern Rect door_button_unlit;
/* 0002d106 */ extern Rect helm_left_pos;
/* 0002d10e */ extern Rect helm_right_pos;
/* 0002d116 */ extern Rect helm_up_pos;
/* 0002d11e */ extern Rect helm_down_pos;
/* 0002d126 */ extern Rect helm_centre_pos;
/* 0002d16e */ extern Picture chart_pictures[CHART_PICTURE_COUNT];
/* 0002d3ae */ extern Picture view_pictures[VIEW_PICTURE_COUNT];
/* 0002de2e */ extern Picture pic_cracked_gauge;
/* 0002de4e */ extern Picture pic_cracked_view;
/* 0002de6e */ extern Rect mine_rects[11];
/* 0002dec6 */ extern Rect chart_number_rect;
/* 0002dec6 */ extern Rect mines_left_rect;
/* 0002ded2 */ extern void * phys_screen;
/* 0002ded6 */ extern int view_distance[10];
/* 0002defe */ extern long view_bearing[10];
/* 0002df26 */ extern ViewPicture view_object[10];
/* 0002df4e */ extern int view_count;
/* 0002df52 */ extern char easter_egg_text[26];
/* 0002df6c */ extern int _argc;
/* 0002df70 */ extern char * _argv[32];
/* 0002dff0 */ extern FILE _iob[20];
/* 0002e1d0 */ extern char _xlatbuf[128];
/* 0002e254 */ extern DFILE _dfiles[20];
/* 0002e2f4 */ extern int _os_sp;
/* 0002e2f8 */ extern UFB _ufbs[20];
#define shiftmd (*(byte *)0xff8260L)

#endif /* GATO_H */
