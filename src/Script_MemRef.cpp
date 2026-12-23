#include "game/script.h"

extern "C" {

typedef void *(*MemRefHook)(void *, int, int);
extern MemRefHook g_ScriptMemRefHandler;
void *Script_MemRef(Script *s, int type, int off) {
    char *base = 0;
    switch (type) {
        case 0:
            base = (char *)s + 0x50;
            break;
        case 1:
            base = ((char *)s->owner) + 0x50;
            break;
        default:
            if (g_ScriptMemRefHandler != 0) {
                return g_ScriptMemRefHandler(s, type, off);
            }
            break;
    }
    return base + off;
}

}
