#ifndef GATO_MAC_TOOLBOX_H
#define GATO_MAC_TOOLBOX_H

/* Classic Macintosh Toolbox types used by the recovered CODE segments. */
typedef unsigned char Boolean;
typedef char *Ptr;
typedef Ptr *Handle;

#if defined(__GNUC__) || defined(__clang__)
typedef signed int MacLong;
#else
typedef signed long MacLong;
#endif

#if defined(__GNUC__) || defined(__clang__)
#pragma pack(push, 2)
#endif

typedef struct Point {
  short v;
  short h;
} Point;

typedef struct Rect {
  short top;
  short left;
  short bottom;
  short right;
} Rect;

typedef unsigned char Pattern[8];
typedef Handle RgnHandle;
typedef struct BitMap {
  Ptr base_addr;
  short row_bytes;
  Rect bounds;
} BitMap;
typedef struct GrafPort {
  short device;
  BitMap port_bits;
  Rect port_rect;
  RgnHandle visible_region;
  RgnHandle clip_region;
  Pattern background_pattern;
  Pattern fill_pattern;
  Point pen_location;
  Point pen_size;
  short pen_mode;
  Pattern pen_pattern;
  short pen_visible;
  short text_font;
  unsigned char text_face;
  unsigned char text_filler;
  short text_mode;
  short text_size;
  MacLong extra_space;
  MacLong foreground_color;
  MacLong background_color;
  short color_bit;
  short pattern_stretch;
  Handle saved_picture;
  Handle saved_region;
  Handle saved_polygon;
  void *graf_procs;
} GrafPort;
typedef GrafPort *GrafPtr;
typedef GrafPort *WindowPtr;
typedef GrafPort *DialogPtr;
typedef struct Picture {
  short pic_size;
  Rect pic_frame;
} Picture;
typedef Picture *PicPtr;
typedef PicPtr *PicHandle;
typedef Handle MenuHandle;
typedef void (*ProcPtr)();
typedef MacLong Fixed;
typedef short OSErr;

typedef struct IOParam {
  void *q_link;
  short q_type;
  short io_trap;
  void *io_cmd_addr;
  void *io_completion;
  OSErr io_result;
  char *io_name_ptr;
  short io_vref_num;
  short io_ref_num;
  unsigned char io_vers_num;
  unsigned char io_permssn;
  void *io_misc;
  void *io_buffer;
  MacLong io_req_count;
  MacLong io_act_count;
  short io_pos_mode;
  MacLong io_pos_offset;
} IOParam;

typedef struct CntrlParam {
  void *q_link;
  short q_type;
  short io_trap;
  void *io_cmd_addr;
  void *io_completion;
  OSErr io_result;
  char *io_name_ptr;
  short io_vref_num;
  short io_cref_num;
  short cs_code;
  short cs_param[11];
} CntrlParam;

typedef struct EventRecord {
  short what;
  MacLong message;
  MacLong when;
  Point where;
  short modifiers;
} EventRecord;

enum MacEventType {
  MAC_MOUSE_DOWN = 1,
  MAC_KEY_DOWN = 3,
  MAC_AUTO_KEY = 5,
  MAC_UPDATE_EVENT = 6
};

enum MacWindowPart {
  MAC_IN_MENU_BAR = 1,
  MAC_IN_SYSTEM_WINDOW = 2,
  MAC_IN_CONTENT = 3
};

#define MAC_EVERY_EVENT (-1)
#define MAC_COMMAND_KEY 0x0100

#if defined(__GNUC__) || defined(__clang__)
#pragma pack(pop)
#endif

/* Direct Toolbox calls observed as A-line traps in the application. */
void InitGraf(GrafPtr *global_port);
void InitFonts(void);
void InitWindows(void);
void InitDialogs(void *resume_proc);
void InitMenus(void);
void TEInit(void);
void InitCursor(void);
void HideCursor(void);
void ShowCursor(void);
Boolean Button(void);
Boolean GetNextEvent(short event_mask,EventRecord *event);
Boolean IsDialogEvent(EventRecord *event);
Boolean DialogSelect(EventRecord *event,DialogPtr *dialog,short *item_hit);
MacLong MenuKey(short key);
MacLong MenuSelect(Point point);
short FindWindow(Point point,WindowPtr *window);
void SystemClick(EventRecord *event,WindowPtr window);
void GetPen(Point *point);
void FlushEvents(short which_mask,long stop_mask);
long TickCount(void);
short Random(void);
Fixed FixRatio(short numerator,short denominator);
short AngleFromSlope(Fixed slope);
short HiWord(MacLong value);
OSErr PBOpen(IOParam *parameters,Boolean asynchronous);
OSErr PBRead(IOParam *parameters,Boolean asynchronous);
OSErr PBWrite(IOParam *parameters,Boolean asynchronous);
OSErr PBClose(IOParam *parameters,Boolean asynchronous);
OSErr PBSetFPos(IOParam *parameters,Boolean asynchronous);
OSErr PBEject(CntrlParam *parameters);
void reset(void);

