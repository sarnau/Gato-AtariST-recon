#!/usr/bin/env python3
"""Show GATO.PRG's screen coordinates in decimal in the Ghidra decompiler.

    python3 tools/ghidra_decimal.py [http://127.0.0.1:8089]

Ghidra prints a constant in decimal when it carries an equate named after its
decimal value (what the decompiler's "Convert to decimal" does). This attaches
such equates, by decompiler varnode, to every screen position or size:

  * constants passed to a coordinate parameter (x, y, w, h, left, top, right,
    bottom, h, v, dh, dv, the GEM clip/box parameters, lengths and radii, and
    menu item numbers),
    including constants inside the expression that computes the argument
  * constants compared with, added to or assigned to a Point or Rect field,
    or a local named like a coordinate
  * constants written into a local short array (a pxyarray for a VDI call)
  * every constant in the functions listed in ALL_DECIMAL (init_sin_table)
  * game quantities: constants in arithmetic, comparisons and remainders, and
    constants assigned to integer variables or fields, in the game's own code
    (depths, distances, timers, scores, battery/fuel/oxygen levels). Left in
    hex: addresses of symbols, bit patterns (2^n, 2^n - 1, 2^n + 1 from 0x80 up),
    anything feeding a pointer, and the functions in NOT_GAME (Toolbox layer,
    metafile code, hardware set-up, keyboard and text parsing)

Values between -9 and 9 already print in decimal and are left alone. Run after
ghidra_types.py and ghidra_autolocals.py, since it relies on their names.
"""
import json
import sys
import urllib.request

