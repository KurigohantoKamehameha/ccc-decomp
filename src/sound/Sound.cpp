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

int Sound_GetAt3State(int a)
{
    return At3_GetState(a);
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

int Sound_GetStopTimeAt3(int i)
{
    int r = 0;
    if (At3_IsValidChannel(i))
        r = g_At3Positions[i];
    return r;
}

void Sound_StopAt3(int i)
{
    if (At3_IsPlaying(i)) {
        g_At3Stopping[i] = 1;
        g_At3States[i] = 0;
    }
}

#define CH(o) ((SeVoices *)(((char *)g_SeVoices) + (o)))

void Sound_StopNote(int id, int n)
{
    int i = SeVoice_Find(id);
    SeVoices *seVoices;
    if (i == -1)
        return;
    i *= 0x2C;
    seVoices = CH(i);
    if (n > 0) {
        seVoices->voices[0].targetVolume = 0;
        seVoices->voices[0].startVolume = seVoices->voices[0].volume;
        seVoices->voices[0].fade = n | (n > 0 ? 0x40000 : 0x80000);
        seVoices->voices[0].current = 0.0f;
        seVoices->voices[0].step = n > 0 ? 1.0f / n : 0.0f;
    } else {
        int r = sceSsNoteOff(0, seVoices->voices[0].tone, id);
        if (r == 0)
            r = func_0899B6F8(CH(i)->voices[0].handle);
        if (r)
            CH(i)->voices[0].used = 0;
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
    struct Th *t;
    g_SeVoiceThreadRunning = 1;
    created = sceKernelCreateThread(D_089BE8AC, (int (*)(unsigned int, void *))SeVoice_ThreadMain, 0x11, 0x1000, 0, 0);
    t = (Th *)g_SeVoices;
    t->id = created;
    if (t->id < 0) {
        return -1;
    }
    id = t->id;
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
    int r = 0;
    if (sound->banks[id] != -1)
        return 0;
    sound->banks[id] = Sound_LoadPbd(sound, name.p);
    if (sound->banks[id] != -1)
        r = 1;
    return r;
}

int Sound_FreeBank(Sound *sound, int i)
{
    if (i < 0 || i >= 0xF1)
        return 0;
    if (sound->banks[i] == -1)
        return 1;
    Sound_StopBank(sound, i);
    int r = Sound_UnloadBank(sound, sound->banks[i]);
    if (r)
        sound->banks[i] = -1;
    return r;
}

int Sound_PlaySeIndex(Sound *sound, int id, unsigned char c, int d, int e, int f)
{
    if (id >= 0 && id < 0x351) {
        SoundEffect se = g_SeTable[id];
        if (sound->banks[se.bank] != -1)
            return Sound_PlaySe(sound, se.bank, se.cue, se.priority, c, d, e, f);
    }
    return 0;
}

void Sound_QueueSe(Sound *sound, int a, int b, unsigned char c, int d, int e, int f)
{
    sound->queuedSe = a;
    sound->queueDelay = b;
    sound->queuedSingle = c;
    sound->queuedFade = d;
    sound->queuedVolume = e;
    sound->queuedPan = f;
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int Sound_PlaySe(Sound *sound, int id, int a, int b, unsigned char flag, int c, int vol, int pan)
{
    if (id < 0 || id >= 0xF1 || sound->banks[id] == -1)
        return 0;
    vol = Clamp(vol, 0, 0x7F);
    vol = (int)((float)vol * ((float)sound->seVolume / 10.0f));
    pan = Clamp(pan, 0, 0x7F);
    return SeVoice_Play(sound->banks[id], a, b, c, vol, pan, flag);
}

int Sound_PlaySeAtPos(int snd, int id, void *c, float a, float b, float d, float e)
{
    int h = Sound_PlaySeIndex((Sound *)snd, id, 0, 0, 0x7F, 0x40);
    if (h)
        Sound_UpdateSePos((Sound *)snd, h, (const Vec3 *)c, a, b, d, e);
    return h;
}

void Sound_ReleaseSe(int unused, int id, int fade)
{
    if (id)
        Sound_StopNote(id, fade);
}

void Sound_SetSeVolume(Sound *sound, void *ch, int vol)
{
    if (ch) {
        int v = (int)(vol * (sound->seVolume / 10.0f));
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            r = v;
            if ((0x7F < r) != 0)
                r = 0x7F;
        }
        SeVoice_SetVolume((int)ch, r);
    }
}

void Sound_FadeSeVolume(Sound *sound, void *ch, int vol, int arg)
{
    if (ch) {
        int v = (int)(vol * (sound->seVolume / 10.0f));
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            r = v;
            if ((0x7F < r) != 0)
                r = 0x7F;
        }
        SeVoice_FadeVolume((int)ch, r, arg);
    }
}

void Sound_SetSePan(Sound *sound, int ch, int vol)
{
    int v = vol;
    if (ch) {
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            if (0x7F < v) {
                v = 0x7F;
            }
            r = v;
        }
        SeVoice_SetPan(ch, r, r, neg);
    }
}

