#include "game/vec.h"
#include "game/atrac.h"
#include "game/camera_funcs.h"
#include "game/sound.h"
#include "game/sound_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/at3_funcs.h"
#include "game/camera_globals.h"
#include "game/game_camera.h"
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
    if (g_Camera)
        view = *(Mat44A *)Camera_GetListenerMatrix(&g_Camera->camera);
    sound->listenerMatrix = view;
    int activeCount = 0;
    for (int i = 0; i < 0x32F6; i++) {
        int channel = sound->voiceIds[i];
        if (channel != -1) {
            if (!At3_IsPlaying(channel)) {
                sound->voiceTimes[i] = Sound_GetStopTimeAt3(sound->voiceIds[i]);
                sound->voiceIds[i] = -1;
            } else {
                if (sound->fades[channel].mode == 0) {
                    if (At3_IsFinished(channel)) {
                        int volume = Lerp(0, sound->channels[channel].volume, sound->fades[channel].value);
                        SetVolume(sound, channel, volume);
                        sound->fades[channel].value += sound->fades[channel].step;
                        if (volume >= sound->channels[channel].volume)
                            sound->fades[channel].mode = 2;
                    }
                } else if (sound->fades[channel].mode == 1) {
                    int volume = Lerp(sound->channels[channel].volume, 0, sound->fades[channel].value);
                    SetVolume(sound, channel, volume);
                    sound->fades[channel].value += sound->fades[channel].step;
                    if (volume <= 0) {
                        sound->fades[channel].mode = 2;
                        Sound_StopAt3(channel);
                        sound->channels[channel].voiceId = -1;
                    }
                } else if (sound->fades[channel].mode == 3) {
                    int volume = Lerp(
                        sound->channels[channel].volume, sound->fades[channel].target, sound->fades[channel].value);
                    SetVolume(sound, channel, volume);
                    sound->fades[channel].value += sound->fades[channel].step;
                    if (sound->fades[channel].value > 1.0f) {
                        sound->fades[channel].mode = 2;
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
