/* 0x08974858 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A22518[1]; struct E { unsigned a, b; }; struct S { struct E e[0x1A0/8]; unsigned f1A0; }; unsigned func_08974748(struct S*, int, const char*, unsigned, int);
void func_08974858(struct S* s, int i, int a){ struct E* e = &s->e[i]; unsigned r = func_08974748(s, a, D_08A22518, s->f1A0, 0); e[1].a = r; e[1].b = (r + s->f1A0 - 1) / s->f1A0 * s->f1A0; }
