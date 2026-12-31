#ifndef GAME_TIME_ICON_FUNCS_H
#define GAME_TIME_ICON_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct TimeIcon TimeIcon;

#ifdef __cplusplus
extern "C" {
#endif
TimeIcon *TimeIcon_Ctor(TimeIcon *timeIcon);
void TimeIcon_Draw(void *iconArg);
void TimeIcon_Dtor(TimeIcon *icon, int flags);
Addr TimeIcon_Get(void);
void TimeIcon_Hide(TimeIcon *icon);
void TimeIcon_HideNow(TimeIcon *icon);
void TimeIcon_Show(TimeIcon *icon);
void TimeIcon_Update(TimeIcon *icon);
#ifdef __cplusplus
bool TimeIcon_Create(void);
}
#endif

#endif
