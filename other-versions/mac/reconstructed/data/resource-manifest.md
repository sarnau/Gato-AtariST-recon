# Macintosh resource-ID audit

This manifest joins the recovered Rez resources to the symbolic IDs in
`src/gato.h`. A resource without a one-to-one C symbol is not necessarily
unused: picture families and history dialogs are selected by computed IDs.

- 190 resources across 5 types
- 56 C resource symbols
- 0 duplicate type/ID pairs
- 0 C symbols without a matching Rez resource
- 0 DLOG resources without a DITL
- 2 DITL resources without a DLOG
- 5 C symbols with no direct source reference

The two standalone DITLs, 3000 and 3001, are the legacy
save-before-open and save-before-quit item lists; their absence of a DLOG
is intentional and is reported rather than treated as a verification error.
