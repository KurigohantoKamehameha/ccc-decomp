#include "game/se_voice_funcs.h"

int SeVoice_IsPlaying(int id)
{
    if (SeVoice_Find(id) == -1)
        return 0;
    return 1;
}
