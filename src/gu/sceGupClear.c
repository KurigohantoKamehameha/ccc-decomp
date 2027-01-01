#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx
{
  REF(unsigned) start;
  REF(unsigned) stall;
  REF(unsigned) current;
  char pad0[0x9C - 12];
  int f9C;
  int fA0;
  int fA4;
  int fA8;
  int sx0;
  int sy0;
  int sx1;
  int sy1;
  int fBC;
  int fC0;
  int fC4;
  int fC8;
  unsigned fCC;
  unsigned fD0;
  int fD4;
} GuCtx;
typedef struct 
{
  unsigned color;
  short x;
  short y;
  short z;
} V;
inline static void sc(GuCtx *c, UAddr cmd)
{
  *(c->current++) = cmd;
}

inline static void s2(GuCtx *c, int cmd, int a)
{
  *(c->current++) = (cmd << 24) | a;
}

inline static void sa(GuCtx *c, unsigned op, UAddr a)
{
  sc(c, 0x10000000 | (((a >> 24) & 15) << 16));
  sc(c, op | (a & 0xFFFFFF));
}

inline static void *mem(GuCtx *c, int n)
{
  unsigned *p = c->current;
  unsigned *q = (unsigned *) ((((char *) p) + n) + 8);
  p[0] = 0x10000000 | (((((UAddr) q) >> 24) & 15) << 16);
  p[1] = 0x08000000 | (((UAddr) q) & 0xFFFFFF);
  c->current = q;
  return p + 2;
}

inline static unsigned col(int m, unsigned v, unsigned s)
{
  if (m == 3)
    v |= s << 24;
  else
    if (m == 1)
    v |= s << 31;
  else
    if (m == 2)
    v |= s << 28;
  return v;
}

inline static void draw(GuCtx *c, int a, int b, int d, int prim, int n, V *v)
{
  sc(c, 0xD3000001 | (((d << 10) | (b << 9)) | (a << 8)));
  sc(c, 0x1280011C);
  if (v)
    sa(c, 0x01000000, (UAddr) v);
  s2(c, 4, (prim << 16) | n);
  sc(c, 0xD3000000);
}

inline static void slow(GuCtx *c, int a, int b, int d)
{
  int x = c->sx0;
  int y = c->sy0;
  int w = (c->sx1 - x) + 1;
  int h = (c->sy1 - y) + 1;
  int m = c->f9C;
  unsigned st = c->fD0;
  unsigned k = c->fCC;
  int z = c->fD4;
  k = col(m, k, st);
  V *v;
  v = (V *)mem(c, 24);
  v[0].color = k;
  v[0].x = x;
  v[0].y = y;
  v[0].z = z;
  v[1].color = k;
  v[1].x = x + w;
  v[1].y = y + h;
  v[1].z = z;
  draw(c, a, b, d, 6, 2, v);
}

void sceGupClear(GuCtx *c, int flags)
{
  int a = flags & 1;
  int b = (flags >> 1) & 1;
  int d = (flags >> 2) & 1;
  if (flags & 0x10)
  {
    int m = c->f9C;
    unsigned st = c->fD0;
    unsigned z = c->fD4;
    unsigned k = col(m, c->fCC, st);
    V *v;
    int n;
    int i;
    if (c->f9C == 3)
    {
      n = 32;
      v = (V *)mem(c, 32 * 12);
      for (i = 0; i < 32; i++)
      {
        int q = i / 2;
        int r = i % 2;
        v[i].x = (q + r) * 32;
        v[i].y = r * 272;
        v[i].color = k;
        v[i].z = z;
      }
    }
    else
    {
      v = (V *)mem(c, 16 * 12);
      n = 16;
      for (i = 0; i < 16; i++)
      {
        int q = i / 2;
        int r = i % 2;
        v[i].color = k;
        v[i].x = (q + r) * 64;
        v[i].y = r * 272;
        v[i].z = z;
      }
    }
    v++;
    v--;
    draw(c, a, b, d, 6, n, v);
  }
  else
  {
    slow(c, a, b, d);
  }
}
