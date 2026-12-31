#include "game/ref.h"

typedef unsigned char u8;
struct Channel { u8 program, volume, expression, pan, hold; u8 pad05[3]; int group, bend; };
struct __attribute__((aligned(16))) Sequence {
    u8 state, loopPending;
    signed char loopCount;
    u8 leftVolume, leftPan, rightVolume, rightPan, status;
    signed char bank;
    u8 needDelta;
    unsigned short division;
    REF(char) start;
    int tempo, tempoOffset, f18;
    REF(u8) cursor;
    REF(u8) loopStart;
    unsigned channelMask;
    unsigned wait;
    int f2C, loops, delta;
    struct Channel channels[16];
};
extern u8 D_08AF4EA0[0x20];
extern unsigned sceSsGetVoice(int, unsigned);
extern int func_0899B81C(unsigned, int), func_0899B8AC(unsigned, int), func_0899B93C(unsigned, int), func_0899B9CC(unsigned, int);
extern int sceSsSetSustainHold(int, int, int);

static inline int scale(int level, int amount) { return level * amount / 127; }

static inline int clamp(int value) {
    value = value < 0 ? 0 : value;
    return value > 127 ? 127 : value;
}

int func_0899CE68(int status, u8 control, u8 value, struct Sequence *s) {
    int n = status & 0xF;
    unsigned mask, i;
    u8 level, left, right;
    int leftPan, rightPan;

    switch (control) {
    case 7:
        s->channels[n].volume = value;
        mask = sceSsGetVoice(n, s->channels[n].group);
        if (mask != 0) {
            for (i = 0;;) {
                if (mask >> i & 1) {
                    level = D_08AF4EA0[i];
                    left = scale(level, s->leftVolume);
                    right = scale(level, s->rightVolume);
                    left = scale(left, s->channels[n].volume);
                    right = scale(right, s->channels[n].volume);
                    left = scale(left, s->channels[n].expression);
                    right = scale(right, s->channels[n].expression);
                    func_0899B81C(i, left);
                    func_0899B93C(i, right);
                }
                if (++i >= 32)
                    break;
            }
        }
        break;
    case 11:
        s->channels[n].expression = value;
        mask = sceSsGetVoice(n, s->channels[n].group);
        if (mask != 0) {
            for (i = 0;;) {
                if (mask >> i & 1) {
                    level = D_08AF4EA0[i];
                    left = scale(level, s->leftVolume);
                    right = scale(level, s->rightVolume);
                    left = scale(left, s->channels[n].volume);
                    right = scale(right, s->channels[n].volume);
                    left = scale(left, s->channels[n].expression);
                    right = scale(right, s->channels[n].expression);
                    func_0899B81C(i, left);
                    func_0899B93C(i, right);
                }
                if (++i >= 32)
                    break;
            }
        }
        break;
    case 64:
        if (value == 127) {
            s->channels[n].hold = 1;
            sceSsSetSustainHold(n, 1, s->channels[n].group);
        } else {
            s->channels[n].hold = 0;
            sceSsSetSustainHold(n, 0, s->channels[n].group);
        }
        break;
    case 10:
        s->channels[n].pan = value;
        mask = sceSsGetVoice(n, s->channels[n].group);
        if (mask != 0) {
            for (i = 0;;) {
                if (mask >> i & 1) {
                    leftPan = clamp(s->leftPan + s->channels[n].pan - 64);
                    rightPan = clamp(s->rightPan + s->channels[n].pan - 64);
                    func_0899B8AC(i, leftPan);
                    func_0899B9CC(i, rightPan);
                }
                if (++i >= 32)
                    break;
            }
        }
        break;
    case 99:
        if (value == 0) {
            s->loopPending = 1;
            s->loopStart = s->cursor;
        } else if (value == 1) {
            if (s->loopStart != 0 || s->loopCount != -1) {
                if (s->loopCount == 0) {
                    s->cursor = s->loopStart;
                } else {
                    s->loopCount--;
                    if (s->loopCount != 0) {
                        s->cursor = s->loopStart;
                    } else {
                        s->loopCount = -1;
                        s->loopStart = 0;
                    }
                }
            }
        }
        break;
    case 6:
        if (s->loopPending) {
            s->loopCount = value;
            s->loopPending = 0;
        }
        break;
    }
    return 0;
}
