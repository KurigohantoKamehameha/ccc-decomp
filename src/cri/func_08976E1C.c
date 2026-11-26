/* 0x08976E1C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fpsp-store-order. */
struct C { void* f0; void* f4; void* f8; void* fC; void* f10; void* f14; void* f18; int f1C, f20, f24, f28, f2C, f30; };
struct S { char p0[0x64]; int f64; int f68; char p1[0x74 - 0x6C]; int f74, f78, f7C, f80, f84, f88; void* f8C; char f90[0xD8 - 0x90]; int fD8; char fDC[0x20]; };
void* criCond_Create(void*, int); void func_089844F0(void*, int, int); int func_089853F4(int, int, struct C*);
void func_08977214(void); void func_08977230(void); void func_0897724C(void);
int func_08976E1C(struct S* s, int a, int b){
 struct C c;
 if (s->f64 == 0) return 1;
 s->f8C = criCond_Create(s->f90, 0x48);
 if (s->f8C == 0) return 0;
 c.f0 = func_08977214; c.f10 = func_0897724C; c.fC = s->f8C; c.f1C = s->f7C; c.f20 = s->f80; c.f24 = s->f84; c.f28 = s->f88; c.f14 = s->f8C; c.f8 = func_08977230; c.f18 = 0; c.f2C = 0; c.f30 = 0; c.f4 = s;
 func_089844F0(s->fDC, 0x20, s->f68);
 c.f18 = s->fDC; c.f2C = s->f74; c.f30 = s->f78;
 s->fD8 = func_089853F4(a, b, &c);
 return s->fD8 != 0; }
