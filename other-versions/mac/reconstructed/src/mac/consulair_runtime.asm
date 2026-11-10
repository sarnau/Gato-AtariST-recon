; Official Consulair Mac C runtime used by Gato 1.3.
;
; The included distribution source defines the nine non-application CODE1
; boundaries START, __GetGlobals, CatchSignal, Signal, LMULS, LMULU, LDIVS,
; LDIVU, and pbCall.  It also supplies CtoPStr and PtoCStr, which the clean C
; reconstruction retains for portable host tests.
;
; This is intentionally an assembler include rather than retyped pseudo-C.
; Build the original Macintosh target with the Consulair/MDS assembler. The
; include search path must contain both the Examples I/text directory holding
; DeskMacCLib.Asm and the Mac C Toolkit/text directory holding M68KLIB.D,
; INITGLOBALS.ASM, MATH.ASM, and BITLIB.ASM. Put this directory first so the
; aggregate MACTRAPS.D resolves to the official SysTraps, QuickTraps, and
; ToolTraps files from the Consulair auxiliary disk. Those paths are recorded
; in consulair-runtime.json and verified by the host test suite.

        INCLUDE "../../../analysis/consulair-runtime/source/extracted/Examples I/text/DeskMacCLib.Asm"
