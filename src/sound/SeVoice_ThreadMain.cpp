#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"
#include "game/se_voice_globals.h"

extern "C" {
struct SndSys {
    unsigned int h00;
    int h04;
    SeVoice ch[32];
};

static SndSys *g_SeVoices;

void func_0899B564(void *);
void func_08999F68(int, int, int, void *);
void sceKernelExitThread(int);
}

static inline unsigned char LerpU8(const unsigned char &a, const unsigned char &b, const float &t)
{
    return (unsigned char)(int)((float)a + (float)(b - a) * t);
}

static inline float ClampF(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v <= hi ? v : hi);
}

int SeVoice_ThreadMain(void)
{
    int bufferIndex = 0;
    while (g_SeVoiceThreadRunning) {
        int i;
        func_0899B564(g_SeVoiceBuffers[bufferIndex]);
        func_08999F68(2, 0x8000, 0x8000, g_SeVoiceBuffers[bufferIndex]);
        bufferIndex ^= 1;
        for (i = 0; i < 32; i++) {
            unsigned int state, flags;
            int timer, volume, changed;
            if (!g_SeVoices->ch[i].used)
                continue;
            state = g_SeVoices->ch[i].fade;
            flags = state >> 16;
            timer = state & 0xFFFF;
            changed = 0;
            volume = 0;
            if (flags & 2) {
                volume =
                    LerpU8(g_SeVoices->ch[i].startVolume, g_SeVoices->ch[i].targetVolume, g_SeVoices->ch[i].current);
                changed = 1;
            } else if (flags & 4) {
                volume =
                    LerpU8(g_SeVoices->ch[i].startVolume, g_SeVoices->ch[i].targetVolume, g_SeVoices->ch[i].current);
                changed = 1;
            }
            if (flags & 3) {
                volume =
                    LerpU8(g_SeVoices->ch[i].startVolume, g_SeVoices->ch[i].targetVolume, g_SeVoices->ch[i].current);
                changed = 1;
            }
            if (!changed)
                continue;
            g_SeVoices->ch[i].current += g_SeVoices->ch[i].step;
            timer--;
            g_SeVoices->ch[i].current = ClampF(g_SeVoices->ch[i].current, 0.0f, 1.0f);
            SeVoice_SetVolume(g_SeVoices->ch[i].serial, volume);
            if (timer < 0) {
                if (flags & 4) {
                    Sound_StopNote(g_SeVoices->ch[i].serial, 0);
                }
                flags = 8;
            }
            {
                int neg = timer < 0;
                if (neg)
                    timer = 0;
            }
            g_SeVoices->ch[i].fade = (flags << 16) | timer;
        }
    }
    sceKernelExitThread(0);
    return 0;
}
