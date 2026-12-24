#include "game/scroll_bar.h"

extern "C" void ScrollBar_ToEnd(ScrollBar* p0){ p0->current.offset = p0->current.maxOffset; }
