#include "game/movie_audio_funcs.h"
#include "game/movie_funcs.h"

extern "C" {
int sceMpegAtracDecode(...);
int sceMpegGetAtracAu(...);

int Movie_DecodeAudio(unsigned int param_1, int param_2, int param_3, int param_4)
{
    int iVar1;
    unsigned char auStack_20[4];
    unsigned int local_1c;

    iVar1 = MovieAudio_GetFreeCount((MovieAudio *)(*(unsigned int *)(param_3 + 4)));
    if (iVar1 == 0) {
        iVar1 = 1;
    } else {
        iVar1 =
            sceMpegGetAtracAu(param_1, *(unsigned int *)(param_2 + 8), *(unsigned int *)(param_2 + 0xc), auStack_20);
        if (iVar1 == 0) {
            MovieAudio_GetWriteBuffer((void *)(*(unsigned int *)(param_3 + 4)), &local_1c);
            iVar1 = sceMpegAtracDecode(param_1, *(unsigned int *)(param_2 + 0xc), local_1c, param_4);
            if (iVar1 == 0) {
                MovieAudio_SetTime(*(unsigned int *)(param_3 + 4), *(unsigned int *)(*(int *)(param_2 + 0xc) + 4));
                iVar1 = 0;
                if (param_4 == 0) {
                    MovieAudio_Push((unsigned int *)(*(unsigned int *)(param_3 + 4)));
                    iVar1 = 0;
                }
            }
        }
    }
    return iVar1;
}
}
