#include "game/model.h"

struct E { int w[8]; int f20; };
struct T { int a; E* f4; int n8; };

extern "C" void Model_SetUvAnim(Model*, E*);
extern "C" int UvAnimPak_Play(T* t, Model* x, int id, float f){ E* e = 0; if (t) { int i; for (i = 0; i < t->n8; i++) { E* q = &t->f4[i]; if (q->f20 == id) { e = q; break; } } } x->uvTime = f; Model_SetUvAnim(x, e); return 1; }
