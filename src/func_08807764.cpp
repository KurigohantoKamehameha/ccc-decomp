/* 0x08807764 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct T T;
typedef struct H H;
struct T
{
  char pad[0x92C];
  int a;
  int b;
};
struct H
{
  char pad[0xC];
  struct T *t;
  int a;
  int b;
};
extern struct H D_08B5D290;
extern void func_08807764(struct T *t)
{
  if (!t)
  {
    D_08B5D290.t = 0;
    D_08B5D290.a = 0;
 do { D_08B5D290.b = 0; } while (0);
    return;
  }
  D_08B5D290.t = t;
  D_08B5D290.a = t->a;
  D_08B5D290.b = t->b;
}

}

