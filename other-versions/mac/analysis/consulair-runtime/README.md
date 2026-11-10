# Consulair runtime provenance

## Established provenance

The official Consulair *Mac C and Mac C Toolkit Programmer's Guide* identifies
`MacCLib` as the minimum runtime library and `MacCLib.ASM` as its supplied
source file. It states that this library performs global initialization and
provides the arithmetic support required by compiled programs. It also names
`START` as the normal entry point, describes the pre-`main` `_InitGraf`,
`_InitFonts`, and `_InitWindows` sequence, and documents the external `QD`
QuickDraw-global pointer. These statements independently match CODE1
`$0000-$01ed`.

The manual separately describes `CatchSignal`/`Signal` as the non-local return
mechanism. `CatchSignal` takes no arguments and initially returns zero;
`Signal` takes one nonzero argument and transfers control to the most recent
active catcher instead of returning to its immediate caller. The CODE1 bytes
implement that mechanism exactly: `CatchSignal` saves SP and the continuation
in the A6 frame, while the internal `$0122` entry walks frames and jumps back
with D0 mirrored into A0. Accordingly, the Ghidra model gives `Signal` a
`void`/no-return prototype rather than inventing a return value.

The preserved Consulair distribution is catalogued at:

- <https://www.macintoshrepository.org/2459-consulair-mac-c-development-system>
- archive filename `consulair.sit`, 852,984 bytes
- SHA-1 `8f2dfd945668e38a033e41bb46b5affce4f348fc`
- SHA-256 `34f3293bad7cc15169d99dd96c570f718d67a1aec240902f24c32a0193c557a9`

The catalog host itself timed out, but the independent preservation mirror
<https://macos.retro-os.live/jdownloads/LatestFiles.html> supplied the same
named 833-KB archive from `MacOS Files/Development Tools/C/consulair.sit`.
The archive is retained verbatim under `downloads/`. It contains five DiskCopy 4.2 images;
their resource forks are preserved on extraction. Four 400-KB MFS disks and
one 800-KB HFS disk are retained both in their original containers and as raw
disk images.

The 54 text files on the `Mac C Toolkit` disk are present twice under
`source/extracted/Mac C Toolkit`: `raw/` preserves their original MacRoman/CR
data forks and Finder metadata, while `text/` is a UTF-8/LF reading copy.
The same preservation/readability split is used for the source and document
files on the other MFS disks. The included `Math.asm`, `initglobals.asm`,
`commonLib.Asm`, `QStartLib.ASM`, `STDCLIB.ASM`, `StdStr.Asm`, and the example
`DeskMacCLib.Asm` are therefore direct distribution evidence rather than names
inferred only from the guide.

The subsequently supplied complete extraction is retained at `../../consulair/`.
Unlike the reading-copy tree, it also contains the original compiled `.Rel`
modules and complete resource/data forks. `scan_exact_runtime_matches.py`
searches every recovered Gato function against that independent file tree and
writes the reproducible results to `exact-runtime-matches.json`.

## Gato byte fingerprints

These are the immutable comparison targets from the original `CODE1.bin`.
Ranges are half-open in the extraction code but shown inclusively here.

| Routine | CODE1 range | Bytes | SHA-256 |
|---|---:|---:|---|
| `START` | `$0000-$002d` | 46 | `b5cafc16ab85b243597c2b6e914e4bc193fadccf17cfb3c746fb2a37a8adbe3e` |
| `__GetGlobals` | `$002e-$0111` | 228 | `09a30a489f9f8e2f4e23f84b91860cbb368c880111bfe9d388cf2e597722ce20` |
| `CatchSignal` and internal `Signal` | `$0112-$0137` | 38 | `2f1b0352c964cf1fb436671212be79e31416ed9848ac0c418105340380eb182e` |
| `LMULS` | `$0138-$015d` | 38 | `0fa67c9bff238386442e1e883c169369514766ef993ac26b31eb3fed545c9d41` |
| `LMULU` | `$015e-$0177` | 26 | `6e6a4805b4191d42d42a669dd72d94548ab139121c1b912272185b8bf3069c5f` |
| `LDIVS` | `$0178-$019f` | 40 | `fd558980d8d6260edba82bcc5ad839b666052ba261c5ad66b1f637ea4b9f6843` |
| `LDIVU` | `$01a0-$01ed` | 78 | `dd45789cbefcdc938ef751d4f9a835f13ab011b2fc528ecf32992930c4b73b82` |
| `pbCall` (`invoke_a_line_trap`) | `$0222-$0235` | 20 | `8ad9c42ec30e9716b4a1f8ce1a70b12549a733cbe5235d6181a7cc0054f83b51` |

The archive resolves the `$0222` helper: it is the `pbCall` implementation in
`DeskMacCLib.Asm`/`commonLib.Asm`. The function itself ends at `$0235`; the
following 52 bytes are Gato's static sound parameter block and padding, not
part of the runtime function. Its instructions match the source algorithm and
MDS encodings: set asynchronous bit `$0400`, patch the next word with the
selected A-line trap, move the parameter block to `A0`, execute it, and return.

## Exact-source comparison results

The recovered `Math.asm` was assembled with `vasmm68k_mot` after a mechanical
MDS-to-vasm syntax/encoding translation. `verify_official_runtime.zsh` performs
that translation and compares the output directly with the original Gato
segment. All 182 bytes at CODE1 `$0138-$01ed` match exactly: 64 bytes for
`LMULS`/`LMULU` and 118 bytes for `LDIVS`/`LDIVU`. This proves that Gato embeds
the distribution's long multiply/divide implementation, including its unusual
quotient-in-`D1`, remainder-in-`D0` convention.

The complete distribution permits a broader binary comparison. Eleven unique
CODE1 functions have complete byte-for-byte matches in independently compiled
Consulair files: `__GetGlobals`, `CatchSignal`, `Signal`, `LMULS`, `LMULU`,
`LDIVS`, `LDIVU`, `CtoPStr`, `PtoCStr`, `pbCall`, and `_SWAP`. The linked
`START` body necessarily contains program-specific displacements and A5-world
values, so it is source-equivalent but is not reported as byte-identical.

Official aliases are preserved as labels: `FINDSTACK` and `localSignal` inside
`Signal`, and `LMODS`/`LMODU` on the signed/unsigned divide entries. `SEGSTART`
labels the four-byte CODE1 segment-base variable preceding `__GetGlobals`.
See `runtime-function-verification.md` for the complete decision table and the
functions deliberately not renamed.
