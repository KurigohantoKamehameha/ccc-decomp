struct S { int a8[0x20]; int f80; int pad84; int n88; int a8C[32]; };
extern "C" void Model_RemoveMotion(S* s, int v){ int i; for (i = 0; i < 32; i++) { if (s->a8C[i] == v) { s->a8C[i] = 0; if (s->f80 == v) s->f80 = 0; s->n88--; return; } } }
