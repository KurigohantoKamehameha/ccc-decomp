struct V { unsigned char v; bool f; };
struct S { char pad[2140]; char m[20]; unsigned char b; };
extern "C" void OptionMenu_SetParam(void *, struct V *);
extern "C" void func_08894F54(struct S *s){ struct V t; t.v = s->b; t.f = true; OptionMenu_SetParam(s->m, &t); }
