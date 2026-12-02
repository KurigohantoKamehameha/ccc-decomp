/* 0x0893F9D4 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct B B;
typedef struct S S;
struct B
{
  char pad[0x70];
  char v[12];
};
struct S
{
  struct B *b;
};
extern void memcpy_fast(void *, const void *, unsigned);
extern void *func_0893F9D4(struct S *s, void *dst)
{
  int new_var;
  new_var = 0x40;
  memcpy_fast(dst, (((char *) s->b) + new_var) + 0x30, 12);
  return dst;
}

}

