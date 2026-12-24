#include "game/movie_time.h"

extern "C" int MovieTime_ClearRing(MovieTime *p0)
{
    p0->writeIndex = 0;
    p0->readIndex = 0;
    p0->count = 0;
    return 0;
}
