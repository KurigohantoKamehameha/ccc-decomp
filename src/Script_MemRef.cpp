#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_globals.h"

extern "C" {
typedef void *(*MemRefHook)(void *, int, int);

void *Script_MemRef(Script *s, int type, int off)
{
    char *base = 0;
    switch (type) {
    case 0:
        base = (char *)s + 0x50;
        break;
    case 1:
        base = ((char *)s->owner) + 0x50;
        break;
    default:
        if ((*(MemRefHook *)&g_ScriptMemRefHandler) != 0) {
            return (*(MemRefHook *)&g_ScriptMemRefHandler)(s, type, off);
        }
        break;
    }
    return base + off;
}
}
