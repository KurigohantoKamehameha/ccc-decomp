#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
typedef struct S S;
extern char D_08A22AA4[UNSIZED];
extern char D_08A22ABC[UNSIZED];
extern char D_08A22AF4[UNSIZED];
void *memset(void *, int, UAddr);
int func_08985054(void *);
void func_089848EC(int, const char *);
struct S
{
  REF(void) f0;
  int f4;
  int f8;
};
struct S *crifsdecomplayla_Create(struct S *s, unsigned int n)
{
  int bad = n < 300;
  struct S **new_var2;
  if (bad)
  {
    func_089848EC(0, D_08A22AF4);
    return 0;
  }
  memset(s, 0, n);
  new_var2 = &s;
  s = *new_var2;
  s->f0 = D_08A22AA4;
  (*new_var2)->f4 = func_08985054(&(*new_var2)->f8);
  if ((*new_var2)->f4 == 0)
  {
    func_089848EC(0, D_08A22ABC);
    return 0;
  }
  return *new_var2;
}
