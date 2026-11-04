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

typedef enum XBIOS_FN {
    Initmous=0,
    Ssbrk=1,
    Physbase=2,
    Logbase=3,
    Getrez=4,
    Setscreen=5,
    Setpalette=6,
    Setcolor=7,
    Floprd=8,
    Flopwr=9,
    Flopfmt=10,
    Midiws=12,
    Mfpint=13,
    Iorec=14,
    Rsconf=15,
    Keytbl=16,
    Random=17,
    Protobt=18,
    Flopver=19,
    Scrdmp=20,
    Cursconf=21,
    Settime=22,
    Gettime=23,
    Bioskeys=24,
    Ikbdws=25,
    Jdisint=26,
    Jenabint=27,
    Giaccess=28,
    Offgibit=29,
    Ongibit=30,
    Xbtimer=31,
    Dosound=32,
    Setprt=33,
    Kbdvbase=34,
    Kbrate=35,
    Prtblk=36,
    Vsync=37,
    Supexec=38,
    Puntaes=39,
    Blitmode=64
} XBIOS_FN;

typedef enum VDI_LOGIC_OP {
    ALL_WHITE=0,
    S_AND_D=1,
    S_AND_NOTD=2,
    S_ONLY=3,
    NOTS_AND_D=4,
    D_ONLY=5,
    S_XOR_D=6,
    S_OR_D=7,
    NOT_SORD=8,
    NOT_SXORD=9,
    NOT_D=10,
    S_OR_NOTD=11,
    NOT_S=12,
    NOTS_OR_D=13,
    NOT_SANDD=14,
    ALL_BLACK=15
} VDI_LOGIC_OP;

typedef struct AESPB AESPB, *PAESPB;

typedef enum RSRC_TYPE {
    R_TREE=0,
    R_OBJECT=1,
    R_TEDINFO=2,
    R_ICONBLK=3,
    R_BITBLK=4,
    R_STRING=5,
    R_IMAGEDATA=6,
    R_OBSPEC=7,
    R_TEPTEXT=8,
    R_TEPTMPLT=9,
    R_TEPVALID=10,
    R_IBPMASK=11,
    R_IBPDATA=12,
    R_IBPTEXT=13,
    R_BIPDATA=14,
    R_FRSTR=15,
    R_FRIMG=16
} RSRC_TYPE;

typedef enum VDI_LINE_STYLE {
    SOLID=1,
    LONGDASH=2,
    DOT=3,
    DASHDOT=4,
    DASH=5,
    DASH2DOT=6,
    USERLINE=7
} VDI_LINE_STYLE;

typedef enum VDI_TEXT_EFFECT {
    TXT_NORMAL=0,
    TXT_THICKENED=1,
    TXT_LIGHT=2,
    TXT_SKEWED=4,
    TXT_UNDERLINED=8,
    TXT_OUTLINED=16,
    TXT_SHADOWED=32
} VDI_TEXT_EFFECT;

typedef struct MFORM MFORM, *PMFORM;

typedef enum VDI_FILL_STYLE {
    PAT_SHADE_1=1,
    PAT_SHADE_2=2,
    PAT_SHADE_3=3,
    PAT_SHADE_4=4,
    PAT_SHADE_5=5,
    PAT_SHADE_6=6,
    PAT_SHADE_7=7,
    PAT_SHADE_8=8,
    PAT_BRICK=9,
    PAT_DIAGONAL_BRICK=10,
    PAT_GRASS=11,
    PAT_TREES=12,
    PAT_DASHED_CROSS=13,
    PAT_COBBLESTONE=14,
    PAT_SAND=15,
    PAT_ROUGH_WEAVE=16,
    PAT_QUILT=17,
    PAT_PATTERNED_CROSS=18,
    PAT_BALLS=19,
    PAT_VERTICAL_SCALES=20,
    PAT_DIAGONAL_SCALES=21,
    PAT_CHECKER=22,
    PAT_FILLED_DIAMOND=23,
    PAT_HERRINGBONE=24
} VDI_FILL_STYLE;

typedef struct VDIPB VDIPB, *PVDIPB;

typedef enum GEMDOS_FN {
    Pterm0=0,
    Cconin=1,
    Cconout=2,
    Cauxin=3,
    Cauxout=4,
    Cprnout=5,
    Crawio=6,
    Crawcin=7,
    Cnecin=8,
    Cconws=9,
    Cconrs=10,
    Cconis=11,
    Dsetdrv=14,
    Cconos=16,
    Cprnos=17,
    Cauxis=18,
    Cauxos=19,
    Dgetdrv=25,
    Fsetdta=26,
    Super=32,
    Tgetdate=42,
    Tsetdate=43,
    Tgettime=44,
    Tsettime=45,
    Fgetdta=47,
    Sversion=48,
    Ptermres=49,
    Dfree=54,
    Dcreate=57,
    Ddelete=58,
    Dsetpath=59,
    Fcreate=60,
    Fopen=61,
    Fclose=62,
    Fread=63,
    Fwrite=64,
    Fdelete=65,
    Fseek=66,
    Fattrib=67,
    Fdup=69,
    Fforce=70,
    Dgetpath=71,
    Malloc=72,
    Mfree=73,
    Mshrink=74,
    Pexec=75,
    Pterm=76,
    Fsfirst=78,
    Fsnext=79,
    Frename=86,
    Fdatime=87
} GEMDOS_FN;

typedef enum GRAF_MOUSE_FORM {
    ARROW=0,
    TEXT_CRSR=1,
    HOURGLASS=2,
    POINT_HAND=3,
    FLAT_HAND=4,
    THIN_CROSS=5,
    THICK_CROSS=6,
    OUTLN_CROSS=7,
    USER_DEF=255,
    M_OFF=256,
    M_ON=257
} GRAF_MOUSE_FORM;

typedef enum BIOS_FN {
    Getmpb=0,
    Bconstat=1,
    Bconin=2,
    Bconout=3,
    Rwabs=4,
    Setexc=5,
    Tickcal=6,
    Getbpb=7,
    Bcostat=8,
    Mediach=9,
    Drvmap=10,
    Kbshift=11
} BIOS_FN;

typedef struct MFDB MFDB, *PMFDB;

typedef enum WIND_UPDATE_MODE {
    END_UPDATE=0,
    BEG_UPDATE=1,
    END_MCTRL=2,
    BEG_MCTRL=3
} WIND_UPDATE_MODE;

typedef struct BASEPAGE BASEPAGE, *PBASEPAGE;

typedef enum VDI_INTERIOR {
    FIS_HOLLOW=0,
    FIS_SOLID=1,
    FIS_PATTERN=2,
    FIS_HATCH=3,
    FIS_USER=4
} VDI_INTERIOR;

typedef enum VDI_WRMODE {
    MD_REPLACE=1,
    MD_TRANS=2,
    MD_XOR=3,
    MD_ERASE=4
} VDI_WRMODE;

typedef enum FMD_MODE {
    FMD_START=0,
    FMD_GROW=1,
    FMD_SHRINK=2,
    FMD_FINISH=3
} FMD_MODE;

typedef enum CtypeFlags {
    _NONE=0,
    _U=1,
    _L=2,
    _N=4,
    _S=8,
    _P=16,
    _C=32,
    _B=64,
    _X=128
} CtypeFlags;

