#include "game/model.h"

struct S { int a; int f4; };

extern "C" void Model_CreateInstanceData(Model*, int);
extern "C" void Model_InitFrom(Model* t, S* s, unsigned int fl, unsigned char b){ t->tagged8 = 1; t->data = (void *)(s->f4); t->flags |= fl; Model_CreateInstanceData(t, b); }
