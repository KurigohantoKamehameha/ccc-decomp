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
extern int sceSsNoteOff(int, int, int);
extern int func_0899CC20(int, int, int, struct Sequence *);
extern int func_0899CE68(int, int, int, struct Sequence *);
extern int func_0899D2F0(int, int, int, struct Sequence *);

static inline int readLength(struct Sequence *sequence)
{
    unsigned char next = *sequence->cursor++;
    int value = next;
    if (next & 0x80) {
        value &= 0x7F;
        do {
            next = *sequence->cursor++;
            value = (value << 7) + (next & 0x7F);
        } while (next & 0x80);
    }
    return value;
}

int func_0899C7D4(struct Sequence *sequence)
{
    unsigned char status;
    int kind = 0, length = 0;
    status = *sequence->cursor++;
    if (!(status & 0x80)) {
        sequence->cursor--;
        status = sequence->status;
    }
    switch (status & 0xF0) {
    case 0x80:
        kind = *sequence->cursor++;
        sequence->cursor++;
        sceSsNoteOff(status & 0xF, kind, sequence->channels[status & 0xF].group);
        break;
    case 0x90:
        kind = *sequence->cursor++;
        length = *sequence->cursor++;
        func_0899CC20(status, kind, length, sequence);
        break;
    case 0xA0:
        sequence->cursor += 2;
        break;
    case 0xB0:
        kind = *sequence->cursor++;
        length = *sequence->cursor++;
        func_0899CE68(status, kind, length, sequence);
        break;
    case 0xC0:
        kind = *sequence->cursor++;
        sequence->channels[status & 0xF].program = kind;
        break;
    case 0xD0:
        sequence->cursor++;
        break;
    case 0xE0:
        kind = *sequence->cursor++;
        length = *sequence->cursor++;
        func_0899D2F0(status, kind, length, sequence);
        break;
    case 0xF0:
        if (status == 0xFF) {
            kind = *sequence->cursor++;
            length = *sequence->cursor++;
            switch (kind) {
            case 0x51:
                sequence->tempo = sequence->cursor[0] << 16 | sequence->cursor[1] << 8 | sequence->cursor[2];
                sequence->cursor += 3;
                break;
            case 0x2F:
            default:
                sequence->cursor += length;
                break;
            }
        } else {
            sequence->cursor += readLength(sequence);
        }
        if (status == 0xFF && kind == 0x2F && length == 0) {
            if (sequence->loopCount != -1)
                sequence->loops--;
            sequence->cursor = (unsigned char *)sequence->start + 0x16;
            sequence->status = 0xFF;
            sequence->needDelta = 1;
            sequence->wait = 0;
            sequence->delta = 0;
            if (sequence->loops == 0)
                sequence->state = 0;
            return 0;
        }
        break;
    }
    sequence->status = status;
    return 0;
}
