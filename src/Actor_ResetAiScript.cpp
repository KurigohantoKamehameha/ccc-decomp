#include "game/actor_funcs.h"

extern "C" {
void Actor_ResetAiScript(Actor *table, const int *offsets)
{
    while (*offsets != -1) {
        int running = 1;
        unsigned char *cursor = (unsigned char *)(table->script.base + *offsets);
        do {
            unsigned int size;
            switch (((unsigned int *)cursor)[0]) {
            case 0:
                cursor += 12;
                break;
            case 1:
                cursor += 16;
                break;
            case 3:
                running = 0;
                break;
            case 4:
                cursor += 12;
                break;
            case 8:
                size = 8 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case 9:
                ((unsigned int *)cursor)[2] = 0;
                size = 12 + ((unsigned int *)cursor)[1] * 16;
                cursor += size;
                break;
            case 10:
                cursor += 4;
                break;
            case 11:
                cursor += 8;
                break;
            case 12:
                cursor += 12;
                break;
            case 13:
                size = 8 + ((unsigned int *)cursor)[1] * 32;
                cursor += size;
                break;
            case 14:
                cursor += 56;
                break;
            case 15:
                cursor += 52;
                break;
            case 16:
                cursor += 16;
                break;
            case 17:
                size = 20 + ((unsigned int *)cursor)[3] * 16;
                cursor += size;
                break;
            case 18:
                cursor += 4;
                break;
            case 19:
                cursor += 8;
                break;
            case 20:
                cursor += 16;
                break;
            case 21:
                cursor += 8;
                break;
            }
        } while (running);
        ++offsets;
    }
}
}
