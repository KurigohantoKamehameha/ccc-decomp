#include "game/scroll_bar.h"

extern "C" void ScrollBar_SetPriority(ScrollBar* s, int x){ s->current.priority = x; }
