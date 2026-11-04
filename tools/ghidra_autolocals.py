#!/usr/bin/env python3
"""Name generic decompiler locals (local_x, iVarN, ...) in GATO.PRG by pattern.

    python3 tools/ghidra_autolocals.py [http://127.0.0.1:8089]

Rules, applied to each game function's decompilation:
  * a local passed as &x to a function with named parameters gets that name
    (form_center(tree, &x, &y, &w, &h), graf_mkstate(&mx, ...), GetPort(&port))
  * a local assigned from a known call gets a name for it (TickCount -> now,
    distance -> dist, course_to -> course, strlen -> len, ...)
  * for-loop counters become i, j, k
  * stack Rects and Points become r, pt (r2, pt2, ...), and number buffers
    passed to DrawNumber become numbuf
Names already in use in the function get a numeric suffix. The result is
written to tools/ghidra_locals.json and applied with /rename_variables.
"""
import json
import os
import re
import sys
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GENERIC = re.compile(r"^(?:local_\w+|[a-z][A-Z]?\w*Var\d+|[a-z]*[A-Z]?[a-z]*Stack\w*_\w+|[a-z]+Stack_\w+|[A-Z]Stack_\w+)$")
FROM_CALL = {"TickCount": "now", "distance": "dist", "course_to": "course", "strlen": "len", "open": "fd",
             "malloc": "mem", "form_do": "exit_obj", "isin": "sine", "FindWindow": "part", "GetNextEvent": "got_event",
             "atan2_deg": "angle", "island_at": "terrain", "isqrt": "root", "confirm_new_game": "ok",
             "save_load_dialog": "ok", "parse_number": "value", "radio_message": "aborted", "extract_bit_field": "bits"}


def get(url, path):
    return json.loads(urllib.request.urlopen(url + path, timeout=120).read())


def post(url, path, payload):
    req = urllib.request.Request(url + path, data=json.dumps(payload).encode(),
                                 headers={"Content-Type": "application/json"})
    return json.loads(urllib.request.urlopen(req, timeout=120).read())


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def calls(code):
    """(callee, [args]) for every call in the code."""
    for m in re.finditer(r"\b([A-Za-z_]\w*)\(", code):
        i, depth = m.end(), 1
        j = i
        while j < len(code) and depth:
            depth += {"(": 1, ")": -1}.get(code[j], 0)
            j += 1
        yield m.group(1), split_args(code[i:j - 1]), m.start()


def main():
    url = (sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8089").rstrip("/")
    # parameter names of every function, from the prototypes
    script = r"""import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
public class P extends GhidraScript { public void run() throws Exception {
  for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
    StringBuilder b = new StringBuilder(f.getName() + " " + Long.toHexString(f.getEntryPoint().getOffset()));
    for (Parameter p : f.getParameters()) b.append(" " + p.getName());
    println("@@" + b);
  }}}"""
    out = post(url, "/run_script_inline", {"code": script})["console_output"]
    params, entries = {}, {}
    for line in out.splitlines():
        if line.startswith("@@"):
            parts = line[2:].split()
            params[parts[0]] = parts[2:]
            entries[parts[0]] = int(parts[1], 16)

    result = {}
    for name, addr in sorted(entries.items(), key=lambda t: t[1]):
        if not (0x10000 <= addr < 0x250D6):
            continue
        code = get(url, "/force_decompile?function=0x%x" % addr).get("decompiled", "")
        decls = re.findall(r"^  ([\w *]+?) \**(\w+)(\[\d+\])?;$", code, re.M)
        declared = {v: t for t, v, _ in decls}
        taken = set(declared) | set(params.get(name, []))
        renames = {}

        def give(old, new):
            if old in renames or not GENERIC.match(old) or old not in declared:
                return
            base, n = new, 2
            while new in taken:
                new = "%s%d" % (base, n)
                n += 1
            renames[old] = new
            taken.add(new)

        loop_names = iter(["i", "j", "k", "m"])
        for v in re.findall(r"for \((\w+) = ", code):
            if v in declared and GENERIC.match(v) and v not in renames:
                give(v, next(loop_names, "n"))
        for callee, args, pos in calls(code):
            pnames = params.get(callee)
            if callee == "rsrc_gaddr" and args and args[0] == "R_TREE" and len(args) == 3:
                m = re.fullmatch(r"&(\w+)", args[2])
                if m:
                    give(m.group(1), "tree")
            for k, a in enumerate(args):
                m = re.fullmatch(r"&(\w+)", a)
                if m and pnames and k < len(pnames) and not pnames[k].startswith("param_"):
                    give(m.group(1), pnames[k].lstrip("p") if pnames[k].startswith("p") and len(pnames[k]) > 4
                         and pnames[k][1].isupper() else pnames[k])
                if callee == "DrawNumber" and k == 1:
                    give(a, "numbuf")
        # a variable that is also assigned anything else is a merged temporary: leave it alone
        sources = {}
        for m in re.finditer(r"\b(\w+) = (?:\(\w[\w ]*\*?\))?([^;]*)", code):
            sources.setdefault(m.group(1), set()).add(re.match(r"(\w+)(?:\(([A-Za-z]*))?", m.group(2)).group(0)
                                                       if re.match(r"\w", m.group(2)) else m.group(2))
        for m in re.finditer(r"\b(\w+) = (?:\(\w[\w ]*\*?\))?(\w+)\(([^;]*)", code):
            var, callee, rest = m.groups()
            if len(sources.get(var, ())) > 1:
                continue
            if callee == "xbios" and rest.startswith("Random"):
                give(var, "rnd")
            elif callee in FROM_CALL:
                give(var, FROM_CALL[callee])
        for v, t in declared.items():
            if t.strip() == "Rect" and GENERIC.match(v):
                give(v, "r")
            elif t.strip() == "Point" and GENERIC.match(v):
                give(v, "pt")
        if renames:
            result["0x%x" % addr] = renames
    path = os.path.join(ROOT, "tools", "ghidra_locals.json")
    json.dump(result, open(path, "w"), indent=1, sort_keys=True)
    total = 0
    for addr, renames in result.items():
        r = post(url, "/rename_variables", {"function": addr, "variable_renames": renames})
        total += r.get("variables_renamed", 0)
    print("%d functions, %d renames proposed, %d applied -> %s"
          % (len(result), sum(len(v) for v in result.values()), total, path))


if __name__ == "__main__":
    main()
