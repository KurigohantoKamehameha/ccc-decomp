struct V { int v; bool f; };
struct S { char pad[0xB0]; char m[0x14]; int b; };
extern "C" void SvtSelect_SetParam(void *, struct V *);
extern "C" void SvtSelect_Finish(struct S *s){ struct V t; t.v = s->b; t.f = true; SvtSelect_SetParam(s->m, &t); }
