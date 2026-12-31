#include "game/ref.h"
#include "game/addr.h"

struct Info
{
  int f00;
  int f04;
  int f08;
  int size;
  unsigned id;
  int f14;
};
struct Item
{
  int f00;
  short remaining;
  short index;
  int state;
  int loader;
};
struct Cursor
{
  int f00;
  unsigned buffer;
  int next;
};
struct Group
{
  int f00;
  int binder;
  char pad08[0x22C];
  int count;
  int f238;
  REF(struct Info) infos;
  int f240;
  int index;
  struct Cursor cursor;
  int f254;
  int f258;
  int f25C;
  int f260;
  int f264;
  long long limit;
  int f270;
};
extern struct Item *func_08977750(void);
extern void func_08977894(struct Group *, struct Cursor *);
extern int func_08977A78(struct Group *, struct Info *);
extern void func_08977940(char *, unsigned);
extern void func_0897C43C(Addr, int);
extern void func_0897C430(Addr, int);
extern int func_0897C4D0(int, int);
extern void func_0897C538(Addr, long long);
extern void func_0897C5C4(int, int);
extern long long func_0897750C(long long);
extern int func_0897AF9C(int, int, const char *, long long, long long, Addr, long long);
extern void func_08977A9C(struct Group *, struct Item *);
extern void func_089777E0(struct Item *, int);
int func_08977B2C(struct Group *group)
{
  char name[0x100];
  struct Item *item;
  struct Info *info;
  int remaining;
  int started = 0;
  struct Cursor *cursor;
  while (group->index < group->count)
  {
    item = func_08977750();
    if (item == 0)
    {
      break;
    }
    info = &group->infos[group->index];
    cursor = &group->cursor;
    func_08977894(group, cursor);
    if (func_08977A78(group, info) != 0)
    {
      remaining = group->cursor.next - group->index;
      func_08977940(name, info->id & 0x3FFFFFFF);
      if (remaining >= 2)
      {
        func_0897C43C(item->loader, 1);
        func_0897C430(item->loader, 0);
      }
      else
      {
        func_0897C43C(item->loader, 0);
        func_0897C430(item->loader, 1);
      }
      func_0897C4D0(item->loader, group->f264);
      if (((int *) (&group->limit))[0] | ((int *) (&group->limit))[1])
      {
        func_0897C538(item->loader, group->limit);
      }
      func_0897C5C4(item->loader, group->f270);
      if (func_0897AF9C(item->loader, group->binder, name, 0, cursor->buffer, info->size, func_0897750C(cursor->buffer)) != 0)
      {
        break;
      }
      item->state = 1;
      item->remaining = remaining;
      item->index = group->index;
      started++;
      func_08977A9C(group, item);
    }
    else
    {
      info->id |= 0x40000000;
      func_089777E0(item, 0);
    }
    group->index = cursor->next;
  }

  return started;
}
