#include "game/addr.h"

extern unsigned strlen(const char *);
extern int func_0897D498(char *, unsigned, const char *);
void func_0897D7B0(char *out, unsigned size, const char *dir, const char *name)
{
  unsigned length = 0;
  const char *text;
  out[0] = 0;
  if (dir != 0)
  {
    length = strlen(dir);
    if (length != 0)
    {
      func_0897D498(out, size, dir);
      if (((size >= 2) && ((out[length - 1] != '/') && (out[length - 1] != '\\'))) && (length <= (size - 2)))
      {
        out[length] = '/';
        out[length + 1] = 0;
        length++;
      }
    }
    if (size < length)
    {
      return;
    }
  }
  if (name == 0)
  {
    return;
  }
  text = name;
  if ((length != 0) && ((out[length - 1] == '/') || (out[length - 1] == '\\')))
  {
    for (; (*text) != 0; text++)
    {
      if (((*text) != '/') && ((*text) != '\\'))
      {
        break;
      }
    }

  }
  if ((*text) != 0)
  {
    func_0897D498(out + length, size - length, text);
  }
}
