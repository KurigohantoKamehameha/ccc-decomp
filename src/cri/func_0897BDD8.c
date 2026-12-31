#include "game/ref.h"
#include "game/addr.h"

struct Item
{
  int f[1];
};
struct Request
{
  char pad00[0xC];
  char work[0x9C];
  REF(struct Item) loader;
  int fAC;
  int binder;
  int state;
  char padB8[0x10];
  int lock[20];
  int size;
};
extern const char D_08A23DC0[];
extern int func_08984348(int *, int);
extern void func_08985F94(int);
extern void func_0897C8E0(struct Item *);
extern int func_0897C6C4(struct Item *) __attribute__((pure));
extern int func_0897C6F4(struct Item *) __attribute__((pure));
extern int func_0897C704(struct Item *) __attribute__((pure));
extern void func_089848EC(int, const char *);
extern int func_0897BFF4(struct Request *);
extern void func_0897BFD8(struct Request *, int);
extern void func_08976A88(int, void *);
extern void func_0897DFBC(int, void *);
extern void func_0897AF5C(struct Request *);
int func_0897BDD8(struct Request *request)
{
  int result;
  int retry;
  int finished;
  int state;
  if (request->state != 1)
  {
    return 2;
  }
  if (func_08984348(request->lock, 1) == 1)
  {
    func_08985F94(1);
    return 0;
  }
  state = 1;
  finished = 0;
  retry = 0;
  func_0897C8E0(request->loader);
  switch (func_0897C6C4(request->loader))
  {
    case 0:
      state = 0;
      result = 2;
      break;

    case 2:
      result = func_0897C6F4(request->loader) == 1;
      break;

    case 1:

    case 3:
      result = 0;
      break;

    case 4:
      finished = 1;
      result = 2;
      break;

    case 5:
      finished = 1;
      result = 2;
      break;

    case 6:
      state = 2;
      result = 2;
      break;

    case 7:
      state = 3;
      result = 2;
      break;

    default:
      func_089848EC(0, D_08A23DC0);
      state = 3;
      result = 2;
      break;

  }

  if (state == 3)
  {
    retry = func_0897BFF4(request);
    state = retry ? 1 : state;
  }
  if (state != 1)
  {
    request->size = func_0897C704(request->loader);
  }
  func_0897BFD8(request, state);
  if (finished != 0)
  {
    func_08976A88(request->binder, request->work);
  }
  else
    if (retry != 0)
  {
    func_0897DFBC(request->fAC, request->work);
  }
  else
    if (state != 1)
  {
    func_0897AF5C(request);
  }
  func_08984348(request->lock, 0);
  return result;
}
