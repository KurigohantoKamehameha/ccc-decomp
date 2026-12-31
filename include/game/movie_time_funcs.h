#ifndef GAME_MOVIE_TIME_FUNCS_H
#define GAME_MOVIE_TIME_FUNCS_H

#include "game/addr.h"

typedef struct MovieTime MovieTime;

#ifdef __cplusplus
extern "C" {
#endif
int MovieTime_ClearRing(MovieTime *movieTime);
int MovieTime_CompareAv(MovieTime *movieTime);
int MovieTime_Init(MovieTime *movieTime, Addr video, Addr audio, int capacity);
int MovieTime_Pop(MovieTime *movieTime, unsigned int *outTime);
unsigned int MovieTime_Push(MovieTime *movieTime, int time);
int MovieTime_Release(void *movieTime);
int MovieTime_Reset(MovieTime *movieTime);
#ifdef __cplusplus
}
#endif

#endif
