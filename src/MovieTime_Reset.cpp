#include "game/movie_time.h"
#include "game/movie_time_funcs.h"

int MovieTime_Reset(MovieTime *movieTime)
{
    movieTime->time = 0;
    MovieTime_ClearRing(movieTime);
    return 0;
}
