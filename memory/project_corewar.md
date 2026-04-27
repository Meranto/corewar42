---
name: Corewar project layout and constraints
description: Mandatory-only Corewar — directory layout, libft used, reference binaries, and constraints
type: project
---

**Project:** 42 Corewar at `/home/vboxuser/CC/corewar`. Mandatory part only — **no bonuses**.

**Layout:**
- `libft/` — mcombeau's standard libft (already provided, has split/atoi/strdup/etc., no ft_strcmp).
- `vm_champs/asm_linux` and `vm_champs/corewar_linux` — reference binaries (chmod +x'd). Use them to compare bytecode and VM output.
- `vm_champs/champs/` — sample champions (zork.s, helltrain.s, etc., plus full 2014/2017 championship sets).
- `op.h` / `op.c` at root — given by 42, defines all constants and op_tab[17].

**Deliverables:** binaries `asm` and `corewar` at root, plus a basic champion `.s` file. Top Makefile builds libft → asm → corewar.

**Why:** The user wants strictly the mandatory scope, nothing more. Bonus part won't be graded unless mandatory is perfect.

**How to apply:** Don't add features beyond the subject. Keep VM output identical to `corewar_linux` for the same input. Validate with reference binaries when in doubt about expected behavior.
