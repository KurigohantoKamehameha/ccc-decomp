#ifndef GAME_BY_LANGUAGE_H
#define GAME_BY_LANGUAGE_H

// The port can also show the game in English, where some widths and places differ.
#ifdef CCC_PORT
#include "english.h"
#else
#define BY_LANGUAGE(japanese, english) (japanese)
#endif

#endif
