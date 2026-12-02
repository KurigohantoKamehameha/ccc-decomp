struct Ent { int a, b, c; void *fC; };
struct C { char pad[0x18]; int n; };
struct S { unsigned f0; C *f4; char pad[0x204 - 8]; Ent *f204; };
extern "C" void Mem_Free(void *);
extern "C" void func_0890298C(S *s){ if (s->f204) { if (s->f4) { for (int i = 0; i < s->f4->n; i++) { if (s->f204[i].fC) { Mem_Free(s->f204[i].fC); s->f204[i].fC = 0; } } } s->f0 &= ~0x200; } }
