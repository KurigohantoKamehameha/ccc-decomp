extern "C" {

#include "game/actor.h"

typedef struct H H;
struct H
{
  char pad[0xC];
  Actor *t;
  int a;
  int b;
};
extern struct H D_08B5D290;
extern void func_08807764(Actor *t)
{
  if (!t)
  {
    D_08B5D290.t = 0;
    D_08B5D290.a = 0;
 do { D_08B5D290.b = 0; } while (0);
    return;
  }
  D_08B5D290.t = t;
  D_08B5D290.a = (int)t->f92C;
  D_08B5D290.b = (int)t->leader;
}

}
