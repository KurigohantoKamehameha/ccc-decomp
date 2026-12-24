#include "game/color_anim.h"

struct K { float frameCount; float frameTime; };

extern "C" float ColorAnim_GetLength(ColorAnim* r){ K* k = ((K *)r->data); if (!k) return 0.0f; return (k->frameCount - 1.0f) * k->frameTime; }
