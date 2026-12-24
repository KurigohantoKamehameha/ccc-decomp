#include "game/sound.h"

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
int At3_IsValidChannel(int);
int Sound_IsStreamPlaying(struct SoundView *, int);
int Sound_PlayAt3(struct Chan *);
void At3_SetVolume(int, int);
void Sound_StopAt3(int);
}

extern "C" int Sound_PlayVoice(struct SoundView *s, int id, int ch, unsigned char resume, int fade, int vol)
{
    if (id < 0 || id >= 0x32F6)
        return 0x270F;
    if (ch == 0)
        vol = (int)((float)vol * ((float)s->bgmVolume / 10.0f));
    else
        vol = (int)((float)vol * ((float)s->seVolume / 10.0f));
    struct Entry e = D_08A027DC[id];
    if (ch == -1 || !At3_IsValidChannel(ch))
        goto fail;
    struct Chan c;
    c.name = e.name;
    c.ch = ch;
    c.volume = (int)((float)vol * 0.25f);
    c.loop = e.loop;
    c.id = id;
    c.needsData = 0;
    c.memFile[0] = 0;
    if (resume) {
        c.times[s->index] = s->times[id];
        c.index = s->index;
    } else {
        c.times[0] = 0;
        c.times[1] = 0;
        c.index = s->index;
    }
    struct SoundFade f;
    if (fade > 0) {
        f.mode = 0;
        f.value = 0.0f;
        f.step = 1.0f / (float)fade;
    } else {
        f.mode = 2;
    }
    if (!Sound_IsStreamPlaying(s, ch)) {
        s->ch[ch] = c;
        s->fade[ch] = f;
        if (Sound_PlayAt3(&s->ch[ch]) < 0)
            goto fail;
        s->ids[id] = ch;
        if (s->fade[ch].mode == 0)
            goto start;
        goto done;
    fail:
        return 0x270F;
    } else {
        Sound_StopAt3(ch);
        g_SoundChannelStarted[ch] = 1;
        g_NextStreams[ch] = c;
        g_NextVoiceIds[ch] = id;
        g_NextFades[ch] = f;
        return ch;
    }
start:
    At3_SetVolume(ch, 0);
done:
    return ch;
}
