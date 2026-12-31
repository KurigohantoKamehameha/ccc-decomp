#ifndef GAME_IF_MODEL_GLOBALS_H
#define GAME_IF_MODEL_GLOBALS_H

#include "game/ref.h"

typedef struct IfModel IfModel;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(IfModel) g_IfModel;
extern REF(char) g_IfModelNames[];
extern char IfModel_vtable[];
#ifdef __cplusplus
}
#endif

#endif
