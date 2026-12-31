#include "game/ref.h"

struct Voice {
    unsigned char index;
    char pad01[3];
    unsigned age;
    char pad08[0x50];
    unsigned priority;
};

int func_0899E7B0(REF(struct Voice) *voices, int count, unsigned priority, unsigned mask)
{
    struct Voice *best = 0;
    unsigned age = ~0u;
    while (count--) {
        struct Voice *voice = *voices++;
        unsigned current = voice->priority;
        unsigned busy = mask >> voice->index;
        if (priority >= current && !(busy & 1) && voice->age < age) {
            best = voice;
            age = voice->age;
        }
    }
    return best ? best->index : -1;
}
