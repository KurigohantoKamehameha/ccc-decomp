/* 0x088A3D70 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { char pad[0x10]; };
struct S { E e[9]; int f90[9]; int fB4[9]; void *fD8[9]; int fFC; };
extern "C" void func_088A3D24(void *); extern "C" void func_08988594(void *, int, int, void (*)(void *)); extern "C" char D_2580001[];
extern "C" S *func_088A3D70(S *s){ func_08988594(s, 9, 0x10, func_088A3D24); s->fFC = 0; for (int i = 0; i < 9; i++) { s->f90[i] = 9; s->fB4[i] = 0xC; s->fD8[i] = D_2580001; } return s; }