typedef enum OpenFlags {
    O_RDONLY=0,
    O_WRONLY=1,
    O_RDWR=2,
    O_NDELAY=4,
    O_APPEND=8,
    O_SDRW=16,
    O_SDW=32,
    O_SDN=64,
    O_PVT=128,
    O_CREAT=256,
    O_TRUNC=512,
    O_EXCL=1024,
    O_UNIQ=8192,
    O_TEMP=16384,
    O_RAW=32768
} OpenFlags;

typedef struct UFB UFB, *PUFB;

typedef enum UfbFlags {
    UFB_AP=8,
    UFB_NT=16,
    UFB_WA=32,
    UFB_RA=64,
    UFB_OP=128
} UfbFlags;

typedef enum UfbType {
    D_DISK=0,
    D_CON=1,
    D_PRN=2,
    D_AUX=3,
    D_NULL=4
} UfbType;

typedef struct DFILE DFILE, *PDFILE;

typedef struct DEVNAME DEVNAME, *PDEVNAME;

typedef enum Errno {
    EOSERR=-1,
    EPERM=1,
    ENOENT=2,
    ESRCH=3,
    EINTR=4,
    EIO=5,
    ENXIO=6,
    E2BIG=7,
    ENOEXEC=8,
    EBADF=9,
    ECHILD=10,
    EAGAIN=11,
    ENOMEM=12,
    EACCES=13,
    EFAULT=14,
    ENOTBLK=15,
    EBUSY=16,
    EEXIST=17,
    EXDEV=18,
    ENODEV=19,
    ENOTDIR=20,
    EISDIR=21,
    EINVAL=22,
    ENFILE=23,
    EMFILE=24,
    ENOTTY=25,
    ETXTBSY=26,
    EFBIG=27,
    ENOSPC=28,
    ESPIPE=29,
    EROFS=30,
    EMLINK=31,
    EPIPE=32,
    EDOM=33,
    ERANGE=34
} Errno;

typedef struct FILE FILE, *PFILE;

typedef enum IoFlags {
    _IO_NONE=0,
    _IOREAD=1,
    _IOWRT=2,
    _IONBF=4,
    _IOMYBUF=8,
    _IOEOF=16,
    _IOERR=32,
    _IOLBF=64,
    _IORW=128
} IoFlags;

typedef enum SeekWhence {
    SEEK_SET=0,
    SEEK_CUR=1,
    SEEK_END=2
} SeekWhence;

typedef struct EventRecord EventRecord, *PEventRecord;

typedef enum EventWhat {
    nullEvent=0,
    mouseDown=1,
    keyDown=3,
    updateEvt=6
} EventWhat;

typedef struct Point Point, *PPoint;

typedef enum CursorState {
    CURSOR_ARROW=0
} CursorState;

typedef struct Rect Rect, *PRect;

typedef struct Picture Picture, *PPicture;

typedef struct QDGlobals QDGlobals, *PQDGlobals;

typedef struct GrafPort GrafPort, *PGrafPort;

typedef struct Dialog Dialog, *PDialog;

typedef enum PosMode {
    fsAtMark=0,
    fsFromStart=1,
    fsFromLEOF=2,
    fsFromMark=3
} PosMode;

typedef enum UpdateRequest {
    UPDATE_NONE=0,
    UPDATE_REQUESTED=1
} UpdateRequest;

typedef struct Menu Menu, *PMenu;

typedef struct MenuItem MenuItem, *PMenuItem;

typedef enum MouseLatch {
    MOUSE_RELEASED=0,
    MOUSE_HELD=1
} MouseLatch;

typedef enum WindowPart {
    inDesk=0,
    inMenuBar=1,
    inContent=3
} WindowPart;

typedef enum MissionCategory {
    MISSION_DESTROY=1,
    MISSION_RESCUE=2,
    MISSION_MINE=3
} MissionCategory;

typedef enum ShipName {
    SHIP_NONE=-1,
    FR_AIYO_MARU=0,
    FR_ASAHI_MARU=1,
    FR_ASAKA_MARU=2,
    FR_ASOSAN_MARU=3,
    FR_AWATA_MARU=4,
    FR_BUYU_MARU=5,
    FR_FUJIKAWA_MAR=6,
    FR_GOSHU_MARU=7,
    FR_HAVRE_MARU=8,
    FR_HIROKAWA_MAR=9,
    FR_HORAI_MARU=10,
    FR_KAGA_MARU=11,
    FR_KIMIKAWA_MAR=12,
    FR_KIMISHIMA_MA=13,
    FR_KINUGAWA_MAR=14,
    FR_KOBE_MARU=15,
    FR_NAGARA_MARU=16,
    FR_NAGOYO_MARU=17,
    FR_NICHIYU_MARU=18,
    FR_SAGARA_MARU=19,
    FR_SANUKI_MARU=20,
    FR_SHINKO_MARU=21,
    FR_TAKCHICHO_MA=22,
    FR_TAKAO_MARU=23,
    FR_YAMAURA_MARU=24,
    TK_GENYO_MARU=25,
    TK_GOYO_MARU=26,
    TK_HONAN_MARU=27,
    TK_KOKUYO_MARU=28,
    TK_KYOKUTO_MARU=29,
    TK_NARUTO_MARU=30,
    TK_TATEKAWA_MAR=31,
    TK_TEIYO_MARU=32,
    TK_TOHO_MARU=33,
    TK_YOSHIDA_MARU=34,
    TC_AYATOSAN=35,
    TC_FUKU=36,
    TC_KEISHO=37,
    TC_SAKITO=38,
    TC_YAMAYURI=39,
    TC_KAMOI=40,
    TC_TSUKINADA=41,
    TC_SATURA=42,
    TC_NOJIMA=43,
    TC_IKUSHIMA=44,
    PT_T14_538=45,
    PT_T38_241=46,
    PT_T14_541=47,
    PT_T14_543=48,
    PT_T38_245=49,
    PT_T14_551=50,
    PT_T38_253=51,
    PT_T14_554=52,
    PT_T14_839=53,
    PT_T14_843=54,
    PT_T38_256=55,
    PT_T38_258=56,
    PT_T38_261=57,
    PT_T14_844=58,
    PT_T38_264=59,
    PT_T14_846=60,
    PT_T14_553=61,
    PT_T38_271=62,
    PT_T14_848=63,
    PT_T14_555=64,
    DD_AKIGUMO=65,
    DD_AKITSUKI=66,
    DD_ARARE=67,
    DD_ASAKAZE=68,
    DD_HAKAKAZE=69,
    DD_HAYANAMI=70,
    DD_HUYO=71,
    DD_IKAZUCHI=72,
    DD_INADZUMA=73,
    DD_KARUKAYA=74,
    DD_KAZEGUMO=75,
    DD_KISHINAMI=76,
    DD_MINATSUKI=77,
    DD_MINEKAZE=78,
    DD_NOKAZE=79,
    DD_NUMAKAZE=80,
    DD_OKIKAZE=81,
    DD_OOSHIO=82,
    DD_SANAE=83,
    DD_SAZANAMI=84,
    DD_SHIKINAMI=85,
    DD_TAMANAMI=86,
    DD_TANIKAZE=87,
    DD_UMIKAZE=88
} ShipName;

#define SHIP_NAME_COUNT 89

typedef struct Throttle Throttle, *PThrottle;

