extern "C" {
struct Ch {
    unsigned int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    unsigned int f14;
    float f18;
    float f1C;
    unsigned char f20;
    unsigned char pad21[8];
    unsigned char f29;
    unsigned char f2A;
    unsigned char pad2B;
};

struct SndSys {
    unsigned int h00;
    int h04;
    Ch ch[32];
};

extern unsigned char g_SeVoiceThreadRunning;
extern void *g_SeVoiceBuffers[2];
static SndSys *g_SeVoices;

void func_0899B564(void *);
void func_08999F68(int, int, int, void *);
void SeVoice_SetVolume(int, int);
void Sound_StopNote(int, unsigned int);
void sceKernelExitThread(int);
}

static inline unsigned char LerpU8(const unsigned char &a, const unsigned char &b, const float &t) {
    return (unsigned char)(int)((float)a + (float)(b - a) * t);
}

static inline float ClampF(const float &v, const float &lo, const float &hi) {
    return v < lo ? lo : (v <= hi ? v : hi);
}

extern "C" int SeVoice_ThreadMain(void) {
    int buf = 0;
    while (g_SeVoiceThreadRunning) {
        int i;
        func_0899B564(g_SeVoiceBuffers[buf]);
        func_08999F68(2, 0x8000, 0x8000, g_SeVoiceBuffers[buf]);
        buf ^= 1;
        for (i = 0; i < 32; i++) {
            unsigned int state, flags;
            int timer, vol, changed;
            if (!g_SeVoices->ch[i].f20) continue;
            state = g_SeVoices->ch[i].f14;
            flags = state >> 16;
            timer = state & 0xFFFF;
            changed = 0;
            vol = 0;
            if (flags & 2) {
                vol = LerpU8(g_SeVoices->ch[i].f2A, g_SeVoices->ch[i].f29, g_SeVoices->ch[i].f18);
                changed = 1;
            } else if (flags & 4) {
                vol = LerpU8(g_SeVoices->ch[i].f2A, g_SeVoices->ch[i].f29, g_SeVoices->ch[i].f18);
                changed = 1;
            }
            if (flags & 3) {
                vol = LerpU8(g_SeVoices->ch[i].f2A, g_SeVoices->ch[i].f29, g_SeVoices->ch[i].f18);
                changed = 1;
            }
            if (!changed) continue;
            g_SeVoices->ch[i].f18 += g_SeVoices->ch[i].f1C;
            timer--;
            g_SeVoices->ch[i].f18 = ClampF(g_SeVoices->ch[i].f18, 0.0f, 1.0f);
            SeVoice_SetVolume(g_SeVoices->ch[i].f0C, vol);
            if (timer < 0) {
                if (flags & 4) {
                    Sound_StopNote(g_SeVoices->ch[i].f0C, 0);
                }
                flags = 8;
            }
            {
                int neg = timer < 0;
                if (neg) timer = 0;
            }
            g_SeVoices->ch[i].f14 = (flags << 16) | timer;
        }
    }
    sceKernelExitThread(0);
    return 0;
}
