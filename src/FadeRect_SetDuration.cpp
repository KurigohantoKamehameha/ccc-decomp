#include "game/fade_rect.h"

extern "C" void FadeRect_SetDuration(FadeRect* s, int x){ s->layer = x; }
