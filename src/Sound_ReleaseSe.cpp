#include "game/sound_funcs.h"

extern "C" {
void Sound_ReleaseSe(int unused, int id, int fade)
{
    if (id)
        Sound_StopNote(id, fade);
}
}
