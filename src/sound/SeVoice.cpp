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
    int index = SeVoice_Find(id);
    if (index != -1) {
        func_0899B81C(g_SeVoices->voices[index].handle, volume);
        func_0899B93C(g_SeVoices->voices[index].handle, volume);
        g_SeVoices->voices[index].volume = (unsigned char)volume;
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
    int index = SeVoice_Find(id);
    if (index != -1) {
        func_0899B8AC(g_SeVoices->voices[index].handle, pan);
        func_0899B9CC(g_SeVoices->voices[index].handle, pan);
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
    SeVoices *voice;

    index = 0;
    offset = 0;
    do {
        voice = (SeVoices *)((char *)g_SeVoices + offset);
        if (voice->voices[0].used != 0 && voice->voices[0].bank == bank) {
            result = sceSsNoteOff(0, voice->voices[0].tone, voice->voices[0].serial);
            if (result == 0) {
                result = func_0899B6F8(((SeVoices *)((char *)g_SeVoices + offset))->voices[0].handle);
            }
            if (result != 0) {
                ((SeVoices *)((char *)g_SeVoices + offset))->voices[0].used = 0;
            }
        }
        index += 1;
        offset += sizeof(SeVoice);
    } while (index < 32);
}

void SeVoice_ReleaseAll(void)
{
    sceSsVoiceAllKeyOff();
    SeVoice_Clear();
}

int SeVoice_EndThread(void)
{
    SeVoices *voices = g_SeVoices;
    unsigned char *running = &g_SeVoiceThreadRunning;
    *running = 0;
    sceKernelWaitThreadEnd(voices->thread, 0);
    sceKernelDeleteThread(g_SeVoices->thread);
    return 0;
}

void SeVoice_Clear(void)
{
    int index;
    SeVoices *voice;
    if (!index) {
    }
    voice = g_SeVoices;
    index = 0;
    voice->serial = 0;
    do {
        voice->voices[0].used = 0;
        voice->voices[0].bank = 0;
        voice->voices[0].program = 0;
        voice->voices[0].tone = 0;
        voice->voices[0].serial = 0;
        voice->voices[0].handle = 0;
        voice->voices[0].volume = 0;
        voice->voices[0].targetVolume = 0;
        voice->voices[0].startVolume = 0;
        index = index + 1;
        voice = (SeVoices *)((char *)voice + sizeof(SeVoice));
    } while (index < 32);
}

int SeVoice_Find(int key)
{
    int i;
    int result = -1;
    for (i = 0; i < 32; i++) {
        if (g_SeVoices->voices[i].used && g_SeVoices->voices[i].serial == key) {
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
