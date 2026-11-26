/* 0x0897FCA4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct S S;
extern char D_08A24710[1];
extern char D_08A2471C[1];
void func_08984A78(int, const char *, int);
int func_08984348(void *, int);
int func_0897FD40(void *);
struct S
{
  char p[160];
  int lk;
};
int func_0897FCA4(struct S *s)
{
  int new_var;
  int r;
  new_var = s == 0;
  if (new_var)
  {
    func_08984A78(0, D_08A24710, -2);
    return -2;
  }
  if (func_08984348(&s->lk, 1) == 1)
  {
    func_08984A78(0, D_08A2471C, -4);
    return -4;
  }
  r = func_0897FD40(s);
  func_08984348(&s->lk, 0);
  return r;
}

