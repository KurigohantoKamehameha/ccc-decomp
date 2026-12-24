#include "game/frame_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_funcs.h"
#include "game/sound_funcs.h"

extern "C" int g_Sound;
extern "C" char g_MoviePlayback[];

int Movie_Play(int p0)
{
    Frame_End();
    if (!(g_Sound == 0)) {
        Sound_SilenceStreams((Sound *)g_Sound);
    }
    memset((&g_MoviePlayback), 0, 0x8);
    Movie_Init((const char *)p0);
    Movie_Shutdown();
    Frame_Begin();
    return 0x1;
}