JAVA = r"""import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.util.*;

public class GatoDecimal extends GhidraScript {
  static final Set<String> COORD = new HashSet<>(Arrays.asList(
    "x","y","w","h","v","dh","dv","left","top","right","bottom","x1","y1","x2","y2","x10","y10",
    "xclip","yclip","wclip","hclip","xlittle","ylittle","wlittle","hlittle","xbig","ybig","wbig","hbig",
    "sx","sy","sw","sh","fx","fy","fw","fh","dx","dy","bx","by","bw","bh","minw","minh","mx","my",
    "length","radius","xradius","yradius","needle_length","item"));
  static final Set<Integer> ARITH = new HashSet<>(Arrays.asList(PcodeOp.INT_ADD, PcodeOp.INT_SUB, PcodeOp.INT_MULT,
    PcodeOp.INT_SLESS, PcodeOp.INT_SLESSEQUAL, PcodeOp.INT_LESS, PcodeOp.INT_LESSEQUAL, PcodeOp.INT_EQUAL,
    PcodeOp.INT_NOTEQUAL, PcodeOp.INT_SDIV, PcodeOp.INT_DIV));

  boolean isCoord(Varnode vn, int depth) {
    if (vn == null || depth > 4) return false;
    HighVariable hv = vn.getHigh();
    if (hv != null && hv.getName() != null && COORD.contains(hv.getName())) return true;
    PcodeOp d = vn.getDef();
    if (d == null) return false;
    int oc = d.getOpcode();
    if (oc == PcodeOp.INT_SEXT || oc == PcodeOp.INT_ZEXT || oc == PcodeOp.CAST || oc == PcodeOp.COPY
        || oc == PcodeOp.SUBPIECE) return isCoord(d.getInput(0), depth + 1);
    if (ARITH.contains(oc)) return isCoord(d.getInput(0), depth + 1) || isCoord(d.getInput(1), depth + 1);
    if (oc == PcodeOp.LOAD) {
      PcodeOp p = d.getInput(1).getDef();
      if (p != null && p.getOpcode() == PcodeOp.PTRSUB) {
        Varnode base = p.getInput(0);
        if (base.getHigh() != null && base.getHigh().getDataType() instanceof ghidra.program.model.data.Pointer) {
          String t = ((ghidra.program.model.data.Pointer) base.getHigh().getDataType()).getDataType().getName();
          return t.equals("Point") || t.equals("Rect");
        }
      }
    }
    return false;
  }

  // constants inside the expression that computes a coordinate argument
  void exprConsts(Varnode vn, List<Varnode> out, int depth) {
    if (vn == null || depth > 3) return;
    if (vn.isConstant()) { out.add(vn); return; }
    PcodeOp d = vn.getDef();
    if (d == null) return;
    int oc = d.getOpcode();
    if (ARITH.contains(oc) || oc == PcodeOp.INT_SEXT || oc == PcodeOp.CAST || oc == PcodeOp.INT_ZEXT)
      for (Varnode in : d.getInputs()) exprConsts(in, out, depth + 1);
  }

  // functions where every constant is a plain number (tables written out in the code)
  static final Set<String> ALL_DECIMAL = new HashSet<>(Arrays.asList("init_sin_table"));

  static final Set<String> NOT_GAME = new HashSet<>(Arrays.asList(
    "init_toolbox","DrawMenuBar","EnableItem","DisableItem","CheckItem","pull_down_menu","GetNextEvent",
    "draw_metafile","mirror_metafile_horizontally","metafile_bounds","unpack_picture","atan2_deg","toggle_shifter_rez",
    "handle_event","main","load_neo","load_neo_to_screen","load_ship_and_island_pictures","load_gex_picture","generate_mirrored_ship_views",
    "handle_game_key","handle_ctrl_key","ask_date","parse_number","show_text_page","show_history","NewPort",
    "open_dialog","FSRead","FSWrite","FSOpen","SetFPos","open_and_read_allocated_file","play_sound","morse_char",
    "morse_dot","morse_dash","DrawChar","DrawString","NumToString","TickCount","isin","icos",
    "ENTRY_POINT","swap16","save_palette","restore_palette","open_vwork"));
  static final Set<Integer> GAME_OPS = new HashSet<>(Arrays.asList(PcodeOp.INT_ADD, PcodeOp.INT_SUB,
    PcodeOp.INT_MULT, PcodeOp.INT_SLESS, PcodeOp.INT_SLESSEQUAL, PcodeOp.INT_LESS, PcodeOp.INT_LESSEQUAL,
    PcodeOp.INT_EQUAL, PcodeOp.INT_NOTEQUAL, PcodeOp.INT_SDIV, PcodeOp.INT_DIV, PcodeOp.INT_SREM, PcodeOp.INT_REM));

  static boolean bitPattern(long v) {
    v = Math.abs(v);
    if (v < 0x80) return false;
    for (int n = 7; n < 33; n++) {
      long p = 1L << n;
      if (v == p || v == p - 1 || v == p + 1) return true;
    }
    return false;
  }
  // a value that points at a symbol in the program (a real address, not a map coordinate)
  boolean address(long v) {
    if (v < 0x10000 || v >= 0x30000) return false;
    return currentProgram.getSymbolTable().getPrimarySymbol(toAddr(v)) != null;
  }
  static boolean isPtr(Varnode vn) {
    if (vn == null) return false;
    HighVariable hv = vn.getHigh();
    return hv != null && hv.getDataType() instanceof ghidra.program.model.data.Pointer;
  }
  static boolean plainInt(Varnode vn) {
    if (vn == null || vn.getHigh() == null) return false;
    ghidra.program.model.data.DataType t = vn.getHigh().getDataType();
    if (t instanceof ghidra.program.model.data.TypeDef) t = ((ghidra.program.model.data.TypeDef) t).getBaseDataType();
    return t instanceof ghidra.program.model.data.AbstractIntegerDataType
        && !(t instanceof ghidra.program.model.data.CharDataType) && !(t instanceof ghidra.program.model.data.BooleanDataType);
  }

  int shown = 0;
  int equate(EquateTable et, Varnode vn, boolean dry, String fn) throws Exception {
    if (vn == null || !vn.isConstant()) return 0;
    long val = vn.getOffset();
    int size = vn.getSize();
    long sval = (size < 8 && (val & (1L << (size * 8 - 1))) != 0) ? val - (1L << (size * 8)) : val;
    if (sval > -10 && sval < 10) return 0;
    String name = Long.toString(sval);
    DynamicHash dh = new DynamicHash(vn, 0);
    Address addr = dh.getAddress();
    long hash = dh.getHash();
    if (addr == null || hash == 0) return 0;
    if (dry) { if (shown++ < 400) println(fn + " " + addr + " " + name); return 1; }
    Equate eq = et.getEquate(name);
    if (eq == null) eq = et.createEquate(name, val);
    else if (eq.getValue() != val) return 0;
    eq.addReference(hash, addr);
    return 1;
  }

  public void run() throws Exception {
    DecompInterface di = new DecompInterface();
    di.openProgram(currentProgram);
    EquateTable et = currentProgram.getEquateTable();
    int added = 0, calls = 0, game = 0;
    boolean dry = getScriptArgs().length > 0 && getScriptArgs()[0].equals("dry");
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      long ea = f.getEntryPoint().getOffset();
      if (ea < 0x10000 || ea >= 0x250d6) continue;
      DecompileResults res = di.decompileFunction(f, 60, monitor);
      HighFunction hf = res.getHighFunction();
      if (hf == null) continue;
      Iterator<PcodeOpAST> ops = hf.getPcodeOps();
      while (ops.hasNext()) {
        PcodeOpAST op = ops.next();
        if (!ALL_DECIMAL.contains(f.getName()) && !NOT_GAME.contains(f.getName())) {
          List<Varnode> gc = new ArrayList<>();
          int oc = op.getOpcode();
          if (GAME_OPS.contains(oc) && op.getNumInputs() == 2) {
            Varnode c = op.getInput(1).isConstant() ? op.getInput(1) : op.getInput(0).isConstant() ? op.getInput(0) : null;
            Varnode other = c == op.getInput(1) ? op.getInput(0) : op.getInput(1);
            if (c != null && !other.isConstant() && !isPtr(other) && !isPtr(op.getOutput())) gc.add(c);
          } else if (oc == PcodeOp.COPY && op.getInput(0).isConstant() && plainInt(op.getOutput())) {
            gc.add(op.getInput(0));
          } else if (oc == PcodeOp.STORE && op.getInput(2).isConstant()
                     && (op.getInput(2).getSize() > 1 || plainInt(op.getInput(2)))) {
            gc.add(op.getInput(2));
          }
          for (Varnode vn : gc) {
            long v = vn.getOffset(); int sz = vn.getSize();
            long sv = (sz < 8 && (v & (1L << (sz * 8 - 1))) != 0) ? v - (1L << (sz * 8)) : v;
            if (bitPattern(sv) || address(sv)) continue;
            int r = equate(et, vn, dry, f.getName());
            if (r > 0) { added += r; game += r; }
          }
        }
        List<Varnode> consts = new ArrayList<>();
        if (ALL_DECIMAL.contains(f.getName())) {
          for (Varnode in : op.getInputs()) if (in.isConstant()) consts.add(in);
        } else if (op.getOpcode() == PcodeOp.CALL) {
          Function callee = getFunctionAt(op.getInput(0).getAddress());
          if (callee == null) continue;
          Parameter[] ps = callee.getParameters();
          for (int i = 1; i < op.getNumInputs() && i - 1 < ps.length; i++)
            if (COORD.contains(ps[i - 1].getName())) exprConsts(op.getInput(i), consts, 0);
          calls++;
        } else if (ARITH.contains(op.getOpcode()) && op.getNumInputs() == 2
                   && (op.getInput(0).isConstant() || op.getInput(1).isConstant())) {
          Varnode other = op.getInput(0).isConstant() ? op.getInput(1) : op.getInput(0);
          Varnode out = op.getOutput();
          if (isCoord(other, 0) || (out != null && out.getHigh() != null && out.getHigh().getName() != null
                                    && COORD.contains(out.getHigh().getName())))
            consts.add(op.getInput(0).isConstant() ? op.getInput(0) : op.getInput(1));
          else continue;
        } else if (op.getOpcode() == PcodeOp.COPY && op.getInput(0).isConstant()
                   && isCoord(op.getOutput(), 0)) {
          // x = 18, top = 11, and other scalar coordinate locals
          consts.add(op.getInput(0));
        } else if (op.getOpcode() == PcodeOp.STORE && op.getInput(2).isConstant()) {
          // pt->h = 0x..., r->left = 0x...
          PcodeOp p = op.getInput(1).getDef();
          if (p == null || p.getOpcode() != PcodeOp.PTRSUB) continue;
          Varnode base = p.getInput(0);
          if (base.getHigh() == null || !(base.getHigh().getDataType() instanceof ghidra.program.model.data.Pointer)) continue;
          String t = ((ghidra.program.model.data.Pointer) base.getHigh().getDataType()).getDataType().getName();
          if (!t.equals("Point") && !t.equals("Rect")) continue;
          consts.add(op.getInput(2));
        } else if (op.getOpcode() == PcodeOp.COPY && op.getOutput() != null && op.getOutput().getAddress().isStackAddress()) {
          // constants written into a local short array (a pxyarray handed to a VDI call)
          if (op.getOutput().getSize() != 2) continue;
          long off = op.getOutput().getOffset();
          boolean inArray = false;
          Iterator<HighSymbol> syms = hf.getLocalSymbolMap().getSymbols();
          while (syms.hasNext()) {
            HighSymbol hs = syms.next();
            if (!(hs.getDataType() instanceof ghidra.program.model.data.Array)) continue;
            if (((ghidra.program.model.data.Array) hs.getDataType()).getElementLength() != 2) continue;
            VariableStorage st = hs.getStorage();
            if (!st.isStackStorage()) continue;
            long so = st.getStackOffset(), len = hs.getDataType().getLength();
            long o = (off << 32) >> 32;   // stack offsets are signed
            if (o >= so && o < so + len) { inArray = true; break; }
          }
          if (!inArray) continue;
          consts.add(op.getInput(0));
        } else continue;
        for (Varnode vn : consts) added += equate(et, vn, dry, f.getName());
      }
    }
    println("calls " + calls + ", equates " + added + " (game quantities " + game + ")");
  }
}
"""


def main():
    url = (sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8089").rstrip("/")
    req = urllib.request.Request(url + "/run_script_inline", data=json.dumps({"code": JAVA}).encode(),
                                 headers={"Content-Type": "application/json"})
    out = json.loads(urllib.request.urlopen(req, timeout=900).read()).get("console_output", "")
    print(out.split("--- SCRIPT OUTPUT ---")[-1].replace("=== SCRIPT COMPLETED SUCCESSFULLY ===", "").strip())
    print(urllib.request.urlopen(url + "/save_program").read().decode()[:80])


if __name__ == "__main__":
    main()
