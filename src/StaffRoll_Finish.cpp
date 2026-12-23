struct V { unsigned char v; bool f; };
struct S { char pad[272]; char m[20]; unsigned char b; };
extern "C" void StaffRoll_SetParam(void *, struct V *);
extern "C" void StaffRoll_Finish(struct S *s){ struct V t; t.v = s->b; t.f = true; StaffRoll_SetParam(s->m, &t); }
