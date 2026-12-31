#include "game/ref.h"
#include "game/addr.h"

struct Config
{
  int f00;
  int f04;
  int f08;
};
extern REF(void) D_08AF14E4;
extern REF(void) D_08AF14E8;
extern int D_08AF14EC;
extern char D_08A2386C[];
extern char D_08A23878[];
extern int func_0897A608(struct Config *, int *);
extern int func_08984BB0(int, int);
extern void *func_08984BEC(int, int, Addr, int);
extern int func_08984A78(int, char *, int);
extern void *memset(void *, int, UAddr);
int func_0897A7CC(struct Config *config, Addr buf, int size)
{
  struct Config copy;
  int r;
  int n;
  int w;
  int cur;
  struct Config *p = config;
  size++;
  size--;
  copy.f00 = config->f00;
  copy.f04 = config->f04;
  copy.f08 = config->f08;
  config = &copy;
  if (size < 0)
  {
    func_08984A78(0, D_08A23878, -2);
    return -2;
  }
  if ((func_0897A608(config, &n) != 0) || (size < n))
  {
    func_08984A78(0, D_08A2386C, -3);
    return -3;
  }
  if (size == 0)
  {
    return 0;
  }
  memset((void *) buf, 0, size);
  w = (((copy.f08 + 7) / 8) * 8) + 0x140;
  cur = (int) buf;
  if (config->f00 > 0)
  {
    n = func_08984BB0(w, config->f00);
    D_08AF14E4 = (void *) func_08984BEC(w, config->f00, cur, size);
    if (D_08AF14E4 == 0)
    {
      return -1;
    }
    cur += n;
    size -= n;
  }
  if (config->f04 > 0)
  {
    n = func_08984BB0(w, config->f04);
    r = -1;
    D_08AF14E8 = (void *) func_08984BEC(w, config->f04, cur, size);
    if (D_08AF14E8 == 0)
    {
      return -1;
    }
  }
  D_08AF14EC = config->f08;
  return 0;
}
