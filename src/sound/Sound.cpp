#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_funcs.h"
#include "game/se_voice_globals.h"
#include "game/sound_bank_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/sound_system_funcs.h"
#include "game/stl.h"

extern "C" {
extern char D_089BE864[];
extern int sceKernelCreateThread(const char *, int (*)(unsigned int, void *), int, int, unsigned int, void *);
extern int sceKernelStartThread(int, unsigned int, void *);
int func_0899B6F8(int);
extern char D_089BE8AC[1];
extern char D_08A1BF94[1];
extern char D_08A1BF9C[1];
}

int Sound_GetAt3State(int channel)
{
    return At3_GetState(channel);
}

int Sound_PlayAt3(Atrac *atrac)
{
    if (!At3_IsValidChannel(atrac->channel))
        return -1;
    if (g_At3Playing[atrac->channel] == 1 || g_At3Stopping[atrac->channel] == 1)
        return -1;
    if (!((int)atrac->name))
        return -1;
    g_At3Playing[atrac->channel] = 1;
    g_At3Stopping[atrac->channel] = 0;
    g_At3Positions[atrac->channel] = 0;
    atrac->memFile = (int)ObjFile_FindDataByName((const char *)atrac->name, 0, &atrac->memFileSize);
    g_At3Threads[atrac->channel] =
        sceKernelCreateThread(D_089BE864, (int (*)(unsigned int, void *))Atrac_Decode, 0x10, 0x10000, 0, 0);
    if (g_At3Threads[atrac->channel] < 0)
        return -1;
    if (sceKernelStartThread(g_At3Threads[atrac->channel], 0x40, atrac)) {
        g_At3Playing[atrac->channel] = 0;
        return -1;
    }
    g_At3States[atrac->channel] = 1;
    return g_At3Threads[atrac->channel];
}

int Sound_GetStopTimeAt3(int channel)
{
    int time = 0;
    if (At3_IsValidChannel(channel))
        time = g_At3Positions[channel];
    return time;
}

void Sound_StopAt3(int channel)
{
    if (At3_IsPlaying(channel)) {
        g_At3Stopping[channel] = 1;
        g_At3States[channel] = 0;
    }
}

#define CH(o) ((SeVoices *)(((char *)g_SeVoices) + (o)))

void Sound_StopNote(int id, int fadeFrames)
{
    int index = SeVoice_Find(id);
    SeVoices *seVoices;
    if (index == -1)
        return;
    index *= 0x2C;
    seVoices = CH(index);
    if (fadeFrames > 0) {
        seVoices->voices[0].targetVolume = 0;
        seVoices->voices[0].startVolume = seVoices->voices[0].volume;
        seVoices->voices[0].fade = fadeFrames | (fadeFrames > 0 ? 0x40000 : 0x80000);
        seVoices->voices[0].current = 0.0f;
        seVoices->voices[0].step = fadeFrames > 0 ? 1.0f / fadeFrames : 0.0f;
    } else {
        int result = sceSsNoteOff(0, seVoices->voices[0].tone, id);
        if (result == 0)
            result = func_0899B6F8(CH(index)->voices[0].handle);
        if (result)
            CH(index)->voices[0].used = 0;
    }
}

typedef struct Th Th;

struct Th {
    int id;
};

int Sound_StartThread(void)
{
    int created;
    int id;
    struct Th *thread;
    g_SeVoiceThreadRunning = 1;
    created = sceKernelCreateThread(D_089BE8AC, (int (*)(unsigned int, void *))SeVoice_ThreadMain, 0x11, 0x1000, 0, 0);
    thread = (Th *)g_SeVoices;
    thread->id = created;
    if (thread->id < 0) {
        return -1;
    }
    id = thread->id;
    if (sceKernelStartThread(id, 0, 0)) {
        return -1;
    }
    return 0;
}

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    int data;
} Node;

typedef struct CtorSound {
    Node *list;
    char channels[0x80];
    int fades[8];
    char banks[0x3C4];
    char voiceIds[0xCBD8];
    char voiceTimes[0xCBD8];
    char pad[0x19C60 - 0x19C18];
    unsigned char bgmVolume;
    unsigned char seVolume;
    char pad2[2];
    int index;
    char pad3[0x19C80 - 0x19C68];
    void *vt;
} CtorSound;

Sound *Sound_Ctor(Sound *soundArg)
{
    CtorSound *sound = (CtorSound *)soundArg;
    Node *node;

    sound->vt = Sound_vtable;
    sound->list = 0;
    node = (Node *)Mem_New(sizeof(Node));
    node->next = node;
    node->prev = node;
    sound->list = node;
    bzero(sound->channels, sizeof(sound->channels));
    {
        int *p = sound->fades;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
    }
    bzero(sound->banks, sizeof(sound->banks));
    bzero(sound->voiceIds, sizeof(sound->voiceIds));
    bzero(sound->voiceTimes, sizeof(sound->voiceTimes));
    sound->bgmVolume = 10;
    sound->seVolume = 10;
    sound->index = 0;
    g_Sound = (Sound *)sound;
    Sound_Init((SoundView *)sound);
    return (Sound *)sound;
}