void Sound_StopBank(Sound *sound, int i)
{
    if (i < 0 || i > 0xF0)
        return;
    if (sound->banks[i] == -1)
        return;
    SeVoice_ReleaseBankNotes(sound->banks[i]);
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

void Sound_StopVoiceById(int arg0, int arg1, int arg2)
{
    if (Sound_IsVoicePlaying((Sound *)arg0, arg1) != 0) {
        Sound_StopVoice((Sound *)arg0, (*(int *)((char *)((arg0 + (arg1 * 4))) + 0x468)), arg2);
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

void Sound_StopVoice(Sound *sound, int i, int n)
{
    Snd *s = (Snd *)sound;
    if (Sound_IsStreamPlaying((Sound *)s, i)) {
        if (n == 0) {
            Sound_StopAt3(i);
            s->bank[i].id = -1;
        } else {
            s->c.ch[i].state = 1;
            s->c.ch[i].t = 0.0f;
            s->c.ch[i].rate = 1.0f / (float)n;
        }
    }
}

void Sound_SetStreamVolume(int arg0, int arg1, int arg2, int arg3)
{
    void *temp_a0;
    if ((Sound_IsStreamPlaying((Sound *)arg0, arg1) != 0) &&
        ((temp_a0 = (void *)(arg0 + (arg1 * 0x10)), (*((int *)(((signed char *)temp_a0) + 0x84))) == 2))) {
        if (1) {
        }
        if (!(arg2 != 0)) {
            Sound_ApplyStreamVolume((Sound *)arg0, arg1, arg3);
        } else {
            *((int *)(((signed char *)temp_a0) + 0x84)) = 3;
            *((float *)(((signed char *)temp_a0) + 0x88)) = 0.0f;
            *((float *)(((signed char *)temp_a0) + 0x8C)) = (float)(1.0f / ((float)arg2));
            *((int *)(((signed char *)temp_a0) + 0x90)) = (int)(((float)arg3) * 0.25f);
        }
    }
}

int Sound_IsVoicePlaying(Sound *sound, int i)
{
    int id;
    if (i < 0 || i >= 0x32F6)
        return 0;
    id = sound->voiceIds[i];
    if (id == -1)
        return 0;
    if (At3_IsPlaying(id))
        return 1;
    return 0;
}

int Sound_IsStreamPlaying(Sound *sound, int x)
{
    if (At3_IsPlaying(x))
        return 1;
    return 0;
}

int Sound_IsChannelStarted(void *o, int i)
{
    if (g_SoundChannelStarted[i])
        return 1;
    return 0;
}

inline unsigned char BaseVolume(struct Sound *sound, int ch)
{
    return ch == 0 ? sound->bgmVolume : sound->seVolume;
}

void Sound_ApplyStreamVolume(Sound *sound, int ch, int vol)
{
    if (Sound_IsStreamPlaying(sound, ch)) {
        At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(sound, ch) / 10.0f)));
        sound->channels[ch].volume = (int)((float)vol * 0.25f);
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
    int r = 1;
    int i;
    Sound_SilenceStreams(sound);
    for (i = 0; i < 0xF1; i++) {
        if (sound->banks[i] != -1)
            Sound_FreeBank(sound, i);
    }
    return r;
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

void Sound_SetBgmLevel(Sound *sound, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0)
            r = v;
    }
    sound->bgmVolume = r;
    if (At3_IsPlaying(0))
        At3_SetVolume(0, (int)(sound->channels[0].volume * (sound->bgmVolume / 10.0f)));
}

void Sound_SetVoiceLevel(Sound *sound, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0)
            r = v;
    }
    sound->seVolume = r;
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

void *Sound_LoadFile(void *x, char *src)
{
    return File_Load(src, 0, 0, -1, 0, 0);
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

int Sound_LoadPbd(Sound *sound, const char *n)
{
    LoadPbdSnd *loadPbdSnd = (LoadPbdSnd *)sound;
    char a[256], b[256];
    strcpy(a, n);
    strcat(a, D_08A1BF94);
    strcpy(b, n);
    strcat(b, D_08A1BF9C);
    P *p = (P *)Mem_New(0x14);
    p->header = Sound_LoadFile(loadPbdSnd, a);
    p->body = Sound_LoadFile(loadPbdSnd, b);
    p->id = SeVoice_BindBank((int)p, (int)p->header, (int)p->body);
    int bad = 0;
    if (p->id < 0)
        bad = 1;
    if (bad) {
        if (p->header)
            File_Free(p->header);
        if (p->body)
            File_Free(p->body);
        if (p)
            Mem_Free(p);
        return -1;
    }
    loadPbdSnd->l.push_back(p);
    return p->Id();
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
