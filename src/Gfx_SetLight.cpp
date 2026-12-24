#include "game/gfx_light.h"

extern "C" void func_089970DC(int, int, int);
extern "C" void func_089970A0(int, int, int, int*);
extern "C" void Gfx_SetLight(GfxLight* s){ func_089970DC(s->index, 1, s->color); func_089970DC(s->index, 2, s->color); func_089970DC(s->index, 4, s->color); func_089970A0(s->index, s->type, s->components, ((int *)&s->x)); }
