/* 0x088B79F0 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct T T;
typedef struct S S;
struct T
{
  int x;
  void *p;
};
struct S
{
  struct T *t;
};
extern void func_088E529C(void *, int, int);
extern void func_088B79F0(struct S *s, int a, int b)
{
  int *new_var;
  struct T *t = s->t;
  if (t)
  {
    new_var = &b;
    func_088E529C(t->p, a, *new_var);
  }
}

}

