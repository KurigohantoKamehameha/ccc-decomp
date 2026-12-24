#include "game/sound.h"
#include "game/at3_funcs.h"
#include "game/sound_funcs.h"

int Sound_IsVoicePlaying(Sound *o, int i)
{
    int id;
    if (i < 0 || i >= 0x32F6)
        return 0;
    id = o->voiceIds[i];
    if (id == -1)
        return 0;
    if (At3_IsPlaying(id))
        return 1;
    return 0;
}
