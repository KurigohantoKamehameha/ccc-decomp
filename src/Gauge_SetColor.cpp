struct S { char pad[0x30]; int v; };
extern "C" void Gauge_SetColor(S* s, int x){ s->v = x; }
