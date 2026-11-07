#!/usr/bin/env python3
"""Disassemble the CODE segments of the Macintosh version of Gato (v1.3).

    python3 -I tools/mac_code.py other-versions/mac/extracted/Finder.rsrc OUT_DIR

Reads the application's resource fork (`Finder.rsrc`, written by tools/moof_extract.py; the game is installed
as the disk's Finder) and writes into OUT_DIR one listing per segment, CODE<n>.s, `jumptable.txt` (the 136
entries of CODE 0) and `routines.txt`, a one-line summary of every routine (segment:offset range, Toolbox
traps, calls, numeric constants of 100 or more, string literals). other-versions/mac/code-comparison.md
describes what the listings were used for.

The disassembly uses Capstone (pip package `capstone`, 68000 mode). Under `python3 -I` the user site-packages
directory is not on the path, so it is appended explicitly (appended, not prepended, so nothing in it can shadow
the standard library). The Mac code is only read, never executed.

What the listing adds to Capstone's output:
- A-line words are named after the Toolbox/OS trap (`_FrameRect`, `_GetNextEvent`, ...); unknown ones stay
  `dc.w $Axxx`.
- `jsr off(a5)` through the jump table is resolved to the target `CODEseg:offset` (entry = (off - 34) / 8;
  CODE 0's entries are [offset.w][move.w #seg,-(sp)][_LoadSeg], and a call points at the entry's second word).
- PC-relative operands show their target offset and, if it holds one, the C string there.
- Immediates and displacements other than A5's are printed in decimal (`#$1ef` -> `#495`); A5 offsets (the
  globals) stay in hex (`-$13ea(a5)`).
- Text after an unconditional jump/return is shown as `dc.b "..."`: the compiler packs each segment's string
  literals, NUL-terminated and unaligned, after the routine that uses them (CODE 1 keeps its pool at the end).

Offsets are segment offsets: 0 is the first byte after the segment's 4-byte header, which is how the jump table
counts them (add 4 for an offset into the resource data).

Routines are cut at `link a6` (the compiler starts every C routine with `clr.l -(a7)` / `link.w a6,#n` and ends
it with `unlk a6` / `addq.l #4,a7` / `rts`, passing the first arguments in D0-D3), at jump-table targets and at
`bsr`/`jsr (pc)` targets, so the few hand-written assembly routines (no LINK) get their own entry. Data tables
inside a segment (CODE 1's sine table after 0x5F54, for one) come out as nonsense instructions.
"""
import os
import re
import site
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from mac_artwork import resources  # noqa: E402

try:
    import capstone
except ImportError:
    sys.path.append(site.getusersitepackages())
    import capstone

