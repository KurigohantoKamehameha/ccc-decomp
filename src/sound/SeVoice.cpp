#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_funcs.h"
#include "game/se_voice_globals.h"
#include "game/sound.h"
#include "game/sound_funcs.h"

extern "C" {
int func_0899A054(int, int);
int func_08999EF8(int, int);
int func_0899B548(int);
extern const char D_089BE878[1];
int func_0899ADCC(void);
extern int func_0899AF00(int);
int func_0899B81C(...);
int func_0899B93C(...);
int func_0899B8AC(int, int);
int func_0899B9CC(int, int);
int func_0899B6F8(int);
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
}

struct EffectParam {
    int mask;
    int type;
    int delay;
    int feedback;
    int volLeft;
    int volRight;
    int dry;
    int wet;
};

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE878, 0x9D);
}

int SeVoice_Init(void)
{
    int i, r;
    struct EffectParam p;
    for (i = 0; i < 2; i++)
        g_SeVoiceBuffers[i] = New(0x400, 0x40);
    r = func_0899A054(2, 0);
    if (r < 0)
        return r;
    r = func_08999EF8(2, 0x100);
    if (r < 0)
        return r;
    r = func_0899B548(0x20);
    if (r < 0)
        return r;
    p.mask = -1;
    p.type = 3;
    p.delay = 0;
    p.feedback = 0;
    p.volLeft = 0x1000;
    p.volRight = 0x1000;
    p.dry = 1;
    p.wet = 1;
    r = sceSsSetEffectParam(&p);
    if (r < 0)
        return r;
    g_SeVoices = (SeVoices *)Mem_New(0x588);
    SeVoice_Clear();
    r = Sound_StartThread();
    if (r < 0)
        return r;
    return 0;
}

struct Holder {
    int i;

    Holder(int k) { i = k; }
};

int SeVoice_Shutdown(void)
{
    int a = SeVoice_EndThread();
    if (a < 0)
        return a;
    int b = func_0899ADCC();
    if (b < 0)
        return b;
    void **p = g_SeVoiceBuffers;
    if (g_SeVoices) {
        Mem_Free(g_SeVoices);
        g_SeVoices = 0;
    }
    int i = 0;
    do {
        if (*p) {
            Holder h(i);
            Heap_FreeOrFail(Heap_Get(0), *p);
            *p = 0;
            i = h.i;
        }
        i++;
        p++;
    } while (i < 2);
    return 0;
}

int SeVoice_BindBank(int a, int b, int c)
{
    return sceSsBindSoundData(a, b, c);
}

void SeVoice_UnbindBank(int a)
{
    func_0899AF00(a);
}

void SeVoice_SetVolume(int param_1, unsigned int param_2)
{
    int iVar1;

    iVar1 = SeVoice_Find(param_1);
    if (iVar1 != -1) {
        iVar1 = iVar1 * 0x2c;
        func_0899B81C(*(unsigned int *)((*(int *)&g_SeVoices) + iVar1 + 0x18), param_2);
        func_0899B93C(*(unsigned int *)((*(int *)&g_SeVoices) + iVar1 + 0x18), param_2);
        *(char *)((*(int *)&g_SeVoices) + iVar1 + 0x30) = (char)param_2;
    }
}

void SeVoice_FadeVolume(int p0, int p1, int p2)
{
    int i = SeVoice_Find(p0);
    if (i == -1)
        return;
    i = i * 0x2C;
    if (p2 == 0) {
        SeVoices *seVoices;
        func_0899B81C(((SeVoices *)(((char *)g_SeVoices) + i))->voices[0].handle, p1);
        func_0899B93C(((SeVoices *)(((char *)g_SeVoices) + i))->voices[0].handle, p1);
        seVoices = (SeVoices *)(((char *)g_SeVoices) + i);
        seVoices->voices[0].volume = p1;
        seVoices->voices[0].targetVolume = p1;
        return;
    }
    {
        SeVoices *seVoices = (SeVoices *)(((char *)g_SeVoices) + i);
        float inv = 1.0f / (float)p2;
        seVoices->voices[0].fade = p2 | 0x30000;
        seVoices->voices[0].current = 0.0f;
        seVoices->voices[0].step = inv;
        seVoices->voices[0].targetVolume = p1;
        seVoices->voices[0].startVolume = seVoices->voices[0].volume;
    }
}

void SeVoice_SetPan(int arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int temp_v0;

    temp_v0 = SeVoice_Find(arg0);
    if (temp_v0 != -1) {
        temp_s1 = temp_v0 * 0x2C;
        func_0899B8AC((*(int *)((char *)(((*(int *)&g_SeVoices) + temp_s1)) + 0x18)), arg1);
        func_0899B9CC((*(int *)((char *)(((*(int *)&g_SeVoices) + temp_s1)) + 0x18)), arg1);
    }
}

int SeVoice_IsPlaying(int id)
{
    if (SeVoice_Find(id) == -1)
        return 0;
    return 1;
}

