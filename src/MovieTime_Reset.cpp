#include "game/movie_time.h"

extern "C" int MovieTime_ClearRing();

extern "C" int MovieTime_Reset(MovieTime *movieTime)
{
    movieTime->time = 0;
    MovieTime_ClearRing();
    return 0;
}
