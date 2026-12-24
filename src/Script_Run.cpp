#include "game/script.h"
#include "game/script_funcs.h"

extern "C" int (*g_ScriptOpGroups[])(Script *);

void Script_Run(Script *s)
{
    s->pc = s->exitCode;
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
            return;
    }
}
