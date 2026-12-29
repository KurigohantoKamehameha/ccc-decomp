#ifndef GAME_HUNTING_HUD_GLOBALS_H
#define GAME_HUNTING_HUD_GLOBALS_H

typedef struct HuntingHud HuntingHud;

#ifdef __cplusplus
extern "C" {
#endif
extern HuntingHud *g_HuntingHud;
extern int g_HuntingAreas[];
extern int g_HuntingAreas2[];
extern char HuntingHud_vtable[];
#ifdef __cplusplus
}
#endif

#endif
