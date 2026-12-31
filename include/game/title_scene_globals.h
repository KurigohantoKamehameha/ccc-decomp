#ifndef GAME_TITLE_SCENE_GLOBALS_H
#define GAME_TITLE_SCENE_GLOBALS_H

#include "game/ref.h"

typedef struct TitleScene TitleScene;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(TitleScene) g_TitleScene;
extern char TitleScene_vtable[];
#ifdef __cplusplus
}
#endif

#endif
