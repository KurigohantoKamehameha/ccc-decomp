#include "game/ref.h"
#include "game/addr.h"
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
int func_0899ADCC(void);
extern int func_0899AF00(int);
int func_0899B81C(int, int);
int func_0899B93C(int, int);
int func_0899B8AC(int, int);
int func_0899B9CC(int, int);
int func_0899B6F8(int);
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
extern REF(SeVoices) g_SeVoices;
#ifndef CCC_PORT
static SeVoices *g_SeVoices;
#endif
void func_0899B564(void *);
void func_08999F68(int, int, int, void *);
int sceKernelExitThread(int);
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(HEAP_SOUND), n, 2, align, HEAP_FILE, 0x9D);
}

enum {
    VOICE_ENDED = 1
};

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
    REF(void) *bufferPtr = g_SeVoiceBuffers;
    if (g_SeVoices) {
        Mem_Free(g_SeVoices);
        g_SeVoices = 0;
    }
    int i = 0;
    do {
        if (*bufferPtr) {
            Holder h(i);
            Heap_FreeOrFail(Heap_Get(HEAP_SOUND), *bufferPtr);
            *bufferPtr = 0;
            i = h.i;
        }
        i++;
        bufferPtr++;
    } while (i < 2);
    return 0;
}

int SeVoice_BindBank(Addr bank, Addr header, Addr body)
{
    return sceSsBindSoundData(bank, header, body);
}

void SeVoice_UnbindBank(int id)
{
    func_0899AF00(id);
}

void SeVoice_SetVolume(Addr id, unsigned int volume)
{
    int index = SeVoice_Find(id);
    if (index != -1) {
        func_0899B81C(g_SeVoices->voices[index].handle, volume);
        func_0899B93C(g_SeVoices->voices[index].handle, volume);
        g_SeVoices->voices[index].volume = (unsigned char)volume;
    }
}

void SeVoice_FadeVolume(Addr id, int volume, int frames)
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
        seVoices->voices[0].fade = frames | ((SE_FADE_TO_TARGET | SE_FADE_IN) << SE_FADE_SHIFT);
        seVoices->voices[0].current = 0.0f;
        seVoices->voices[0].step = inv;
        seVoices->voices[0].targetVolume = volume;
        seVoices->voices[0].startVolume = seVoices->voices[0].volume;
    }
}

void SeVoice_SetPan(Addr id, int pan, int arg2, int arg3)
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
    } while (index < SE_VOICE_COUNT);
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
    } while (index < SE_VOICE_COUNT);
}

int SeVoice_Find(Addr key)
{
    int i;
    int result = -1;
    for (i = 0; i < SE_VOICE_COUNT; i++) {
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
    for (i = 0; i < SE_VOICE_COUNT; i++) {
        if ((mask >> i) & 1)
            return i;
    }
    return 0;
}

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
        for (int i = 0; i < SE_VOICE_COUNT; i++) {
            if (g_SeVoices->voices[i].used && g_SeVoices->voices[i].bank == bank &&
                g_SeVoices->voices[i].program == program && g_SeVoices->voices[i].tone == tone) {
                Sound_StopNote(g_SeVoices->voices[i].serial, 0);
                found = true;
                seVoice = &g_SeVoices->voices[i];
            }
        }
    }
    if (!found) {
        for (int i = 0; i < SE_VOICE_COUNT; i++) {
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
    seVoice->fade = fade | (fade > 0 ? SE_FADE_IN << SE_FADE_SHIFT : SE_FADE_NONE << SE_FADE_SHIFT);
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

void SeVoice_UpdateFinished(void)
{
    int i;
    for (i = 0; i < SE_VOICE_COUNT; i++) {
        if (g_SeVoices->voices[i].used) {
            int status = sceSsVoiceGetStatus(g_SeVoices->voices[i].handle);
            if (status < 0 || status == VOICE_ENDED)
                g_SeVoices->voices[i].used = 0;
        }
    }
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
        for (i = 0; i < SE_VOICE_COUNT; i++) {
            unsigned int state, flags;
            int timer, volume, changed;
            if (!g_SeVoices->voices[i].used)
                continue;
            state = g_SeVoices->voices[i].fade;
            flags = state >> SE_FADE_SHIFT;
            timer = state & 0xFFFF;
            changed = 0;
            volume = 0;
            if (flags & SE_FADE_IN) {
                volume = LerpU8(g_SeVoices->voices[i].startVolume, g_SeVoices->voices[i].targetVolume,
                    g_SeVoices->voices[i].current);
                changed = 1;
            } else if (flags & SE_FADE_OUT) {
                volume = LerpU8(g_SeVoices->voices[i].startVolume, g_SeVoices->voices[i].targetVolume,
                    g_SeVoices->voices[i].current);
                changed = 1;
            }
            if (flags & (SE_FADE_TO_TARGET | SE_FADE_IN)) {
                volume = LerpU8(g_SeVoices->voices[i].startVolume, g_SeVoices->voices[i].targetVolume,
                    g_SeVoices->voices[i].current);
                changed = 1;
            }
            if (!changed)
                continue;
            g_SeVoices->voices[i].current += g_SeVoices->voices[i].step;
            timer--;
            g_SeVoices->voices[i].current = ClampF(g_SeVoices->voices[i].current, 0.0f, 1.0f);
            SeVoice_SetVolume(g_SeVoices->voices[i].serial, volume);
            if (timer < 0) {
                if (flags & SE_FADE_OUT) {
                    Sound_StopNote(g_SeVoices->voices[i].serial, 0);
                }
                flags = SE_FADE_NONE;
            }
            {
                int neg = timer < 0;
                if (neg)
                    timer = 0;
            }
            g_SeVoices->voices[i].fade = (flags << SE_FADE_SHIFT) | timer;
        }
    }
    sceKernelExitThread(0);
    return 0;
}
