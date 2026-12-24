struct Raw
{
  int f0;
  int f4;
  int f8;
  int fC;
  long long offset;
  long long f18;
  long long f20;
};
struct Info
{
  int f0;
  int f4;
  long long offset;
};
struct Toc
{
  int kind;
  char pad04[0x24];
  char header[0xA0];
  char table[0x90];
  long long base;
};
extern long long func_089834A8(void *);
extern int func_0898118C(void *, struct Raw *, int);
int func_08975914(struct Toc *toc, struct Info *out, int id)
{
  struct Raw raw;
  if (((toc->kind == 0x12) && (func_089834A8(toc->header) != 0)) && (func_0898118C(toc->table, &raw, id) != 0))
  {
    out->f4 = raw.fC;
    out->f0 = raw.f8;
    out->offset = raw.offset + toc->base;
    return 1;
  }
  out->f0 = (out->f4 = 0);
  out->offset = 0;
  return 0;
}
