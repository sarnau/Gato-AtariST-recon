# Residual Ghidra decompiler artifact audit

This audit counts presentation artifacts in the evidence exports. It does not
equate a token occurrence with a reconstruction defect. The approved source under
`reconstructed/src/` is the clean source representation.

| Category | Occurrences | Affected functions | Interpretation |
|---|---:|---:|---|
| `extraout` | 296 | 36 | Unmodeled secondary register result or trap side effect; not a C variable name. |
| `unaff` | 20 | 8 | Incoming register/global-base state Ghidra cannot prove locally. |
| `concat` | 26 | 19 | Decompiler expression for assembling a wider integer from pieces. |
| `subpiece` | 5 | 4 | Decompiler expression for extracting part of a wider integer. |
| `undefined_type` | 822 | 79 | Width is known but the source-level scalar/pointer type is not proven. |
| `generic_local` | 5673 | 136 | Decompiler-generated local name; cosmetic unless its role is independently proven. |

## Decompiler warnings

- 180 × Unknown calling convention
- 10 × Removing unreachable block (ram,<address>)
- 2 × Globals starting with '_' overlap smaller symbols at the same address
- 2 × Could not recover jumptable at <address>. Too many branches
- 2 × Treating indirect jump as call
- 1 × Type propagation algorithm not settling
- 1 × Control flow encountered bad instruction data
- 1 × Read-only address (ram,<address>) is written
- 1 × Bad instruction - Truncating control flow here

## Cleanup policy

Only independently verified names, types, trap effects, and register results are
written back to Ghidra. Synthetic names are not bulk-renamed because doing so would
replace explicit uncertainty with invented semantics. `ModelConsulairRuntimeFlows.java`
and `AnnotateMacToolboxTraps.java` address the supported runtime/trap cases; the
remaining generated names stay confined to evidence exports.
