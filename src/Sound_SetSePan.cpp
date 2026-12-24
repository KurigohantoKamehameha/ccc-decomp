#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
void Sound_SetSePan(Sound *sound, int ch, int vol)
{
    int v = vol;
    if (ch) {
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            if (0x7F < v) {
                v = 0x7F;
            }
            r = v;
        }
        SeVoice_SetPan(ch, r, r, neg);
    }
}
}
