/* 0x0897C1E8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct S S;
extern char D_08A23E04[1];
extern char D_08A23E10[1];
void func_08984A78(int, const char *, int);
int func_08984348(void *, int);
int func_0897C284(void *);
struct S
{
  char p[196];
  int lk;
};
int func_0897C1E8(struct S *s)
{
  int new_var2;
  int r;
  int new_var;
  new_var2 = s == 0;
  if (new_var2)
  {
    func_08984A78(0, D_08A23E04, -2);
    return -2;
  }
  if (func_08984348(&s->lk, 1) == 1)
  {
    func_08984A78(0, D_08A23E10, -4);
    new_var = -4;
    return new_var;
  }
  r = func_0897C284(s);
  func_08984348(&s->lk, 0);
  return r;
}

