# Fate/Extra CCC decompilation — working rules

Byte-matching decompilation of Fate/Extra CCC (PSP, Japanese, NPJH50505), aiming at a PC port.
Read docs/MATCHING.md (workflow, tools, compiler patterns) and docs/NOTES.md (findings per session) first.

## Rules
- No comments in C/C++ code, ever. tools/guard.py enforces this (also no inline asm outside src/vfpu/,
  no raw .word data, no "alloc" in game-code names; allocators are Mem_New / Heap_New).
- Never commit game data, ISOs, EBOOTs, generated asm, compilers, Sony SDK files, SN Systems docs or
  anything from other decomp repos. Licence is GPL-3.0. Ideas from other projects only, no copied code.
- The JP original and the English patch stay separate.
- Do not bypass Cloudflare or other bot protection.
- `git pull --rebase` before every push (the owner also edits on GitHub). Commit only verified matches.
- Do not re-add a "Style" section to the README.

## Compiler
SN Systems pspsnc 1.2.7503.0 (ProDG for PSP 1.4.1), run through wibo. Flag sets: `-O2`, `-O2 CPP`
(compile as .cpp), `-O2 -Xc=cp`. CRI middleware uses GCC 3.3.3 instead. decomp.me has the same compiler
(`pspsnc_1.2.7503.0`).

## Everyday loop
- Remaining work: docs/REMAINING.md (`python3 tools/remaining.py`); look-alikes: docs/SIMILAR.md
  (`python3 tools/similar.py`, then `tools/fromtemplate.py`).
- Test candidates: `BT_ID=<n> BT_ACC=<dir> python3 tools/bt.py FILE` (`//== NAME [CPP|XC]` sections,
  `<<<a|||b>>>` variants).
- Save + verify: `python3 tools/collect.py <dir...>` (dedupes, saves through the guard, verifies).
- Full check: `python3 tools/build.py` must print OK. Refresh `python3 tools/progress.py --readme`.

## Helpers
Codex and Gemini work in their own clones under /mnt/d/CCC and only write to /mnt/d/CCC/codex-acc and
/mnt/d/CCC/gemini-acc; collect those with tools/collect.py and commit only exact matches. Codex takes game
functions below 0x088C0000, Gemini 0x088C0000 and up; permuter jobs are listed in /mnt/d/CCC/codex-skip.txt.
