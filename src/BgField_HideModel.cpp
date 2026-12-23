struct E { unsigned flags; char pad[0x6C0 - 4]; };
struct S { int a, b; E *e; };
extern "C" void BgField_HideModel(S *s, int i){ E *e = &s->e[i]; if (e && (e->flags & 1)) { e->flags &= ~1; e->flags |= 0x20; } }
