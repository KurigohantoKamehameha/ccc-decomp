struct V { int a; int b; bool f; };
struct S { char pad[0x110]; char m[0x14]; int a; int b; };
extern "C" void DungeonSelect_SetParam(void *, struct V *);
extern "C" void func_088CA4DC(struct S *s){ struct V t; t.a = s->a; t.b = s->b; t.f = true; DungeonSelect_SetParam(s->m, &t); }
