struct S { unsigned char index, type, components; int color; int position[1]; };
extern "C" void func_089970DC(int, int, int);
extern "C" void func_089970A0(int, int, int, int*);
extern "C" void Gfx_SetLight(S* s){ func_089970DC(s->index, 1, s->color); func_089970DC(s->index, 2, s->color); func_089970DC(s->index, 4, s->color); func_089970A0(s->index, s->type, s->components, s->position); }
