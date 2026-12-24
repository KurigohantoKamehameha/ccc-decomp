#include "game/vec.h"
#include "game/atrac.h"
#include "game/sound.h"
extern "C" {
extern struct Mat44A g_IdentityMatrix;
extern unsigned char g_SoundChannelStarted[1];
extern int g_NextVoiceIds[1];
extern struct Atrac g_NextStreams[1];
extern struct SoundFade g_NextFades[1];
extern char *g_Camera;
struct Mat44A *Camera_GetListenerMatrix(void *);
int At3_IsPlaying(int);
int Sound_GetStopTimeAt3(int);
int At3_IsFinished(int);
void At3_UpdateDelay(int);
void At3_SetVolume(int, int);
void Sound_StopAt3(int);
int Sound_PlayAt3(struct Atrac *);
void Sound_UpdateQueuedSe(Sound *);
void SeVoice_UpdateFinished(void);
}

inline unsigned char BaseVolume(Sound *s, int ch)
{
    return ch == 0 ? s->bgmVolume : s->seVolume;
}

inline void SetVolume(Sound *s, int ch, int vol)
{
    At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f)));
}

inline int Lerp(const int &a, const int &b, const float &t)
{
    return (int)((float)a + (float)(b - a) * t);
}

extern "C" void Sound_Update(Sound *s)
{
    struct Mat44A view = g_IdentityMatrix;
    if (g_Camera)
        view = *Camera_GetListenerMatrix(g_Camera + 0x50);
    s->listenerMatrix = view;
    int n = 0;
    for (int i = 0; i < 0x32F6; i++) {
        int ch = s->voiceIds[i];
        if (ch != -1) {
            if (!At3_IsPlaying(ch)) {
                s->voiceTimes[i] = Sound_GetStopTimeAt3(s->voiceIds[i]);
                s->voiceIds[i] = -1;
            } else {
                if (s->fades[ch].mode == 0) {
                    if (At3_IsFinished(ch)) {
                        int vol = Lerp(0, s->channels[ch].volume, s->fades[ch].value);
                        SetVolume(s, ch, vol);
                        s->fades[ch].value += s->fades[ch].step;
                        if (vol >= s->channels[ch].volume)
                            s->fades[ch].mode = 2;
                    }
                } else if (s->fades[ch].mode == 1) {
                    int vol = Lerp(s->channels[ch].volume, 0, s->fades[ch].value);
                    SetVolume(s, ch, vol);
                    s->fades[ch].value += s->fades[ch].step;
                    if (vol <= 0) {
                        s->fades[ch].mode = 2;
                        Sound_StopAt3(ch);
                        s->channels[ch].voiceId = -1;
                    }
                } else if (s->fades[ch].mode == 3) {
                    int vol = Lerp(s->channels[ch].volume, s->fades[ch].target, s->fades[ch].value);
                    SetVolume(s, ch, vol);
                    s->fades[ch].value += s->fades[ch].step;
                    if (s->fades[ch].value > 1.0f) {
                        s->fades[ch].mode = 2;
                        vol = s->channels[ch].volume = s->fades[ch].target;
                        SetVolume(s, ch, vol);
                    }
                } else {
                    SetVolume(s, ch, s->channels[ch].volume);
                }
            }
            At3_UpdateDelay(ch);
            n++;
        }
        if (n >= 2)
            break;
    }
    for (int i = 0; i < 2; i++) {
        if (g_SoundChannelStarted[i] && !At3_IsPlaying(i)) {
            s->channels[i] = g_NextStreams[i];
            s->fades[i] = g_NextFades[i];
            g_SoundChannelStarted[i] = 0;
            if (Sound_PlayAt3(&s->channels[i]) >= 0) {
                if (s->fades[i].mode == 0)
                    At3_SetVolume(i, 0);
                s->voiceIds[g_NextVoiceIds[i]] = i;
            }
        }
    }
    Sound_UpdateQueuedSe(s);
    SeVoice_UpdateFinished();
}
