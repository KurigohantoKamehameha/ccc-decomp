struct S { int a8[0x20]; int f80; int pad84; int n88; int a8C[32]; };
extern "C" void Model_ClearMotions(S* s){ int i; s->n88 = 0; for (i = 0; i < 32; i++) s->a8C[i] = 0; }
