#include "game/sound.h"

extern "C" {
void SeVoice_SetVolume(void *, int);

void Sound_SetSeVolume(Sound *s, void *ch, int vol)
{
    if (ch) {
        int v = (int)(vol * (s->seVolume / 10.0f));
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            r = v;
            if ((0x7F < r) != 0)
                r = 0x7F;
        }
        SeVoice_SetVolume(ch, r);
    }
}
}
