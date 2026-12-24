#include "game/poem.h"

extern "C" Poem* g_Poem;
extern "C" void Poem_Close(void){ if (g_Poem) { g_Poem->done = 1; g_Poem = 0; } }
