#include "game/movie_time.h"
#include "game/movie_time_funcs.h"

int MovieTime_ClearRing(MovieTime *movieTime)
{
    movieTime->writeIndex = 0;
    movieTime->readIndex = 0;
    movieTime->count = 0;
    return 0;
}
