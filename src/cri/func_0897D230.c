/* 0x0897D230 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fpsp-store-order. */
struct Obj; struct VT { int f0; long long (*f4)(struct Obj*, int, long long, int, long long); void (*f8)(struct Obj*, int, int, int*); int (*fC)(struct Obj*); }; struct Obj { struct VT* vt; };
struct S { char p0[8]; struct Obj* f8; int fC; char p1[4]; int f14; char p2[0x30 - 0x18]; long long f30; char p3[0x48 - 0x38]; int f48; char p4[0x54 - 0x4C]; int f54; int f58; int f5C; int f60; };
extern char D_08A23F94[1], D_08A23FC4[1], D_08A24000[1]; void func_089848EC(int, const char*);
int func_0897D230(struct S* s){
 int n, r; const char* msg;
 if (s->f8->vt->fC(s->f8) == 0x81 && s->f30 > 0) n = s->f30;
 else s->f8->vt->f8(s->f8, s->f60, s->f48, &n);
 if (n <= 0) { func_089848EC(0, D_08A23F94); s->f14 = 6; s->fC = 7; return 0; }
 if (s->f5C < n) { func_089848EC(0, D_08A23FC4); s->f14 = 6; s->fC = 7; return 0; }
 r = s->f8->vt->f4(s->f8, s->f60, s->f54, s->f60, n);
 if (r != n) { func_089848EC(0, D_08A24000); s->f14 = 6; s->fC = 7; return 0; }
 s->fC = 6; s->f58 = r;
 return 0; }
