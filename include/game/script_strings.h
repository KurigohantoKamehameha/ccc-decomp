#ifndef GAME_SCRIPT_STRINGS_H
#define GAME_SCRIPT_STRINGS_H

#include "game/libc_funcs.h"
#include "game/script_state.h"

// A macro, because more inline calls change the code of the largest functions.
#define STRING_WORDS(size) ((((size) + 3) & ~3) / 4)

// The code after a string of this size (with its zero) and some more words.
#define AFTER_STRING(pc, size, words) ((int *)((char *)(pc) + (STRING_WORDS(size) * sizeof(int) + (words) * sizeof(int))))

// Strings stand in the code itself and are padded to whole words.
static inline void SkipString(Script *script)
{
    int *text = script->pc;
    int size = strlen((const char *)text) + 1;
    script->pc = text + STRING_WORDS(size);
}

// The same, but the position is read again to measure the string.
static inline void SkipStringReread(Script *script)
{
    int *text = script->pc;
    int size = strlen(script->str) + 1;
    script->pc = text + STRING_WORDS(size);
}

#endif
