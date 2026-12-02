struct Ctx { char p0[8]; unsigned int *pc; unsigned int *entry; };
typedef int (*Op)(struct Ctx *);
extern "C" Op g_ScriptOpGroups[];
extern "C" unsigned int *Script_RunAt(struct Ctx *c, unsigned int *at){ unsigned int *save = c->pc; c->pc = at; if (c->pc) { do { if (!g_ScriptOpGroups[*c->pc & 0xFF](c)) break; } while (c->pc); } unsigned int *r = c->pc; c->pc = save; return r; }
