#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
void Sound_SetVoiceLevel(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0)
            r = v;
    }
    s->seVolume = r;
    if (At3_IsPlaying(1))
        At3_SetVolume(1, (int)(s->channels[1].volume * (s->seVolume / 10.0f)));
}
}