typedef enum ShipArmament {
    SHIP_UNARMED=0,
    SHIP_ARMED=1
} ShipArmament;

typedef enum CtrlKey {
    CTRL_D=0x200004,
    CTRL_V=0x2f0016,
    CTRL_M=0x32000d,
    CTRL_S=0x1f0013,
    CTRL_L=0x26000c,
    CTRL_T=0x140014,
    CTRL_E=0x120005,
    CTRL_R=0x130012,
    CTRL_Q=0x100011,
    CTRL_N=0x31000e
} CtrlKey;

typedef struct Flash Flash, *PFlash;

typedef enum FlashKind {
    FLASH_OFF=1,
    FLASH_ON=2
} FlashKind;

typedef enum TenderVisit {
    TENDER_AWAY=0,
    TENDER_RESUPPLIED=1
} TenderVisit;

typedef enum DivePlanes {
    PLANES_UP=-1,
    PLANES_CENTRE=0,
    PLANES_DOWN=1
} DivePlanes;

typedef struct Sub Sub, *PSub;

typedef struct MineSlot MineSlot, *PMineSlot;

typedef struct TubePanel TubePanel, *PTubePanel;

typedef struct Dial Dial, *PDial;

typedef struct Periscope Periscope, *PPeriscope;

typedef struct Helm Helm, *PHelm;

typedef enum RadarPower {
    RADAR_OFF=0,
    RADAR_ON=1
} RadarPower;

typedef struct LevelGauge LevelGauge, *PLevelGauge;

typedef struct OxygenGauge OxygenGauge, *POxygenGauge;

typedef struct PowerPanel PowerPanel, *PPowerPanel;

typedef struct MissionHeader MissionHeader, *PMissionHeader;

typedef struct ShipSlot ShipSlot, *PShipSlot;

typedef enum TubeDoors {
    DOORS_CLOSED=0,
    DOORS_OPEN=1
} TubeDoors;

typedef struct TubeSlot TubeSlot, *PTubeSlot;

typedef enum PeriscopeState {
    PERISCOPE_DOWN=0,
    PERISCOPE_UP=1
} PeriscopeState;

typedef enum PeriscopeDirection {
    LOOK_AHEAD=0,
    LOOK_STARBOARD=1,
    LOOK_ASTERN=2,
    LOOK_PORT=3
} PeriscopeDirection;

typedef enum Rudder {
    RUDDER_LEFT=-1,
    RUDDER_CENTRE=0,
    RUDDER_RIGHT=1
} Rudder;

typedef enum Propulsion {
    PROP_ELECTRIC=0,
    PROP_OFF=1,
    PROP_DIESEL=2
} Propulsion;

typedef enum ShipClass {
    PT_BOAT=0,
    DESTROYER=1,
    FREIGHTER=2,
    TROOP_CARRIER=3,
    TANKER=4,
    SUB_TENDER=5
} ShipClass;

typedef enum TubeActive {
    TUBE_IDLE=0,
    TUBE_FIRED=1
} TubeActive;

typedef enum TubeLoad {
    LOAD_TORPEDO=0,
    LOAD_MINE=1
} TubeLoad;

typedef enum MapScreen {
    MAIN_SCREEN=0,
    MAP_SCREEN=1
} MapScreen;

typedef struct SubSettings SubSettings, *PSubSettings;

typedef enum SoundSetting {
    SOUND_OFF=0,
    SOUND_ON=1
} SoundSetting;

typedef enum ViewPicture {
    VIEW_NONE=-1,
    VIEW_PT_000=0,
    VIEW_PT_030=1,
    VIEW_PT_060=2,
    VIEW_PT_090=3,
    VIEW_PT_120=4,
    VIEW_PT_150=5,
    VIEW_PT_180=6,
    VIEW_PT_210=7,
    VIEW_PT_240=8,
    VIEW_PT_270=9,
    VIEW_PT_300=10,
    VIEW_PT_330=11,
    VIEW_DESTROYER_000=12,
    VIEW_DESTROYER_030=13,
    VIEW_DESTROYER_060=14,
    VIEW_DESTROYER_090=15,
    VIEW_DESTROYER_120=16,
    VIEW_DESTROYER_150=17,
    VIEW_DESTROYER_180=18,
    VIEW_DESTROYER_210=19,
    VIEW_DESTROYER_240=20,
    VIEW_DESTROYER_270=21,
    VIEW_DESTROYER_300=22,
    VIEW_DESTROYER_330=23,
    VIEW_FREIGHTER_000=24,
    VIEW_FREIGHTER_030=25,
    VIEW_FREIGHTER_060=26,
    VIEW_FREIGHTER_090=27,
    VIEW_FREIGHTER_120=28,
    VIEW_FREIGHTER_150=29,
    VIEW_FREIGHTER_180=30,
    VIEW_FREIGHTER_210=31,
    VIEW_FREIGHTER_240=32,
    VIEW_FREIGHTER_270=33,
    VIEW_FREIGHTER_300=34,
    VIEW_FREIGHTER_330=35,
    VIEW_TROOP_CARRIER_000=36,
    VIEW_TROOP_CARRIER_030=37,
    VIEW_TROOP_CARRIER_060=38,
    VIEW_TROOP_CARRIER_090=39,
    VIEW_TROOP_CARRIER_120=40,
    VIEW_TROOP_CARRIER_150=41,
    VIEW_TROOP_CARRIER_180=42,
    VIEW_TROOP_CARRIER_210=43,
    VIEW_TROOP_CARRIER_240=44,
    VIEW_TROOP_CARRIER_270=45,
    VIEW_TROOP_CARRIER_300=46,
    VIEW_TROOP_CARRIER_330=47,
    VIEW_TANKER_000=48,
    VIEW_TANKER_030=49,
    VIEW_TANKER_060=50,
    VIEW_TANKER_090=51,
    VIEW_TANKER_120=52,
    VIEW_TANKER_150=53,
    VIEW_TANKER_180=54,
    VIEW_TANKER_210=55,
    VIEW_TANKER_240=56,
    VIEW_TANKER_270=57,
    VIEW_TANKER_300=58,
    VIEW_TANKER_330=59,
    VIEW_SUB_TENDER_000=60,
    VIEW_SUB_TENDER_030=61,
    VIEW_SUB_TENDER_060=62,
    VIEW_SUB_TENDER_090=63,
    VIEW_SUB_TENDER_120=64,
    VIEW_SUB_TENDER_150=65,
    VIEW_SUB_TENDER_180=66,
    VIEW_SUB_TENDER_210=67,
    VIEW_SUB_TENDER_240=68,
    VIEW_SUB_TENDER_270=69,
    VIEW_SUB_TENDER_300=70,
    VIEW_SUB_TENDER_330=71,
    VIEW_ISLAND_Q2=72,
    VIEW_ISLAND_Q4=73,
    VIEW_ISLAND_Q5=74,
    VIEW_ISLAND_Q6=75,
    VIEW_ISLAND_Q9=76,
    VIEW_ISLAND_Q10=77,
    VIEW_ISLAND_Q11=78,
    VIEW_ISLAND_Q13=79,
    VIEW_ISLAND_Q14=80,
    VIEW_ISLAND_Q16=81,
    VIEW_ISLAND_Q18=82,
    VIEW_ISLAND_Q19=83,
    VIEW_PICTURE_COUNT=84
} ViewPicture;