void SetPort(GrafPtr port);
void GetPort(GrafPtr *port);
void SetRect(Rect *rect,short left,short top,short right,short bottom);
void SetPt(Point *point,short h,short v);
Boolean PtInRect(Point point,const Rect *rect);
Boolean PtInRgn(Point point,RgnHandle region);
void GlobalToLocal(Point *point);
void MoveTo(short h,short v);
void LineTo(short h,short v);
void Line(short dh,short dv);
void DrawChar(short character);
void PenMode(short mode);
void TextMode(short mode);
void TextSize(short size);
void TextFont(short font);
void TextFace(short face);
void PenSize(short width,short height);
void PenPat(const Pattern pattern);
void FillRect(const Rect *rect,const Pattern pattern);
void FillRgn(RgnHandle region,const Pattern pattern);
void EraseRect(const Rect *rect);
void InvertRect(const Rect *rect);
void FillOval(const Rect *rect,const Pattern pattern);
void InvertOval(const Rect *rect);
void ClipRect(const Rect *rect);
void SetClip(RgnHandle region);
RgnHandle NewRgn(void);
void DisposRgn(RgnHandle region);
void ScrollRect(const Rect *rect,short dh,short dv,RgnHandle update_region);
void FrameRect(const Rect *rect);
void FrameOval(const Rect *rect);
void OpenRgn(void);
void CloseRgn(RgnHandle region);
void UnionRgn(RgnHandle first,RgnHandle second,RgnHandle result);
void InsetRect(Rect *rect,short dh,short dv);
void OffsetRect(Rect *rect,short dh,short dv);
Boolean RectInRgn(const Rect *rect,RgnHandle region);
void SetPortBits(const BitMap *bits);
void CopyBits(const BitMap *source,const BitMap *destination,
              const Rect *source_rect,const Rect *destination_rect,
              short mode,RgnHandle mask_region);
void BlockMove(const void *source,void *destination,MacLong byte_count);
void ReadDateTime(MacLong *seconds);
void Secs2Date(MacLong seconds,void *date_record);

WindowPtr GetNewWindow(short resource_id,void *storage,WindowPtr behind);
WindowPtr NewWindow(void *storage,const Rect *bounds,char *title,
                    Boolean visible,short proc_id,WindowPtr behind,
                    Boolean go_away,MacLong ref_con);
void SelectWindow(WindowPtr window);
void BeginUpdate(WindowPtr window);
void EndUpdate(WindowPtr window);
void DisposWindow(WindowPtr window);
DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind);
void DisposDialog(DialogPtr dialog);
void ModalDialog(void *filter_proc,short *item_hit);
void ParamText(char *param0,char *param1,char *param2,char *param3);
void GetDItem(DialogPtr dialog,short item,short *kind,Handle *item_handle,
              Rect *box);
void GetIText(Handle item_handle,char *text);
void SetIText(Handle item_handle,char *text);
void SetDItem(DialogPtr dialog,short item,short kind,Handle item_handle,
              const Rect *box);
void SelIText(DialogPtr dialog,short item,short start,short end);
void SetCtlValue(Handle control,short value);
void HiliteControl(Handle control,short hilite_state);

PicHandle GetPicture(short resource_id);
void DrawPicture(PicHandle picture,const Rect *destination);
void KillPicture(PicHandle picture);
void SystemTask(void);
void SysBeep(short duration);
MenuHandle GetRMenu(short resource_id);
void InsertMenu(MenuHandle menu,short before_id);
void AddResMenu(MenuHandle menu,MacLong resource_type);
void DrawMenuBar(void);
void GetItem(MenuHandle menu,short item,char *text);
short OpenDeskAcc(char *name);
Boolean SysEdit(short command);
void HiliteMenu(short menu_id);
void EnableItem(MenuHandle menu,short item);
void DisableItem(MenuHandle menu,short item);
void CheckItem(MenuHandle menu,short item,Boolean checked);
void PurgeMem(MacLong bytes_needed);
MacLong CompactMem(MacLong bytes_needed);
MacLong FreeMem(void);
void UnloadSeg(ProcPtr routine);
Handle GetResource(MacLong resource_type,short resource_id);
void ReleaseResource(Handle resource);
void ExitToShell(void);

#endif
