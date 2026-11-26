/* 0x08976B54 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct S S;
extern char D_08A22AA4[1];
extern char D_08A22ABC[1];
extern char D_08A22AF4[1];
void *func_0898D2BC(void *, int, unsigned int);
int func_08985054(void *);
void func_089848EC(int, const char *);
struct S
{
  void *f0;
  int f4;
  int f8;
};
struct S *crifsdecomplayla_Create(struct S *s, unsigned int n)
{
  int bad = n < 300;
  struct S **new_var2;
  if (bad)
  {
    func_089848EC(0, D_08A22AF4);
    return 0;
  }
  func_0898D2BC(s, 0, n);
  new_var2 = &s;
  s = *new_var2;
  s->f0 = D_08A22AA4;
  (*new_var2)->f4 = func_08985054(&(*new_var2)->f8);
  if ((*new_var2)->f4 == 0)
  {
    func_089848EC(0, D_08A22ABC);
    return 0;
  }
  return *new_var2;
}