typedef enum ChartPicture {
    CHART_ISLAND_Q2=0,
    CHART_ISLAND_Q4=1,
    CHART_ISLAND_Q5=3,
    CHART_ISLAND_Q6=5,
    CHART_ISLAND_Q9=6,
    CHART_ISLAND_Q10=8,
    CHART_ISLAND_Q11=9,
    CHART_ISLAND_Q13=10,
    CHART_ISLAND_Q14=13,
    CHART_ISLAND_Q16=14,
    CHART_ISLAND_Q18=15,
    CHART_ISLAND_Q19=17,
    CHART_PICTURE_COUNT=18
} ChartPicture;

typedef enum SubStatus {
    SUB_LOST=0,
    SUB_AFLOAT=3
} SubStatus;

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

typedef enum DamageState {
    SYSTEM_INTACT=0,
    SYSTEM_DAMAGED=1
} DamageState;

typedef struct MissionProgress MissionProgress, *PMissionProgress;

typedef enum TaskState {
    TASK_IN_PROGRESS=0,
    TASK_DONE=1
} TaskState;

typedef enum DialogTree {
    TREE_ABOUT=0,
    TREE_LEVEL=1,
    TREE_EXTRA_MISSIONS=2,
    TREE_ABOUT_3=3,
    TREE_ABOUT_4=4,
    TREE_ABOUT_5=5,
    TREE_ABOUT_6=6,
    TREE_CONFIRM=7,
    TREE_QUIT=8,
    TREE_LOAD_SAVE=9,
    TREE_SUB_SETTINGS=10,
    TREE_SHIP_SETTINGS=11,
    TREE_LOADOUT=12
} DialogTree;

typedef struct ShipSettings ShipSettings, *PShipSettings;

typedef enum Terrain {
    TERRAIN_WATER=0,
    TERRAIN_SHOAL=1,
    TERRAIN_LAND=2
} Terrain;

typedef struct SubCondition SubCondition, *PSubCondition;

typedef struct GameStatus GameStatus, *PGameStatus;

typedef enum RapidSub {
    RAPID_SUB_OFF=0,
    RAPID_SUB_ON=1
} RapidSub;

typedef enum Daytime {
    NIGHT_TIME=0,
    DAY_TIME=1
} Daytime;

typedef enum GameRunState {
    GAME_RUNNING=0,
    GAME_SUSPENDED=1
} GameRunState;

typedef enum MenuLock {
    MENUS_DISABLED=0,
    MENUS_ENABLED=1
} MenuLock;

typedef enum GameLevel {
    LEVEL_0=0,
    LEVEL_1=1,
    LEVEL_2=2,
    LEVEL_3=3,
    LEVEL_4=4,
    LEVEL_5=5,
    LEVEL_6=6,
    LEVEL_7=7,
    LEVEL_8=8,
    LEVEL_9=9
} GameLevel;

typedef struct GameState GameState, *PGameState;

typedef enum HitResult {
    HIT_DAMAGED=0,
    HIT_SUNK=1
} HitResult;

typedef enum MenuId {
    MENU_NONE=-1,
    MENU_DESK=0,
    MENU_FILE=1,
    MENU_GAME=2,
    MENU_REPORTS=3,
    MENU_SETTINGS=4,
    MENU_MISSION=5,
    MENU_SPECIAL=6
} MenuId;

typedef struct ShipListEntry ShipListEntry, *PShipListEntry;

typedef enum GameColor {
    COLOR_BLACK=0,
    COLOR_WHITE=1,
    COLOR_BLUE=2,
    COLOR_RED=3
} GameColor;

typedef enum ViewKind {
    VIEW_BRIDGE=0,
    VIEW_PERISCOPE=1
} ViewKind;

typedef enum PanelZone {
    PANEL_ZONE_NONE=-1,
    PANEL_ZONE_TUBES=0,
    PANEL_ZONE_THROTTLE=1,
    PANEL_ZONE_HELM=2,
    PANEL_ZONE_PERISCOPE=3,
    PANEL_ZONE_POWER=4,
    PANEL_ZONE_COUNT=5
} PanelZone;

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
    enum UfbFlags ufbflg;
    enum UfbType ufbtyp;
    struct DFILE *ufbfh;
};

struct DFILE {
    void *handler;
    int fh;
};

struct DEVNAME {
    enum UfbType type;
    char name[8];
};

struct FILE {
    char *_ptr;
    int _rcnt;
    int _wcnt;
    char *_base;
    enum IoFlags _flag;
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
    enum EventWhat what;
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
    enum FlashKind kind;
    byte count;
    struct Rect rect;
};

struct TubeSlot {
    enum TubeActive active;
    enum TubeLoad is_mine;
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
    enum TubeDoors stern_open;
    enum TubeDoors bow_open;
    int torpedoes;
    struct TubeSlot tubes[11];
};

struct Helm {
    enum DivePlanes dive_planes;
    enum Rudder rudder;
};

struct PowerPanel {
    struct Rect buttons[3];
    byte pad_0x18[8];
    enum Propulsion mode;
    byte pad_0x21[1];
};

