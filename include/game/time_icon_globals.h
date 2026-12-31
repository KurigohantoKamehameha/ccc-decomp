#ifndef GAME_TIME_ICON_GLOBALS_H
#define GAME_TIME_ICON_GLOBALS_H

#include "game/ref.h"

typedef struct TimeIcon TimeIcon;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(TimeIcon) g_TimeIcon;
extern REF(const char) g_TimeIconPart;
extern char TimeIcon_vtable[];
#ifdef __cplusplus
}
#endif

#endif
