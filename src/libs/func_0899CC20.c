#include "game/ref.h"

struct Channel { unsigned char program, volume, expression, pan, velocity; unsigned char pad05[3]; int group, bend; };
struct Level { unsigned char leftVolume, leftPan, rightVolume, rightPan; int addPitch; };
struct __attribute__((aligned(16))) Sequence {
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
    int f2C, loops, delta;
    struct Channel channels[16];
};
extern unsigned char D_08AF4EA0[0x20];
extern int sceSsNoteOff(int, int, int);
extern unsigned sceSsNoteOn(int, int, int, int, int, struct Level *, int);
extern int _sceSsSndp_calcAddPitch(int, int);
extern int func_0899B78C(int, int);

static inline int clamp(int value)
{
    value = value < 0 ? 0 : value;
    return value > 127 ? 127 : value;
}

int func_0899CC20(int status, int key, int velocity, struct Sequence *sequence)
{
    struct Level level;
    int channel = status & 0xF;
    unsigned i, mask;
    unsigned loudness = velocity & 0xFF, note = key & 0xFF;
    if (loudness == 0) {
        sceSsNoteOff(channel, note, ((struct Sequence *)((char *)sequence + channel * 16))->channels[0].group);
        return 0;
    }
    if (sequence->channelMask >> channel & 1) {
        unsigned left, right;
        int leftPan, rightPan;
        left = sequence->leftVolume * sequence->channels[channel].volume / 127;
        left = left * sequence->channels[channel].expression / 127;
        left = left * loudness / 127;
        leftPan = clamp(sequence->leftPan + sequence->channels[channel].pan - 64);
        right = sequence->rightVolume * sequence->channels[channel].volume / 127;
        right = right * sequence->channels[channel].expression / 127;
        right = right * loudness / 127;
        rightPan = clamp(sequence->rightPan + sequence->channels[channel].pan - 64);
        level.leftVolume = left;
        level.leftPan = leftPan;
        level.rightVolume = right;
        level.rightPan = rightPan;
        level.addPitch = 0;
        mask = sceSsNoteOn(sequence->bank, channel, sequence->channels[channel].program, note, sequence->channels[channel].velocity, &level, ((struct Sequence *)((char *)sequence + channel * 16))->channels[0].group);
        if (mask != 0) {
            for (i = 0; i < 0x20; i++) {
                if (mask >> i & 1) {
                    D_08AF4EA0[i] = loudness;
                    if (((struct Sequence *)((char *)sequence + channel * 16))->channels[0].bend != 0x2000)
                        func_0899B78C(i, _sceSsSndp_calcAddPitch(i, ((struct Sequence *)((char *)sequence + channel * 16))->channels[0].bend));
                }
            }
        }
    }
    return 0;
}
