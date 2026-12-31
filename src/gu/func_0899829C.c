#include "game/ref.h"

struct Context { int f00; int f04; REF(unsigned) current; };
static inline void sendCommandi(struct Context *context, int command, int argument) { *(context->current++) = (command << 24) | (argument & 0xFFFFFF); }

void func_0899829C(struct Context *context, int index, int mode, int value)
{
    switch (mode) {
    case 1:
        sendCommandi(context, index * 3 + 0x8F, value);
        break;
    case 2:
        sendCommandi(context, index * 3 + 0x90, value);
        break;
    case 4:
        sendCommandi(context, index * 3 + 0x91, value);
        break;
    case 3:
        sendCommandi(context, index * 3 + 0x8F, value);
        sendCommandi(context, index * 3 + 0x90, value);
        break;
    case 6:
        sendCommandi(context, index * 3 + 0x90, value);
        sendCommandi(context, index * 3 + 0x91, value);
        break;
    }
}
