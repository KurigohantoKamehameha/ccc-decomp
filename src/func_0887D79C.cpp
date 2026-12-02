/* 0x0887D79C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { int f0; int f4; int f8; };
struct S { char pad[0x1224]; T t; char p[0x1304 - 0x1224 - sizeof(T)]; int f1304; int f1308; };
extern "C" int func_088846D4(S *, int, int, int);
extern "C" int func_0887D79C(S *s){ if (s->f1308 == 1) { T *t = &s->t; return func_088846D4(s, t->f0, s->f1304, t->f8); } return 0; }
