/* 0x0893A7B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" {

typedef struct TT TT;
typedef struct T T;
struct TT
{
  int a;
  int b;
};
struct T
{
  char pad[8];
  char *p8;
  char *pC;
  int z10;
  int z14;
  char p2[0x44 - 0x18];
  char *base;
  char p3[0xD4 - 0x48];
  struct T *self;
};
extern int func_0893A7B8(struct T *s, struct TT *t)
{
  int *new_var2;
  volatile unsigned long new_var5;
  struct T *new_var3;
  struct T *new_var;
  struct T *new_var4;
  int new_var6;
  s->self = s;
  new_var = s;
  new_var->base = (char *) t;
  new_var2 = &t->a;
  new_var5 = 0;
  new_var3 = new_var;
  new_var6 = *new_var2;
  new_var3->p8 = new_var3->base - (-new_var6);
  new_var4 = new_var3;
  new_var4->pC = new_var->base + t->b;
  new_var->z14 = (new_var5, new_var5);
  new_var3->z10 = new_var5;
  return 1;
}

}

