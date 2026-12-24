#ifndef GAME_TIME_ICON_FUNCS_H
#define GAME_TIME_ICON_FUNCS_H

typedef struct Menu Menu;
typedef struct TimeIcon TimeIcon;

#ifdef __cplusplus
extern "C" {
#endif
Menu *TimeIcon_Ctor(TimeIcon *menu);
void TimeIcon_Draw(void *sArg);
void TimeIcon_Dtor(TimeIcon *icon, int f);
int TimeIcon_Get(void);
void TimeIcon_Hide(TimeIcon *icon);
void TimeIcon_HideNow(int arg0);
void TimeIcon_Show(int arg0);
void TimeIcon_Update(void *arg0);
#ifdef __cplusplus
bool TimeIcon_Create(void);
}
#endif

#endif
