/* 0x0888F670 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" int memcmp(const void *, const void *, unsigned);
struct S { char pad[0x2BC]; char b[0x40]; };
extern "C" char *D_08A28C48;
extern "C" bool func_0888F670(struct S *s){ char *p = s->b; return memcmp(p + 16, D_08A28C48, 8) != 0; }
