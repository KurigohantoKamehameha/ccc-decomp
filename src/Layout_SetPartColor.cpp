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
extern void Mob_SetPartColor(void *, int, int);
extern void Layout_SetPartColor(struct S *s, int a, int b)
{
  int *new_var;
  struct T *t = s->t;
  if (t)
  {
    new_var = &b;
    Mob_SetPartColor(t->p, a, *new_var);
  }
}

}
