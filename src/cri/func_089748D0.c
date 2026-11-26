/* 0x089748D0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

typedef struct E E;
typedef struct S S;
struct E
{
  int x;
  int y;
};
struct S
{
  char p[8];
  struct E e[1];
};
void func_089747E0(struct S *, int);
void func_089748D0(struct S *s, int i)
{
  struct E *new_var;
  new_var = &s->e[i];
  func_089747E0(s, (*new_var).x);
  s->e[(unsigned long long) i].x = (s->e[i].y = 0);
}