TRAPS = {
    0xA000: "Open", 0xA001: "Close", 0xA002: "Read", 0xA003: "Write", 0xA004: "Control", 0xA005: "Status",
    0xA006: "KillIO", 0xA007: "GetVolInfo", 0xA008: "Create", 0xA009: "Delete", 0xA00A: "OpenRF",
    0xA00B: "Rename", 0xA00C: "GetFileInfo", 0xA00D: "SetFileInfo", 0xA00E: "UnmountVol", 0xA00F: "MountVol",
    0xA010: "Allocate", 0xA011: "GetEOF", 0xA012: "SetEOF", 0xA013: "FlushVol", 0xA014: "GetVol",
    0xA015: "SetVol", 0xA016: "InitQueue", 0xA017: "Eject", 0xA018: "GetFPos", 0xA019: "InitZone",
    0xA01A: "GetZone", 0xA01B: "SetZone", 0xA01C: "FreeMem", 0xA01D: "MaxMem", 0xA01E: "NewPtr",
    0xA01F: "DisposPtr", 0xA020: "SetPtrSize", 0xA021: "GetPtrSize", 0xA022: "NewHandle",
    0xA023: "DisposHandle", 0xA024: "SetHandleSize", 0xA025: "GetHandleSize", 0xA026: "HandleZone",
    0xA027: "ReallocHandle", 0xA028: "RecoverHandle", 0xA029: "HLock", 0xA02A: "HUnlock", 0xA02B: "EmptyHandle",
    0xA02C: "InitApplZone", 0xA02D: "SetApplLimit", 0xA02E: "BlockMove", 0xA02F: "PostEvent",
    0xA030: "OSEventAvail", 0xA031: "GetOSEvent", 0xA032: "FlushEvents", 0xA033: "VInstall", 0xA034: "VRemove",
    0xA035: "OffLine", 0xA036: "MoreMasters", 0xA038: "WriteParam", 0xA039: "ReadDateTime",
    0xA03A: "SetDateTime", 0xA03B: "Delay", 0xA03C: "CmpString", 0xA03D: "DrvrInstall", 0xA03E: "DrvrRemove",
    0xA03F: "InitUtil", 0xA040: "ResrvMem", 0xA041: "SetFilLock", 0xA042: "RstFilLock", 0xA043: "SetFilType",
    0xA044: "SetFPos", 0xA045: "FlushFile", 0xA046: "GetTrapAddress", 0xA047: "SetTrapAddress",
    0xA048: "PtrZone", 0xA049: "HPurge", 0xA04A: "HNoPurge", 0xA04B: "SetGrowZone", 0xA04C: "CompactMem",
    0xA04D: "PurgeMem", 0xA04E: "AddDrive", 0xA04F: "RDrvrInstall", 0xA050: "RelString", 0xA055: "StripAddress",
    0xA850: "InitCursor", 0xA851: "SetCursor", 0xA852: "HideCursor", 0xA853: "ShowCursor",
    0xA855: "ShieldCursor", 0xA856: "ObscureCursor", 0xA858: "BitAnd", 0xA859: "BitXor", 0xA85A: "BitNot",
    0xA85B: "BitOr", 0xA85C: "BitShift", 0xA85D: "BitTst", 0xA85E: "BitSet", 0xA85F: "BitClr",
    0xA861: "Random", 0xA862: "ForeColor", 0xA863: "BackColor", 0xA864: "ColorBit", 0xA865: "GetPixel",
    0xA866: "StuffHex", 0xA867: "LongMul", 0xA868: "FixMul", 0xA869: "FixRatio", 0xA86A: "HiWord",
    0xA86B: "LoWord", 0xA86C: "FixRound", 0xA86D: "InitPort", 0xA86E: "InitGraf", 0xA86F: "OpenPort",
    0xA870: "LocalToGlobal", 0xA871: "GlobalToLocal", 0xA872: "GrafDevice", 0xA873: "SetPort",
    0xA874: "GetPort", 0xA875: "SetPortBits", 0xA876: "PortSize", 0xA877: "MovePortTo", 0xA878: "SetOrigin",
    0xA879: "SetClip", 0xA87A: "GetClip", 0xA87B: "ClipRect", 0xA87C: "BackPat", 0xA87D: "ClosePort",
    0xA87E: "AddPt", 0xA87F: "SubPt", 0xA880: "SetPt", 0xA881: "EqualPt", 0xA882: "StdText",
    0xA883: "DrawChar", 0xA884: "DrawString", 0xA885: "DrawText", 0xA886: "TextWidth", 0xA887: "TextFont",
    0xA888: "TextFace", 0xA889: "TextMode", 0xA88A: "TextSize", 0xA88B: "GetFontInfo", 0xA88C: "StringWidth",
    0xA88D: "CharWidth", 0xA88E: "SpaceExtra", 0xA890: "StdLine", 0xA891: "LineTo", 0xA892: "Line",
    0xA893: "MoveTo", 0xA894: "Move", 0xA896: "HidePen", 0xA897: "ShowPen", 0xA898: "GetPenState",
    0xA899: "SetPenState", 0xA89A: "GetPen", 0xA89B: "PenSize", 0xA89C: "PenMode", 0xA89D: "PenPat",
    0xA89E: "PenNormal", 0xA8A0: "StdRect", 0xA8A1: "FrameRect", 0xA8A2: "PaintRect", 0xA8A3: "EraseRect",
    0xA8A4: "InverRect", 0xA8A5: "FillRect", 0xA8A6: "EqualRect", 0xA8A7: "SetRect", 0xA8A8: "OffsetRect",
    0xA8A9: "InsetRect", 0xA8AA: "SectRect", 0xA8AB: "UnionRect", 0xA8AC: "Pt2Rect", 0xA8AD: "PtInRect",
    0xA8AE: "EmptyRect", 0xA8AF: "StdRRect", 0xA8B0: "FrameRoundRect", 0xA8B1: "PaintRoundRect",
    0xA8B2: "EraseRoundRect", 0xA8B3: "InverRoundRect", 0xA8B4: "FillRoundRect", 0xA8B6: "StdOval",
    0xA8B7: "FrameOval", 0xA8B8: "PaintOval", 0xA8B9: "EraseOval", 0xA8BA: "InvertOval", 0xA8BB: "FillOval",
    0xA8BC: "SlopeFromAngle", 0xA8BD: "StdArc", 0xA8BE: "FrameArc", 0xA8BF: "PaintArc", 0xA8C0: "EraseArc",
    0xA8C1: "InvertArc", 0xA8C2: "FillArc", 0xA8C3: "PtToAngle", 0xA8C4: "AngleFromSlope", 0xA8C5: "StdPoly",
    0xA8C6: "FramePoly", 0xA8C7: "PaintPoly", 0xA8C8: "ErasePoly", 0xA8C9: "InvertPoly", 0xA8CA: "FillPoly",
    0xA8CB: "OpenPoly", 0xA8CC: "ClosePgon", 0xA8CD: "KillPoly", 0xA8CE: "OffsetPoly", 0xA8CF: "PackBits",
    0xA8D0: "UnpackBits", 0xA8D1: "StdRgn", 0xA8D2: "FrameRgn", 0xA8D3: "PaintRgn", 0xA8D4: "EraseRgn",
    0xA8D5: "InverRgn", 0xA8D6: "FillRgn", 0xA8D8: "NewRgn", 0xA8D9: "DisposRgn", 0xA8DA: "OpenRgn",
    0xA8DB: "CloseRgn", 0xA8DC: "CopyRgn", 0xA8DD: "SetEmptyRgn", 0xA8DE: "SetRecRgn", 0xA8DF: "RectRgn",
    0xA8E0: "OffsetRgn", 0xA8E1: "InsetRgn", 0xA8E2: "EmptyRgn", 0xA8E3: "EqualRgn", 0xA8E4: "SectRgn",
    0xA8E5: "UnionRgn", 0xA8E6: "DiffRgn", 0xA8E7: "XorRgn", 0xA8E8: "PtInRgn", 0xA8E9: "RectInRgn",
    0xA8EA: "SetStdProcs", 0xA8EB: "StdBits", 0xA8EC: "CopyBits", 0xA8ED: "StdTxMeas", 0xA8EE: "StdGetPic",
    0xA8EF: "ScrollRect", 0xA8F0: "StdPutPic", 0xA8F1: "StdComment", 0xA8F2: "PicComment",
    0xA8F3: "OpenPicture", 0xA8F4: "ClosePicture", 0xA8F5: "KillPicture", 0xA8F6: "DrawPicture",
    0xA8F8: "ScalePt", 0xA8F9: "MapPt", 0xA8FA: "MapRect", 0xA8FB: "MapRgn", 0xA8FC: "MapPoly",
    0xA8FE: "InitFonts", 0xA8FF: "GetFName", 0xA900: "GetFNum", 0xA901: "FMSwapFont", 0xA902: "RealFont",
    0xA903: "SetFontLock", 0xA904: "DrawGrowIcon", 0xA905: "DragGrayRgn", 0xA906: "NewString",
    0xA907: "SetString", 0xA908: "ShowHide", 0xA909: "CalcVis", 0xA90A: "CalcVBehind", 0xA90B: "ClipAbove",
    0xA90C: "PaintOne", 0xA90D: "PaintBehind", 0xA90E: "SaveOld", 0xA90F: "DrawNew", 0xA910: "GetWMgrPort",
    0xA911: "CheckUpDate", 0xA912: "InitWindows", 0xA913: "NewWindow", 0xA914: "DisposWindow",
    0xA915: "ShowWindow", 0xA916: "HideWindow", 0xA917: "GetWRefCon", 0xA918: "SetWRefCon",
    0xA919: "GetWTitle", 0xA91A: "SetWTitle", 0xA91B: "MoveWindow", 0xA91C: "HiliteWindow",
    0xA91D: "SizeWindow", 0xA91E: "TrackGoAway", 0xA91F: "SelectWindow", 0xA920: "BringToFront",
    0xA921: "SendBehind", 0xA922: "BeginUpdate", 0xA923: "EndUpdate", 0xA924: "FrontWindow",
    0xA925: "DragWindow", 0xA926: "DragTheRgn", 0xA927: "InvalRgn", 0xA928: "InvalRect", 0xA929: "ValidRgn",
    0xA92A: "ValidRect", 0xA92B: "GrowWindow", 0xA92C: "FindWindow", 0xA92D: "CloseWindow",
    0xA92E: "SetWindowPic", 0xA92F: "GetWindowPic", 0xA930: "InitMenus", 0xA931: "NewMenu",
    0xA932: "DisposMenu", 0xA933: "AppendMenu", 0xA934: "ClearMenuBar", 0xA935: "InsertMenu",
    0xA936: "DeleteMenu", 0xA937: "DrawMenuBar", 0xA938: "HiliteMenu", 0xA939: "EnableItem",
    0xA93A: "DisableItem", 0xA93B: "GetMenuBar", 0xA93C: "SetMenuBar", 0xA93D: "MenuSelect",
    0xA93E: "MenuKey", 0xA93F: "GetItmIcon", 0xA940: "SetItmIcon", 0xA941: "GetItmStyle",
    0xA942: "SetItmStyle", 0xA943: "GetItmMark", 0xA944: "SetItmMark", 0xA945: "CheckItem", 0xA946: "GetItem",
    0xA947: "SetItem", 0xA948: "CalcMenuSize", 0xA949: "GetMHandle", 0xA94A: "SetMFlash", 0xA94B: "PlotIcon",
    0xA94C: "FlashMenuBar", 0xA94D: "AddResMenu", 0xA94E: "PinRect", 0xA94F: "DeltaPoint",
    0xA950: "CountMItems", 0xA951: "InsertResMenu", 0xA954: "NewControl", 0xA955: "DisposControl",
    0xA956: "KillControls", 0xA957: "ShowControl", 0xA958: "HideControl", 0xA959: "MoveControl",
    0xA95A: "GetCRefCon", 0xA95B: "SetCRefCon", 0xA95C: "SizeControl", 0xA95D: "HiliteControl",
    0xA95E: "GetCTitle", 0xA95F: "SetCTitle", 0xA960: "GetCtlValue", 0xA961: "GetMinCtl", 0xA962: "GetMaxCtl",
    0xA963: "SetCtlValue", 0xA964: "SetMinCtl", 0xA965: "SetMaxCtl", 0xA966: "TestControl",
    0xA967: "DragControl", 0xA968: "TrackControl", 0xA969: "DrawControls", 0xA96A: "GetCtlAction",
    0xA96B: "SetCtlAction", 0xA96C: "FindControl", 0xA96E: "Dequeue", 0xA96F: "Enqueue",
    0xA970: "GetNextEvent", 0xA971: "EventAvail", 0xA972: "GetMouse", 0xA973: "StillDown", 0xA974: "Button",
    0xA975: "TickCount", 0xA976: "GetKeys", 0xA977: "WaitMouseUp", 0xA979: "CouldDialog",
    0xA97A: "FreeDialog", 0xA97B: "InitDialogs", 0xA97C: "GetNewDialog", 0xA97D: "NewDialog",
    0xA97E: "SelIText", 0xA97F: "IsDialogEvent", 0xA980: "DialogSelect", 0xA981: "DrawDialog",
    0xA982: "CloseDialog", 0xA983: "DisposDialog", 0xA985: "Alert", 0xA986: "StopAlert", 0xA987: "NoteAlert",
    0xA988: "CautionAlert", 0xA989: "CouldAlert", 0xA98A: "FreeAlert", 0xA98B: "ParamText",
    0xA98C: "ErrorSound", 0xA98D: "GetDItem", 0xA98E: "SetDItem", 0xA98F: "SetIText", 0xA990: "GetIText",
    0xA991: "ModalDialog", 0xA992: "DetachResource", 0xA993: "SetResPurge", 0xA994: "CurResFile",
    0xA995: "InitResources", 0xA996: "RsrcZoneInit", 0xA997: "OpenResFile", 0xA998: "UseResFile",
    0xA999: "UpdateResFile", 0xA99A: "CloseResFile", 0xA99B: "SetResLoad", 0xA99C: "CountResources",
    0xA99D: "GetIndResource", 0xA99E: "CountTypes", 0xA99F: "GetIndType", 0xA9A0: "GetResource",
    0xA9A1: "GetNamedResource", 0xA9A2: "LoadResource", 0xA9A3: "ReleaseResource", 0xA9A4: "HomeResFile",
    0xA9A5: "SizeRsrc", 0xA9A6: "GetResAttrs", 0xA9A7: "SetResAttrs", 0xA9A8: "GetResInfo",
    0xA9A9: "SetResInfo", 0xA9AA: "ChangedResource", 0xA9AB: "AddResource", 0xA9AD: "RmveResource",
    0xA9AF: "ResError", 0xA9B0: "WriteResource", 0xA9B1: "CreateResFile", 0xA9B2: "SystemEvent",
    0xA9B3: "SystemClick", 0xA9B4: "SystemTask", 0xA9B5: "SystemMenu", 0xA9B6: "OpenDeskAcc",
    0xA9B7: "CloseDeskAcc", 0xA9B8: "GetPattern", 0xA9B9: "GetCursor", 0xA9BA: "GetString", 0xA9BB: "GetIcon",
    0xA9BC: "GetPicture", 0xA9BD: "GetNewWindow", 0xA9BE: "GetNewControl", 0xA9BF: "GetRMenu",
    0xA9C0: "GetNewMBar", 0xA9C1: "UniqueID", 0xA9C2: "SysEdit", 0xA9C6: "Secs2Date", 0xA9C7: "Date2Secs",
    0xA9C8: "SysBeep", 0xA9C9: "SysError", 0xA9CB: "TEGetText", 0xA9CC: "TEInit", 0xA9CD: "TEDispose",
    0xA9CE: "TextBox", 0xA9CF: "TESetText", 0xA9D0: "TECalText", 0xA9D1: "TESetSelect", 0xA9D2: "TENew",
    0xA9D3: "TEUpdate", 0xA9D4: "TEClick", 0xA9D5: "TECopy", 0xA9D6: "TECut", 0xA9D7: "TEDelete",
    0xA9D8: "TEActivate", 0xA9D9: "TEDeactivate", 0xA9DA: "TEIdle", 0xA9DB: "TEPaste", 0xA9DC: "TEKey",
    0xA9DD: "TEScroll", 0xA9DE: "TEInsert", 0xA9DF: "TESetJust", 0xA9E0: "Munger", 0xA9E1: "HandToHand",
    0xA9E2: "PtrToXHand", 0xA9E3: "PtrToHand", 0xA9E4: "HandAndHand", 0xA9E5: "InitPack",
    0xA9E6: "InitAllPacks", 0xA9E7: "Pack0", 0xA9E8: "Pack1", 0xA9E9: "Pack2", 0xA9EA: "Pack3",
    0xA9EB: "Pack4", 0xA9EC: "Pack5", 0xA9ED: "Pack6", 0xA9EE: "Pack7", 0xA9EF: "PtrAndHand",
    0xA9F0: "LoadSeg", 0xA9F1: "UnloadSeg", 0xA9F2: "Launch", 0xA9F3: "Chain", 0xA9F4: "ExitToShell",
    0xA9F5: "GetAppParms", 0xA9F6: "GetResFileAttrs", 0xA9F7: "SetResFileAttrs", 0xA9F9: "InfoScrap",
    0xA9FA: "UnlodeScrap", 0xA9FB: "LodeScrap", 0xA9FC: "ZeroScrap", 0xA9FD: "GetScrap", 0xA9FE: "PutScrap",
    0xA9FF: "Debugger",
}


