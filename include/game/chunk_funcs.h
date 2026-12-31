#ifndef GAME_CHUNK_FUNCS_H
#define GAME_CHUNK_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
const void *Chunk_Find(void *block, Addr id);
#ifdef __cplusplus
}
#endif

#endif
