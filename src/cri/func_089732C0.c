#include "game/ref.h"
#include "game/addr.h"

struct Key
{
  int kind;
  REF(const char) path;
  int f8;
  int fC;
};
extern int func_0896FE88(const char *, int *);
extern int func_08972014(const char *) __attribute__((pure));
extern int func_08974404(Addr);
extern int func_0897313C(Addr, struct Key *, Addr);
extern int func_08973284(int, int, int);
extern int func_08973368(int, int, int);
int func_089732C0(int binder, const char *path, int out)
{
  struct Key key;
  int id;
  int index;
  if (func_0896FE88(path, &id) != 0)
  {
    return func_08973368(binder, id, out);
  }
  index = func_08972014(path);
  if (index >= 0)
  {
    return func_08973284(binder, index, out);
  }
  index = 2;
  key.kind = index;
  key.path = path;
  return func_0897313C(func_08974404(binder), &key, out);
}
