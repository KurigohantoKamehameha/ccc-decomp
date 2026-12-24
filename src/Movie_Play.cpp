#include "game/funcs.h"
extern "C" int g_Sound;
extern "C" char g_MoviePlayback[];
extern "C" int Frame_End();
extern "C" int Sound_SilenceStreams(int);
extern "C" int memset(void *, int, int);
extern "C" int Movie_Shutdown();
extern "C" int Frame_Begin();

extern "C" int Movie_Play(int p0)
{
    Frame_End();
    if (!(g_Sound == 0)) {
        Sound_SilenceStreams(g_Sound);
    }
    memset((&g_MoviePlayback), 0, 0x8);
    Movie_Init(p0);
    Movie_Shutdown();
    Frame_Begin();
    return 0x1;
}
