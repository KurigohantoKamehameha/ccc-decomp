#include "game/uv_anim_data.h"
struct K { float f0; float f4; };

extern "C" float UvAnimData_GetLength(UvAnimData* c){ K* k = ((K *)c->data); if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }
