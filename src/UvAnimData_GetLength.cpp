#include "game/uv_anim_data.h"
struct K { float frameCount; float frameTime; };

extern "C" float UvAnimData_GetLength(UvAnimData* c){ K* k = ((K *)c->data); if (!k) return 0.0f; return (k->frameCount - 1.0f) * k->frameTime; }
