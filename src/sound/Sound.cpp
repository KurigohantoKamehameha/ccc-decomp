#ifdef CCC_PORT
#include "subtitles.h"
#endif
#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/at3_globals.h"
#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/psp_funcs.h"
#include "game/se_globals.h"
#include "game/se_voice_funcs.h"
#include "game/se_voice_globals.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_bank_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_global_funcs.h"
#include "game/sound_globals.h"
#include "game/sound_system_funcs.h"
#include "game/stl.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "backlog_voice.h"
#endif

extern "C" {
extern int sceKernelCreateThread(const char *, int (*)(unsigned int, void *), int, int, unsigned int, void *);
extern int sceKernelStartThread(int, unsigned int, void *);
int func_0899B6F8(int);
extern struct Mat44A g_IdentityMatrix;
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
    if (!atrac->name)
        return -1;
    g_At3Playing[atrac->channel] = 1;
    g_At3Stopping[atrac->channel] = 0;
    g_At3Positions[atrac->channel] = 0;
    atrac->file.data = (Addr)ObjFile_FindDataByName(atrac->name, 0, &atrac->file.size);
    g_At3Threads[atrac->channel] =
        sceKernelCreateThread("ATRAC3 play thread", (int (*)(unsigned int, void *))Atrac_Decode, 0x10, 0x10000, 0, 0);
    if (g_At3Threads[atrac->channel] < 0)
        return -1;
    if (sceKernelStartThread(g_At3Threads[atrac->channel], 0x40, atrac)) {
        g_At3Playing[atrac->channel] = 0;
        return -1;
    }
    g_At3States[atrac->channel] = AT3_STARTED;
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
        g_At3States[channel] = AT3_IDLE;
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
        seVoices->voices[0].fade =
            fadeFrames | (fadeFrames > 0 ? SE_FADE_OUT << SE_FADE_SHIFT : SE_FADE_NONE << SE_FADE_SHIFT);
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

int Sound_StartThread(void)
{
    int created;
    int id;
    SeVoices *voices;
    g_SeVoiceThreadRunning = 1;
    created =
        sceKernelCreateThread("sndp_Thread", (int (*)(unsigned int, void *))SeVoice_ThreadMain, 0x11, 0x1000, 0, 0);
    voices = (SeVoices *)g_SeVoices;
    voices->thread = created;
    if (voices->thread < 0) {
        return -1;
    }
    id = voices->thread;
    if (sceKernelStartThread(id, 0, 0)) {
        return -1;
    }
    return 0;
}

typedef struct Node {
    REF(struct Node) next;
    REF(struct Node) prev;
    int data;
} Node;

Sound *Sound_Ctor(Sound *sound)
{
    Node *node;

    sound->vtable = Sound_vtable;
    sound->bankList = 0;
    node = (Node *)Mem_New(sizeof(Node));
    node->next = node;
    node->prev = node;
    sound->bankList = node;
    bzero(sound->channels, sizeof(sound->channels));
    {
        int *p = (int *)sound->fades;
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
    g_Sound = sound;
    Sound_Init(sound);
    return sound;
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
    REF(T) p;

    R(T *q) : p(q) {}
};

int Sound_LoadBank(Sound *sound, int id)
{
    if (id < 0 || id >= SOUND_BANK_COUNT)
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
    if (id < 0 || id >= SOUND_BANK_COUNT)
        return 0;
    if (sound->banks[id] == -1)
        return 1;
    Sound_StopBank(sound, id);
    int result = Sound_UnloadBank((LoadedBankList *)sound, sound->banks[id]);
    if (result)
        sound->banks[id] = -1;
    return result;
}

int Sound_PlaySeIndex(Sound *sound, int id, unsigned char single, int fade, int volume, int pan)
{
    if (id >= 0 && id < SE_COUNT) {
        SoundEffect se = g_SeTable[id];
        if (sound->banks[se.bank] != -1)
            return Sound_PlaySe(sound, se.bank, se.program, se.tone, single, fade, volume, pan);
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
#ifdef CCC_PORT
    Subtitles_ShowSe(bank, tone);
#endif
    if (bank < 0 || bank >= SOUND_BANK_COUNT || sound->banks[bank] == -1)
        return 0;
    volume = Clamp<int>(volume, 0, FULL_VOLUME);
    volume = (int)((float)volume * ((float)sound->seVolume / 10.0f));
    pan = Clamp(pan, 0, 0x7F);
    return SeVoice_Play(sound->banks[bank], program, tone, fade, volume, pan, single);
}

int Sound_PlaySeAtPos(Addr sound, int id, void *pos, float near, float far, float volNear, float volFar)
{
    int handle = Sound_PlaySeIndex((Sound *)sound, id, 0, 0, FULL_VOLUME, CENTER_PAN);
    if (handle)
        Sound_UpdateSePos((Sound *)sound, handle, (const Vec3 *)pos, near, far, volNear, volFar);
    return handle;
}

template <class T> inline T MinDistance(const T &v, const T &hi)
{
    T r = v;
    if (hi < r)
        r = hi;
    return r;
}

template <class T> inline T ClampDistance(T v, const T &lo, const T &hi)
{
    T r = lo;
    if (r <= v)
        r = MinDistance(v, hi);
    return r;
}

inline Vec4A NormalizeDirection(const Vec4A &v)
{
    Vec4A r;
    Vfpu_Vec4Normalize3(&r, &v);
    r.w = 0.0f;
    return r;
}

inline void SetVec4(Vec4A &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

void Sound_UpdateSePos(Sound *sound, Addr handle, const Vec3 *pos, float near, float far, float volNear, float volFar)
{
    if (!handle)
        return;
    Vec4A localDir;
    Vec4A in;
    Vec4A *pin = &in;
    Mat44A listener;
    SetVec4(in, pos->x, pos->y, pos->z, 1.0f);
    memcpy(&listener, &sound->listenerMatrix, sizeof(listener));
    Vfpu_Mat4TransformVec4(&localDir, &listener, pin);
    localDir.w = 0.0f;
    float dist = Vfpu_Sqrtf(localDir.x * localDir.x + localDir.y * localDir.y + localDir.z * localDir.z);
    float clampedDist = ClampDistance(dist, near, far);
    dist = MinDistance(dist, far);
    float volume = far == near ? volNear : (clampedDist - near) / (far - near) * (volFar - volNear) + volNear;
    localDir.y = 0.0f;
    localDir = NormalizeDirection(localDir);
    volume *= 127.0f;
    if (localDir.z < 0.0f)
        volume *= (localDir.z + 1.0f) * 0.5f + 0.5f;
    float pan = 64.0f;
    if (localDir.x != 0.0f) {
        if (localDir.x > 0.0f)
            pan -= dist / far * 64.0f;
        else
            pan += dist / far * 64.0f;
    }
    Sound_SetSeVolume(sound, (void *)handle, (int)volume);
    Sound_SetSePan(sound, handle, (int)pan);
}

void Sound_ReleaseSe(Addr unused, int id, int fade)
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
            if ((FULL_VOLUME < clamped) != 0)
                clamped = FULL_VOLUME;
        }
        SeVoice_SetVolume((Addr)handle, clamped);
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
            if ((FULL_VOLUME < clamped) != 0)
                clamped = FULL_VOLUME;
        }
        SeVoice_FadeVolume((Addr)handle, clamped, frames);
    }
}

