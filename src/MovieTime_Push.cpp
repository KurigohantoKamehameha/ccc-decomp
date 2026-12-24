#include "game/movie_time_funcs.h"
#include "game/movie_globals.h"

extern "C" {

unsigned int MovieTime_Push(MovieTime *movieTime, int param_2)
{
    int param_1 = (int)movieTime;
    unsigned int new_var;
    new_var = 0;
    if (param_2 == (-1)) {
        param_2 = (*((int *)(param_1 + 0x1c))) + g_MovieFrameTicks;
    }
    *((int *)(param_1 + 0x1c)) = param_2;
    *((int *)((*((int *)(param_1 + 8))) + (2 * ((*((int *)(param_1 + 0xc))) * 2)))) = param_2;
    *((int *)(param_1 + 0x14)) = (*((int *)(param_1 + 0x14))) + 1;
    *((int *)(param_1 + 0xc)) = ((*((int *)(param_1 + 0xc))) + 1) % (*((int *)(param_1 + 0x18)));
    return new_var;
}
}