void Sound_Dtor(Sound *sound, int flag)
{
    if (sound) {
        sound->vtable = Sound_vtable;
        Sound_ReleaseAllBanks(sound);
        Sound_CloseStreams(sound);
        g_Sound = 0;
        Sound_Shutdown(sound);
        List_ClearNoFail_089A51C0((ListHead *)sound);
        if (sound->bankList)
            Mem_Free(sound->bankList);
        if (flag & 1)
            Mem_Free(sound);
    }
}

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

int Sound_LoadBank(Sound *sound, int id)
{
    if (id < 0 || id >= 0xF1)
        return 0;
    R<char> name(g_SoundBankFiles[id]);
    int result = 0;
    if (sound->banks[id] != -1)
        return 0;
    sound->banks[id] = Sound_LoadPbd(sound, name.p);
    if (sound->banks[id] != -1)
        result = 1;
    return result;
}

int Sound_FreeBank(Sound *sound, int id)
{
    if (id < 0 || id >= 0xF1)
        return 0;
    if (sound->banks[id] == -1)
        return 1;
    Sound_StopBank(sound, id);
    int result = Sound_UnloadBank(sound, sound->banks[id]);
    if (result)
        sound->banks[id] = -1;
    return result;
}

int Sound_PlaySeIndex(Sound *sound, int id, unsigned char single, int fade, int volume, int pan)
{
    if (id >= 0 && id < 0x351) {
        SoundEffect se = g_SeTable[id];
        if (sound->banks[se.bank] != -1)
            return Sound_PlaySe(sound, se.bank, se.cue, se.priority, single, fade, volume, pan);
    }
    return 0;
}

