#include "game/movie_audio_funcs.h"
#include "game/movie_audio_globals.h"

extern "C" {

unsigned int MovieAudio_SetTime(int param_1, int param_2)
{
    unsigned int new_var;
    new_var = 0;
    if (param_2 == (-1)) {
        param_2 = (*((int *)(param_1 + 0x24))) + g_MovieAudioTicks;
    }
    *((int *)(param_1 + 0x24)) = param_2;
    *((int *)((*((int *)(param_1 + 8))) + ((*((int *)(param_1 + 0xc))) * 4))) = param_2;
    return new_var;
}
}
