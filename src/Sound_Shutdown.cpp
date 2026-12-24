#include "game/sound_funcs.h"
#include "game/sound_system_funcs.h"

void Sound_Shutdown(Sound *sound, int b, int c, int d)
{
    SoundSystem_Shutdown((int)sound, b, c, d);
}
