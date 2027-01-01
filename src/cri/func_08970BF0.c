#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Loader;
struct Item { int status, f04; int path[6]; int f20, binder; int f28, f2C, f30, f34; };
struct Work { int f00; char pad04[0x1C]; int list[0x70]; int f1E0, f1E4, f1E8, flags; REF(struct Item) item; };
struct Binder { char pad00[0x1C]; int status, f20; char pad24[0x18]; REF(struct Work) work; };
extern int D_08AF0D54;
extern const char D_08A21D90[UNSIZED], D_08A21D48[UNSIZED];
extern struct Binder *func_08974404(Addr);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern int func_0897AA30(REF(struct Loader) *);
extern int func_0896FAC4(struct Loader *, Addr, int *);
extern void func_0896FA58(struct Loader *);
extern void func_0897AC98(struct Loader *);
extern void func_08970988(struct Item *);
extern int func_08983CD4(void);
extern void func_08974B28(int *);
extern void func_08974914(int *, Addr, int);
extern void *func_08974BD8(int *, int, struct Work *);
extern void criCs_Enter(Addr);
extern void criCs_Leave(Addr);

int func_08970BF0(int id)
{
  struct Item *item;
  struct Work *work;
  int result;
  REF(struct Loader) loader;
  struct Binder *binder;
  binder = func_08974404(id);
  if (0 == binder)
  {
    func_08984A78(0, D_08A21D90, -2);
    return -2;
  }
  if (binder->status != 3)
    return -1;
  work = binder->work;
  item = work->item;
  if (0 == item)
    return -1;
  if (2 == item->status)
    return 0;
  if (func_08974404(item->binder) != 0)
  {
    item->f34 = 0;
    item->status = 2;
  }
  else
  {
    int *path = item->path;
    if (item->path[0] != 0)
    {
      loader = 0;
      if (0 != func_0897AA30(&loader))
        func_089848EC(0, D_08A21D48);
      if (loader != 0)
      {
        if (func_0896FAC4(loader, item->f20, path) != 0)
          func_0896FA58(loader);
        func_0897AC98(loader);
      }
    }
    item->status = 1;
    func_08970988(item);
    if (item->status == 6)
      return 0;
  }
  result = func_08983CD4();
  if (result != 1)
  {
    if (item->status == 2)
      return 0;
    work->flags |= 1;
    binder->f20 = 1;
    return 0;
  }
    func_08974B28(work->list);
  binder->f20 = result;
  work->f00 = 0;
  criCs_Enter(D_08AF0D54);
  func_08974914(work->list, work->f1E4, work->f1E8);
  criCs_Leave(D_08AF0D54);
  return func_08974BD8(work->list, work->f1E0, work) == 0 ? -1 : 0;
}
