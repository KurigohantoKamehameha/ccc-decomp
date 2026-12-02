/* 0x08834D7C — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct C C;
typedef struct B B;
typedef struct S S;
struct C
{
  char pad[0x8];
  int a[1];
};
struct B
{
  char pad[0x44];
  struct C *c;
};
struct S
{
  char pad[0xE0];
  struct B *b;
};
extern void func_0893A894(struct B *, int);
extern void func_08834D7C(struct S *s, int i)
{
  int *new_var;
  func_0893A894(s->b, (new_var = s->b->c->a)[i]);
}

}

