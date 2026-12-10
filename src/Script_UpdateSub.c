typedef struct Thread { char pad0[8]; unsigned int *pc; char padC[8]; int wait; char pad18[0xE0 - 0x18]; } Thread;
typedef struct Script { char pad0[0x7C]; Thread *threads; } Script;
typedef int (*OpFn)(Thread *t);
extern OpFn g_ScriptOpGroups[];
void Script_RunAt(Thread *t, int at);
void Script_UpdateSub(Script *s, int idx)
{
    Thread *t = &s->threads[idx];
    if (t->wait != 0)
        Script_RunAt(t, t->wait);
    t = &s->threads[idx];
    while (t->pc != 0) {
        if (g_ScriptOpGroups[*t->pc & 0xFF](t) == 0)
            break;
        t = &s->threads[idx];
    }
}
