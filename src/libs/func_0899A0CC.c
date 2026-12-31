#include "game/ref.h"
#include "game/addr.h"

enum { VOICES = 8, BLOCKS = 16, BLOCK_SAMPLES = 28, ADPCM_BLOCK = 16, MONO_BLOCK = 0x38, STEREO_BLOCK = 0x70 };
enum {
    VOICE_LOOP = 1, VOICE_MODE = 0xFF, VOICE_PCM = 0x100, VOICE_STEREO = 0x200, VOICE_SILENT = 0x400,
    FADE_TO_NEXT = 0x10000, FADE_TO_SEEK = 0x20000, FADE_TO_STOP = 0x40000, VOICE_FADING = 0x100000
};
enum { BLOCK_LOOP_END = 3, BLOCK_LOOP_START = 6 };
typedef struct { short history[2]; } AdpcmState;
typedef struct {
    REF(signed char) data;
    int size;
    int volL, volR;
    int loopStart, loopEnd;
    int flags;
    int on;
    int pos;
    int f24, f28, f2C;
    AdpcmState adpcm;
    int fadeVolume, fadeLength, fadePos;
} Voice;

extern volatile int D_08AF35D0;
extern short D_08AF3654[2][BLOCKS][BLOCK_SAMPLES * 2];
extern Voice D_08AF4454[VOICES], D_08AF4654[VOICES];
extern REF(signed char) D_08AF4860;
extern REF(short) D_08AF4864;
extern int D_08AF4868;
extern void *sceKernelMemset(void *, int, unsigned);
extern void *sceKernelMemcpy(void *, const void *, unsigned);
extern int sceKernelWaitEventFlag(int, unsigned, unsigned, unsigned *, unsigned *);
extern int sceAudioOutputBlocking(int, int, void *);
extern int sceKernelExitThread(int);
extern int func_0899A948(short *, signed char *, AdpcmState *);

static inline void decodeAdpcm(int i) {
    signed char *data = D_08AF4454[i].data;
    short *out;
    int kind;

    if (data == 0)
        return;
    out = D_08AF4864;
    sceKernelMemset(out, 0, STEREO_BLOCK);
    switch (D_08AF4454[i].flags & VOICE_MODE) {
    case 0:
        if (D_08AF4454[i].size < D_08AF4454[i].pos + ADPCM_BLOCK) {
            D_08AF4454[i].pos = 0;
            D_08AF4454[i].on = 0;
            break;
        }
        sceKernelMemcpy(D_08AF4860, data + D_08AF4454[i].pos, ADPCM_BLOCK);
        D_08AF4454[i].pos += ADPCM_BLOCK;
        func_0899A948(out, D_08AF4860, &D_08AF4454[i].adpcm);
        break;
    case 1:
        if (D_08AF4454[i].size < ADPCM_BLOCK)
            break;
        if (D_08AF4454[i].size >= D_08AF4454[i].pos + ADPCM_BLOCK) {
            sceKernelMemcpy(D_08AF4860, data + D_08AF4454[i].pos, ADPCM_BLOCK);
        } else {
            D_08AF4454[i].pos = D_08AF4454[i].loopStart;
            sceKernelMemcpy(D_08AF4860, data + D_08AF4454[i].pos, ADPCM_BLOCK);
        }
        kind = func_0899A948(out, D_08AF4860, &D_08AF4454[i].adpcm);
        switch (kind) {
        default:
            D_08AF4454[i].pos += ADPCM_BLOCK;
            break;
        case BLOCK_LOOP_START:
            D_08AF4454[i].loopStart = D_08AF4454[i].pos;
            D_08AF4454[i].pos += ADPCM_BLOCK;
            break;
        case BLOCK_LOOP_END:
            D_08AF4454[i].loopEnd = D_08AF4454[i].pos;
            D_08AF4454[i].pos = D_08AF4454[i].loopStart;
            break;
        }
        break;
    case 2:
        if (D_08AF4454[i].size < ADPCM_BLOCK)
            break;
        if (D_08AF4454[i].size < D_08AF4454[i].pos + ADPCM_BLOCK) {
            D_08AF4454[i].pos = 0;
            D_08AF4454[i].on = 0;
            break;
        }
        sceKernelMemcpy(D_08AF4860, data + D_08AF4454[i].pos, ADPCM_BLOCK);
        kind = func_0899A948(out, D_08AF4860, &D_08AF4454[i].adpcm);
        switch (kind) {
        case BLOCK_LOOP_START:
            D_08AF4454[i].loopStart = D_08AF4454[i].pos;
            D_08AF4454[i].pos += ADPCM_BLOCK;
            break;
        case BLOCK_LOOP_END:
            D_08AF4454[i].loopEnd = D_08AF4454[i].pos;
            D_08AF4454[i].pos = D_08AF4454[i].loopStart;
            break;
        default:
            D_08AF4454[i].pos += ADPCM_BLOCK;
            break;
        }
        break;
    }
}

