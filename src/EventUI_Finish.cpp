struct V { bool f; unsigned char v; };
struct S { char pad[176]; char m[21]; unsigned char b; };
extern "C" void EventUI_SetParam(void *, struct V *);
extern "C" void EventUI_Finish(struct S *s){ struct V t; t.v = s->b; t.f = true; EventUI_SetParam(s->m, &t); }
