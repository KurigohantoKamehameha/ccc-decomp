#ifndef GAME_SG_GLOBALS_H
#define GAME_SG_GLOBALS_H

#include "game/ref.h"
#include "game/sg_files.h"

typedef struct Sg Sg;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Sg) g_Sg;
extern SgFiles g_SgFiles;
extern REF(const char) g_SgListParts[9][2];
extern char Sg_vtable[];
#ifdef __cplusplus
}
#endif

#endif
