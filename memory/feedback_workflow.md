---
name: Norminette workflow
description: Run norminette after every step rather than at the end, to avoid debugging large violations late
type: feedback
---

Run `norminette` after every meaningful step (after each new file/function), not in one big pass at the end.

**Why:** User explicitly asked for this — fixing norm violations on big chunks of finished code is painful. Catching them per-step is much faster.

**How to apply:** After writing or editing C source/headers, run `norminette <file>` and fix issues immediately before moving on. Keep functions ≤ 25 lines, max 5 functions per file, all 42-norm rules.
