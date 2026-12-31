#ifndef GAME_FIELD_SCENE_GLOBALS_H
#define GAME_FIELD_SCENE_GLOBALS_H

#include "game/ref.h"

typedef struct FieldScene FieldScene;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(FieldScene) g_FieldScene;
extern char FieldScene_vtable[];
#ifdef __cplusplus
}
#endif

#endif
