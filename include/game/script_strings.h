#ifndef GAME_SCRIPT_STRINGS_H
#define GAME_SCRIPT_STRINGS_H

#include "game/libc_funcs.h"
#include "game/script_state.h"

// Strings stand in the code itself and are padded to whole words.
static inline void SkipString(Script *script)
{
    int *text = script->pc;
    int size = strlen((const char *)text) + 1;
    script->pc = text + ((size + 3) & ~3) / 4;
}

// The same, but the position is read again to measure the string.
static inline void SkipStringReread(Script *script)
{
    int *text = script->pc;
    int size = strlen(script->str) + 1;
    script->pc = text + ((size + 3) & ~3) / 4;
}

#endif
