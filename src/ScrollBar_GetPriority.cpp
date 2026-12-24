#include "game/scroll_bar.h"

extern "C" int ScrollBar_GetPriority(ScrollBar* s){ return s->current.priority; }
