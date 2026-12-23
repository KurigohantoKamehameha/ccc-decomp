#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "game/types.h"
#include "game/script_state.h"

#define SCRIPT_SUBOP(s) ((*(s)->pc >> 8) & 0xFF)

Script *Script_Init(Script *s);
int Script_LoadFile(Script *s, const char *path);
int Script_Arg(Script *s, int v);

#endif
