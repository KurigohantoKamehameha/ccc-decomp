struct S { char pad[0x88]; int a[16]; int n; };
extern "C" void Actor_AddHitId(struct S *s, int v){ s->a[s->n] = v; s->n++; if (s->n == 16) s->n = 0; }
