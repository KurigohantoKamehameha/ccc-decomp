struct V { unsigned char v; bool f; };
struct S { char pad[160]; char m[20]; unsigned char b; };
extern "C" void DeadEnd_SetParam(void *, struct V *);
extern "C" void DeadEnd_Finish(struct S *s){ struct V t; t.v = s->b; t.f = true; DeadEnd_SetParam(s->m, &t); }
