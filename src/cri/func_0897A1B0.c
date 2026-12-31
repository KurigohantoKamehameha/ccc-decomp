#include "game/ref.h"
#include "game/addr.h"

#ifdef CCC_PORT
#include <stddef.h>
#else
typedef unsigned int size_t;
#endif
extern REF_FUNCTION(int, D_08AF149C, (void));
extern REF(char) D_08AF14A0;
extern char D_08AF14A4[];
extern const char D_08A2378C[], D_08A237B4[];
extern size_t strlen(const char *) __attribute__((pure));
extern void *memcpy(void *, const void *, size_t);
extern int func_089848EC(int, const char *);
extern void func_08974464(int);

int func_0897A1B0(int (*dnas)(void), const char *ext)
{
  size_t length;
  D_08AF14A0 = 0;
  D_08AF149C = 0;
  if (0 == dnas)
  {
    func_08974464(1);
    return 0;
  }
  if (0 == ext)
  {
    func_089848EC(0, D_08A237B4);
    return -1;
  }
  length = strlen(ext);
  if (length == 0 || length > 4)
  {
    func_089848EC(0, D_08A2378C);
    return -1;
  }
  memcpy(D_08AF14A4, ext, length);
  D_08AF14A0 = D_08AF14A4;
  D_08AF149C = dnas;
  func_08974464(0);
  return 0;
}
