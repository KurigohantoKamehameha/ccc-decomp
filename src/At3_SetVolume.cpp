#include "game/at3_funcs.h"

extern "C" int g_At3Volumes[];

template <class T> static inline void Clamp(T &v, const T &lo, const T &hi)
{
    if (v < lo)
        v = lo;
    else if (hi < v)
        v = hi;
}

void At3_SetVolume(int i, int v)
{
    if (At3_IsPlaying(i)) {
        Clamp(v, 0, 0x7F);
        g_At3Volumes[i] = v;
    }
}
