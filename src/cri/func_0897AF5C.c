/* 0x0897AF5C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct S S;
struct S;
typedef void (*F)(int, struct S *);
struct S
{
  char p[0xD2];
  char fD2;
  char q[9];
  F fDC;
  int fE0;
};
void func_0897AF5C(struct S *s)
{
  int new_var;
  F f = s->fDC;
  new_var = s->fE0;
  if (f != 0)
  {
    s->fD2 = 1;
    f(new_var, s);
    s->fD2 = 0;
  }
}

