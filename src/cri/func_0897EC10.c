/* 0x0897EC10 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct S S;
struct S
{
  int f0;
};
int func_0897B170(int, long long, long long, long long, long long);
int func_0897E820(int, int);
long long func_0897C370(int, unsigned *);
long long func_0897EC10(struct S *s, long long a, long long b, long long c, long long d)
{
  unsigned tmp;
  long long r;
  if (b == 0)
  {
    return 0;
  }
  if (func_0897B170(s->f0, a, b, c, d) != 0)
  {
    return -1;
  }
  if (func_0897E820(s->f0, 1) != 2)
  {
    return -1;
  }
  func_0897C370(s->f0, &tmp);
  r = tmp;
  return r;
}

