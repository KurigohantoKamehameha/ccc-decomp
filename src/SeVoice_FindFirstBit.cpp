#include "game/se_voice_funcs.h"

int SeVoice_FindFirstBit(unsigned int m)
{
    int i;
    for (i = 0; i < 32; i++) {
        if ((m >> i) & 1)
            return i;
    }
    return 0;
}
