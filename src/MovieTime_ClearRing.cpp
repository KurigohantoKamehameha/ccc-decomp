#include "game/movie_time.h"

extern "C" int MovieTime_ClearRing(MovieTime *movieTime)
{
    movieTime->writeIndex = 0;
    movieTime->readIndex = 0;
    movieTime->count = 0;
    return 0;
}
