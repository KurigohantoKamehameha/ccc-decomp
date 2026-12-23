struct S { char pad[0x88]; int a[16]; int n; };
extern "C" int Actor_HasHitId(struct S *s, int v){ for (int i = 0; i < 16; i++) if (s->a[i] == v) return 1; return 0; }
