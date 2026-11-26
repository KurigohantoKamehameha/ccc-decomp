/* 0x0897B06C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

extern char D_08A23A10[1];
void func_08984A78(int, const char *, int);
int func_0897B318(int, int, int, int, int);
int func_0897B3D0(int, long long, long long, int, long long);
int func_0897B06C(int h, int a, int b, long long x, long long y, int z, long long w)
{
  int r;
  r = h == 0;
  if (r)
  {
    func_08984A78(0, D_08A23A10, -2);
    return -2;
  }
  r = func_0897B318(h, 0, b, -1, a);
  if (r != 0)
  {
    return r;
  }
  return func_0897B3D0(h, x, y, z, w);
}

