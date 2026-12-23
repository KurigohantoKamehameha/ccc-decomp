#include "game/sound.h"

int At3_IsPlaying(int);
void At3_SetVolume(int, int);
void Sound_SetBgmLevel(Sound *s, unsigned char vol)
{
    int v = vol & 0xFF;
    int r = 0;
    int neg = v < 0;
    if (!neg) {
        r = 10;
        if ((r < v) == 0) r = v;
    }
    s->masterVolume = r;
    if (At3_IsPlaying(0)) At3_SetVolume(0, (int)(s->bgmLevel * (s->masterVolume / 10.0f)));
}
