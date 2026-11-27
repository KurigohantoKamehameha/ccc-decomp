/* 0x0880A0E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x3F0]; int x; };
extern "C" void func_088FCF98(void *, int, void *);
extern "C" void *memcpy(void *, const void *, unsigned);
extern "C" int func_0880A0E8(struct S *s, int a, void *dst){ char buf[0x40]; func_088FCF98(&s->x, a, buf); memcpy(dst, buf, 0x40); return 1; }
