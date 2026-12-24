#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
extern int (*g_ScriptOpGroups[])(Script *);

void Script_UpdateSub(Script *s, int index)
{
    Script *sub = &s->subs[index];
    if (sub->frameCode != 0)
        Script_RunAt(sub, sub->frameCode);
    sub = &s->subs[index];
    while (sub->pc != 0) {
        if (g_ScriptOpGroups[*sub->pc & 0xFF](sub) == 0)
            break;
        sub = &s->subs[index];
    }
}
}
