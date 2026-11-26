/* 0x0897D740 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

int func_0897D740(const char *s)
{
  int h = 0;
  int i = 1;
  int k = 0;
  while (*s)
  {
    char c = *s;
    int sep;
    if (k)
    {
      k = 0;
    }
    else
    {
      if ((c == '/') || (c == '\\'))
      {
        c = 0;
      }
      k = 0;
      k = (*s) < k;
    }
    h += c * i;
    s++;
    i++;
  }

  return h;
}

