#ifndef GAME_DAY_FUNCS_H
#define GAME_DAY_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Day_Advance(void);
int Day_GetIndexInRound(int chapter);
int Day_GetNearestRound(void);
int Day_GetNumberInRound(int arg0);
int Day_GetRound(void);
void Day_RequestNext(void);
void Day_Set(int arg0);
#ifdef __cplusplus
}
#endif

#endif