static inline void copyOnce(int i, char *data, char *out, int bytes) {
    if (D_08AF4454[i].size < D_08AF4454[i].pos + bytes) {
        sceKernelMemset(out, 0, STEREO_BLOCK);
        sceKernelMemcpy(out, data + D_08AF4454[i].pos, D_08AF4454[i].size - D_08AF4454[i].pos);
        D_08AF4454[i].pos = 0;
        D_08AF4454[i].on = 0;
    } else {
        sceKernelMemcpy(out, data + D_08AF4454[i].pos, bytes);
        D_08AF4454[i].pos += bytes;
    }
}

// A macro, because it has to advance the caller's out for the registers to match.
#define copyLooped(i, data, out, bytes) do { \
    int done, left; \
    if (D_08AF4454[i].size >= bytes) { \
        if (D_08AF4454[i].pos + bytes < D_08AF4454[i].size) { \
            sceKernelMemcpy(out, data + D_08AF4454[i].pos, bytes); \
            D_08AF4454[i].pos += bytes; \
        } else { \
            int done, left; \
            done = D_08AF4454[i].size - D_08AF4454[i].pos; \
            sceKernelMemcpy(out, data + D_08AF4454[i].pos, done); \
            D_08AF4454[i].pos = 0; \
            left = bytes - done; \
            out += done; \
            sceKernelMemcpy(out, data, left); \
            D_08AF4454[i].pos = left; \
        } \
    } else { \
        done = D_08AF4454[i].size - D_08AF4454[i].pos; \
        sceKernelMemcpy(out, data + D_08AF4454[i].pos, done); \
        D_08AF4454[i].pos = 0; \
        left = bytes - done; \
        for (;;) { \
            if (D_08AF4454[i].size >= left) \
                break; \
            sceKernelMemcpy(out + done, data, D_08AF4454[i].size); \
            done += D_08AF4454[i].size; \
            left -= D_08AF4454[i].size; \
        } \
        sceKernelMemcpy(out + done, data, left); \
        D_08AF4454[i].pos += left; \
    } \
} while (0)

static inline void copyPcm(int i) {
    char *data = (char *)D_08AF4454[i].data;
    char *out;

    if (data == 0)
        return;
    out = (char *)D_08AF4864;
    if (!(D_08AF4454[i].flags & VOICE_LOOP)) {
        if (!(D_08AF4454[i].flags & VOICE_STEREO))
            copyOnce(i, data, out, MONO_BLOCK);
        else
            copyOnce(i, data, out, STEREO_BLOCK);
    } else {
        if (!(D_08AF4454[i].flags & VOICE_STEREO))
            copyLooped(i, data, out, MONO_BLOCK);
        else
            copyLooped(i, data, out, STEREO_BLOCK);
    }
}

