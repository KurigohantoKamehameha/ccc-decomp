@AGENTS.md

## Local helper setup (owner's machine)
Codex and Gemini work in their own clones under /mnt/d/CCC and only write to /mnt/d/CCC/codex-acc and
/mnt/d/CCC/gemini-acc; collect those with tools/collect.py and commit only exact matches. Codex takes game
functions below 0x088C0000, Gemini 0x088C0000 and up; permuter jobs are listed in /mnt/d/CCC/codex-skip.txt.
