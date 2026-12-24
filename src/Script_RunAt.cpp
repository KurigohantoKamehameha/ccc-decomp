#include "game/script.h"
#include "game/script_funcs.h"

extern "C" int (*g_ScriptOpGroups[])(Script *);

int *Script_RunAt(Script *s, int *pc)
{
    int *saved = s->pc;
    s->pc = pc;
    if (s->pc) {
        do {
            if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
                break;
        } while (s->pc);
    }
    int *end = s->pc;
    s->pc = saved;
    return end;
}
