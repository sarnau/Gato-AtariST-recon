#!/usr/bin/env python3
"""Export reconstructed/src/gato.h from Ghidra: every struct, enum and prototype.

    python3 tools/ghidra_header.py [http://127.0.0.1:8089]

Run after ghidra_labels.py and ghidra_types.py. Uses Ghidra's own C writer
for the data types (categories /Atari, /Lattice, /GATO, /GATO/Toolbox), then
lists every function prototype and every named global with its address.
Addresses are Ghidra addresses (TEXT at 0x10000).
"""
import json
import os
import sys
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

JAVA = r"""
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class GatoHeader extends GhidraScript { public void run() throws Exception {
  DataTypeManager dtm = currentProgram.getDataTypeManager();
  List<DataType> types = new ArrayList<>();
  for (String cat : new String[]{"/Atari", "/Lattice", "/GATO/Toolbox", "/GATO"}) {
    Category c = dtm.getCategory(new CategoryPath(cat));
    if (c != null) types.addAll(Arrays.asList(c.getDataTypes()));
  }
  StringWriter tw = new StringWriter();
  new DataTypeWriter(dtm, tw, false).write(types, monitor);

  StringBuilder fn = new StringBuilder();
  for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
    String p = f.getPrototypeString(true, false);
    String note = f.getCallFixup() != null ? "  /* call fixup " + f.getCallFixup() + " */" : "";
    fn.append(String.format("/* %08x */ %s;%s\n", f.getEntryPoint().getOffset(), p, note));
  }

  StringBuilder gl = new StringBuilder();
  Listing listing = currentProgram.getListing();
  SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
  while (it.hasNext()) {
    Symbol s = it.next();
    if (s.getSymbolType() != SymbolType.LABEL || s.getSource() != SourceType.USER_DEFINED) continue;
    if (!s.isGlobal() || listing.getInstructionAt(s.getAddress()) != null) continue;   // code labels, switch labels
    Data d = listing.getDataAt(s.getAddress());
    String t = (d == null) ? "undefined" : d.getDataType().getDisplayName();
    String decl = t.contains("[") ? t.substring(0, t.indexOf('[')) + " " + s.getName() + t.substring(t.indexOf('['))
                                  : t + " " + s.getName();
    gl.append(String.format("/* %08x */ extern %s;\n", s.getAddress().getOffset(), decl));
  }
  println("@@TYPES@@\n" + tw + "\n@@FUNCS@@\n" + fn + "\n@@GLOBALS@@\n" + gl + "\n@@END@@");
}}
"""


def tidy_types(text):
    """Drop repeated definitions (DataTypeWriter repeats dependencies) and turn runs of
    one-byte 'undefined fieldN_0xX;' members into a single padding array."""
    import re
    blocks, cur, depth = [], [], 0
    for line in text.splitlines():
        cur.append(line)
        depth += line.count("{") - line.count("}")
        if depth == 0 and (line.rstrip().endswith(";") or not line.strip()):
            blocks.append("\n".join(cur))
            cur = []
    if cur:
        blocks.append("\n".join(cur))
    seen, out = set(), []
    for b in blocks:
        key = b.strip()
        if key and key in seen:
            continue
        seen.add(key)
        out.append(b)
    # put struct/union bodies in dependency order: a struct embedded by value comes first
    bodies, other = {}, []
    for blk in out:
        m = re.match(r"\s*(struct|union) (\w+) \{", blk)
        if m:
            bodies[m.group(2)] = blk
        else:
            other.append(blk)
    order, state = [], {}

    def visit(name):
        if state.get(name) == 2 or name not in bodies:
            return
        state[name] = 1
        for dep in re.findall(r"^\s+(?:struct|union) (\w+) [\w\[\]]+;", bodies[name], re.M):
            if state.get(dep) != 1:
                visit(dep)
        state[name] = 2
        order.append(name)
    for name in bodies:
        visit(name)
    text = "\n".join(other) + "\n\n" + "\n\n".join(bodies[n] for n in order)

    def collapse(m):
        lines = m.group(0).splitlines()
        first = re.search(r"_0x([0-9a-f]+);", lines[0]).group(1)
        indent = lines[0][:len(lines[0]) - len(lines[0].lstrip())]
        return "%sbyte pad_0x%s[%d];" % (indent, first, len(lines))
    text = re.sub(r"(?:^[ \t]+undefined field\d+_0x[0-9a-f]+;\n?)+", lambda m: collapse(m) + "\n", text, flags=re.M)
    return re.sub(r"\n{3,}", "\n\n", text)


