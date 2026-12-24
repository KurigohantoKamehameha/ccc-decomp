#include "game/sound.h"

struct Mgr {
    int thread;
    int serial;
    struct SeVoice ch[32];
};

struct Tone {
    unsigned char volL;
    unsigned char panL;
    unsigned char volR;
    unsigned char panR;
    int f4;
};

inline void Chan_Start(struct SeVoice *c, struct Mgr *m, unsigned char on)
{
    m->serial++;
    c->used = on;
    c->serial = m->serial;
    c->f24 = on;
}

extern "C" {
extern struct Mgr *g_SeVoices;
void Sound_StopNote(int, int);
int sceSsNoteOnByTone(int, int, int, int, struct Tone *);
int SeVoice_FindFirstBit(int);

int SeVoice_Play(int bank, int prog, int tone, int fade, int vol, int pan, unsigned char single)
{
    struct SeVoice *c = 0;
    bool found = false;
    if (single) {
        for (int i = 0; i < 32; i++) {
            if (g_SeVoices->ch[i].used && g_SeVoices->ch[i].bank == bank && g_SeVoices->ch[i].program == prog &&
                g_SeVoices->ch[i].tone == tone) {
                Sound_StopNote(g_SeVoices->ch[i].serial, 0);
                found = true;
                c = &g_SeVoices->ch[i];
            }
        }
    }
    if (!found) {
        for (int i = 0; i < 32; i++) {
            if (!g_SeVoices->ch[i].used) {
                c = &g_SeVoices->ch[i];
                found = true;
                break;
            }
        }
    }
    if (!found)
        return 0;
    struct Tone t;
    t.volL = fade > 0 ? 0 : (unsigned char)vol;
    t.panL = pan;
    struct Mgr *m = g_SeVoices;
    t.volR = fade > 0 ? 0 : (unsigned char)vol;
    t.panR = pan;
    t.f4 = 0;
    c->startVolume = fade > 0 ? 0 : (unsigned char)vol;
    c->targetVolume = vol;
    c->volume = fade > 0 ? 0 : (unsigned char)vol;
    c->fade = fade | (fade > 0 ? 0x20000 : 0x80000);
    c->step = fade > 0 ? 1.0f / (float)fade : 0.0f;
    c->current = 0.0f;
    c->bank = bank;
    c->program = prog;
    c->tone = tone;
    int h = sceSsNoteOnByTone(c->bank, c->tone, 0x40, m->serial + 1, &t);
    if (h < 0)
        return 0;
    int handle = SeVoice_FindFirstBit(h << 1);
    m = g_SeVoices;
    c->handle = handle;
    Chan_Start(c, m, 1);
    return c->serial;
}
}