void SeVoice_ReleaseBankNotes(int arg0)
{
    int var_a0;
    int var_s2;
    int var_s3;
    void *temp_a0;

    var_s3 = 0;
    var_s2 = 0;
    do {
        temp_a0 = (void *)((*(int *)&g_SeVoices) + var_s2);
        if (((*(unsigned char *)((char *)temp_a0 + 0x28)) != 0) && ((*(int *)((char *)temp_a0 + 8)) == arg0)) {
            var_a0 = sceSsNoteOff(0, (*(int *)((char *)temp_a0 + 0x10)), (*(int *)((char *)temp_a0 + 0x14)));
            if (var_a0 == 0) {
                var_a0 = func_0899B6F8((*(int *)((char *)(((*(int *)&g_SeVoices) + var_s2)) + 0x18)));
            }
            if (var_a0 != 0) {
                (*(signed char *)((char *)(((*(int *)&g_SeVoices) + var_s2)) + 0x28)) = 0;
            }
        }
        var_s3 += 1;
        var_s2 += 0x2C;
    } while (var_s3 < 0x20);
}

void SeVoice_ReleaseAll(void)
{
    sceSsVoiceAllKeyOff();
    SeVoice_Clear();
}

int SeVoice_EndThread(void)
{
    int *p = ((int *)g_SeVoices);
    unsigned char *f = &g_SeVoiceThreadRunning;
    *f = 0;
    sceKernelWaitThreadEnd(*p, 0);
    sceKernelDeleteThread(*((int *)g_SeVoices));
    return 0;
}

void SeVoice_Clear(void)
{
    int var_a1;
    void *var_a0;
    if (!var_a1) {
    }
    var_a0 = g_SeVoices;
    var_a1 = 0;
    *((int *)(((signed char *)var_a0) + 4)) = 0;
    do {
        *((signed char *)(((signed char *)var_a0) + 0x28)) = 0;
        *((int *)(((signed char *)var_a0) + 8)) = 0;
        *((int *)(((signed char *)var_a0) + 0xC)) = 0;
        *((int *)(((signed char *)var_a0) + 0x10)) = 0;
        *((int *)(((signed char *)var_a0) + 0x14)) = 0;
        *((int *)(((signed char *)var_a0) + 0x18)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x30)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x31)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x32)) = 0;
        var_a1 = var_a1 + 1;
        var_a0 = (void *)(((signed char *)var_a0) + 0x2C);
    } while (var_a1 < 0x20);
}

struct E {
    char p[0x14];
    int serial;
    char q[0x28 - 0x18];
    unsigned char used;
    char r[3];
};

int SeVoice_Find(int key)
{
    int i;
    int r = -1;
    for (i = 0; i < 32; i++) {
        if (((E *)g_SeVoices)[i].used && ((E *)g_SeVoices)[i].serial == key) {
            r = i;
            break;
        }
    }
    return r;
}

int SeVoice_FindFirstBit(unsigned int m)
{
    int i;
    for (i = 0; i < 32; i++) {
        if ((m >> i) & 1)
            return i;
    }
    return 0;
}

struct Tone {
    unsigned char volL;
    unsigned char panL;
    unsigned char volR;
    unsigned char panR;
    int f4;
};

inline void Chan_Start(struct SeVoice *seVoice, SeVoices *seVoices, unsigned char on)
{
    seVoices->serial++;
    seVoice->used = on;
    seVoice->serial = seVoices->serial;
    seVoice->f24 = on;
}

int SeVoice_Play(int bank, int prog, int tone, int fade, int vol, int pan, unsigned char single)
{
    struct SeVoice *seVoice = 0;
    bool found = false;
    if (single) {
        for (int i = 0; i < 32; i++) {
            if (g_SeVoices->voices[i].used && g_SeVoices->voices[i].bank == bank &&
                g_SeVoices->voices[i].program == prog && g_SeVoices->voices[i].tone == tone) {
                Sound_StopNote(g_SeVoices->voices[i].serial, 0);
                found = true;
                seVoice = &g_SeVoices->voices[i];
            }
        }
    }
    if (!found) {
        for (int i = 0; i < 32; i++) {
            if (!g_SeVoices->voices[i].used) {
                seVoice = &g_SeVoices->voices[i];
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
    SeVoices *seVoices = g_SeVoices;
    t.volR = fade > 0 ? 0 : (unsigned char)vol;
    t.panR = pan;
    t.f4 = 0;
    seVoice->startVolume = fade > 0 ? 0 : (unsigned char)vol;
    seVoice->targetVolume = vol;
    seVoice->volume = fade > 0 ? 0 : (unsigned char)vol;
    seVoice->fade = fade | (fade > 0 ? 0x20000 : 0x80000);
    seVoice->step = fade > 0 ? 1.0f / (float)fade : 0.0f;
    seVoice->current = 0.0f;
    seVoice->bank = bank;
    seVoice->program = prog;
    seVoice->tone = tone;
    int h = sceSsNoteOnByTone(seVoice->bank, seVoice->tone, 0x40, seVoices->serial + 1, &t);
    if (h < 0)
        return 0;
    int handle = SeVoice_FindFirstBit(h << 1);
    seVoices = g_SeVoices;
    seVoice->handle = handle;
    Chan_Start(seVoice, seVoices, 1);
    return seVoice->serial;
}
