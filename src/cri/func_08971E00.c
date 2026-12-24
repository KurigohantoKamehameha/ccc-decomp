struct Info { int f00, f04; long long offset; int size, extract, f18, binder; };
extern void func_0896F42C(struct Info *);
extern int func_0897D6D4(const char *, const char *);

int func_08971E00(struct Info *info, const char *a, const char *b, struct Info *out)
{
  if (out != 0)
    func_0896F42C(out);
  if (func_0897D6D4(a, b) != 0)
    return 0;
  if (out != 0)
  {
    out->f00 = info->f00;
    out->offset = info->offset;
    out->size = info->size;
    out->extract = info->extract;
    out->f18 = info->f18;
    out->binder = info->binder;
  }
  return 1;
}
