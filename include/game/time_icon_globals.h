#ifndef GAME_TIME_ICON_GLOBALS_H
#define GAME_TIME_ICON_GLOBALS_H

typedef struct TimeIcon TimeIcon;

#ifdef __cplusplus
extern "C" {
#endif
extern TimeIcon *g_TimeIcon;
extern const char *g_TimeIconPart;
extern char TimeIcon_vtable[];
#ifdef __cplusplus
}
#endif

#endif
