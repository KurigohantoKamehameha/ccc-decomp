extern "C" {
struct Ch {
    unsigned int bank;
    int prog;
    int tone;
    int serial;
    int handle;
    unsigned int fade;
    float cur;
    float step;
    unsigned char used;
    unsigned char pad21[8];
    unsigned char max;
    unsigned char min;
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
            if (!g_SeVoices->ch[i].used) continue;
            state = g_SeVoices->ch[i].fade;
            flags = state >> 16;
            timer = state & 0xFFFF;
            changed = 0;
            vol = 0;
            if (flags & 2) {
                vol = LerpU8(g_SeVoices->ch[i].min, g_SeVoices->ch[i].max, g_SeVoices->ch[i].cur);
                changed = 1;
            } else if (flags & 4) {
                vol = LerpU8(g_SeVoices->ch[i].min, g_SeVoices->ch[i].max, g_SeVoices->ch[i].cur);
                changed = 1;
            }
            if (flags & 3) {
                vol = LerpU8(g_SeVoices->ch[i].min, g_SeVoices->ch[i].max, g_SeVoices->ch[i].cur);
                changed = 1;
            }
            if (!changed) continue;
            g_SeVoices->ch[i].cur += g_SeVoices->ch[i].step;
            timer--;
            g_SeVoices->ch[i].cur = ClampF(g_SeVoices->ch[i].cur, 0.0f, 1.0f);
            SeVoice_SetVolume(g_SeVoices->ch[i].serial, vol);
            if (timer < 0) {
                if (flags & 4) {
                    Sound_StopNote(g_SeVoices->ch[i].serial, 0);
                }
                flags = 8;
            }
            {
                int neg = timer < 0;
                if (neg) timer = 0;
            }
            g_SeVoices->ch[i].fade = (flags << 16) | timer;
        }
    }
    sceKernelExitThread(0);
    return 0;
}
