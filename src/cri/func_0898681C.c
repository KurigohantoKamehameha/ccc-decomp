#include "game/ref.h"
#include "game/addr.h"

typedef struct I I;
typedef struct E E;
typedef struct T T;
struct I
{
  int f[6];
};
struct E
{
  int f0;
  char p[4];
  unsigned char b8;
  unsigned char b9;
  unsigned short hA;
  char q[4];
  struct I info;
};
struct T
{
  char p[0x1C];
  int f1C;
  char q[4];
  REF(char) f24;
  char r[6];
  unsigned short h2E;
  unsigned f30;
  REF(struct E) f34;
};
Addr func_0898681C(struct T *t, unsigned idx, int i)
{
  struct E *e = &t->f34[i];
  int r;
  if ((e->b9 != 0) && (idx < t->f30))
  {
    unsigned char *p = (((unsigned char *) t->f24) + (t->h2E * idx)) + e->hA;
    int v = (((p[0] << ((unsigned long) 24)) | (p[1] << 16)) | (p[2] << 8)) | p[3];
    r = 0;
    if (v != 0)
    {
      r = t->f1C + v;
    }
  }
  else
  {
    int x = 0;
    if (e->b8)
    {
      x = e->info.f[2];
    }
    r = x;
  }
  return r;
}
