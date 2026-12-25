#include "game/vec.h"
#include "game/atrac.h"
#include "game/camera_funcs.h"
#include "game/sound.h"
#include "game/sound_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/at3_funcs.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"
extern "C" {
extern struct Mat44A g_IdentityMatrix;
}

inline unsigned char BaseVolume(Sound *sound, int ch)
{
    return ch == 0 ? sound->bgmVolume : sound->seVolume;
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
    if (((char *)g_Camera))
        view = *(Mat44A *)Camera_GetListenerMatrix((Camera *)(((char *)g_Camera) + 0x50));
    sound->listenerMatrix = view;
    int n = 0;
    for (int i = 0; i < 0x32F6; i++) {
        int ch = sound->voiceIds[i];
        if (ch != -1) {
            if (!At3_IsPlaying(ch)) {
                sound->voiceTimes[i] = Sound_GetStopTimeAt3(sound->voiceIds[i]);
                sound->voiceIds[i] = -1;
            } else {
                if (sound->fades[ch].mode == 0) {
                    if (At3_IsFinished(ch)) {
                        int vol = Lerp(0, sound->channels[ch].volume, sound->fades[ch].value);
                        SetVolume(sound, ch, vol);
                        sound->fades[ch].value += sound->fades[ch].step;
                        if (vol >= sound->channels[ch].volume)
                            sound->fades[ch].mode = 2;
                    }
                } else if (sound->fades[ch].mode == 1) {
                    int vol = Lerp(sound->channels[ch].volume, 0, sound->fades[ch].value);
                    SetVolume(sound, ch, vol);
                    sound->fades[ch].value += sound->fades[ch].step;
                    if (vol <= 0) {
                        sound->fades[ch].mode = 2;
                        Sound_StopAt3(ch);
                        sound->channels[ch].voiceId = -1;
                    }
                } else if (sound->fades[ch].mode == 3) {
                    int vol = Lerp(sound->channels[ch].volume, sound->fades[ch].target, sound->fades[ch].value);
                    SetVolume(sound, ch, vol);
                    sound->fades[ch].value += sound->fades[ch].step;
                    if (sound->fades[ch].value > 1.0f) {
                        sound->fades[ch].mode = 2;
                        vol = sound->channels[ch].volume = sound->fades[ch].target;
                        SetVolume(sound, ch, vol);
                    }
                } else {
                    SetVolume(sound, ch, sound->channels[ch].volume);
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
            sound->channels[i] = g_NextStreams[i];
            sound->fades[i] = g_NextFades[i];
            g_SoundChannelStarted[i] = 0;
            if (Sound_PlayAt3(&sound->channels[i]) >= 0) {
                if (sound->fades[i].mode == 0)
                    At3_SetVolume(i, 0);
                sound->voiceIds[g_NextVoiceIds[i]] = i;
            }
        }
    }
    Sound_UpdateQueuedSe(sound);
    SeVoice_UpdateFinished();
}
