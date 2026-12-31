#include "game/ref.h"
#include "game/addr.h"

extern int func_089707C4(int, void *, int *);
extern int func_08978788(void) __attribute__((pure));
extern void func_08979A94(Addr, int);
extern void func_08976310(void *, int, int, long long);
extern char func_089789F0(Addr, int, long long *);
struct Work
{
  int state;
  int f04;
  int buffer;
  int f0C;
  long long size;
  int f18;
  int f1C;
  int f20;
  int f24;
  int f28;
  int loader;
  int f30;
  int error;
};
struct Player
{
  char pad00[0x20];
  char timer[0x1D0];
  REF(struct Work) work;
};
struct Owner
{
  char pad00[0x3C];
  REF(struct Player) player;
};
int func_08970888(struct Owner *owner)
{
  struct Work *work;
  int result;
  int error;
  long long length;
  work = owner->player->work;
  if (work->state != 1)
  {
    return 0;
  }
  result = func_089707C4(work->loader, &work->buffer, &error);
  if (result == 2)
  {
    if (func_08978788() == 0)
    {
      func_08979A94(work->buffer, work->f20);
      work->state = 2;
    }
    else
    {
      work->state = 2;
    }
    func_08976310(owner->player->timer, work->f20, work->buffer, work->size);
    func_089789F0(work->f30, work->buffer, &length);
    work->f18 = (work->f1C = length);
  }
  else
    if (result == 3)
  {
    work->state = 6;
    work->error = error;
  }
  if (1 != work->state)
  {
    work->loader = 0;
    return 0;
  }
  return 1;
}