void Sound_SetSePan(Sound *sound, Addr handle, int pan)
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
    if (bank < 0 || bank >= SOUND_BANK_COUNT)
        return;
    if (sound->banks[bank] == -1)
        return;
    SeVoice_ReleaseBankNotes(sound->banks[bank]);
}

// Stops the sound effects, not the streams, despite its name.
void Sound_StopEffects(Sound *sound)
{
    SeVoice_ReleaseAll();
    sound->queueDelay = -1;
    sound->queuedSe = -1;
    sound->queuedSingle = 0;
    sound->queuedFade = 0;
    sound->queuedVolume = FULL_VOLUME;
    sound->queuedPan = CENTER_PAN;
}

void Sound_StopVoiceById(Addr sound, int id, int fadeFrames)
{
    if (Sound_IsVoicePlaying((Sound *)sound, id) != 0) {
        Sound_StopVoice((Sound *)sound, ((Sound *)sound)->voiceIds[id], fadeFrames);
    }
}

void Sound_StopVoice(Sound *sound, int channel, int fadeFrames)
{
    if (Sound_IsStreamPlaying(sound, channel)) {
        if (fadeFrames == 0) {
            Sound_StopAt3(channel);
            sound->channels[channel].voiceId = -1;
        } else {
            sound->fades[channel].mode = SOUND_FADE_OUT;
            sound->fades[channel].value = 0.0f;
            sound->fades[channel].step = 1.0f / (float)fadeFrames;
        }
    }
}

