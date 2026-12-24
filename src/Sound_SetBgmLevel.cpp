#include "game/sound.h"

extern "C" {
int At3_IsPlaying(int);
void At3_SetVolume(int, int);

void Sound_SetBgmLevel(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0)
            r = v;
    }
    s->bgmVolume = r;
    if (At3_IsPlaying(0))
        At3_SetVolume(0, (int)(s->channels[0].volume * (s->bgmVolume / 10.0f)));
}
}
