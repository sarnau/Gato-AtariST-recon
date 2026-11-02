#!/usr/bin/env python3
"""Show GATO.PRG's screen coordinates in decimal in the Ghidra decompiler.

    python3 tools/ghidra_decimal.py [http://127.0.0.1:8089]

Ghidra prints a constant in decimal when it carries an equate named after its
decimal value (what the decompiler's "Convert to decimal" does). This attaches
such equates, by decompiler varnode, to every screen position or size:

  * constants passed to a coordinate parameter (x, y, w, h, left, top, right,
    bottom, h, v, dh, dv, the GEM clip/box parameters, lengths and radii),
    including constants inside the expression that computes the argument
  * constants compared with, added to or assigned to a Point or Rect field,
    or a local named like a coordinate
  * constants written into a local short array (a pxyarray for a VDI call)
  * every constant in the functions listed in ALL_DECIMAL (init_sin_table)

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
    "length","radius","xradius","yradius","needle_length"));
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

  public void run() throws Exception {
    DecompInterface di = new DecompInterface();
    di.openProgram(currentProgram);
    EquateTable et = currentProgram.getEquateTable();
    int added = 0, calls = 0;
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
        for (Varnode vn : consts) {
          if (vn == null || !vn.isConstant()) continue;
          long val = vn.getOffset();
          int size = vn.getSize();
          long sval = (size < 8 && (val & (1L << (size * 8 - 1))) != 0) ? val - (1L << (size * 8)) : val;
          if (sval > -10 && sval < 10) continue;
          String name = Long.toString(sval);
          DynamicHash dh = new DynamicHash(vn, 0);
          Address addr = dh.getAddress();
          long hash = dh.getHash();
          if (addr == null || hash == 0) continue;
          if (dry) { if (added < 15) println(f.getName() + " " + addr + " " + name); added++; continue; }
          Equate eq = et.getEquate(name);
          if (eq == null) eq = et.createEquate(name, val);
          else if (eq.getValue() != val) continue;
          eq.addReference(hash, addr);
          added++;
        }
      }
    }
    println("calls " + calls + ", equates " + added);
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
