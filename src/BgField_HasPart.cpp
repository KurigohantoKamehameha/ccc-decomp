struct E { int a; int id; char pad[0x28]; };
struct V { char pad[0x150]; E *b; E *e; };
extern "C" E *BgField_PartsBegin(V *); extern "C" E *BgField_PartsEnd(V *);
extern "C" int BgField_HasPart(V *v, E *k){ if (v->e - v->b) { E *end; for (E *it = BgField_PartsBegin(v), *x = (end = BgField_PartsEnd(v), (E *)0); it != end; it++) { if (it && it->id == k->id) return 1; } } return 0; }
