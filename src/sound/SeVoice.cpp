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
    int i, result;
    struct EffectParam param;
    for (i = 0; i < 2; i++)
        g_SeVoiceBuffers[i] = New(0x400, 0x40);
    result = func_0899A054(2, 0);
    if (result < 0)
        return result;
    result = func_08999EF8(2, 0x100);
    if (result < 0)
        return result;
    result = func_0899B548(0x20);
    if (result < 0)
        return result;
    param.mask = -1;
    param.type = 3;
    param.delay = 0;
    param.feedback = 0;
    param.volLeft = 0x1000;
    param.volRight = 0x1000;
    param.dry = 1;
    param.wet = 1;
    result = sceSsSetEffectParam(&param);
    if (result < 0)
        return result;
    g_SeVoices = (SeVoices *)Mem_New(0x588);
    SeVoice_Clear();
    result = Sound_StartThread();
    if (result < 0)
        return result;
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
    void **bufferPtr = g_SeVoiceBuffers;
    if (g_SeVoices) {
        Mem_Free(g_SeVoices);
        g_SeVoices = 0;
    }
    int i = 0;
    do {
        if (*bufferPtr) {
            Holder h(i);
            Heap_FreeOrFail(Heap_Get(0), *bufferPtr);
            *bufferPtr = 0;
            i = h.i;
        }
        i++;
        bufferPtr++;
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

void SeVoice_SetVolume(int id, unsigned int volume)
{
    int index;

    index = SeVoice_Find(id);
    if (index != -1) {
        index = index * 0x2c;
        func_0899B81C(*(unsigned int *)((*(int *)&g_SeVoices) + index + 0x18), volume);
        func_0899B93C(*(unsigned int *)((*(int *)&g_SeVoices) + index + 0x18), volume);
        *(char *)((*(int *)&g_SeVoices) + index + 0x30) = (char)volume;
    }
}

void SeVoice_FadeVolume(int id, int volume, int frames)
{
    int index = SeVoice_Find(id);
    if (index == -1)
        return;
    index = index * 0x2C;
    if (frames == 0) {
        SeVoices *seVoices;
        func_0899B81C(((SeVoices *)(((char *)g_SeVoices) + index))->voices[0].handle, volume);
        func_0899B93C(((SeVoices *)(((char *)g_SeVoices) + index))->voices[0].handle, volume);
        seVoices = (SeVoices *)(((char *)g_SeVoices) + index);
        seVoices->voices[0].volume = volume;
        seVoices->voices[0].targetVolume = volume;
        return;
    }
    {
        SeVoices *seVoices = (SeVoices *)(((char *)g_SeVoices) + index);
        float inv = 1.0f / (float)frames;
        seVoices->voices[0].fade = frames | 0x30000;
        seVoices->voices[0].current = 0.0f;
        seVoices->voices[0].step = inv;
        seVoices->voices[0].targetVolume = volume;
        seVoices->voices[0].startVolume = seVoices->voices[0].volume;
    }
}

void SeVoice_SetPan(int id, int pan, int arg2, int arg3)
{
    int offset;
    int index;

    index = SeVoice_Find(id);
    if (index != -1) {
        offset = index * 0x2C;
        func_0899B8AC((*(int *)((char *)(((*(int *)&g_SeVoices) + offset)) + 0x18)), pan);
        func_0899B9CC((*(int *)((char *)(((*(int *)&g_SeVoices) + offset)) + 0x18)), pan);
    }
}

int SeVoice_IsPlaying(int id)
{
    if (SeVoice_Find(id) == -1)
        return 0;
    return 1;
}

void SeVoice_ReleaseBankNotes(int bank)
{
    int result;
    int offset;
    int index;
    void *voice;

    index = 0;
    offset = 0;
    do {
        voice = (void *)((*(int *)&g_SeVoices) + offset);
        if (((*(unsigned char *)((char *)voice + 0x28)) != 0) && ((*(int *)((char *)voice + 8)) == bank)) {
            result = sceSsNoteOff(0, (*(int *)((char *)voice + 0x10)), (*(int *)((char *)voice + 0x14)));
            if (result == 0) {
                result = func_0899B6F8((*(int *)((char *)(((*(int *)&g_SeVoices) + offset)) + 0x18)));
            }
            if (result != 0) {
                (*(signed char *)((char *)(((*(int *)&g_SeVoices) + offset)) + 0x28)) = 0;
            }
        }
        index += 1;
        offset += 0x2C;
    } while (index < 0x20);
}

void SeVoice_ReleaseAll(void)
{
    sceSsVoiceAllKeyOff();
    SeVoice_Clear();
}

int SeVoice_EndThread(void)
{
    int *threadPtr = ((int *)g_SeVoices);
    unsigned char *running = &g_SeVoiceThreadRunning;
    *running = 0;
    sceKernelWaitThreadEnd(*threadPtr, 0);
    sceKernelDeleteThread(*((int *)g_SeVoices));
    return 0;
}

void SeVoice_Clear(void)
{
    int index;
    void *voice;
    if (!index) {
    }
    voice = g_SeVoices;
    index = 0;
    *((int *)(((signed char *)voice) + 4)) = 0;
    do {
        *((signed char *)(((signed char *)voice) + 0x28)) = 0;
        *((int *)(((signed char *)voice) + 8)) = 0;
        *((int *)(((signed char *)voice) + 0xC)) = 0;
        *((int *)(((signed char *)voice) + 0x10)) = 0;
        *((int *)(((signed char *)voice) + 0x14)) = 0;
        *((int *)(((signed char *)voice) + 0x18)) = 0;
        *((signed char *)(((signed char *)voice) + 0x30)) = 0;
        *((signed char *)(((signed char *)voice) + 0x31)) = 0;
        *((signed char *)(((signed char *)voice) + 0x32)) = 0;
        index = index + 1;
        voice = (void *)(((signed char *)voice) + 0x2C);
    } while (index < 0x20);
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
    int result = -1;
    for (i = 0; i < 32; i++) {
        if (((E *)g_SeVoices)[i].used && ((E *)g_SeVoices)[i].serial == key) {
            result = i;
            break;
        }
    }
    return result;
}

int SeVoice_FindFirstBit(unsigned int mask)
{
    int i;
    for (i = 0; i < 32; i++) {
        if ((mask >> i) & 1)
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

int SeVoice_Play(int bank, int program, int tone, int fade, int volume, int pan, unsigned char single)
{
    struct SeVoice *seVoice = 0;
    bool found = false;
    if (single) {
        for (int i = 0; i < 32; i++) {
            if (g_SeVoices->voices[i].used && g_SeVoices->voices[i].bank == bank &&
                g_SeVoices->voices[i].program == program && g_SeVoices->voices[i].tone == tone) {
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
    struct Tone toneParam;
    toneParam.volL = fade > 0 ? 0 : (unsigned char)volume;
    toneParam.panL = pan;
    SeVoices *seVoices = g_SeVoices;
    toneParam.volR = fade > 0 ? 0 : (unsigned char)volume;
    toneParam.panR = pan;
    toneParam.f4 = 0;
    seVoice->startVolume = fade > 0 ? 0 : (unsigned char)volume;
    seVoice->targetVolume = volume;
    seVoice->volume = fade > 0 ? 0 : (unsigned char)volume;
    seVoice->fade = fade | (fade > 0 ? 0x20000 : 0x80000);
    seVoice->step = fade > 0 ? 1.0f / (float)fade : 0.0f;
    seVoice->current = 0.0f;
    seVoice->bank = bank;
    seVoice->program = program;
    seVoice->tone = tone;
    int mask = sceSsNoteOnByTone(seVoice->bank, seVoice->tone, 0x40, seVoices->serial + 1, &toneParam);
    if (mask < 0)
        return 0;
    int handle = SeVoice_FindFirstBit(mask << 1);
    seVoices = g_SeVoices;
    seVoice->handle = handle;
    Chan_Start(seVoice, seVoices, 1);
    return seVoice->serial;
}
