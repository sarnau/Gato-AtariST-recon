# Macintosh trap-effect audit

This is a side-effect model, not an invented C-call conversion. OS traps use
their register/parameter-block ABI; Toolbox traps retain their Pascal stack
result slots. This distinction prevents false D0 return values.

- 1116 trap instructions
- 113 distinct trap words

- 1121 decoded traps in live Ghidra; 8 live sites omitted by decompilation; 3 decompiler-only trap representations

## Live/export differences

Live sites absent from the decompiled C:

| Program | Function | Address | Trap |
|---|---|---:|---|
| CODE4.bin | `show_shortcuts` | `0001043e` | `0xa032` (`FlushEvents`) |
| CODE4.bin | `show_shortcuts` | `00010444` | `0xa914` (`DisposWindow`) |
| CODE4.bin | `show_shortcuts` | `00010436` | `0xa9b4` (`SystemTask`) |
| CODE4.bin | `show_target_book` | `00010324` | `0xa032` (`FlushEvents`) |
| CODE4.bin | `show_target_book` | `0001032a` | `0xa914` (`DisposWindow`) |
| CODE4.bin | `show_target_book` | `0001031c` | `0xa9b4` (`SystemTask`) |
| CODE9.bin | `radio_message_box` | `000103e2` | `0xa032` (`FlushEvents`) |
| CODE9.bin | `radio_message_box` | `000103e8` | `0xa914` (`DisposWindow`) |

Decompiler-only representations introduced by typed call overrides rather than literal A-line instructions in those function bodies:

| Program | Function | Trap | Uses |
|---|---|---|---:|
| CODE1.bin | `course_to` | `0xa869` (`FixRatio`) | 1 |
| CODE1.bin | `course_to` | `0xa8c4` (`AngleFromSlope`) | 1 |
| CODE13.bin | `handle_content_click` | `0xa9f1` (`UnloadSeg`) | 1 |

## Trap effects