void Sound_SetStreamVolume(Addr soundArg, int channel, int fadeFrames, int volume)
{
    Sound *sound = (Sound *)soundArg;
    if (Sound_IsStreamPlaying(sound, channel) != 0 && sound->fades[channel].mode == SOUND_FADE_NONE) {
        if (1) {
        }
        if (fadeFrames == 0) {
            Sound_ApplyStreamVolume(sound, channel, volume);
        } else {
            sound->fades[channel].mode = SOUND_FADE_TO_TARGET;
            sound->fades[channel].value = 0.0f;
            sound->fades[channel].step = 1.0f / (float)fadeFrames;
            sound->fades[channel].target = (int)((float)volume * 0.25f);
        }
    }
}

int Sound_IsVoicePlaying(Sound *sound, int voiceId)
{
    int channel;
    if (voiceId < 0 || voiceId >= VOICE_COUNT)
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

void Sound_FadeOutStreams(Sound *sound, int frames)
{
    int i;
    for (i = 0; i < SOUND_CHANNEL_COUNT; i++) {
        if (frames == 0) {
            Sound_StopAt3(i);
            sound->channels[i].voiceId = -1;
        } else {
            sound->fades[i].mode = SOUND_FADE_OUT;
            sound->fades[i].value = 0.0f;
            sound->fades[i].step = 1.0f / (float)frames;
        }
    }
}

void Sound_SilenceStreams(Sound *sound)
{
    Sound_StopEffects(sound);
    Sound_FadeOutStreams(sound, 0);
}

int Sound_ReleaseAllBanks(Sound *sound)
{
    int result = 1;
    int i;
    Sound_SilenceStreams(sound);
    for (i = 0; i < SOUND_BANK_COUNT; i++) {
        if (sound->banks[i] != -1)
            Sound_FreeBank(sound, i);
    }
    return result;
}

struct Holder {
    REF(Atrac) p;
    int i;

    Holder(Atrac *a, int b)
    {
        i = b;
        p = a;
    }
};

void Sound_CloseStreams(Sound *sound)
{
    int i = 0;
    Atrac *element = sound->channels;
    do {
        Holder h(element, i);
        Atrac_CloseFile(h.p);
        i = h.i;
        element = h.p;
        i++;
        element++;
    } while (i < SOUND_CHANNEL_COUNT);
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
    if (At3_IsPlaying(CHANNEL_BGM))
        At3_SetVolume(CHANNEL_BGM, (int)(sound->channels[CHANNEL_BGM].volume * (sound->bgmVolume / 10.0f)));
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
    if (At3_IsPlaying(CHANNEL_VOICE))
        At3_SetVolume(CHANNEL_VOICE, (int)(sound->channels[CHANNEL_VOICE].volume * (sound->seVolume / 10.0f)));
}

void Sound_Init(Sound *sound)
{
    int i;
    SoundSystem_Init();
    List_ClearNoFail_089A51C0((ListHead *)sound);
    for (i = 0; i < SOUND_CHANNEL_COUNT; i++) {
        sound->channels[i].f10 = -1;
        sound->channels[i].atracId = -1;
        sound->channels[i].voiceId = -1;
        g_SoundChannelStarted[i] = 0;
        sound->fades[i].mode = SOUND_FADE_NONE;
        sound->fades[i].value = 0.0f;
        sound->fades[i].step = 0.0f;
    }
    for (int j = 0; j < SOUND_BANK_COUNT; j++)
        sound->banks[j] = -1;
    for (int k = 0; k < VOICE_COUNT; k++) {
        sound->voiceIds[k] = -1;
        sound->voiceTimes[k] = 0;
    }
    sound->queueDelay = -1;
    sound->queuedSe = -1;
    sound->queuedSingle = 0;
    sound->queuedFade = 0;
    sound->queuedVolume = FULL_VOLUME;
    sound->queuedPan = CENTER_PAN;
}

void Sound_Shutdown(Sound *sound)
{
    SoundSystem_Shutdown((Addr)sound);
}

void *Sound_LoadFile(void *x, char *path)
{
    return File_Load(path, 0, 0, -1, 0, 0);
}

struct LoadPbdSnd {
    List<REF(SoundBankEntry)> l;
};

static inline int BankId(const SoundBankEntry *bank)
{
    return bank->id;
}

int Sound_LoadPbd(Sound *sound, const char *basePath)
{
    LoadPbdSnd *loadPbdSnd = (LoadPbdSnd *)sound;
    char headerPath[256], bodyPath[256];
    strcpy(headerPath, basePath);
    strcat(headerPath, ".phd");
    strcpy(bodyPath, basePath);
    strcat(bodyPath, ".pbd");
    SoundBankEntry *bank = (SoundBankEntry *)Mem_New(0x14);
    bank->header = Sound_LoadFile(loadPbdSnd, headerPath);
    bank->body = Sound_LoadFile(loadPbdSnd, bodyPath);
    bank->id = SeVoice_BindBank((Addr)bank, (Addr)bank->header, (Addr)bank->body);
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
    return BankId(bank);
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

inline unsigned char BaseVolume(Sound *sound, int ch)
{
    return ch == CHANNEL_BGM ? sound->bgmVolume : sound->seVolume;
}

inline void SetVolume(Sound *sound, int ch, int vol)
{
    At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(sound, ch) / 10.0f)));
}

