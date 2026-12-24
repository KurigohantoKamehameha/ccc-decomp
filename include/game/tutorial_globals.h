#ifndef GAME_TUTORIAL_GLOBALS_H
#define GAME_TUTORIAL_GLOBALS_H

typedef struct Tutorial Tutorial;

#ifdef __cplusplus
extern "C" {
#endif
extern Tutorial *g_Tutorial;
extern const char *g_TutorialNames[];
extern char Tutorial_vtable[];
#ifdef __cplusplus
}
#endif

#endif
