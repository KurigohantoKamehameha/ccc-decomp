#ifndef GAME_DEMO_SCENE_GLOBALS_H
#define GAME_DEMO_SCENE_GLOBALS_H

#include "game/ref.h"

typedef struct DemoScene DemoScene;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DemoScene) g_DemoScene;
extern char DemoScene_vtable[];
#ifdef __cplusplus
}
#endif

#endif
