# Residual control-flow warning audit

Every warning is retained when it describes real 68000 behavior that cannot be
expressed honestly as ordinary structured C. `explained` means closed by binary
evidence; it does not mean the instruction was hidden or rewritten.

- Explained: 254
- Unresolved: 0

| Count | Warning class |
|---:|---|
| 180 | `Unknown calling convention` |
| 63 | `Globals starting with '_' overlap smaller symbols at the same address` |
| 3 | `Removing unreachable block` |
| 2 | `Treating indirect jump as call` |
| 1 | `Bad instruction - Truncating control flow here` |
| 1 | `Control flow encountered bad instruction data` |
| 1 | `Could not recover jumptable at 0x00010120. Too many branches` |
| 1 | `Could not recover jumptable at 0x00010136. Too many branches` |
| 1 | `Read-only address` |
| 1 | `Type propagation algorithm not settling` |

## Exceptional runtime flows

- `CatchSignal`/`Signal`: verified Consulair non-local return; the destination is a saved runtime continuation.
- `pbCall`: verified Consulair self-modifying A-line bridge; its apparent bad opcode is the patch site.
- `__GetGlobals`: verified Consulair table-driven relocation initializer.
