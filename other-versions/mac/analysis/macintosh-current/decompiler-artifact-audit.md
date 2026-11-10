# Residual Ghidra decompiler artifact audit

This audit counts presentation artifacts in the evidence exports. It does not
equate a token occurrence with a reconstruction defect. The approved source under
`reconstructed/src/` is the clean source representation.

| Category | Occurrences | Affected functions | Interpretation |
|---|---:|---:|---|
| `extraout` | 212 | 30 | Unmodeled secondary register result or trap side effect; not a C variable name. |
| `unaff` | 28 | 12 | Incoming register/global-base state Ghidra cannot prove locally. |
| `concat` | 35 | 27 | Decompiler expression for assembling a wider integer from pieces. |
| `subpiece` | 11 | 7 | Decompiler expression for extracting part of a wider integer. |
| `undefined_type` | 738 | 78 | Width is known but the source-level scalar/pointer type is not proven. |
| `generic_local` | 5914 | 139 | Decompiler-generated local name; cosmetic unless its role is independently proven. |

## Decompiler warnings

- 180 × Unknown calling convention
- 63 × Globals starting with '_' overlap smaller symbols at the same address
- 3 × Removing unreachable block (ram,<address>)
- 2 × Could not recover jumptable at <address>. Too many branches
- 2 × Treating indirect jump as call
- 1 × Type propagation algorithm not settling
- 1 × Control flow encountered bad instruction data
- 1 × Read-only address (ram,<address>) is written
- 1 × Bad instruction - Truncating control flow here

The 63 overlapping-global warnings are expected: a CODE0 linker label and its
typed synthetic A5 entry intentionally occupy the same address. Calls now render
as direct typed calls through explicit call overrides; anonymous `pcRam0100...`
targets and named `(*_function_name)` indirect calls are absent.

## Cleanup policy

Only independently verified names, types, trap effects, and register results are
written back to Ghidra. CODE 0 supplies the synthetic A5 entry names; unrelated
generated locals are not bulk-renamed because that would replace explicit uncertainty
with invented semantics. `ApplyVerifiedLocalVariables.java` records the smaller set whose
roles are proven by use. `ModelConsulairRuntimeFlows.java`
and `AnnotateMacToolboxTraps.java` address the supported runtime/trap cases; the
remaining generated names stay confined to evidence exports.
