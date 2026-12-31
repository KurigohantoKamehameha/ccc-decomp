#include "game/ref.h"

struct Channel { unsigned char program, volume, expression, pan, velocity; unsigned char pad05[3]; int group, bend; };
struct Sequence {
    unsigned char state, f1, f2, leftVolume, leftPan, rightVolume, rightPan, status;
    signed char bank;
    unsigned char needDelta;
    unsigned short division;
    REF(char) start;
    int tempo, tempoOffset, f18;
    REF(unsigned char) cursor;
    int f20;
    unsigned channelMask;
    unsigned wait;
    int loopCount, loops, delta;
    struct Channel channels[16];
};

int func_0899C70C(struct Sequence *sequence, int id)
{
    unsigned i;
    sequence->start = 0;
    sequence->state = 4;
    sequence->cursor = 0;
    sequence->tempoOffset = 0;
    sequence->bank = -1;
    sequence->delta = 0;
    sequence->tempo = 1000000;
    sequence->wait = 0;
    sequence->needDelta = 1;
    sequence->status = -1;
    sequence->loopCount = 0;
    sequence->loops = 0;
    sequence->leftVolume = 0x7F;
    sequence->rightVolume = 0x7F;
    sequence->leftPan = 0x40;
    sequence->f20 = 0;
    sequence->rightPan = 0x40;
    sequence->f1 = 0;
    sequence->f2 = -1;
    sequence->channelMask = -1;
    for (i = 0; i < 16; i++) {
        sequence->channels[i].program = 0;
        sequence->channels[i].volume = 0x7F;
        sequence->channels[i].expression = 0x7F;
        sequence->channels[i].pan = 0x40;
        sequence->channels[i].bend = 0x2000;
        sequence->channels[i].group = 0xFF000000 | id << 8 | i;
        sequence->channels[i].velocity = 0;
    }
    return 0;
}
