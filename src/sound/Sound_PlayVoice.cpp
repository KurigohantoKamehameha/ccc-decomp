#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

struct Entry {
    const char *name;
    unsigned char loop;
};

struct Chan {
    const char *name;
    int heapBuffer;
    int bufferSize;
    int ch;
    int f10;
    int atracId;
    int volume;
    unsigned char loop;
    int id;
    unsigned char needsData;
    int times[2];
    int index;
    int binder;
    int memFile[2];
};

struct SoundView {
    int f0;
    struct Chan ch[2];
    struct SoundFade fade[2];
    char padA4[0x468 - 0xA4];
    int ids[0x32F6];
    int times[0x32F6];
    char pad19C18[0x48];
    unsigned char bgmVolume;
    unsigned char seVolume;
    char pad19C62[2];
    int index;
};

extern "C" {
extern const struct Entry D_08A027DC[1];
extern unsigned char g_SoundChannelStarted[1];
extern int g_NextVoiceIds[1];
extern struct Chan g_NextStreams[1];
extern struct SoundFade g_NextFades[1];
}

int Sound_PlayVoice(SoundView *sound, int id, int channel, unsigned char resume, int fade, int volume)
{
    if (id < 0 || id >= 0x32F6)
        return 0x270F;
    if (channel == 0)
        volume = (int)((float)volume * ((float)sound->bgmVolume / 10.0f));
    else
        volume = (int)((float)volume * ((float)sound->seVolume / 10.0f));
    struct Entry entry = D_08A027DC[id];
    if (channel == -1 || !At3_IsValidChannel(channel))
        goto fail;
    struct Chan stream;
    stream.name = entry.name;
    stream.ch = channel;
    stream.volume = (int)((float)volume * 0.25f);
    stream.loop = entry.loop;
    stream.id = id;
    stream.needsData = 0;
    stream.memFile[0] = 0;
    if (resume) {
        stream.times[sound->index] = sound->times[id];
        stream.index = sound->index;
    } else {
        stream.times[0] = 0;
        stream.times[1] = 0;
        stream.index = sound->index;
    }
    struct SoundFade fadeState;
    if (fade > 0) {
        fadeState.mode = 0;
        fadeState.value = 0.0f;
        fadeState.step = 1.0f / (float)fade;
    } else {
        fadeState.mode = 2;
    }
    if (!Sound_IsStreamPlaying((Sound *)sound, channel)) {
        sound->ch[channel] = stream;
        sound->fade[channel] = fadeState;
        if (Sound_PlayAt3((Atrac *)&sound->ch[channel]) < 0)
            goto fail;
        sound->ids[id] = channel;
        if (sound->fade[channel].mode == 0)
            goto start;
        goto done;
    fail:
        return 0x270F;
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
