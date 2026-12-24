#include "game/script.h"

extern "C" int (*g_ScriptOpGroups[])(Script *);

extern "C" void Script_Run(Script *s)
{
    s->pc = s->exitCode;
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
            return;
    }
}