inline int Lerp(const int &a, const int &b, const float &t)
{
    return (int)((float)a + (float)(b - a) * t);
}

void Sound_Update(Sound *sound)
{
    struct Mat44A view = g_IdentityMatrix;
    if (g_Camera)
        view = *(Mat44A *)Camera_GetListenerMatrix(&g_Camera->camera);
    sound->listenerMatrix = view;
    int activeCount = 0;
    for (int i = 0; i < VOICE_COUNT; i++) {
        int channel = sound->voiceIds[i];
        if (channel != -1) {
            if (!At3_IsPlaying(channel)) {
                sound->voiceTimes[i] = Sound_GetStopTimeAt3(sound->voiceIds[i]);
                sound->voiceIds[i] = -1;
            } else {
                if (sound->fades[channel].mode == SOUND_FADE_IN) {
                    if (At3_IsBlockDone(channel)) {
                        int volume = Lerp(0, sound->channels[channel].volume, sound->fades[channel].value);
                        SetVolume(sound, channel, volume);
                        sound->fades[channel].value += sound->fades[channel].step;
                        if (volume >= sound->channels[channel].volume)
                            sound->fades[channel].mode = SOUND_FADE_NONE;
                    }
                } else if (sound->fades[channel].mode == SOUND_FADE_OUT) {
                    int volume = Lerp(sound->channels[channel].volume, 0, sound->fades[channel].value);
                    SetVolume(sound, channel, volume);
                    sound->fades[channel].value += sound->fades[channel].step;
                    if (volume <= 0) {
                        sound->fades[channel].mode = SOUND_FADE_NONE;
                        Sound_StopAt3(channel);
                        sound->channels[channel].voiceId = -1;
                    }
                } else if (sound->fades[channel].mode == SOUND_FADE_TO_TARGET) {
                    int volume = Lerp(
                        sound->channels[channel].volume, sound->fades[channel].target, sound->fades[channel].value);
                    SetVolume(sound, channel, volume);
                    sound->fades[channel].value += sound->fades[channel].step;
                    if (sound->fades[channel].value > 1.0f) {
                        sound->fades[channel].mode = SOUND_FADE_NONE;
                        volume = sound->channels[channel].volume = sound->fades[channel].target;
                        SetVolume(sound, channel, volume);
                    }
                } else {
                    SetVolume(sound, channel, sound->channels[channel].volume);
                }
            }
            At3_UpdateDelay(channel);
            activeCount++;
        }
        if (activeCount >= 2)
            break;
    }
    for (int i = 0; i < SOUND_CHANNEL_COUNT; i++) {
        if (g_SoundChannelStarted[i] && !At3_IsPlaying(i)) {
            sound->channels[i] = g_NextStreams[i];
#ifdef CCC_PORT
            Subtitles_ShowVoice(i, g_NextStreams[i].name);
#endif
            sound->fades[i] = g_NextFades[i];
            g_SoundChannelStarted[i] = 0;
            if (Sound_PlayAt3(&sound->channels[i]) >= 0) {
                if (sound->fades[i].mode == SOUND_FADE_IN)
                    At3_SetVolume(i, 0);
                sound->voiceIds[g_NextVoiceIds[i]] = i;
            }
        }
    }
    Sound_UpdateQueuedSe(sound);
    SeVoice_UpdateFinished();
}