void Sound_QueueSe(Sound *sound, int seId, int delay, unsigned char single, int fade, int volume, int pan)
{
    sound->queuedSe = seId;
    sound->queueDelay = delay;
    sound->queuedSingle = single;
    sound->queuedFade = fade;
    sound->queuedVolume = volume;
    sound->queuedPan = pan;
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int Sound_PlaySe(Sound *sound, int bank, int program, int tone, unsigned char single, int fade, int volume, int pan)
{
    if (bank < 0 || bank >= 0xF1 || sound->banks[bank] == -1)
        return 0;
    volume = Clamp(volume, 0, 0x7F);
    volume = (int)((float)volume * ((float)sound->seVolume / 10.0f));
    pan = Clamp(pan, 0, 0x7F);
    return SeVoice_Play(sound->banks[bank], program, tone, fade, volume, pan, single);
}

int Sound_PlaySeAtPos(int sound, int id, void *pos, float near, float far, float volNear, float volFar)
{
    int handle = Sound_PlaySeIndex((Sound *)sound, id, 0, 0, 0x7F, 0x40);
    if (handle)
        Sound_UpdateSePos((Sound *)sound, handle, (const Vec3 *)pos, near, far, volNear, volFar);
    return handle;
}

void Sound_ReleaseSe(int unused, int id, int fade)
{
    if (id)
        Sound_StopNote(id, fade);
}

void Sound_SetSeVolume(Sound *sound, void *handle, int volume)
{
    if (handle) {
        int scaled = (int)(volume * (sound->seVolume / 10.0f));
        int neg = scaled < 0;
        int clamped = 0;
        if (!neg) {
            clamped = scaled;
            if ((0x7F < clamped) != 0)
                clamped = 0x7F;
        }
        SeVoice_SetVolume((int)handle, clamped);
    }
}

void Sound_FadeSeVolume(Sound *sound, void *handle, int volume, int frames)
{
    if (handle) {
        int scaled = (int)(volume * (sound->seVolume / 10.0f));
        int neg = scaled < 0;
        int clamped = 0;
        if (!neg) {
            clamped = scaled;
            if ((0x7F < clamped) != 0)
                clamped = 0x7F;
        }
        SeVoice_FadeVolume((int)handle, clamped, frames);
    }
}

void Sound_SetSePan(Sound *sound, int handle, int pan)
{
    int value = pan;
    if (handle) {
        int neg = value < 0;
        int clamped = 0;
        if (!neg) {
            if (0x7F < value) {
                value = 0x7F;
            }
            clamped = value;
        }
        SeVoice_SetPan(handle, clamped, clamped, neg);
    }
}

void Sound_StopBank(Sound *sound, int bank)
{
    if (bank < 0 || bank > 0xF0)
        return;
    if (sound->banks[bank] == -1)
        return;
    SeVoice_ReleaseBankNotes(sound->banks[bank]);
}

void Sound_StopStream(Sound *sound)
{
    SeVoice_ReleaseAll();
    sound->queueDelay = -1;
    sound->queuedSe = -1;
    sound->queuedSingle = 0;
    sound->queuedFade = 0;
    sound->queuedVolume = 0x7F;
    sound->queuedPan = 0x40;
}

void Sound_StopVoiceById(int sound, int id, int fadeFrames)
{
    if (Sound_IsVoicePlaying((Sound *)sound, id) != 0) {
        Sound_StopVoice((Sound *)sound, (*(int *)((char *)((sound + (id * 4))) + 0x468)), fadeFrames);
    }
}

typedef struct Ch {
    int state;
    float t;
    float rate;
    int pad;
} Ch;

typedef struct Bank {
    int pad[9];
    int id;
    int pad2[6];
} Bank;

typedef union Snd {
    Bank bank[8];

    struct {
        char pad[0x84];
        Ch ch[8];
    } c;
} Snd;

void Sound_StopVoice(Sound *sound, int channel, int fadeFrames)
{
    Snd *s = (Snd *)sound;
    if (Sound_IsStreamPlaying((Sound *)s, channel)) {
        if (fadeFrames == 0) {
            Sound_StopAt3(channel);
            s->bank[channel].id = -1;
        } else {
            s->c.ch[channel].state = 1;
            s->c.ch[channel].t = 0.0f;
            s->c.ch[channel].rate = 1.0f / (float)fadeFrames;
        }
    }
}

void Sound_SetStreamVolume(int sound, int channel, int fadeFrames, int volume)
{
    void *fade;
    if ((Sound_IsStreamPlaying((Sound *)sound, channel) != 0) &&
        ((fade = (void *)(sound + (channel * 0x10)), (*((int *)(((signed char *)fade) + 0x84))) == 2))) {
        if (1) {
        }
        if (!(fadeFrames != 0)) {
            Sound_ApplyStreamVolume((Sound *)sound, channel, volume);
        } else {
            *((int *)(((signed char *)fade) + 0x84)) = 3;
            *((float *)(((signed char *)fade) + 0x88)) = 0.0f;
            *((float *)(((signed char *)fade) + 0x8C)) = (float)(1.0f / ((float)fadeFrames));
            *((int *)(((signed char *)fade) + 0x90)) = (int)(((float)volume) * 0.25f);
        }
    }
}

int Sound_IsVoicePlaying(Sound *sound, int voiceId)
{
    int channel;
    if (voiceId < 0 || voiceId >= 0x32F6)
        return 0;
    channel = sound->voiceIds[voiceId];
    if (channel == -1)
        return 0;
    if (At3_IsPlaying(channel))
        return 1;
    return 0;
}

int Sound_IsStreamPlaying(Sound *sound, int channel)
{
    if (At3_IsPlaying(channel))
        return 1;
    return 0;
}

int Sound_IsChannelStarted(void *o, int channel)
{
    if (g_SoundChannelStarted[channel])
        return 1;
    return 0;
}

inline unsigned char BaseVolume(struct Sound *sound, int ch)
{
    return ch == 0 ? sound->bgmVolume : sound->seVolume;
}

void Sound_ApplyStreamVolume(Sound *sound, int channel, int volume)
{
    if (Sound_IsStreamPlaying(sound, channel)) {
        At3_SetVolume(channel, (int)((float)volume * ((float)BaseVolume(sound, channel) / 10.0f)));
        sound->channels[channel].volume = (int)((float)volume * 0.25f);
    }
}

void Sound_FadeOutStreams(Sound *sound, int frames)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (frames == 0) {
            Sound_StopAt3(i);
            sound->channels[i].voiceId = -1;
        } else {
            sound->fades[i].mode = 1;
            sound->fades[i].value = 0.0f;
            sound->fades[i].step = 1.0f / (float)frames;
        }
    }
}

void Sound_SilenceStreams(Sound *sound)
{
    Sound_StopStream(sound);
    Sound_FadeOutStreams(sound, 0);
}

int Sound_ReleaseAllBanks(Sound *sound)
{
    int result = 1;
    int i;
    Sound_SilenceStreams(sound);
    for (i = 0; i < 0xF1; i++) {
        if (sound->banks[i] != -1)
            Sound_FreeBank(sound, i);
    }
    return result;
}

struct Elem {
    char pad[0x40];
};

struct Owner {
    int f0;
    Elem e[2];
};

struct Holder {
    Elem *p;
    int i;

    Holder(Elem *a, int b)
    {
        i = b;
        p = a;
    }
};

