#ifndef GAME_MOVIE_TIME_FUNCS_H
#define GAME_MOVIE_TIME_FUNCS_H

struct MovieTime;

extern "C" {
int MovieTime_ClearRing(MovieTime *movieTime);
int MovieTime_CompareAv(MovieTime *movieTime);
int MovieTime_Init(MovieTime *movieTime, int a, int b, int n);
int MovieTime_Pop(MovieTime *movieTime, unsigned int *param_2);
unsigned int MovieTime_Push(MovieTime *movieTime, int param_2);
int MovieTime_Release(void *oArg);
int MovieTime_Reset(MovieTime *movieTime);
}

#endif
