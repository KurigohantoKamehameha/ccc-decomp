/* 0x08806F90 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" {

typedef struct P P;
struct P
{
  int a;
  int b;
  int c;
  int d;
  int e;
  int f;
  int g;
};
extern void func_08806F90(struct P *p)
{
  volatile unsigned int new_var;
  unsigned long new_var2;
  int new_var3;
  new_var2 = 10;
  new_var3 = 1;
  new_var = new_var3;
  p->a = 2;
  p->b = new_var3;
  p->c = 7;
  p->d = new_var2;
  p->e = 0;
  p->f = new_var;
  p->g = 0;
}

}

