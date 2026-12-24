extern const char D_08A247E4[], D_08A24818[];
extern void func_089848EC(int, const char *);
struct Writer { int f00, f04, status, f0C, f10, f14; long long offset, size; int f28[4]; long long f38, f40, limit; int f50; char f54, f55, f56, f57, f58, f59; int f5C; };

int func_0897FF34(struct Writer *writer, int a, int b, int c, int d, int e, int f, int g, int h, long long offset, long long size, int k, long long limit)
{
  if (writer->status != 0 && writer->status != 6 && writer->status != 7)
  {
    func_089848EC(0, D_08A24818);
    return -1;
  }
  if (size > limit)
  {
    func_089848EC(0, D_08A247E4);
    return -1;
  }
  writer->f00 = a;
  writer->f10 = f;
  writer->f5C = g;
  writer->f04 = b;
  writer->f55 = h;
  writer->f56 = c;
  writer->f57 = d;
  writer->f58 = e;
  writer->offset = offset;
  writer->size = size;
  writer->f38 = 0;
  writer->f40 = 0;
  writer->status = 1;
  writer->f50 = k;
  writer->f59 = 0;
  writer->f0C = 0;
  writer->limit = limit;
  return 0;
}
