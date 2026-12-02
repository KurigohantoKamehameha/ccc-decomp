struct Ctx { char p0[8]; unsigned int *pc; unsigned int *entry; };
typedef int (*Op)(struct Ctx *);
extern "C" Op g_ScriptOpGroups[];
extern "C" void Script_Run(struct Ctx *c){ c->pc = c->entry; while (c->pc) { if (!g_ScriptOpGroups[*c->pc & 0xFF](c)) return; } }