static inline void stepFade(int i) {
    Voice *v = &D_08AF4454[i];
    Voice *next = &D_08AF4654[i];

    if (v->flags & VOICE_FADING) {
        v->fadeVolume = (v->fadeLength - v->fadePos) * 127 / v->fadeLength;
        if (v->fadeVolume < 0)
            v->fadeVolume = 0;
        v->fadePos++;
        if (v->fadePos >= v->fadeLength) {
            v->flags &= ~VOICE_FADING;
            v->fadePos = 0;
            if (v->flags & FADE_TO_NEXT) {
                v->flags &= ~FADE_TO_NEXT;
                v->on = next->on;
                v->pos = next->pos;
                v->volL = next->volL;
                v->volR = next->volR;
                v->adpcm.history[0] = next->adpcm.history[0];
                v->adpcm.history[1] = next->adpcm.history[1];
                v->f28 = next->f28;
                v->f2C = next->f2C;
            } else if (v->flags & FADE_TO_SEEK) {
                v->flags &= ~FADE_TO_SEEK;
                v->on = next->on;
                v->pos = next->pos;
                v->adpcm.history[0] = next->adpcm.history[0];
                v->adpcm.history[1] = next->adpcm.history[1];
                v->f28 = next->f28;
                v->f2C = next->f2C;
            } else if (v->flags & FADE_TO_STOP) {
                v->flags &= ~FADE_TO_STOP;
                v->on = next->on;
            }
        }
    } else {
        v->fadeVolume = 127;
    }
}

static inline void mixVoice(int i, short *out) {
    short *src = D_08AF4864;
    int k;

    for (k = 0; k < BLOCK_SAMPLES; k++) {
        int left, right, flags, sum;

        stepFade(i);
        flags = D_08AF4454[i].flags;
        if (!(flags & VOICE_PCM)) {
            left = D_08AF4454[i].volL * D_08AF4454[i].fadeVolume / 127;
            right = D_08AF4454[i].volR * D_08AF4454[i].fadeVolume / 127;
            left = left * src[k] / 4096;
            right = right * src[k] / 4096;
        } else if (!(flags & VOICE_STEREO)) {
            left = D_08AF4454[i].volL * D_08AF4454[i].fadeVolume / 127;
            right = D_08AF4454[i].volR * D_08AF4454[i].fadeVolume / 127;
            left = left * src[k] / 4096;
            right = right * src[k] / 4096;
        } else {
            left = D_08AF4454[i].volL * D_08AF4454[i].fadeVolume / 127;
            right = D_08AF4454[i].volR * D_08AF4454[i].fadeVolume / 127;
            left = left * src[k * 2] / 4096;
            right = right * src[k * 2 + 1] / 4096;
        }
        sum = out[k * 2];
        sum += left;
        if (sum > 0x7FFF)
            sum = 0x7FFF;
        if (sum < -0x8000)
            sum = -0x8000;
        out[k * 2] = sum;
        sum = out[k * 2 + 1];
        sum += right;
        if (sum > 0x7FFF)
            sum = 0x7FFF;
        if (sum < -0x8000)
            sum = -0x8000;
        out[k * 2 + 1] = sum;
    }
}

int func_0899A0CC(int args, int *channel) {
    int buffer = 0;

    while (D_08AF35D0 == 0) {
        int playing = 0, block;

        for (block = 0; block < BLOCKS; block++) {
            int active = 0, i;
            short *out = D_08AF3654[buffer][block];

            sceKernelMemset(out, 0, STEREO_BLOCK);
            for (i = 0; i < VOICES; i++) {
                if (D_08AF4454[i].on == 0)
                    continue;
                active++;
                if (!(D_08AF4454[i].flags & VOICE_SILENT)) {
                    if (!(D_08AF4454[i].flags & VOICE_PCM)) {
                        if (D_08AF4454[i].data)
                            decodeAdpcm(i);
                    } else {
                        if (D_08AF4454[i].data)
                            copyPcm(i);
                    }
                }
                mixVoice(i, out);
            }
            playing |= active;
        }
        if (playing == 0)
            sceKernelWaitEventFlag(D_08AF4868, 1, 0x20, 0, 0);
        sceAudioOutputBlocking(channel[1], 0x8000, D_08AF3654[buffer]);
        buffer ^= 1;
    }
    sceAudioOutputBlocking(channel[1], 0, 0);
    sceKernelExitThread(0);
    return 0;
}
