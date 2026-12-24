#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

inline unsigned char BaseVolume(struct Sound *s, int ch)
{
    return ch == 0 ? s->bgmVolume : s->seVolume;
}

void Sound_ApplyStreamVolume(Sound *s, int ch, int vol)
{
    if (Sound_IsStreamPlaying(s, ch)) {
        At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f)));
        s->channels[ch].volume = (int)((float)vol * 0.25f);
    }
}
