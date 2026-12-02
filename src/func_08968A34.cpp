/* 0x08968A34 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct T T;
struct T
{
  char pad[0x200];
  unsigned char b;
};
extern struct T *func_08967710(void);
extern void func_08968A34(unsigned char a)
{
  unsigned short new_var2;
  struct T *t = func_08967710();
  unsigned char new_var;
  new_var = a;
  if (t)
  {
    new_var2 = new_var;
    t->b = new_var2;
  }
}

}

