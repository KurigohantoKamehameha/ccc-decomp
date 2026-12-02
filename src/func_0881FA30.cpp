/* 0x0881FA30 — matches SNC 1.2.7503.0 -O2 CPP. */
struct Q { int v[4]; };
struct S { char pad[0x630]; int m; };
extern "C" void func_0882025C(S *, Q *); extern "C" int func_08809BA8(S *); extern "C" void func_08810BB4(void *, int, Q *, int);
extern "C" void func_0881FA30(S *s, int b){ Q q; int *m = &s->m; func_0882025C(s, &q); func_08810BB4(m, b, &q, func_08809BA8(s)); }
