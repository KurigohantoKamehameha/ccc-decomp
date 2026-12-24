struct Key
{
  int kind;
  const char *path;
  int f8;
  int fC;
};
extern int func_0896FE88(const char *, int *);
extern int func_08972014(const char *) __attribute__((pure));
extern int func_08974404(int);
extern void func_0897313C(int, struct Key *, int);
extern void func_08973284(int, int, int);
extern void func_08973368(int, int, int);
void func_089732C0(int binder, const char *path, int out)
{
  struct Key key;
  int id;
  int index;
  if (func_0896FE88(path, &id) != 0)
  {
    func_08973368(binder, id, out);
    return;
  }
  index = func_08972014(path);
  if (index >= 0)
  {
    func_08973284(binder, index, out);
    return;
  }
  index = 2;
  key.kind = index;
  key.path = path;
  func_0897313C(func_08974404(binder), &key, out);
}
