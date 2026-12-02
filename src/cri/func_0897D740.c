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
