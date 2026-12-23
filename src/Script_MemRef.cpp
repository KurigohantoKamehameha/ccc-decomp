#include "game/script.h"

extern "C" {

typedef void *(*MemRefHook)(void *, int, int);
extern MemRefHook D_08A2A354;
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
            if (D_08A2A354 != 0) {
                return D_08A2A354(s, type, off);
            }
            break;
    }
    return base + off;
}

}
