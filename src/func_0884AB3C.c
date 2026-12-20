typedef struct E { int f0; char p4[0xC]; char m10[0x240 - 0x10]; char m240[0x264 - 0x240]; char m264[8]; char m26C[8]; char m274[0x6C0 - 0x274]; } E;
typedef struct P { E *e; void *f4; char p8[0x74 - 8]; void *f74; int f78; } P;
extern void FieldMap_ReleasePak(P *);
extern void func_088FAAE0(void *);
extern void func_088FB21C(void *);
extern void func_088FB404(void *);
extern void func_088FEE00(void *);
extern void func_089077D8(void *);
extern void func_0890A778(void *);
extern void func_0890ACB8(void *);
extern void File_Free(void *);
extern void func_0893A76C(void *, int);
extern int func_08961608(void);
void func_0884AB3C(P *p){ int i; if (p->f74) File_Free(p->f74);
 if (func_08961608() == p->f78) { for (i = 0; i < 5; i++) { E *e = &p->e[i]; func_088FB21C(e->m10); func_088FEE00(e->m10); func_088FB404(e->m10); e->f0 = 0; } if (p->f4) { func_0893A76C(p->f4, 3); p->f4 = 0; } }
 else { for (i = 0; i < 5; i++) { E *e = &p->e[i]; func_0890ACB8(e->m240); func_0890A778(e->m274); func_089077D8(e->m26C); func_088FAAE0(e->m264); func_088FB21C(e->m10); func_088FEE00(e->m10); func_088FB404(e->m10); e->f0 = 0; } if (p->f4) { func_0893A76C(p->f4, 3); p->f4 = 0; } FieldMap_ReleasePak(p); } }
