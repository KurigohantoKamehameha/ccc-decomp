/* 0x088CDDE0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x34]; char f34; char pad35[0x44 - 0x35]; virtual ~B(); };
struct P2 { int a; int b; };
struct S { char pad[0x1AC]; B *f1AC; };
extern "C" void func_08817A90(void); extern "C" void func_08817970(void);
extern "C" void func_088B69F4(void *); extern "C" void func_0880555C(void *);
extern "C" P2 D_08B65658; extern "C" void *D_08A29AA0; extern "C" void func_08911DD8(void *, int);
extern "C" void func_088CDAA8(S *); extern "C" void func_088F06EC(int); extern "C" void func_088E5754(int); extern "C" void func_088E46E4(int);
extern "C" char D_089BCDC0[1]; extern "C" void func_089A48C0(void *, void *, int);
extern "C" void func_088CDDE0(S *s){ if (s->f1AC) s->f1AC->f34 = 1; if (s->f1AC) { delete s->f1AC; s->f1AC = 0; } func_08817A90(); func_08817970(); func_088B69F4((char *)s + 0xB0); func_088B69F4((char *)s + 0x50);
 func_0880555C(&D_08B65658); D_08B65658.a = 0; D_08B65658.b = 0; func_0880555C(&D_08B65658);
 func_08911DD8(D_08A29AA0, 4); func_08911DD8(D_08A29AA0, 0x58); func_088CDAA8(s);
 func_088F06EC(0x299); func_088E5754(0x442); func_088E46E4(0x445); func_088E46E4(0x442);
 func_089A48C0((char *)s + 0x110, D_089BCDC0, 0); }