void Sound_CloseStreams(Sound *sound)
{
    Owner *owner = (Owner *)sound;
    int i = 0;
    Elem *element = owner->e;
    do {
        Holder h(element, i);
        Atrac_CloseFile((Atrac *)h.p);
        i = h.i;
        element = h.p;
        i++;
        element++;
    } while (i < 2);
}

void Sound_SetBgmLevel(Sound *sound, unsigned char level)
{
    int value = level & 0xFF;
    int clamped = 0;
    int neg = value < 0;
    if (!neg) {
        clamped = 10;
        if ((clamped < value) == 0)
            clamped = value;
    }
    sound->bgmVolume = clamped;
    if (At3_IsPlaying(0))
        At3_SetVolume(0, (int)(sound->channels[0].volume * (sound->bgmVolume / 10.0f)));
}

void Sound_SetVoiceLevel(Sound *sound, unsigned char level)
{
    int value = level & 0xFF;
    int clamped = 0;
    int neg = value < 0;
    if (!neg) {
        clamped = 10;
        if ((clamped < value) == 0)
            clamped = value;
    }
    sound->seVolume = clamped;
    if (At3_IsPlaying(1))
        At3_SetVolume(1, (int)(sound->channels[1].volume * (sound->seVolume / 10.0f)));
}

struct Chan {
    char pad00[0x14];
    int f10;
    int atracId;
    char pad1C[8];
    int voiceId;
    char pad28[0x18];
};

struct SoundView {
    struct Chan ch[2];
    int pad80;
    struct SoundFade fade[2];
    int notes[0xF1];
    int ids[0x32F6];
    int times[0x32F6];
    char pad[0x19C68 - 0xD040 - 0x32F6 * 4];
    int queueDelay;
    int queuedSe;
    char queuedSingle;
    int queuedFade;
    int queuedVolume;
    int queuedPan;
};

void Sound_Init(SoundView *sound)
{
    int i;
    SoundSystem_Init();
    List_ClearNoFail_089A51C0((ListHead *)sound);
    for (i = 0; i < 2; i++) {
        sound->ch[i].f10 = -1;
        sound->ch[i].atracId = -1;
        sound->ch[i].voiceId = -1;
        g_SoundChannelStarted[i] = 0;
        sound->fade[i].mode = 2;
        sound->fade[i].value = 0.0f;
        sound->fade[i].step = 0.0f;
    }
    for (int j = 0; j < 0xF1; j++)
        sound->notes[j] = -1;
    for (int k = 0; k < 0x32F6; k++) {
        sound->ids[k] = -1;
        sound->times[k] = 0;
    }
    sound->queueDelay = -1;
    sound->queuedSe = -1;
    sound->queuedSingle = 0;
    sound->queuedFade = 0;
    sound->queuedVolume = 0x7F;
    sound->queuedPan = 0x40;
}

void Sound_Shutdown(Sound *sound)
{
    SoundSystem_Shutdown((int)sound);
}

void *Sound_LoadFile(void *x, char *path)
{
    return File_Load(path, 0, 0, -1, 0, 0);
}

struct P {
    int f0, f4;
    void *header, *body;
    int id;

    int Id() const { return id; }
};

struct LoadPbdSnd {
    List<P *> l;
};

int Sound_LoadPbd(Sound *sound, const char *basePath)
{
    LoadPbdSnd *loadPbdSnd = (LoadPbdSnd *)sound;
    char headerPath[256], bodyPath[256];
    strcpy(headerPath, basePath);
    strcat(headerPath, D_08A1BF94);
    strcpy(bodyPath, basePath);
    strcat(bodyPath, D_08A1BF9C);
    P *bank = (P *)Mem_New(0x14);
    bank->header = Sound_LoadFile(loadPbdSnd, headerPath);
    bank->body = Sound_LoadFile(loadPbdSnd, bodyPath);
    bank->id = SeVoice_BindBank((int)bank, (int)bank->header, (int)bank->body);
    int bad = 0;
    if (bank->id < 0)
        bad = 1;
    if (bad) {
        if (bank->header)
            File_Free(bank->header);
        if (bank->body)
            File_Free(bank->body);
        if (bank)
            Mem_Free(bank);
        return -1;
    }
    loadPbdSnd->l.push_back(bank);
    return bank->Id();
}

void Sound_UpdateQueuedSe(Sound *sound)
{
    if (sound->queueDelay > 0)
        sound->queueDelay--;
    else if (sound->queueDelay == 0) {
        if (sound->queuedSe >= 0)
            Sound_PlaySeIndex(
                sound, sound->queuedSe, sound->queuedSingle, sound->queuedFade, sound->queuedVolume, sound->queuedPan);
        sound->queueDelay = -1;
    }
}
