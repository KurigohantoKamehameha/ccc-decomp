#include "game/ref.h"

unsigned char *func_0899E318(unsigned *fromCount, REF(unsigned char) *from, int *toCount, REF(unsigned char) *to, int id)
{
    unsigned count = *fromCount;
    unsigned char *entry = 0;
    unsigned i = 0, j;
    for (; i < count; i++) {
        if (*from[i] == id) {
            entry = from[i];
            break;
        }
    }
    if (i != count - 1) {
        for (j = i; j < count - 1; j++)
            from[j] = from[j + 1];
    }
    (*fromCount)--;
    to[(*toCount)++] = entry;
    return entry;
}
