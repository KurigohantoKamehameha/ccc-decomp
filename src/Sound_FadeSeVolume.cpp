#include "game/sound.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
void Sound_FadeSeVolume(Sound *s, void *ch, int vol, int arg)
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
        SeVoice_FadeVolume((int)ch, r, arg);
    }
}
}
