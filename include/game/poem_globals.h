#ifndef GAME_POEM_GLOBALS_H
#define GAME_POEM_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct Poem Poem;
typedef struct PoemTask PoemTask;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(PoemTask) g_Poem;
extern REF(Poem) g_PoemCurrent;
extern AssetBuffer g_PoemPos;
extern char g_PoemSequences[];
extern char D_089BD554[];
extern char D_089BD56C[];
extern char Poem_ifaceVtable[];
extern char Poem_vtable[];
#ifdef __cplusplus
}
#endif

#endif
