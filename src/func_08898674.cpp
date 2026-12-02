/* 0x08898674 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" {

typedef struct B B;
struct B
{
  char pad[0x318];
  unsigned char b;
};
extern int func_08898674(struct B *s)
{
  struct B *new_var2;
  volatile unsigned char new_var;
  new_var2 = &(*s);
  new_var = (*new_var2).b;
  return new_var;
}

}