| Trap | Name | ABI | Uses | Verified effect |
|---:|---|---|---:|---|
| `0xa000` | `Open` | os-register | 1 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa001` | `Close` | os-register | 1 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa002` | `Read` | os-register | 2 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa003` | `Write` | os-register | 1 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa017` | `Eject` | os-register | 2 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa01c` | `FreeMem` | os-register | 2 | register ABI with D0/A0 result or input as defined by Memory Manager |
| `0xa01f` | `DisposPtr` | os-register | 1 | register input; memory-manager state changes |
| `0xa025` | `GetHandleSize` | os-register | 1 | register ABI with D0/A0 result or input as defined by Memory Manager |
| `0xa029` | `HLock` | os-register | 1 | register input; memory-manager state changes |
| `0xa02a` | `HUnlock` | os-register | 1 | register input; memory-manager state changes |
| `0xa02e` | `BlockMove` | os-register | 3 | OS register/parameter-block ABI; D0/D1/A0/A1 are volatile |
| `0xa032` | `FlushEvents` | os-register | 3 | OS register/parameter-block ABI; D0/D1/A0/A1 are volatile |
| `0xa039` | `ReadDateTime` | os-register | 1 | OS register/parameter-block ABI; D0/D1/A0/A1 are volatile |
| `0xa044` | `SetFPos` | os-register | 1 | A0 parameter block input; D0.w OSErr output; parameter-block memory may change |
| `0xa04c` | `CompactMem` | os-register | 13 | register ABI with D0/A0 result or input as defined by Memory Manager |
| `0xa11e` | `NewPtr` | os-register | 2 | D0.l allocation size input; A0 pointer result; memory-manager state changes |
| `0xa14d` | `PurgeMem` | os-register | 13 | register ABI with D0/A0 result or input as defined by Memory Manager |
| `0xa850` | `InitCursor` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitCursor(void); |
| `0xa852` | `HideCursor` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void HideCursor(void); |
| `0xa861` | `Random` | toolbox-pascal | 12 | Pascal stack ABI; 0 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; short Random(void); |
| `0xa869` | `FixRatio` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; Fixed FixRatio(short numerator,short denominator); |
| `0xa86a` | `HiWord` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; short HiWord(MacLong value); |
| `0xa86e` | `InitGraf` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitGraf(GrafPtr *global_port); |
| `0xa871` | `GlobalToLocal` | toolbox-pascal | 3 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GlobalToLocal(Point *point); |
| `0xa873` | `SetPort` | toolbox-pascal | 93 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetPort(GrafPtr port); |
| `0xa874` | `GetPort` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GetPort(GrafPtr *port); |
| `0xa875` | `SetPortBits` | toolbox-pascal | 2 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetPortBits(const BitMap *bits); |
| `0xa879` | `SetClip` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetClip(RgnHandle region); |
| `0xa87b` | `ClipRect` | toolbox-pascal | 4 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void ClipRect(const Rect *rect); |
| `0xa880` | `SetPt` | toolbox-pascal | 39 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetPt(Point *point,short h,short v); |
| `0xa883` | `DrawChar` | toolbox-pascal | 4 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DrawChar(short character); |
| `0xa887` | `TextFont` | toolbox-pascal | 6 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void TextFont(short font); |
| `0xa888` | `TextFace` | toolbox-pascal | 1 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void TextFace(short face); |
| `0xa889` | `TextMode` | toolbox-pascal | 2 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void TextMode(short mode); |
| `0xa88a` | `TextSize` | toolbox-pascal | 7 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void TextSize(short size); |
| `0xa891` | `LineTo` | toolbox-pascal | 71 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void LineTo(short h,short v); |
| `0xa892` | `Line` | toolbox-pascal | 7 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void Line(short dh,short dv); |
| `0xa893` | `MoveTo` | toolbox-pascal | 78 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void MoveTo(short h,short v); |
| `0xa89a` | `GetPen` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GetPen(Point *point); |
| `0xa89b` | `PenSize` | toolbox-pascal | 6 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void PenSize(short width,short height); |
| `0xa89c` | `PenMode` | toolbox-pascal | 33 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void PenMode(short mode); |
| `0xa89d` | `PenPat` | toolbox-pascal | 33 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void PenPat(const Pattern pattern); |
| `0xa8a1` | `FrameRect` | toolbox-pascal | 3 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void FrameRect(const Rect *rect); |
| `0xa8a3` | `EraseRect` | toolbox-pascal | 9 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void EraseRect(const Rect *rect); |
| `0xa8a4` | `InvertRect` | toolbox-pascal | 3 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InvertRect(const Rect *rect); |
| `0xa8a5` | `FillRect` | toolbox-pascal | 25 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void FillRect(const Rect *rect,const Pattern pattern); |
| `0xa8a7` | `SetRect` | toolbox-pascal | 100 | Pascal stack ABI; 12 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetRect(Rect *rect,short left,short top,short right,short bottom); |
| `0xa8a8` | `OffsetRect` | toolbox-pascal | 3 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void OffsetRect(Rect *rect,short dh,short dv); |
| `0xa8a9` | `InsetRect` | toolbox-pascal | 8 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InsetRect(Rect *rect,short dh,short dv); |
| `0xa8ad` | `PtInRect` | toolbox-pascal | 11 | Pascal stack ABI; 8 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean PtInRect(Point point,const Rect *rect); |
| `0xa8b7` | `FrameOval` | toolbox-pascal | 8 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void FrameOval(const Rect *rect); |
| `0xa8ba` | `InvertOval` | toolbox-pascal | 2 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InvertOval(const Rect *rect); |
| `0xa8bb` | `FillOval` | toolbox-pascal | 15 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void FillOval(const Rect *rect,const Pattern pattern); |
| `0xa8c4` | `AngleFromSlope` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; short AngleFromSlope(Fixed slope); |
| `0xa8d6` | `FillRgn` | toolbox-pascal | 16 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void FillRgn(RgnHandle region,const Pattern pattern); |
| `0xa8d8` | `NewRgn` | toolbox-pascal | 17 | Pascal stack ABI; 0 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; RgnHandle NewRgn(void); |
| `0xa8d9` | `DisposRgn` | toolbox-pascal | 5 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DisposRgn(RgnHandle region); |
| `0xa8da` | `OpenRgn` | toolbox-pascal | 14 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void OpenRgn(void); |
| `0xa8db` | `CloseRgn` | toolbox-pascal | 14 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void CloseRgn(RgnHandle region); |
| `0xa8e5` | `UnionRgn` | toolbox-pascal | 2 | Pascal stack ABI; 12 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void UnionRgn(RgnHandle first,RgnHandle second,RgnHandle result); |
| `0xa8e8` | `PtInRgn` | toolbox-pascal | 11 | Pascal stack ABI; 8 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean PtInRgn(Point point,RgnHandle region); |
| `0xa8e9` | `RectInRgn` | toolbox-pascal | 1 | Pascal stack ABI; 8 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean RectInRgn(const Rect *rect,RgnHandle region); |
| `0xa8ec` | `CopyBits` | toolbox-pascal | 1 | Pascal stack ABI; 22 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void CopyBits(const BitMap *source,const BitMap *destination, const Rect *source_rect,const Rect *destination_rect, short mode,RgnHandle mask_region); |
| `0xa8ef` | `ScrollRect` | toolbox-pascal | 1 | Pascal stack ABI; 12 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void ScrollRect(const Rect *rect,short dh,short dv,RgnHandle update_region); |
| `0xa8f5` | `KillPicture` | toolbox-pascal | 3 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void KillPicture(PicHandle picture); |
| `0xa8f6` | `DrawPicture` | toolbox-pascal | 35 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DrawPicture(PicHandle picture,const Rect *destination); |
| `0xa8fe` | `InitFonts` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitFonts(void); |
| `0xa912` | `InitWindows` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitWindows(void); |
| `0xa913` | `NewWindow` | toolbox-pascal | 2 | Pascal stack ABI; 26 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; WindowPtr NewWindow(void *storage,const Rect *bounds,char *title, Boolean visible,short proc_id,WindowPtr behind, Boolean go_away,MacLong ref_con); |
| `0xa914` | `DisposWindow` | toolbox-pascal | 2 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DisposWindow(WindowPtr window); |
| `0xa91f` | `SelectWindow` | toolbox-pascal | 22 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SelectWindow(WindowPtr window); |
| `0xa922` | `BeginUpdate` | toolbox-pascal | 13 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void BeginUpdate(WindowPtr window); |
| `0xa923` | `EndUpdate` | toolbox-pascal | 13 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void EndUpdate(WindowPtr window); |
| `0xa92c` | `FindWindow` | toolbox-pascal | 2 | Pascal stack ABI; 8 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; short FindWindow(Point point,WindowPtr *window); |
| `0xa930` | `InitMenus` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitMenus(void); |
| `0xa935` | `InsertMenu` | toolbox-pascal | 1 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InsertMenu(MenuHandle menu,short before_id); |
| `0xa937` | `DrawMenuBar` | toolbox-pascal | 2 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DrawMenuBar(void); |
| `0xa938` | `HiliteMenu` | toolbox-pascal | 1 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void HiliteMenu(short menu_id); |
| `0xa939` | `EnableItem` | toolbox-pascal | 30 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void EnableItem(MenuHandle menu,short item); |
| `0xa93a` | `DisableItem` | toolbox-pascal | 31 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DisableItem(MenuHandle menu,short item); |
| `0xa93d` | `MenuSelect` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; MacLong MenuSelect(Point point); |
| `0xa93e` | `MenuKey` | toolbox-pascal | 1 | Pascal stack ABI; 2 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; MacLong MenuKey(short key); |
| `0xa945` | `CheckItem` | toolbox-pascal | 9 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void CheckItem(MenuHandle menu,short item,Boolean checked); |
| `0xa946` | `GetItem` | toolbox-pascal | 1 | Pascal stack ABI; 10 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GetItem(MenuHandle menu,short item,char *text); |
| `0xa94d` | `AddResMenu` | toolbox-pascal | 1 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void AddResMenu(MenuHandle menu,MacLong resource_type); |
| `0xa95d` | `HiliteControl` | toolbox-pascal | 1 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void HiliteControl(Handle control,short hilite_state); |
| `0xa963` | `SetCtlValue` | toolbox-pascal | 1 | Pascal stack ABI; 6 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetCtlValue(Handle control,short value); |
| `0xa970` | `GetNextEvent` | toolbox-pascal | 2 | Pascal stack ABI; 6 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean GetNextEvent(short event_mask,EventRecord *event); |
| `0xa974` | `Button` | toolbox-pascal | 5 | Pascal stack ABI; 0 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean Button(void); |
| `0xa975` | `TickCount` | toolbox-pascal | 10 | Pascal stack ABI; 0 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; long TickCount(void); |
| `0xa97b` | `InitDialogs` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void InitDialogs(void *resume_proc); |
| `0xa97c` | `GetNewDialog` | toolbox-pascal | 19 | Pascal stack ABI; 10 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind); |
| `0xa97f` | `IsDialogEvent` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean IsDialogEvent(EventRecord *event); |
| `0xa980` | `DialogSelect` | toolbox-pascal | 1 | Pascal stack ABI; 12 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean DialogSelect(EventRecord *event,DialogPtr *dialog,short *item_hit); |
| `0xa983` | `DisposDialog` | toolbox-pascal | 29 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void DisposDialog(DialogPtr dialog); |
| `0xa98b` | `ParamText` | toolbox-pascal | 10 | Pascal stack ABI; 16 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void ParamText(char *param0,char *param1,char *param2,char *param3); |
| `0xa98d` | `GetDItem` | toolbox-pascal | 5 | Pascal stack ABI; 18 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GetDItem(DialogPtr dialog,short item,short *kind,Handle *item_handle, Rect *box); |
| `0xa98f` | `SetIText` | toolbox-pascal | 1 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SetIText(Handle item_handle,char *text); |
| `0xa990` | `GetIText` | toolbox-pascal | 2 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void GetIText(Handle item_handle,char *text); |
| `0xa991` | `ModalDialog` | toolbox-pascal | 19 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void ModalDialog(void *filter_proc,short *item_hit); |
| `0xa9a0` | `GetResource` | toolbox-pascal | 2 | Pascal stack ABI; 6 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; Handle GetResource(MacLong resource_type,short resource_id); |
| `0xa9a3` | `ReleaseResource` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void ReleaseResource(Handle resource); |
| `0xa9b3` | `SystemClick` | toolbox-pascal | 2 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SystemClick(EventRecord *event,WindowPtr window); |
| `0xa9b4` | `SystemTask` | toolbox-pascal | 2 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SystemTask(void); |
| `0xa9b6` | `OpenDeskAcc` | toolbox-pascal | 1 | Pascal stack ABI; 4 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; short OpenDeskAcc(char *name); |
| `0xa9bc` | `GetPicture` | toolbox-pascal | 36 | Pascal stack ABI; 2 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; PicHandle GetPicture(short resource_id); |
| `0xa9bf` | `GetRMenu` | toolbox-pascal | 1 | Pascal stack ABI; 2 argument bytes; 4-byte result slot; D0/D1/A0/A1 volatile; MenuHandle GetRMenu(short resource_id); |
| `0xa9c2` | `SysEdit` | toolbox-pascal | 1 | Pascal stack ABI; 2 argument bytes; 2-byte result slot; D0/D1/A0/A1 volatile; Boolean SysEdit(short command); |
| `0xa9c6` | `Secs2Date` | toolbox-pascal | 1 | Pascal stack ABI; 8 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void Secs2Date(MacLong seconds,void *date_record); |
| `0xa9c8` | `SysBeep` | toolbox-pascal | 5 | Pascal stack ABI; 2 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void SysBeep(short duration); |
| `0xa9cc` | `TEInit` | toolbox-pascal | 1 | Pascal stack ABI; 0 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void TEInit(void); |
| `0xa9f1` | `UnloadSeg` | toolbox-pascal | 54 | Pascal stack ABI; 4 argument bytes; 0-byte result slot; D0/D1/A0/A1 volatile; void UnloadSeg(ProcPtr routine); |
| `0xa9f4` | `ExitToShell` | nonreturn | 1 | terminates the process; no fallthrough |
