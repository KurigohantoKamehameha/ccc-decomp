#include "game/ref.h"

struct Stdio
{
  REF(void) pool;
  char pad04[0x84];
  REF(void) writer;
  char pad8C[0x1F];
  signed char open;
};
extern const char D_08A24504[];
extern int func_08984A78(int, const char *, int);
extern void func_0897F4C4(struct Stdio *);
extern int func_0897FF2C(void *);
extern void func_0897F5F4(struct Stdio *, long long, long long, int, long long);
extern void func_0897F528(struct Stdio *);
extern void func_0897FEAC(void *);
extern void func_08984F9C(void *, void *);
static inline int isValid(struct Stdio *file)
{
  return file != 0;
}

int func_0897F3F8(struct Stdio *file)
{
  void *pool;
  if (!isValid(file))
  {
    func_08984A78(0, D_08A24504, -2);
    return -2;
  }
  func_0897F4C4(file);
  if (file->writer != 0)
  {
    if (0 != file->open)
    {
      if (func_0897FF2C(file->writer) != 0)
      {
        if (file->writer)
        {
          func_0897F5F4(file, 0LL, 0LL, 0, 0LL);
        }
        else
        {
          func_0897F5F4(file, 0LL, 0LL, 0, 0LL);
        }
      }
      func_0897F528(file);
    }
    func_0897FEAC(file->writer);
    file->writer = 0;
  }
  pool = file->pool;
  if (pool != 0)
    func_08984F9C(pool, file);
  return 0;
}
