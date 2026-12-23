#include "game/color_anim.h"

struct K { float f0; float f4; };

extern "C" float ColorAnim_GetLength(ColorAnim* r){ K* k = ((K *)r->data); if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }
