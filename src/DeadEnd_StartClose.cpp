struct V { unsigned char v; unsigned char f; };
struct S { char pad[160]; char m[21]; unsigned char b; };
extern "C" void DeadEnd_SetParam(void *, struct V *);
extern "C" void DeadEnd_StartClose(struct S *s){ struct V t; t.v = 0; t.f = s->b; DeadEnd_SetParam(s->m, &t); }