def main():
    url = (sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8089").rstrip("/")
    req = urllib.request.Request(url + "/run_script_inline", data=json.dumps({"code": JAVA}).encode(),
                                 headers={"Content-Type": "application/json"})
    out = json.loads(urllib.request.urlopen(req, timeout=600).read()).get("console_output", "")
    body = out[out.index("@@TYPES@@"):out.index("@@END@@")]
    types, rest = body[len("@@TYPES@@"):].split("@@FUNCS@@")
    funcs, globs = rest.split("@@GLOBALS@@")
    text = ["/*",
            " * gato.h - types, functions and globals of GATO.PRG (Atari ST, 1986),",
            " * exported from the Ghidra project by tools/ghidra_header.py.",
            " *",
            " * Addresses are Ghidra addresses: TEXT is loaded at 0x10000, so subtract",
            " * 0x10000 for the offsets used in FORMATS.md and MECHANICS.md.",
            " * int is 32 bits (Lattice C). ldiv/lmul/ulmul take their operands in D0/D1;",
            " * vdi()/aes() take the parameter block in A0 using a custom calling convention.",
            " */",
            "",
            "#ifndef GATO_H",
            "#define GATO_H",
            "",
            "#ifndef true",
            "#define true 1",
            "#define false 0",
            "#endif",
            "",
            "/* ---- Types ---- */",
            tidy_types(types).strip(),
            "",
            "/* ---- Functions ---- */",
            funcs.strip(),
            "",
            "/* ---- Globals ---- */",
            globs.strip(),
            "",
            "#endif /* GATO_H */",
            ""]
    # globals: Ghidra's 'pointer' is void *, and any type not declared above becomes 'undefined'
    import re
    header = "\n".join(text)
    known = set(re.findall(r"typedef [^;]*?\b(\w+)(?:\[\d+\])?;", header)) | set(re.findall(r"(?:struct|enum|union) (\w+)", header))
    known |= {"char", "short", "int", "long", "unsigned", "void", "float", "double", "uint", "ushort", "uchar", "ulong"}
    fixed = []
    for line in header.splitlines():
        m = re.match(r"(/\* \w+ \*/ extern )(\w+)(.*)", line)
        if m:
            t = m.group(2)
            if t == "pointer":
                line = m.group(1) + "void *" + m.group(3).lstrip()
            elif t not in known:
                line = m.group(1) + "undefined" + m.group(3) + "  /* Ghidra type " + t + " */"
        fixed.append(line)
    # drop Ghidra's built-in undefinedN typedefs once nothing uses them
    body = "\n".join(fixed)
    text = [l for l in fixed
            if not (re.match(r"typedef [\w ]+\b(undefined\d?);$", l)
                    and len(re.findall(r"\b%s\b" % re.match(r"typedef [\w ]+\b(undefined\d?);$", l).group(1), body)) == 1)]
    header = "\n".join(text)
    header = header.replace(
        "typedef struct GrafPort GrafPort, *PGrafPort;",
        "typedef struct GrafPort GrafPort, *PGrafPort;\n\n"
        "typedef struct Dialog Dialog, *PDialog;",
    )
    header = header.replace(
        "struct MenuItem {",
        "struct Dialog {\n    byte data[0x76];\n};\n\nstruct MenuItem {",
    )
    header = header.replace(
        "void * open_dialog(DialogTree tree);",
        "Dialog * open_dialog(DialogTree tree);",
    )
    header = header.replace(
        "void do_dialog(void * unused, int * exit_object);",
        "void do_dialog(Dialog * dialog, int * exit_object);",
    )
    header = header.replace(
        "void close_dialog(void);",
        "void close_dialog(Dialog * dialog);",
    )
    header = header.replace(
        "int draw_metafile(short * data, Rect * r, Picture * pic);",
        "void draw_metafile(short * data, Rect * r, Picture * pic);",
    )
    header = re.sub(
        r"typedef enum CtrlKeyCase \{.*?\}\s*CtrlKeyCase;",
        """typedef enum CtrlKey {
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
} CtrlKey;""",
        header,
        flags=re.S,
    )
    path = os.path.join(ROOT, "reconstructed", "src", "gato.h")
    open(path, "w").write(header)
    print(path)


if __name__ == "__main__":
    main()