struct MissionHeader {
    char orders[256];
    byte required;
    bool accomplished;
    enum MissionCategory category;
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
    enum ShipClass ship_class;
    enum ShipArmament armed;
    enum ShipName name_index;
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
    enum PeriscopeState up;
    enum PeriscopeDirection direction;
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
    enum RadarPower radar_on;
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
    enum TaskState task_done; /* Set when the mission's task succeeds (ships sunk, rescue made, mines laid); the mission completes on returning to allied waters */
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
    enum RapidSub rapid_sub; /* Special > Rapid Sub (time x 10); switched off while a ship has the sub spotted */
    enum SoundSetting sound_on; /* Settings > Sound */
    enum Daytime daytime; /* Settings > Day time / Night time; at night visual detection is halved */
    enum GameRunState suspended; /* Game > Suspend / Continue: while suspended the simulation, mission clock, window clicks and keys are ignored */
    enum MenuLock menus_enabled; /* MENUS_DISABLED while a ship has the sub spotted (Rapid Sub and some Settings/Mission items greyed out); MENUS_ENABLED again once detection drops below 14400. The saves hold 0 or 255; any non-zero value means enabled */
    sbyte time_scale; /* 1, or 10 with Rapid Sub */
    enum GameLevel level; /* Settings > Level, 0 (easiest) to 9 */
    enum TenderVisit tender_visit; /* TENDER_RESUPPLIED after a resupply until the sub is 1000 or more from the tender again, so each visit resupplies once */
    bool aground; /* Sub has run onto an island shoal */
    enum SubStatus sub_afloat; /* SUB_LOST ends the game (hull damage over 50, collision, island, oxygen, mine); mission_tick then offers to load a game or quit */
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
/* 00010000 */ void ENTRY_POINT(BASEPAGE * bp);
/* 000101c2 */ void _XCEXIT(int code);
/* 000101c8 */ void open_vwork(void);
/* 00010224 */ void init_toolbox(void);
/* 00010502 */ void DrawMenuBar(void);
/* 00010758 */ int MenuSelect(Point * where);
/* 0001077e */ void HiliteMenu(MenuId menu);
/* 00010858 */ void EnableItem(MenuId menu, int item);
/* 00010888 */ void DisableItem(MenuId menu, int item);
/* 000108ba */ void CheckItem(MenuId menu, int item, int checked);
/* 00010954 */ void set_port_clip(void);
/* 0001099a */ void SetPort(GrafPort * port);
/* 000109b0 */ void GetPort(GrafPort * * port);
/* 000109c6 */ void GlobalToLocal(Point * pt);
/* 000109f4 */ void InitCursor(void);
/* 00010a0a */ void HideCursor(void);
/* 00010a22 */ void ShowCursor(void);
/* 00010a3a */ void SetRect(Rect * r, int left, int top, int right, int bottom);
/* 00010a64 */ void InsetRect(Rect * r, int dh, int dv);
/* 00010aa4 */ void OffsetRect(Rect * r, int dh, int dv);
/* 00010ae4 */ bool PtInRect(Point * pt, Rect * r);
/* 00010b2e */ void EraseRect(Rect * r);
/* 00010bc2 */ void InvertRect(Rect * r);
/* 00010c42 */ void FillRect(Rect * r, uchar * pat);
/* 00010cbc */ void set_write_mode(VDI_WRMODE mode);
/* 00010cda */ void set_line_width(int width);
/* 00010cf8 */ void LineTo(int h, int v);
/* 00010d84 */ void MoveTo(int h, int v);
/* 00010da6 */ void Line(int dh, int dv);
/* 00010dd6 */ int TickCount(void);
/* 00010e12 */ void set_fill_color(GameColor color);
/* 00010e30 */ void set_line_color(GameColor color);
/* 00010e4e */ void DrawPicture(Picture * pic, Rect * r);
/* 00010e6c */ void draw_metafile(short * data, Rect * r, Picture * pic);
/* 000118a4 */ void load_gex_picture(Picture * pic, char * name);
/* 000119fe */ void DrawString(char * s);
/* 00011a50 */ void DrawChar(char c);
/* 00011b16 */ void GetPen(Point * pt);
/* 00011b36 */ short swap16(short w);
/* 00011b68 */ void swap_word_bytes(char * p, int n);
/* 00011b9c */ int mirror_metafile_horizontally(short * data);
/* 00011e50 */ int metafile_bounds(short * data, int * left, int * top, int * right, int * bottom);
/* 000121e0 */ int load_resource_file(char * name);
/* 000121f4 */ GrafPort * NewPort(int id, Rect * bounds);
/* 00012286 */ WindowPart FindWindow(Point * where, GrafPort * * window);
/* 000122b6 */ void draw_string_at_pen(char * s);
/* 000122ca */ void SetPt(Point * pt, int h, int v);
/* 000122e4 */ void FSOpen(char * name, int perm, int * fd);
/* 00012304 */ void FSRead(int fd, uint n, void * buf);
/* 00012322 */ void FSWrite(int fd, uint n, void * buf);
/* 00012340 */ void FSClose(int fd);
/* 00012354 */ void SetFPos(int fd, PosMode mode, long pos);
/* 000123a6 */ bool GetNextEvent(int mask, EventRecord * ev);
/* 000124fe */ void track_menu_bar(EventRecord * ev);
/* 000126c4 */ void pull_down_menu(MenuId menu, EventRecord * ev);
/* 00012bee */ void toggle_shifter_rez(void);
/* 00012c52 */ void load_neo_to_screen(MFDB * mfdb, char * name, short * palette);
/* 00012d04 */ void load_neo(MFDB * mfdb, char * name, short * palette);
/* 00012dbc */ void CopyBits(MFDB * src, Rect * dstRect, Rect * srcRect);
/* 00012e54 */ void copy_mfdb_rects(MFDB * dst, MFDB * src, Rect * srcRect, Rect * dstRect);
/* 00012ec0 */ void copy_mfdb(MFDB * dst, MFDB * src, Rect * r);
/* 00012f30 */ void save_palette(void);
/* 00012f78 */ void restore_palette(void);
/* 00012fb8 */ Dialog * open_dialog(DialogTree tree);
/* 0001309a */ void do_dialog(Dialog * dialog, int * exit_object);
/* 0001310e */ void close_dialog(Dialog * dialog);
/* 00013166 */ void main(int argc, char * * argv);
/* 000133fc */ void game_tick(GameState * gs);
/* 00013542 */ void sub_update(GameState * gs);
/* 00013766 */ void sub_speed(Sub * sub);
/* 00013904 */ void sub_move_position(GameState * gs);
/* 00013b72 */ void sub_turn(Sub * sub);
/* 00013be2 */ void sub_oxygen(Sub * sub);
/* 00013c68 */ void draw_oxygen_gauge(OxygenGauge * g);
/* 00013cea */ void draw_oxygen_bar(OxygenGauge * g);
/* 00013dc6 */ void sub_power(Sub * sub);
/* 00013f80 */ void sub_depth(Sub * sub, GameState * gs);
/* 00014264 */ void torpedo_update(TubePanel * tp);
/* 00014396 */ void mines_update(Sub * sub, MissionHeader * mission);
/* 000145b0 */ GrafPort * create_and_set_port(Rect * bounds, int id, int kind);
/* 000145fa */ void draw_round_gauge(Dial * d);
/* 0001465a */ void launch_torpedo(Sub * sub, int tube);
/* 00014774 */ void draw_torpedo_count(TubePanel * tp);
/* 000147ea */ void draw_periscope_direction_indicator(Periscope * p);
/* 000148ec */ void draw_tube_panel(TubePanel * tp);
/* 00014ba0 */ void draw_periscope_lamp(Periscope * p);
/* 00014c40 */ void flash_button(Flash * f);
/* 00014cea */ void draw_power_buttons(PowerPanel * pp);
/* 00014d62 */ void draw_needle(int x, int y, int length, int degrees);
/* 00014e00 */ short isin(int degrees);
/* 00014eb4 */ void radar_update(GameState * gs);
/* 0001504a */ void radar_draw_scope(GameState * gs);
/* 00015128 */ void update_ship_radar_echo(ShipSlot * ship, Sub * sub);
/* 0001530a */ void handle_event(GameState * gs);
/* 0001548a */ void ship_detect_sub(ShipSlot * ship, Sub * sub, GameState * gs);
/* 0001590e */ void draw_dot(int h, int v);
/* 00015946 */ void damage_subsystem(Sub * sub, int n);
/* 00015b0e */ void draw_damage_panel(Sub * sub, DamageSystem sys);
/* 00015f10 */ void ship_init(ShipSlot * ship);
/* 0001603e */ void ship_move(ShipSlot * ship, GameState * gs);
/* 00016a4c */ short course_to(int x1, int y1, int x2, int y2);
/* 00016a90 */ int isqrt(int n);
/* 00016b06 */ int distance(int x1, int y1, int x2, int y2);
/* 00016b52 */ int atan_sector(int ratio);
/* 00016b9a */ int atan2_deg(int dx, int dy);
/* 00016ccc */ void copy_rect(Rect * dst, Rect * src);
/* 00016cf0 */ void resolve_ship_contacts(ShipSlot * ship, GameState * gs);
/* 000171fa */ void remove_mine(Sub * sub, int n);
/* 00017290 */ void draw_crosshair(void);
/* 00017432 */ void draw_dial_digits(Dial * d);
/* 0001748c */ void draw_level_readout(LevelGauge * g);
/* 00017532 */ void reverse_string(char * s);
/* 00017576 */ void DrawNumber(int n, char * buf);
/* 000175e6 */ void draw_view_background(GameState * gs);
/* 00017a08 */ void draw_control_panel(Sub * sub);
/* 00017b34 */ void draw_helm_buttons(Helm * helm);
/* 00017da8 */ void draw_throttle_knob(Throttle * t);
/* 00017e28 */ void draw_sea(void);
/* 00017eae */ void lay_mine(TubeSlot * tube, Sub * sub, int x10, int y10, int tube_no);
/* 00017fe8 */ void draw_tube_button(TubePanel * tp, int tube);
/* 000180c8 */ void draw_mines_left(Sub * sub);
/* 00018134 */ void redraw_mines_left(Sub * sub);
/* 00018154 */ void draw_sky(void);
/* 0001829a */ void alert(char * text);
/* 000182e6 */ void init_sin_table(void);
/* 000185be */ void mission_tick(GameState * gs);
/* 000189d2 */ void update_gauges(Sub * sub);
/* 00018a80 */ void draw_dial_value(Dial * d);
/* 00018ae6 */ void draw_dial_needle(Dial * d);
/* 00018bb8 */ void update_level_readout(LevelGauge * g);
/* 00018c22 */ void about_dialog(void);
/* 00018c5c */ int level_dialog(void);
/* 00018eee */ void show_target_book(void);
/* 00019346 */ void show_history(void);
/* 0001945e */ void mission_time_alert(GameState * gs);
/* 000195c2 */ int show_text_page(char * text);
/* 0001972c */ void ask_date(void);
/* 00019af4 */ int parse_number(char * s);
/* 00019b54 */ void sub_settings_dialog(void);
/* 00019f52 */ void ship_settings_dialog(void);
/* 0001a366 */ void loadout_dialog(GameState * gs);
/* 0001a5b8 */ Terrain island_at(int x, int y);
/* 0001a662 */ void draw_patrol_chart(void);
/* 0001b01e */ void draw_quadrant_chart(int quadrant);
/* 0001b7e4 */ void redraw_all(GameState * gs);
/* 0001b8bc */ void redraw_port(GrafPort * port, GameState * gs);
/* 0001bc72 */ bool save_load_dialog(GameState * gs, int slot);
/* 0001bcf4 */ void quit_dialog(void);
/* 0001bd76 */ bool confirm_new_game(GameState * gs);
/* 0001bde6 */ void save_game(GameState * gs, int slot);
/* 0001beec */ void load_game(GameState * gs, int slot);
/* 0001c2ae */ void show_sub_lost(GameState * gs);
/* 0001c468 */ void ship_hit(ShipSlot * ship, MissionHeader * mission, GameState * gs, HitResult kind);
/* 0001d004 */ void init_ship_avoidance_island_rects(void);
/* 0001d21c */ void init_game_ui_state(GameState * gs);
/* 0001db98 */ void init_tender(GameState * gs);
/* 0001dc4e */ void init_menus(void);
/* 0001e1ca */ void load_ship_and_island_pictures(void);
/* 0001e64a */ void generate_mirrored_ship_views(void);
/* 0001e858 */ void copy_and_mirror_picture(Picture * dst, Picture * src);
/* 0001e8d6 */ void open_and_read_allocated_file(int * fd, char * name, void * * buf, uint n);
/* 0001e91e */ void unpack_picture(char * * cursor, Picture * pic);
/* 0001ea76 */ void close_file_and_free_buffer(int fd, void * buf);
/* 0001ea96 */ void init_dialog_states(void);
/* 0001ef6a */ int level_passthrough_stub(void);
/* 0001ef6c */ void resupply_step_hook_stub(int param_1);
/* 0001ef6e */ void swap_periscope_target_stub(int * param_1, int * param_2);
/* 0001ef70 */ void handle_content_click(GrafPort * window, GameState * gs, EventRecord * ev);
/* 0001f1dc */ void click_control_panel(GameState * gs, Point * pt);
/* 0001f2b0 */ void handle_torpedo_panel_click(Sub * sub, Point * mouse);
/* 0001f4cc */ void handle_periscope_control_click(GameState * gs, Point * pt);
/* 0001f670 */ void click_power_buttons(Sub * sub, Point * pt);
/* 0001f772 */ void toggle_tube_load_from_click(Sub * sub, Point * pt);
/* 0001f936 */ void click_rudder_planes(Sub * sub, Point * pt);
/* 0001fa58 */ void set_throttle_from_click(Throttle * t, Point * pt);
/* 0001fb28 */ void handle_ctrl_key(GameState * gs, long key);
/* 0001fcda */ void handle_game_key(GameState * gs, char key);
/* 000205e8 */ void plot_sub_on_chart(int x, int y);
/* 00020774 */ void show_captains_log(void);
/* 00020c20 */ void draw_log_frame(void);
/* 00020d0e */ void show_growlers_flag(void);
/* 00020f1c */ void handle_menu_command(int menu_hit, GameState * gs);
/* 000213ea */ void tender_resupply(GameState * gs);
/* 00021610 */ void xo_report(GameState * gs);
/* 00021aac */ void sonar_report(GameState * gs);
/* 00021f4c */ void extra_missions_dialog(GameState * gs);
/* 00021fce */ void start_mission(GameState * gs, int mission);
/* 00022188 */ bool radio_message(char * text, bool wrap, bool morse);
/* 00022244 */ void radio_message_page(char * text, bool wrap, bool morse);
/* 000223be */ void radio_message_box(char * text, bool morse);
/* 000224ae */ void morse_char(char c);
/* 000225be */ uint extract_bit_field(int value, int high_bit, uint count);
/* 000225e6 */ void read_mission_header(MissionHeader * hdr, int mission);
/* 00022650 */ void load_mission(MissionHeader * hdr, ShipSlot * ships, int mission);
/* 000226d4 */ void assign_ship_name(ShipSlot * ship);
/* 0002277c */ void release_names(void);
/* 000227b4 */ ShipClass ship_class_from_name_index(ShipName index);
/* 0002282a */ void read_ship_slot(ShipSlot * ship, int mission, int slot);
/* 000228b6 */ void radio_for_help(GameState * gs);
/* 000228f2 */ void mission_complete(GameState * gs);
/* 00022990 */ void morse_dot(void);
/* 00022a0c */ void morse_dash(void);
/* 00022a86 */ void play_sound(char * ym_registers);
/* 00022ad0 */ void collect_visible_ships(GameState * gs);
/* 00022d68 */ void collect_visible_islands(GameState * gs);
/* 0002300e */ void sort_periscope_targets_by_distance(void);
/* 0002310a */ void draw_periscope_view(GameState * gs);
/* 0002361a */ void draw_periscope_mask_upper_left(void);
/* 00023c7c */ void draw_periscope_mask_lower_left(void);
/* 000242f8 */ void draw_periscope_mask_upper_right(void);
/* 0002499c */ void draw_periscope_mask_lower_right(void);
/* 000250d6 */ void _main(char * line);
/* 000252b2 */ int puts(char * s);
/* 00025344 */ int fputs(char * s, FILE * fp);
/* 0002539e */ int setbuf(FILE * fp, char * buf);
/* 000253ee */ void exit(int code);
/* 00025456 */ FILE * fopen(char * name, char * mode);
/* 000254a8 */ FILE * freopen(char * name, char * mode, FILE * fp);
/* 000256b4 */ int fclose(FILE * fp);
/* 00025722 */ int setnbf(FILE * fp);
/* 0002578e */ void * malloc(uint size);
/* 000257d4 */ void * calloc(uint count, uint size);
/* 0002581a */ void free(void * p);
/* 00025842 */ int _filbf(FILE * fp);
/* 00025964 */ int _flsbf(int c, FILE * fp);
/* 00025bc2 */ int _getbuf(FILE * fp);
/* 00025c32 */ int rstmem(void);
/* 00025c6a */ int allmem(void);
/* 00025c72 */ int bldmem(int blocks);
/* 00025cfa */ long sizmem(void);
/* 00025d0a */ void * getml(long size);
/* 00025d20 */ void * _getml(long size);
/* 00025e12 */ int rlsml(void * p, long size);
/* 00025e2c */ int _rlsml(void * p, long size);
/* 00025f82 */ UFB * chkufb(int fd);
/* 00025fd8 */ int open(char * name, OpenFlags mode, ...);
/* 00026234 */ int creat(char * name, int mode);
/* 00026266 */ int read(int fd, char * buf, uint n);
/* 00026394 */ int write(int fd, char * buf, uint n);
/* 00026558 */ long lseek(int fd, long offset, SeekWhence whence);
/* 0002662c */ int close(int fd);
/* 00026678 */ int unlink(char * name);
/* 0002669c */ int remove(char * name);
/* 000266ae */ void _exit(int code);
/* 000266c6 */ void * lsbrk(long size);
/* 000266f8 */ void * sbrk(uint size);
/* 0002671c */ int rbrk(void);
/* 0002675e */ DFILE * dopen(char * name, int mode);
/* 00026918 */ DFILE * dcreat(char * name);
/* 0002697e */ int dclose(DFILE * fh);
/* 000269e0 */ int ddelete(char * name);
/* 00026a1e */ int dread(DFILE * fh, char * buf, int n);
/* 00026a5e */ int dwrite(DFILE * fh, char * buf, int n);
/* 00026aa2 */ long dseek(DFILE * fh, long offset, int mode);
/* 00026b06 */ long _file_io(DFILE * fh, char * buf, int n, int write);
/* 00026b6e */ int _aux_read(DFILE * fh, char * buf, int n);
/* 00026b8c */ int _aux_write(DFILE * fh, char * buf, int n);
/* 00026bcc */ int _lst_write(DFILE * fh, char * buf, int n);
/* 00026c0c */ int _conread(DFILE * fh, char * buf, int n);
/* 00026cda */ int _conwrite(DFILE * fh, char * buf, int n);
/* 00026d44 */ int _nil_io(DFILE * fh, char * buf, int n, int write);
/* 00026d5a */ DFILE * _dalloc(void);
/* 00026d96 */ void _dfree(DFILE * fh);
/* 00026da4 */ int toupper(int c);
/* 00026dcc */ int _chreqi(int a, int b);
/* 00026e02 */ int _devmatch(char * names, char * name);
/* 00026efa */ char * strcat(char * dst, char * src);
/* 00026f34 */ char * strncat(char * dst, char * src, int n);
/* 00026f82 */ long gemdosw(GEMDOS_FN fn, int nwords, ...);
/* 00026fca */ long gemdos(GEMDOS_FN fn, ...);
/* 00027018 */ long bios(BIOS_FN fn, ...);
/* 00027066 */ long xbios(XBIOS_FN fn, ...);
/* 000270b6 */ void movmem(char * src, char * dst, int n);
/* 000270de */ void setmem(char * p, int n, int c);
/* 000270f6 */ int ldiv(int a, int b);  /* call fixup lattice_ldiv */
/* 0002713a */ int lmul(int a, int b);  /* call fixup lattice_lmul */
/* 0002717e */ uint ulmul(int a, int b);  /* call fixup lattice_lmul */
/* 000271ae */ char * strcpy(char * dst, char * src);
/* 000271d8 */ char * strncpy(char * dst, char * src, int n);
/* 00027216 */ int strcmp(char * a, char * b);
/* 0002725a */ int strlen(char * s);
/* 0002727e */ void v_opnvwk(short * work_in, short * handle, short * work_out);
/* 000272ea */ void v_clsvwk(int handle);
/* 0002730e */ void v_clrwk(int handle);
/* 00027332 */ int vst_load_fonts(int handle, int select);
/* 00027362 */ void vst_unload_fonts(int handle, int select);
/* 0002738e */ void vs_clip(int handle, int clip_flag, short * pxyarray);
/* 000273d2 */ void v_pline(int handle, int count, short * pxyarray);
/* 0002740c */ void v_pmarker(int handle, int count, short * pxyarray);
/* 00027446 */ void v_gtext(int handle, int x, int y, char * string);
/* 0002749a */ void v_fillarea(int handle, int count, short * pxyarray);
/* 000274d4 */ void v_cellarray(int handle, short * pxyarray, int row_length, int el_used, int num_rows, int wrt_mode, short * colarray);
/* 0002753a */ void v_contourfill(int handle, int x, int y, int index);
/* 00027574 */ void vr_recfl(int handle, short * pxyarray);
/* 000275ae */ void v_bar(int handle, short * pxyarray);
/* 000275ee */ void v_arc(int handle, int x, int y, int radius, int begang, int endang);
/* 0002764e */ void v_pieslice(int handle, int x, int y, int radius, int begang, int endang);
/* 000276ae */ void v_circle(int handle, int x, int y, int radius);
/* 000276f8 */ void v_ellarc(int handle, int x, int y, int xradius, int yradius, int begang, int endang);
/* 0002774a */ void v_ellpie(int handle, int x, int y, int xradius, int yradius, int begang, int endang);
/* 0002779c */ void v_ellipse(int handle, int x, int y, int xradius, int yradius);
/* 000277e0 */ void v_rbox(int handle, short * pxyarray);
/* 00027820 */ void v_rfbox(int handle, short * pxyarray);
/* 00027860 */ void v_justified(int handle, int x, int y, char * string, int length, int word_space, int char_space);
/* 000278d2 */ int vswr_mode(int handle, VDI_WRMODE mode);
/* 00027902 */ void vs_color(int handle, int index, short * rgb_in);
/* 00027948 */ int vsl_type(int handle, VDI_LINE_STYLE style);
/* 00027978 */ void vsl_udsty(int handle, int pattern);
/* 000279a4 */ int vsl_width(int handle, int width);
/* 000279d8 */ int vsl_color(int handle, GameColor color_index);
/* 00027a08 */ void vsl_ends(int handle, int beg_style, int end_style);
/* 00027a3a */ int vsm_type(int handle, int symbol);
/* 00027a6a */ int vsm_height(int handle, int height);
/* 00027a9a */ int vsm_color(int handle, GameColor color_index);
/* 00027aca */ void vst_height(int handle, int height, short * char_width, short * char_height, short * cell_width, short * cell_height);
/* 00027b20 */ int vst_point(int handle, int point, short * char_width, short * char_height, short * cell_width, short * cell_height);
/* 00027b76 */ int vst_rotation(int handle, int angle);
/* 00027ba6 */ int vst_font(int handle, int font);
/* 00027bd6 */ int vst_color(int handle, GameColor color_index);
/* 00027c06 */ int vst_effects(int handle, VDI_TEXT_EFFECT effects);
/* 00027c36 */ void vst_alignment(int handle, int hor_in, int vert_in, short * hor_out, short * vert_out);
/* 00027c7e */ int vsf_interior(int handle, VDI_INTERIOR style);
/* 00027cae */ int vsf_style(int handle, VDI_FILL_STYLE style_index);
/* 00027cde */ int vsf_color(int handle, GameColor color_index);
/* 00027d0e */ int vsf_perimeter(int handle, int per_vis);
/* 00027d3e */ void vsf_udpat(int handle, short * pfill_pat, int planes);
/* 00027d7e */ void vro_cpyfm(int handle, VDI_LOGIC_OP wr_mode, short * pxyarray, MFDB * psrcMFDB, MFDB * pdesMFDB);
/* 00027dcc */ void vrt_cpyfm(int handle, int wr_mode, short * pxyarray, MFDB * psrcMFDB, MFDB * pdesMFDB, short * color_index);
/* 00027e34 */ void vr_trnfm(int handle, MFDB * psrcMFDB, MFDB * pdesMFDB);
/* 00027e64 */ void v_get_pixel(int handle, int x, int y, short * pel, short * index);
/* 00027eae */ void vsc_form(int handle, short * pcur_form);
/* 00027ee8 */ void vex_timv(int handle, void * tim_addr, void * * otim_addr, short * tim_conv);
/* 00027f28 */ void v_show_c(int handle, int reset);
/* 00027f54 */ void v_hide_c(int handle);
/* 00027f78 */ void vq_mouse(int handle, short * pstatus, short * x, short * y);
/* 00027fba */ void vex_butv(int handle, void * pusrcode, void * * psavcode);
/* 00027ff2 */ void vex_motv(int handle, void * pusrcode, void * * psavcode);
/* 0002802a */ void vex_curv(int handle, void * pusrcode, void * * psavcode);
/* 00028062 */ void vq_key_s(int handle, short * pstatus);
/* 00028096 */ void vq_extnd(int handle, int owflag, short * work_out);
/* 000280f0 */ int vq_color(int handle, int color_index, int set_flag, short * rgb);
/* 00028136 */ void vql_attributes(int handle, short * attrib);
/* 00028188 */ void vqm_attributes(int handle, short * attrib);
/* 000281da */ void vqf_attributes(int handle, short * attrib);
/* 00028212 */ void vqt_attributes(int handle, short * attrib);
/* 00028264 */ void vqt_extent(int handle, char * string, short * extent);
/* 000282b6 */ int vqt_width(int handle, int character, short * cell_width, short * left_delta, short * right_delta);
/* 00028304 */ int vqt_name(int handle, int element_num, char * name);
/* 00028354 */ void vq_cellarray(int handle, short * pxyarray, int row_len, int num_rows, short * el_used, short * rows_used, short * status, short * colarray);
/* 000283c0 */ void vqin_mode(int handle, int dev_type, short * input_mode);
/* 000283fa */ void vqt_fontinfo(int handle, short * minADE, short * maxADE, short * distances, short * maxwidth, short * effects);
/* 0002846a */ int appl_init(void);
/* 00028498 */ int appl_read(int ap_rid, int ap_rlength, void * ap_rpbuff);
/* 000284dc */ int appl_write(int ap_wid, int ap_wlength, void * ap_wpbuff);
/* 00028520 */ int appl_find(char * ap_fpname);
/* 00028554 */ int appl_tplay(void * ap_tpmem, int ap_tpnum, int ap_tpscale);
/* 00028598 */ int appl_trecord(void * ap_trmem, int ap_trcount);
/* 000285d6 */ int appl_exit(void);
/* 00028606 */ int objc_add(OBJECT * tree, int parent, int child);
/* 0002864a */ int objc_delete(OBJECT * tree, int delob);
/* 00028688 */ int objc_draw(OBJECT * tree, int startob, int depth, int xclip, int yclip, int wclip, int hclip);
/* 000286e4 */ int objc_find(OBJECT * tree, int startob, int depth, int mx, int my);
/* 00028734 */ int objc_offset(OBJECT * tree, int obj, short * x, short * y);
/* 00028782 */ int objc_order(OBJECT * tree, int obj, int newpos);
/* 000287c6 */ int objc_edit(OBJECT * tree, int obj, int inchar, short * idx, int kind);
/* 0002881e */ int objc_change(OBJECT * tree, int obj, int resvd, int x, int y, int w, int h, int newstate, int redraw);
/* 00028886 */ int form_do(OBJECT * tree, int startob);
/* 000288c4 */ int form_dial(FMD_MODE flag, int xlittle, int ylittle, int wlittle, int hlittle, int xbig, int ybig, int wbig, int hbig);
/* 0002892c */ int form_alert(int defbutton, char * string);
/* 0002896a */ int form_error(int errnum);
/* 000289a0 */ int form_center(OBJECT * tree, short * x, short * y, short * w, short * h);
/* 000289f6 */ int graf_rubberbox(int x, int y, int minw, int minh, short * lastw, short * lasth);
/* 00028a4e */ int graf_dragbox(int w, int h, int sx, int sy, int bx, int by, int bw, int bh, short * endx, short * endy);
/* 00028abe */ int graf_movebox(int w, int h, int sx, int sy, int dx, int dy);
/* 00028b12 */ int graf_growbox(int sx, int sy, int sw, int sh, int fx, int fy, int fw, int fh);
/* 00028b72 */ int graf_shrinkbox(int fx, int fy, int fw, int fh, int sx, int sy, int sw, int sh);
/* 00028bd2 */ int graf_watchbox(OBJECT * tree, int obj, int instate, int outstate);
/* 00028c1c */ int graf_slidebox(OBJECT * tree, int parent, int obj, int isvert);
/* 00028c66 */ int graf_handle(short * wchar, short * hchar, short * wbox, short * hbox);
/* 00028cb4 */ int graf_mouse(GRAF_MOUSE_FORM form, MFORM * mform);
/* 00028cf2 */ int graf_mkstate(short * mx, short * my, short * mstate, short * kstate);
/* 00028d42 */ int wind_create(int kind, int x, int y, int w, int h);
/* 00028d90 */ int wind_open(int handle, int x, int y, int w, int h);
/* 00028dde */ int wind_close(int handle);
/* 00028e14 */ int wind_delete(int handle);
/* 00028e4a */ int wind_get(int handle, int field, short * w1, short * w2, short * w3, short * w4);
/* 00028ea6 */ int wind_set(int handle, int field, int w1, int w2, int w3, int w4);
/* 00028efa */ int wind_find(int mx, int my);
/* 00028f36 */ int wind_update(WIND_UPDATE_MODE flag);
/* 00028f6c */ int wind_calc(int type, int kind, int x, int y, int w, int h, short * ox, short * oy, short * ow, short * oh);
/* 00028fe2 */ int rsrc_load(char * name);
/* 00029018 */ int rsrc_free(void);
/* 00029046 */ int rsrc_gaddr(RSRC_TYPE type, int index, void * addr);
/* 00029094 */ int rsrc_saddr(RSRC_TYPE type, int index, void * addr);
/* 000290d8 */ int rsrc_obfix(OBJECT * tree, int obj);
/* 00029116 */ short vdi(VDIPB * pb);
/* 00029120 */ short aes(AESPB * pb);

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
