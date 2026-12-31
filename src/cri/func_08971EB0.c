#include "game/addr.h"
extern int func_08978794(int, int *, int *);
extern int func_089788F4(Addr, int, int *);
extern int func_089706F8(Addr, int *, int *, unsigned *);
extern void func_0896FA58(int);
extern int func_0897C448(Addr, int *);
extern void func_089789F0(Addr, int, long long *);
extern void func_0897C424(Addr, int);
extern void func_0897B06C(int, int, int, long long, long long, int, long long);
extern void func_0897AC98(Addr);
long long func_08971EB0(int id)
{
  int binder;
  int handle;
  int status;
  int loader;
  int buffer;
  unsigned error;
  long long size;
  int result;
  size = -1;
  loader = 0;
  if (func_08978794(id, &binder, &handle) != 0)
  {
    return -1;
  }
  result = func_089788F4(handle, id, &status);
  if ((status != 1) || (result != 0))
  {
    return -1;
  }
  func_089706F8(id, &loader, &handle, &error);
  if ((error != 0) || (loader == 0))
  {
    return -1;
  }
  func_0896FA58(loader);
  if ((func_0897C448(loader, &buffer) == 0) && (buffer != 0))
  {
    func_089789F0(handle, buffer, &size);
  }
  else
  {
    size = -1;
  }
  func_0897C424(loader, 1);
  func_0897B06C(loader, buffer, id, 0, 0, 0, 0);
  func_0896FA58(loader);
  func_0897AC98(loader);
  return size;
}
