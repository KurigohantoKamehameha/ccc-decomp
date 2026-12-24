#include "game/movie_video_funcs.h"

extern "C" {
void MovieVideo_GetWriteBuffer(void *param_1, unsigned int *param_2)
{
    int iVar1;
    iVar1 = MovieVideo_GetFreeCount((MovieVideo *)param_1);
    if (!(iVar1 < 1)) {
        *param_2 = *((unsigned int *)((*((int *)(((int)param_1) + 8))) + ((*((int *)(((int)param_1) + 0x14))) * 4)));
    } else {
        *param_2 = 0;
        if (!param_2) {
        }
    }
    return;
}
}
