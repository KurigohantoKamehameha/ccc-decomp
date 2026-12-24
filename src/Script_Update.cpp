#include "game/script.h"
#include "game/render_task_funcs.h"
#include "game/script_funcs.h"

extern "C" {
typedef int (*OpFn)(Script *);
extern OpFn g_ScriptOpGroups[256];

int Script_Update(Script *s, int flag)
{
    int i;
    if (s->frameCode)
        Script_RunAt(s, s->frameCode);
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
            break;
    }
    if (s->flags & 1)
        return 0;
    for (i = 0; i < s->subCount; i++) {
        if (s->subs[i].frameCode)
            Script_RunAt(&s->subs[i], s->subs[i].frameCode);
        while (s->subs[i].pc) {
            if (!g_ScriptOpGroups[*s->subs[i].pc & 0xFF](&s->subs[i]))
                break;
        }
    }
    if (flag)
        RenderTask_UpdateAll((MobLayout *)s);
    return 1;
}
}
