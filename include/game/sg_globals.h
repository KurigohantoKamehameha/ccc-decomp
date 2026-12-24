#ifndef GAME_SG_GLOBALS_H
#define GAME_SG_GLOBALS_H

#include "game/sg_files.h"

typedef struct Sg Sg;

#ifdef __cplusplus
extern "C" {
#endif
extern Sg *g_Sg;
extern SgFiles g_SgFiles;
extern const char *D_089B9518[9][2];
extern char Sg_vtable[];
#ifdef __cplusplus
}
#endif

#endif