def trap_name(w):
    """Name of an A-line word, or None."""
    if w & 0x0800:                      # Toolbox trap; bit 10 is the auto-pop flag
        return TRAPS.get(w & 0xFBFF)
    return TRAPS.get(w & 0xF0FF)        # OS trap; bits 8 and 9 are flags (sync/async, sys/curzone)


def load(path):
    """-> (segments {n: code bytes after the 4-byte header}, jump table [(seg, offset)])."""
    res = resources(path)
    segs = {i: d[4:] for (t, i), (_, d) in res.items() if t == "CODE" and i not in (0, 255)}
    jt0 = res[("CODE", 0)][1]
    _, _, size, _ = struct.unpack(">IIII", jt0[:16])
    table = []
    for k in range(size // 8):
        off, _, seg, _ = struct.unpack(">HHHH", jt0[16 + 8 * k:24 + 8 * k])
        table.append((seg, off))
    return segs, table


def c_string(code, pos):
    """The NUL-terminated printable string at pos, or None."""
    end = pos
    while end < len(code) and (32 <= code[end] < 127 or code[end] in (9, 10, 13)):
        end += 1
    if end < len(code) and code[end] == 0 and end - pos >= 1:
        return code[pos:end].decode("latin-1")
    return None


def decimalise(ops):
    ops = re.sub(r"(-?)#\$([0-9a-f]+)", lambda m: "#%s%d" % (m.group(1), int(m.group(2), 16)), ops)
    return re.sub(r"(-?)\$([0-9a-f]+)\((a[0-6]|a7)\)",
                  lambda m: "%s%d(%s)" % (m.group(1), int(m.group(2), 16), m.group(3))
                  if m.group(3) != "a5" else m.group(0), ops)


def disassemble(seg, code, table):
    """-> list of (offset, length, text, note) lines and the set of routine starts."""
    md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_000)
    starts = {off for s, off in table if s == seg and off < len(code)} | {0}
    out = []
    pos = 0
    prev_end = True
    in_strings = False
    while pos < len(code) - 1:
        # string literals after a routine's last instruction
        if prev_end:
            s = c_string(code, pos)
            if s is not None and (len(s) >= 3 or (in_strings and len(s) >= 1)):
                n = len(s) + 1                # packed: the strings are not aligned
                out.append((pos, n, 'dc.b "%s"' % s, ""))
                pos += n
                in_strings = True
                continue
            if pos & 1:                       # pad byte(s) before the next routine
                out.append((pos, 1, "dc.b $%02x" % code[pos], ""))
                pos += 1
                continue
            if in_strings and code[pos:pos + 2] == b"\0\0":
                out.append((pos, 2, "dc.w 0", ""))
                pos += 2
                continue
        in_strings = False
        w = struct.unpack(">H", code[pos:pos + 2])[0]
        if w & 0xF000 == 0xA000:
            nm = trap_name(w)
            out.append((pos, 2, "_%s" % nm if nm else "dc.w $%04x" % w, "trap $%04x" % w))
            prev_end = w in (0xA9F4,)
            pos += 2
            continue
        ins = next(md.disasm(code[pos:pos + 10], pos), None)
        if ins is None:
            out.append((pos, 2, "dc.w $%04x" % w, ""))
            pos += 2
            prev_end = False
            continue
        mn, ops = ins.mnemonic, ins.op_str
        note = ""
        m = re.search(r"(-?)\$([0-9a-f]+)\(a5\)", ops)
        if m and mn.startswith("jsr") or (m and mn.startswith("jmp")):
            off = int(m.group(2), 16) * (-1 if m.group(1) else 1)
            if off >= 34 and (off - 34) % 8 == 0 and (off - 34) // 8 < len(table):
                s, o = table[(off - 34) // 8]
                note = "-> CODE%d:%04x (jt %d)" % (s, o, (off - 34) // 8)
        m = re.search(r"\$([0-9a-f]+)\(pc", ops)
        if m:
            tgt = int(m.group(1), 16)
            # Capstone prints the resolved target for pc-relative operands
            s = c_string(code, tgt) if tgt < len(code) else None
            note = "pc -> %04x" % tgt + (' "%s"' % s if s else "")
            if mn.startswith(("jsr", "bsr")):
                starts.add(tgt)
        if mn.startswith("bsr"):
            m2 = re.match(r"\$([0-9a-f]+)", ops)
            if m2:
                starts.add(int(m2.group(1), 16))
        if mn.startswith("link"):
            st = pos - 2 if pos >= 2 and code[pos - 2:pos] == b"\x42\xa7" else pos
            starts.add(st)
        out.append((pos, ins.size, "%-8s %s" % (mn, decimalise(ops)), note))
        prev_end = mn in ("rts", "rte", "rtd") or mn.startswith(("jmp", "bra"))
        pos += ins.size
    return out, starts


def routines(lines, starts):
    """Split lines into routines at the start offsets: [(start, [lines])]."""
    res = []
    cur = None
    for ln in lines:
        if ln[0] in starts or cur is None:
            cur = (ln[0], [])
            res.append(cur)
        cur[1].append(ln)
    return res


def summary(seg, start, body):
    traps, calls, consts, strs = [], [], [], []
    for off, n, text, note in body:
        if text.startswith("_"):
            traps.append(text[1:])
        if note.startswith("->"):
            calls.append(note.split()[1])
        elif note.startswith("pc ->") and text.startswith(("jsr", "bsr")):
            calls.append("CODE%d:%s" % (seg, note.split()[2]))
        if text.startswith("dc.b"):
            strs.append(text[5:][:50])
        for v in re.findall(r"#(-?\d+)", text):
            if abs(int(v)) >= 100:
                consts.append(v)
    end = body[-1][0] + body[-1][1]
    return "CODE%d:%04x-%04x  traps[%s] calls[%s] consts[%s] strs[%s]" % (
        seg, start, end, " ".join(traps), " ".join(calls), " ".join(dict.fromkeys(consts)), " | ".join(strs))


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -I tools/mac_code.py Finder.rsrc OUT_DIR")
    src, out_dir = sys.argv[1], sys.argv[2]
    os.makedirs(out_dir, exist_ok=True)
    segs, table = load(src)
    summ = []
    with open(os.path.join(out_dir, "jumptable.txt"), "w") as f:
        for k, (s, o) in enumerate(table):
            f.write("jt %3d  a5+%d  CODE%d:%04x\n" % (k, 34 + 8 * k, s, o))
    for seg in sorted(segs):
        lines, starts = disassemble(seg, segs[seg], table)
        rts = routines(lines, starts)
        with open(os.path.join(out_dir, "CODE%d.s" % seg), "w") as f:
            for start, body in rts:
                f.write("\n; ---- CODE%d:%04x ----\n" % (seg, start))
                for off, n, text, note in body:
                    f.write("%04x  %-12s %-44s %s\n" % (off, segs[seg][off:off + n][:6].hex(), text,
                                                        ("; " + note) if note else ""))
                summ.append(summary(seg, start, body))
    with open(os.path.join(out_dir, "routines.txt"), "w") as f:
        f.write("\n".join(summ) + "\n")


if __name__ == "__main__":
    main()