void Sound_PlaySeAt(int p0, Addr p1, float arg2, float arg3, float arg4, float arg5)
{
    Sound_PlaySeAtPos((Addr)g_Sound, p0, (void *)p1, arg2, arg3, arg4, arg5);
}

int SoundBank_FindByName(Addr name)
{
    int *filePtr;
    int index;

    index = 0;
    filePtr = (int *)&g_SoundBankFiles;
loop_1:
    if (strcmp((const char *)AS_POINTER(*filePtr), (const char *)name) != 0) {
        index += 1;
        filePtr += 1;
        if (index >= SOUND_BANK_COUNT) {
            return -1;
        }
        goto loop_1;
    }
    return index;
}

void SoundGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct VoiceEntry {
    REF(const char) name;
    unsigned char loop;
};

extern "C" {
extern const struct VoiceEntry D_08A027DC[UNSIZED];
}

int Sound_PlayVoice(Sound *sound, Addr id, int channel, unsigned char resume, int fade, int volume)
{
    if (id < 0 || id >= VOICE_COUNT)
        return PLAY_VOICE_FAILED;
#ifdef CCC_PORT
    BacklogVoice_NoteVoice(channel, id);
#endif
    if (channel == CHANNEL_BGM)
        volume = (int)((float)volume * ((float)sound->bgmVolume / 10.0f));
    else
        volume = (int)((float)volume * ((float)sound->seVolume / 10.0f));
    struct VoiceEntry entry = D_08A027DC[id];
    if (channel == -1 || !At3_IsValidChannel(channel))
        goto fail;
    Atrac stream;
    stream.name = entry.name;
    stream.channel = channel;
    stream.volume = (int)((float)volume * 0.25f);
    stream.loop = entry.loop;
    stream.voiceId = id;
    stream.needsData = 0;
    stream.file.data = 0;
    if (resume) {
        stream.startSamples[sound->index] = sound->voiceTimes[id];
        stream.startIndex = sound->index;
    } else {
        stream.startSamples[0] = 0;
        stream.startSamples[1] = 0;
        stream.startIndex = sound->index;
    }
    SoundFade fadeState;
    if (fade > 0) {
        fadeState.mode = SOUND_FADE_IN;
        fadeState.value = 0.0f;
        fadeState.step = 1.0f / (float)fade;
    } else {
        fadeState.mode = SOUND_FADE_NONE;
    }
    if (!Sound_IsStreamPlaying(sound, channel)) {
        sound->channels[channel] = stream;
#ifdef CCC_PORT
        Subtitles_ShowVoice(channel, stream.name);
#endif
        sound->fades[channel] = fadeState;
        if (Sound_PlayAt3(&sound->channels[channel]) < 0)
            goto fail;
        sound->voiceIds[id] = channel;
        if (sound->fades[channel].mode == SOUND_FADE_IN)
            goto start;
        goto done;
    fail:
        return PLAY_VOICE_FAILED;
    } else {
        Sound_StopAt3(channel);
        g_SoundChannelStarted[channel] = 1;
        g_NextStreams[channel] = stream;
        g_NextVoiceIds[channel] = id;
        g_NextFades[channel] = fadeState;
        return channel;
    }
start:
    At3_SetVolume(channel, 0);
done:
    return channel;
}

void Sound_ApplyStreamVolume(Sound *sound, int channel, int volume)
{
    if (Sound_IsStreamPlaying(sound, channel)) {
        At3_SetVolume(channel, (int)((float)volume * ((float)BaseVolume(sound, channel) / 10.0f)));
        sound->channels[channel].volume = (int)((float)volume * 0.25f);
    }
}

struct LoadedBankList {
    List<REF(SoundBankEntry)> list;
};

int Sound_UnloadBank(LoadedBankList *banks, int id)
{
    if (!banks->list.size())
        return 0;
    int removed = 0;
    List<REF(SoundBankEntry)>::iterator it;
    it = banks->list.begin();
    while (it != banks->list.end()) {
        if ((*it)->id == id) {
            SeVoice_UnbindBank((*it)->id);
            if ((*it)->header)
                File_Free((*it)->header);
            if ((*it)->body)
                File_Free((*it)->body);
            Mem_Free(*it);
            banks->list.erase(it);
            removed = 1;
            break;
        }
        ++it;
    }
    return removed;
}
