#include "game/sound_funcs.h"

void Sound_SilenceStreams(Sound *sound)
{
    Sound_StopStream(sound);
    Sound_FadeOutStreams(sound, 0);
}
